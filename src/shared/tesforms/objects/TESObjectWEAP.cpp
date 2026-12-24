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

// @f4 0x140347f60
namespace ns_TESObjectWEAP_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TESObjectWEAP_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TESObjectWEAP_lambda_3763db3e_ctor

// @f4 0x140347f80
namespace ns_TESObjectWEAP_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TESObjectWEAP_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TESObjectWEAP_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TESObjectWEAP_lambda_3763db3e_operator_call

// @f4 0x140347fc0
namespace ns_WeaponUtils_GetWeaponBoneName {
void WeaponUtils_InitializeArrays();
extern uint64_t WeaponUtils_weaponToWeaponBoneName[];
extern uint64_t WeaponUtils_InitializeArrays_data_12;

uint64_t* WeaponUtils_GetWeaponBoneName(int index)
{
    WeaponUtils_InitializeArrays();
    if ((unsigned)index <= 0xc)
        return &WeaponUtils_weaponToWeaponBoneName[index];
    return &WeaponUtils_InitializeArrays_data_12;
}
}   // namespace ns_WeaponUtils_GetWeaponBoneName

// @f4 0x140348000
namespace ns_WeaponUtils_IsWeaponAttachBone {
extern uint64_t FixedStrings_strShieldBone;
extern uint64_t FixedStrings_strQuiverBone;
extern uint64_t WeaponUtils_weaponToWeaponBoneName[12];

bool WeaponUtils_IsWeaponAttachBone(uint64_t* p) {
    uint64_t v = *p;
    bool found = v == FixedStrings_strShieldBone || v == FixedStrings_strQuiverBone;
    for (uint32_t i = 0; i < 12 && !found; ++i)
        found = v == WeaponUtils_weaponToWeaponBoneName[i];
    return found;
}
}   // namespace ns_WeaponUtils_IsWeaponAttachBone

// @f4 0x140348080
namespace ns_TESObjectWEAP_RangedData_ctor {
struct StandInConstructedState {
    void* field_0x00;
    int32_t field_0x08;
    float field_0x0c;
    float field_0x10;
    float field_0x14;
    int32_t field_0x18;
    int32_t field_0x1c;
    float field_0x20;
    int32_t field_0x24;
    int32_t field_0x28;
    bool field_0x2c;
};

StandInConstructedState* TESObjectWEAP_RangedData_ctor(StandInConstructedState* object) {
    object->field_0x0c = 0.5f;
    object->field_0x10 = 1.0f;
    object->field_0x00 = nullptr;
    object->field_0x08 = 0;
    object->field_0x14 = 0.33f;
    object->field_0x18 = 0;
    object->field_0x1c = 0;
    object->field_0x20 = 0.25f;
    object->field_0x24 = 0;
    object->field_0x28 = 0;
    object->field_0x2c = true;
    return object;
}
}   // namespace ns_TESObjectWEAP_RangedData_ctor

// @f4 0x1403480c0
namespace ns_TESObjectWEAP_RangedData_LoadFrom {
struct RecordReader {
  const unsigned char *begin;
  unsigned length;
  const unsigned char *cursor;
  unsigned short version;

  template <class T>
  void read(T &value) {
    unsigned char *bytes = reinterpret_cast<unsigned char *>(&value);
    for (unsigned i = 0; i < sizeof(value); ++i) {
      bytes[i] = *cursor;
      ++cursor;
    }
  }
};

struct VersionedRecord {
  unsigned __int64 reference;
  unsigned values[9];
  unsigned char flags;
};

void TESObjectWEAP_RangedData_LoadFrom(VersionedRecord &record, RecordReader &reader) {
  unsigned reference = 0;
  reader.read(record.values[0]);
  reader.read(record.values[1]);
  reader.read(record.values[2]);
  reader.read(record.values[3]);
  reader.read(record.values[4]);
  if (reader.version >= 85)
    reader.read(record.values[5]);
  if (reader.version >= 102)
    reader.read(record.values[6]);
  reader.read(record.flags);
  if (reader.version >= 80)
    reader.read(reference);
  record.reference = reference;
  if (reader.version >= 126)
    reader.read(record.values[8]);
  if (reader.version >= 126)
    reader.read(record.values[7]);
}
}   // namespace ns_TESObjectWEAP_RangedData_LoadFrom

// @f4 0x1403483f0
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

// @f4 0x140348520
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

// @f4 0x140348550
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

class TESForm
{
public:
    virtual ~TESForm();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void CopyFromTemplate(TESForm* source);

    void SetTemporary();
    bool IsTemporary() const { return (bool)((flags >> 14) & 1); }

    void*    sourceFiles;        // +0x08
    uint32_t flags;              // +0x10
};

class OwnedData50
{
public:
    virtual ~OwnedData50();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyFrom(OwnedData50* source);
};

class OwnedData80
{
public:
    virtual ~OwnedData80();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void CopyFrom(OwnedData80* source);

    uint64_t unk08;
    uint64_t unk10;
    int      count;              // +0x18
};

struct HeapArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

struct ItemArray;
struct Array98;

OwnedData50* BGSBlockBashData_ctor(void* memory);
OwnedData80* BGSKeywordForm_ctor(void* memory);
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
    OwnedData50* unk50;
    void*        unk58;
    void*        unk60;
    void*        unk68;
    void*        unk70;
    void*        unk78;
    OwnedData80* unk80;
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

InstanceData& InstanceData::TESObjectWEAP_InstanceData_operator_assign(const InstanceData& src)
{
    unkc8 = src.unkc8;
    unkc4 = src.unkc4;
    unkcc = src.unkcc;
    unkd0 = src.unkd0;
    unkd4 = src.unkd4;
    unkc0 = src.unkc0;
    unkd8 = src.unkd8;
    unkdc = src.unkdc;
    unke0 = src.unke0;
    unk110 = src.unk110;
    unk118 = src.unk118;
    unk120 = src.unk120;
    unk128 = src.unk128;
    unk130 = src.unk130;
    unke4 = src.unke4;
    unke8 = src.unke8;
    unk104 = src.unk104;
    unk137 = src.unk137;
    unkec = src.unkec;
    unk10c = src.unk10c;
    unk132 = src.unk132;
    unk134 = src.unk134;
    unk58 = src.unk58;
    unk68 = src.unk68;
    unk60 = src.unk60;
    unk70 = src.unk70;
    unk78 = src.unk78;
    unk10 = src.unk10;
    unk18 = src.unk18;
    unk20 = src.unk20;
    unk28 = src.unk28;
    unk30 = src.unk30;
    unk38 = src.unk38;
    unk40 = src.unk40;
    unk48 = src.unk48;
    unk114 = src.unk114;
    unkf0 = src.unkf0;
    unk136 = src.unk136;
    unkf4 = src.unkf4;
    unkf8 = src.unkf8;
    unkfc = src.unkfc;
    unk100 = src.unk100;
    unk108 = src.unk108;

    if (src.unk98) {
        SetupBowData(src.unk98);
    } else {
        HeapFree(unk98);
        unk98 = 0;
    }

    if (src.unk80 && src.unk80->count != 0) {
        if (!unk80) {
            void* memory = HeapAllocate(0x20);
            unk80 = memory ? BGSKeywordForm_ctor(memory) : 0;
        }
        unk80->CopyFrom(src.unk80);
    } else {
        delete unk80;
        unk80 = 0;
    }

    if (src.unka0 && src.unka0->size > 0) {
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
        BSTArray_CopyTo_EnchantmentItem(src.unka0, unka0);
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

    if (src.unka8 && src.unka8->size > 0) {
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
        BSTArray_CopyTo_BGSMaterialSwap(src.unka8, unka8);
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

    if (src.unk50) {
        if (!unk50) {
            void* memory = HeapAllocate(0x18);
            unk50 = memory ? BGSBlockBashData_ctor(memory) : 0;
        }
        unk50->CopyFrom(src.unk50);
    } else {
        delete unk50;
        unk50 = 0;
    }

    if (src.unk88) {
        if (src.unk88->IsTemporary()) {
            if (!unk88 || !unk88->IsTemporary()) {
                void* memory = HeapAllocate(0x60);
                unk88 = memory ? BGSAimModel_ctor(memory) : 0;
                unk88->SetTemporary();
            }
            unk88->CopyFromTemplate(src.unk88);
        } else {
            if (unk88 && unk88->IsTemporary())
                delete unk88;
            unk88 = src.unk88;
        }
    } else {
        if (unk88 && unk88->IsTemporary())
            delete unk88;
        unk88 = 0;
    }

    if (src.unk90) {
        if (src.unk90->IsTemporary()) {
            if (!unk90 || !unk90->IsTemporary()) {
                void* memory = HeapAllocate(0x40);
                unk90 = memory ? BGSZoomData_ctor(memory) : 0;
                unk90->SetTemporary();
            }
            unk90->CopyFromTemplate(src.unk90);
        } else {
            if (unk90 && unk90->IsTemporary())
                delete unk90;
            unk90 = src.unk90;
        }
    } else {
        if (unk90 && unk90->IsTemporary())
            delete unk90;
        unk90 = 0;
    }

    if (src.unkb0)
        CopyItemArray(&unkb0, src.unkb0);
    else
        BGSTypedFormValuePair_Clear(&unkb0);

    if (src.unkb8)
        CopyItemArray(&unkb8, src.unkb8);
    else
        BGSTypedFormValuePair_Clear(&unkb8);

    return *this;
}
}   // namespace ns_TESObjectWEAP_InstanceData_operator_assign

// @f4 0x140349070
namespace ns_TESObjectWEAP_InstanceData_Clear {
class Object;
class Type1_88;
class Type2_90;

struct Memberb0_Object
{
	char data[0x8];
};

struct Memberb8_Object
{
	char data[0x8];
};

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	char pad08[0x80];
	Type1_88* p88;
	Type2_90* p90;
	unsigned __int64 u98;
	char pada0[0x10];
	Memberb0_Object kb0;
	Memberb8_Object kb8;
};

class Type1_88
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

class Type2_90
{

public:
	virtual void V0(unsigned int);
	char pad08[0x8];
	unsigned int u10;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
void BGSTypedFormValuePair_Clear(void*);

void TESObjectWEAP_InstanceData_Clear(Object* apThis)
{
	unsigned __int64 v0 = apThis->u98;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v0, false);
	apThis->u98 = 0;
	apThis->V2();
	apThis->V8();
	apThis->V5();
	Type1_88* v1 = apThis->p88;
	if (v1)
	{
	if (((unsigned char)(v1->u10 >> 0xe) & 1))
	{
	v1->V0(1);
	apThis->p88 = 0;
	}
	}
	Type2_90* v2 = apThis->p90;
	if (v2)
	{
	if (((unsigned char)(v2->u10 >> 0xe) & 1))
	{
	v2->V0(1);
	apThis->p90 = 0;
	}
	}
	BGSTypedFormValuePair_Clear(&apThis->kb0);
	BGSTypedFormValuePair_Clear(&apThis->kb8);
}
}   // namespace ns_TESObjectWEAP_InstanceData_Clear

// @f4 0x1403492e0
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
        BGSKeywordForm* keywords;  // 0x80
    };
};

// src: modding community (TBO_InstanceData::GetKeywordData, vtable slot 1)
BGSKeywordForm* TESObjectWEAP::InstanceData::GetKeywordData() const
{
    return keywords;
}
}   // namespace ns_TESObjectWEAP_InstanceData_GetKeywordData

// @f4 0x1403492f0
namespace ns_TESObjectWEAP_InstanceData_CreateKeywordData {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	char pad08[0x78];
	unsigned __int64 u80;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BGSKeywordForm_ctor(unsigned __int64);

void TESObjectWEAP_InstanceData_CreateKeywordData(Object* apThis)
{
	apThis->V2();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x20, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = BGSKeywordForm_ctor(r2);
	apThis->u80 = r3;
	return;
	}
	apThis->u80 = 0;
}
}   // namespace ns_TESObjectWEAP_InstanceData_CreateKeywordData

// @f4 0x140349370
namespace ns_TESObjectWEAP_InstanceData_DeleteKeywordData {
// src: reasoned (an owned object with a deleting destructor in slot 0)
class Owned
{
public:
    virtual void DeleteThis(uint32_t free); // slot 0
};

// src: RTTI (TESObjectWEAP::InstanceData)
struct WeaponInstanceData
{
    void TESObjectWEAP_InstanceData_DeleteKeywordData();

    uint8_t          unk00[0x80];
    Owned* extra; // 0x80
};

// Virtual slot 2: deletes the extra data.
void WeaponInstanceData::TESObjectWEAP_InstanceData_DeleteKeywordData()
{
    if (extra)
        extra->DeleteThis(1);
    extra = NULL;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteKeywordData

// @f4 0x1403493b0
namespace ns_TESObjectWEAP_InstanceData_GetBlockBashData {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* TESObjectWEAP_InstanceData_GetBlockBashData(UnkObject* self) {
    return self->unk50;
}
}   // namespace ns_TESObjectWEAP_InstanceData_GetBlockBashData

// @f4 0x1403493c0
namespace ns_TESObjectWEAP_InstanceData_CreateBlockBashData {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	char pad08[0x48];
	unsigned __int64 u50;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 BGSBlockBashData_ctor(unsigned __int64);

void TESObjectWEAP_InstanceData_CreateBlockBashData(Object* apThis)
{
	apThis->V5();
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r2 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x18, 0, false);
	if (r2)
	{
	unsigned __int64 r3 = BGSBlockBashData_ctor(r2);
	apThis->u50 = r3;
	return;
	}
	apThis->u50 = 0;
}
}   // namespace ns_TESObjectWEAP_InstanceData_CreateBlockBashData

// @f4 0x140349430
namespace ns_TESObjectWEAP_InstanceData_DeleteBlockBashData {
struct RefObject {
    virtual void unk00(int flags) = 0;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    RefObject* ref;
};

void TESObjectWEAP_InstanceData_DeleteBlockBashData(Owner* owner) {
    if (owner->ref != 0)
        owner->ref->unk00(1);
    owner->ref = 0;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteBlockBashData

// @f4 0x140349460
namespace ns_TESObjectWEAP_InstanceData_GetEnchantmentArray {
struct Obj {
    char m_pad_0x0[0xa0];
    void* m_value;
};

void* TESObjectWEAP_InstanceData_GetEnchantmentArray(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectWEAP_InstanceData_GetEnchantmentArray

// @f4 0x140349470
namespace ns_TESObjectWEAP_InstanceData_CreateEnchantmentArray {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, bool a, bool b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0xa0];
    void* unk_a0;
};

extern "C" void TESObjectWEAP_InstanceData_CreateEnchantmentArray(Cls* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*)>(vtbl[8])(self);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x18, false, false);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk_a0 = mem;
    } else {
        self->unk_a0 = nullptr;
    }
}
}   // namespace ns_TESObjectWEAP_InstanceData_CreateEnchantmentArray

// @f4 0x140349500
namespace ns_TESObjectWEAP_InstanceData_DeleteEnchantmentArray {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void TESObjectWEAP_InstanceData_DeleteEnchantmentArray(int64_t argument1)

{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0xa0);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 0xa0) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 0xa0) = 0;
  return;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteEnchantmentArray

// @f4 0x1403495a0
namespace ns_TESObjectWEAP_InstanceData_GetMaterialSwapArray {
struct Obj {
    char m_pad_0x0[0xa8];
    void* m_value;
};

void* TESObjectWEAP_InstanceData_GetMaterialSwapArray(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectWEAP_InstanceData_GetMaterialSwapArray

// @f4 0x1403495b0
namespace ns_TESObjectWEAP_InstanceData_CreateMaterialSwapArray {
// src: PDB 1.10.155
struct BGSMaterialSwap;
struct BGSBlockBashData;
struct BGSKeywordForm;
struct BGSSoundDescriptorForm;
struct BGSImpactDataSet;
struct TESLevItem;
struct TESAmmo;
struct BGSEquipSlot;
struct SpellItem;
struct BGSAimModel;
struct BGSZoomData;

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
struct BSIntrusiveRefCounted {
    volatile uint32_t refCount;
};

// src: PDB 1.10.155
struct TBO_InstanceData : BSIntrusiveRefCounted {
    virtual ~TBO_InstanceData();
    virtual void* GetKeywordData() const;
    virtual void DeleteKeywordData();
    virtual void CreateKeywordData();
    virtual void* GetBlockBashData() const;
    virtual void DeleteBlockBashData();
    virtual void CreateBlockBashData();
    virtual void* GetEnchantmentArray() const;
    virtual void DeleteEnchantmentArray();
    virtual void CreateEnchantmentArray();
    virtual void* GetMaterialSwapArray() const;
    virtual void DeleteMaterialSwapArray();
    virtual void CreateMaterialSwapArray();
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

// @f4 0x140349640
namespace ns_TESObjectWEAP_InstanceData_DeleteMaterialSwapArray {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void TESObjectWEAP_InstanceData_DeleteMaterialSwapArray(int64_t argument1)

{
  int64_t *value1;

  value1 = *(int64_t **)(argument1 + 0xa8);
  if (value1 != (int64_t *)0x0) {
    if (*value1 != 0) {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(value1));
      *(uint32_t *)(value1 + 2) = 0;
    }
    BSTArrayBase_dtor((uint64_t)(value1 + 2));
    BSTArrayHeapAllocator_dtor((uint64_t)(value1));
    if (MemoryManager_Instance_uiinitFence != 2) {
      MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
    }
    MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    *(uint64_t *)(argument1 + 0xa8) = 0;
    return;
  }
  *(uint64_t *)(argument1 + 0xa8) = 0;
  return;
}
}   // namespace ns_TESObjectWEAP_InstanceData_DeleteMaterialSwapArray

// @f4 0x1403496e0
namespace ns_TESObjectWEAP_InstanceData_GetWeight {
struct Obj {
    char m_pad_0x0[0xec];
    float m_value;
};

float TESObjectWEAP_InstanceData_GetWeight(Obj* self) { return self->m_value; }
}   // namespace ns_TESObjectWEAP_InstanceData_GetWeight

// @f4 0x1403496f0
namespace ns_TESObjectWEAP_InstanceData_GetValue {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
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
    unsigned int unk10c;
};

unsigned int TESObjectWEAP_InstanceData_GetValue(C* self)
{
    return self->unk10c;
}
}   // namespace ns_TESObjectWEAP_InstanceData_GetValue

// @f4 0x140349700
namespace ns_TESObjectWEAP_InstanceData_GetColorRemappingIndex {
float TESObjectWEAP_InstanceData_GetColorRemappingIndex(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x100);
}
}   // namespace ns_TESObjectWEAP_InstanceData_GetColorRemappingIndex

// @f4 0x140349710
namespace ns_TESObjectWEAP_InstanceData_PostApplyMods {
// src: PC_PDB_2019 0x140349710
void WeaponUtils_FillInstanceAnimationTimes(void* obj, void* data);
struct Globals { uint8_t pad[0x10]; volatile uint32_t flags; };
extern Globals* pPlayer_2;
struct InstanceData { void PostApplyMods(const void* apObj); };
void InstanceData::PostApplyMods(const void* apObj)
{
    auto f = pPlayer_2->flags;
    if ((((unsigned char)(f >> 3)) & 1) && apObj)
        WeaponUtils_FillInstanceAnimationTimes((void*)apObj, this);
}
}   // namespace ns_TESObjectWEAP_InstanceData_PostApplyMods

// @f4 0x140349740
namespace ns_TESObjectWEAP_InstanceData_PostAttach3D {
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
	virtual Node* Get();      // slot 4, +0x20
	char pad08[0x108 - 8];
	uint64_t flags;                     // 0x108
};

struct Target
{
	virtual void v0();
	virtual void Destroy();             // +8
	volatile long refCount;             // 0x08 (shared with vptr slot; see below)
};

struct Obj
{
	virtual void v0();
	virtual void v1();
	virtual void v2();
	virtual void v3();
	virtual Node* Get();      // +0x20
};

struct Ref
{
	virtual void v0();
	virtual void Destroy();
	volatile long refCount;             // 0x08
	char pad0c[0x108 - 0xc];
	uint64_t flags;                     // 0x108
};

struct Visitor
{
	Ref** slot;
};

void TBO_InstanceData_PostAttach3D(void* self);
void BSVisit_TraverseScenegraphNodes_lambda_addf6805(void* node, Visitor* v);
void BSGraphics_Utility_CombineIntoCombinedTriShapes(Ref* ref, bool a, int b, int c);

void TESObjectWEAP_InstanceData_PostAttach3D(void* self, Obj* obj, void* unused)
{
	TBO_InstanceData_PostAttach3D(self);
	if (obj)
	{
		Node* node = (Node*)obj->Get();
		if (node && TESObjectWEAP_AutomaticWeaponCombinationS)
		{
			if (node->Get())
			{
				Ref* ref = 0;
				Visitor v;
				v.slot = &ref;
				BSVisit_TraverseScenegraphNodes_lambda_addf6805(node, &v);
				BSGraphics_Utility_CombineIntoCombinedTriShapes(ref, true, 0, 0);
				ref->flags &= 0xffffffffbfffffffULL;
				Ref* p = ref;
				if (p && AtomicDecrement(&p->refCount) == 0)
					p->Destroy();
			}
		}
	}
}
}   // namespace ns_TESObjectWEAP_InstanceData_PostAttach3D

// @f4 0x1403497f0
namespace ns_TESObjectWEAP_Data_Load {
// The file a record is loaded from; only its format version is used here.
struct SourceFile
{
    char pad000[0x2B0];
    unsigned short formatVersion;   // 0x2B0
};

// A form looked up by its identifier.
struct LinkedForm
{
    char pad00[0x14];
    unsigned int formID;            // 0x14
};

// The settings block filled from the record, field by field.
struct Settings
{
    char pad000[0x10];
    unsigned __int64 value10;       // 0x10
    unsigned __int64 value18;       // 0x18
    unsigned __int64 value20;       // 0x20
    unsigned __int64 value28;       // 0x28
    unsigned __int64 value30;       // 0x30
    unsigned __int64 value38;       // 0x38
    unsigned __int64 value40;       // 0x40
    unsigned __int64 value48;       // 0x48
    char pad050[0x68 - 0x50];
    unsigned __int64 value68;       // 0x68
    char pad070[0xC0 - 0x70];
    unsigned int unkC0;             // 0xC0
    unsigned int unkC4;             // 0xC4
    unsigned int unkC8;             // 0xC8
    unsigned int unkCC;             // 0xCC
    unsigned int unkD0;             // 0xD0
    unsigned int unkD4;             // 0xD4
    unsigned int unkD8;             // 0xD8
    unsigned int unkDC;             // 0xDC
    unsigned int unkE0;             // 0xE0
    unsigned int unkE4;             // 0xE4
    char padE8[0xEC - 0xE8];
    unsigned int unkEC;             // 0xEC
    char padF0[0xF4 - 0xF0];
    unsigned int unkF4;             // 0xF4
    unsigned int unkF8;             // 0xF8
    unsigned int unkFC;             // 0xFC
    char pad100[0x108 - 0x100];
    unsigned int unk108;            // 0x108
    unsigned int unk10C;            // 0x10C
    unsigned int flags110;          // 0x110
    unsigned int unk114;            // 0x114
    unsigned int unk118;            // 0x118
    char pad11C[0x120 - 0x11C];
    unsigned __int64 linkA;         // 0x120
    unsigned __int64 linkB;         // 0x128
    unsigned short unk130;          // 0x130
    unsigned short unk132;          // 0x132
    unsigned short unk134;          // 0x134
    unsigned char unk136;           // 0x136
    unsigned char unk137;           // 0x137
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

    bool oldFormat = file->formatVersion < 0x2E;

    unsigned int value;
    ReadValue(cursor, value);
    unsigned int linkIDA = 0;
    unsigned int linkIDB = 0;
    ReadValue(cursor, settings->unkC8);
    if (file->formatVersion >= 0x3D)
    {
        ReadValue(cursor, settings->unkC4);
    }
    ReadValue(cursor, settings->unkCC);
    ReadValue(cursor, settings->unkD0);
    ReadValue(cursor, settings->unkD4);
    ReadValue(cursor, settings->unkD8);
    ReadValue(cursor, settings->unkDC);
    if (file->formatVersion < 0x57)
    {
        cursor.position += 4;
    }
    ReadValue(cursor, settings->unkE0);
    ReadValue(cursor, settings->unk118);
    ReadValue(cursor, linkIDA);
    ReadValue(cursor, linkIDB);
    if (file->formatVersion < 0x4E)
    {
        LinkedForm* formA = ActorValue_RemapActorValueIndex(linkIDA);
        settings->linkA = formA ? (unsigned __int64)formA->formID : 0;
        LinkedForm* formB = ActorValue_RemapActorValueIndex(linkIDB);
        settings->linkB = formB ? (unsigned __int64)formB->formID : 0;
    }
    else
    {
        settings->linkA = linkIDA;
        settings->linkB = linkIDB;
    }
    if (file->formatVersion < 0x48)
    {
        settings->unkD8 = 0;
    }
    settings->value68 = value;

    if (oldFormat)
    {
        unsigned short oldFlags;
        ReadValue(cursor, oldFlags);
        settings->flags110 = oldFlags & 0x34FF;
    }
    else
    {
        ReadValue(cursor, settings->flags110);
    }
    ReadValue(cursor, settings->unk130);
    if (file->formatVersion < 0x43)
    {
        ReadValue(cursor, settings->unk136);
        cursor.position += 1;
    }
    if (file->formatVersion < 0x4C)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->unk137);
    if (oldFormat)
    {
        unsigned char extraFlags;
        ReadValue(cursor, extraFlags);
        settings->flags110 |= (extraFlags & 0xBB) << 14;
    }
    if (file->formatVersion < 0x4D)
    {
        cursor.position += 1;
    }
    ReadValue(cursor, settings->unkE4);
    if (file->formatVersion >= 0x36)
    {
        ReadValue(cursor, settings->unkEC);
        ReadValue(cursor, settings->unk10C);
        ReadValue(cursor, settings->unk132);
    }
    if (file->formatVersion >= 0x37)
    {
        ReadValue(cursor, settings->unk114);
        ReadValue(cursor, value);
        settings->value10 = value;
        ReadValue(cursor, value);
        settings->value18 = value;
        ReadValue(cursor, value);
        settings->value20 = value;
        ReadValue(cursor, value);
        settings->value28 = value;
        ReadValue(cursor, value);
        settings->value30 = value;
        ReadValue(cursor, value);
        settings->value38 = value;
        ReadValue(cursor, value);
        settings->value40 = value;
        if (file->formatVersion >= 0x7B)
        {
            ReadValue(cursor, value);
            settings->value48 = value;
        }
    }
    unsigned short version = file->formatVersion;
    if (version >= 0x43)
    {
        if (version < 0x6C)
        {
            float oldValue = 0.0f;
            ReadValue(cursor, oldValue);
            settings->unk136 = (unsigned char)(unsigned int)oldValue;
        }
        else
        {
            ReadValue(cursor, settings->unk136);
        }
    }
    if (file->formatVersion >= 0x4A)
    {
        ReadValue(cursor, settings->unkC0);
    }
    if (file->formatVersion >= 0x4B)
    {
        ReadValue(cursor, settings->unk134);
    }
    if (file->formatVersion >= 0x4D)
    {
        ReadValue(cursor, settings->unkF4);
    }
    if (file->formatVersion >= 0x67)
    {
        ReadValue(cursor, settings->unkF8);
    }
    if (file->formatVersion >= 0x69)
    {
        ReadValue(cursor, settings->unkFC);
    }
    if (file->formatVersion >= 0x57)
    {
        ReadValue(cursor, settings->unk108);
    }
}
}   // namespace ns_TESObjectWEAP_Data_Load

// @f4 0x14034a2c0
namespace ns_TESObjectWEAP_Data_LoadCriticalData {
// src: PC_PDB_2019 0x14034a2c0

class TESFile {
public:
    uint8_t unk00[0x2b0];
    uint16_t formVersion;

    bool GetChunkData(void* data, uint32_t maxSize);
};

namespace TESObjectWEAP {

struct Data {
    uint8_t unk00[0x78];
    uint64_t val78;
    uint8_t unk80[0x68];
    uint32_t valE8;
    uint8_t unkEC[0x18];
    float val104;
    uint8_t unk108[8];
    uint32_t flags110;

    void LoadCriticalData(TESFile* file);
};

struct ChunkReader {
    uint8_t buf[0x20];
    uint8_t* ptr;
    uint16_t unk28;

    uint8_t ReadByte() {
        return *ptr++;
    }
    void Skip(int n) {
        ptr += n;
    }
    void Read4(uint8_t* dst) {
        dst[0] = ReadByte();
        dst[1] = ReadByte();
        dst[2] = ReadByte();
        dst[3] = ReadByte();
    }
};

void Data::LoadCriticalData(TESFile* file) {
    ChunkReader r;
    r.unk28 = 0;
    r.ptr = r.buf;
    file->GetChunkData(r.buf, 0x20);
    uint16_t ver = file->formVersion;
    bool oldVer = ver < 0x2e;
    if (ver < 0x75) {
        r.Skip(2);
    } else {
        r.Read4(reinterpret_cast<uint8_t*>(&val104));
    }
    if (oldVer) {
        r.Skip(2);
    }
    r.Read4(reinterpret_cast<uint8_t*>(&valE8));
    if (oldVer) {
        bool b = r.ReadByte() != 0;
        if (b) {
            flags110 |= 0x100;
        }
        r.Skip(3);
    }
    uint32_t v78;
    r.Read4(reinterpret_cast<uint8_t*>(&v78));
    val78 = v78;
}

}
}   // namespace ns_TESObjectWEAP_Data_LoadCriticalData

// @f4 0x14034a410
namespace ns_TESObjectWEAP_Data_Init {
struct PluginFile;
struct SoundDescriptor;

class SpellItem : public TESForm {};
class TESAmmo : public TESForm {};
class TESLevItem : public TESForm {};
class BGSImpactDataSet : public TESForm {};
class BGSAimModel : public TESForm {};
class BGSZoomData : public TESForm {};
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

struct RangedWeaponData {
    FormLink<BGSProjectile> projectile;
};

struct WeaponInstance {
    void* methods;
    uint32_t references;
    FormLink<SoundDescriptor> attackSound;
    FormLink<SoundDescriptor> firstPersonAttackSound;
    FormLink<SoundDescriptor> attackLoopSound;
    FormLink<SoundDescriptor> failedAttackSound;
    FormLink<SoundDescriptor> idleSound;
    FormLink<SoundDescriptor> equipSound;
    FormLink<SoundDescriptor> unequipSound;
    FormLink<SoundDescriptor> fastEquipSound;
    void* bashData;
    FormLink<BGSImpactDataSet> impactData;
    FormLink<TESLevItem> npcAmmoList;
    FormLink<TESAmmo> ammo;
    void* equipSlot;
    FormLink<SpellItem> spellEffect;
    void* keywords;
    FormLink<BGSAimModel> aimModel;
    FormLink<BGSZoomData> zoomData;
    RangedWeaponData* rangedData;
    void* enchantments;
    void* materialSwaps;
    void* damageTypes;
    void* actorValues;
    float attackTime, reloadSpeed, speed, reach, minimumRange, maximumRange, attackDelay;
    unsigned char otherWeaponStats[0x44];
    FormLink<ActorValueInfo> skill;
    FormLink<ActorValueInfo> resistance;
};

// Normalize weapon data and resolve the file-local references in the instance.
void TESObjectWEAP_Data_Init(WeaponInstance* weapon, TESForm* owner)
{
    if (weapon->speed <= 0) weapon->speed = 1;
    if (weapon->reloadSpeed <= 0) weapon->reloadSpeed = 1;
    if (weapon->attackDelay < 0) weapon->attackDelay = 0;
    if (weapon->reach <= 0) weapon->reach = 1;
    uint32_t formId;
    weapon->ammo.Resolve(owner, formId);
    weapon->npcAmmoList.Resolve(owner, formId);
    weapon->attackSound.Resolve(owner, formId);
    weapon->firstPersonAttackSound.Resolve(owner, formId);
    weapon->attackLoopSound.Resolve(owner, formId);
    weapon->failedAttackSound.Resolve(owner, formId);
    weapon->idleSound.Resolve(owner, formId);
    weapon->equipSound.Resolve(owner, formId);
    weapon->unequipSound.Resolve(owner, formId);
    weapon->fastEquipSound.Resolve(owner, formId);
    weapon->spellEffect.Resolve(owner, formId);
    weapon->impactData.Resolve(owner, formId);
    weapon->aimModel.Resolve(owner, formId);
    weapon->zoomData.Resolve(owner, formId);
    if (weapon->skill.form) weapon->skill.Resolve(owner, formId);
    if (weapon->resistance.form) weapon->resistance.Resolve(owner, formId);
    if (weapon->rangedData && weapon->rangedData->projectile.form)
        weapon->rangedData->projectile.Resolve(owner, formId);
}
}   // namespace ns_TESObjectWEAP_Data_Init

// @f4 0x14034a920
namespace ns_GetComponentsWEAP {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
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

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSModelMaterialSwap : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPreloadable : public BaseFormComponent
{
};

class BGSMessageIcon : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t unk08;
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
    AttachParentArray attachParents;   // 0x2e8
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
BaseFormComponent* GetComponentsWEAP(TESForm* form, unsigned int componentID)
{
    TESObjectWEAP* const item = static_cast<TESObjectWEAP*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (componentID == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (componentID == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (componentID == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace ns_GetComponentsWEAP

// @f4 0x14034a970
namespace ns_TESObjectWEAP_RegisterWeaponFiredEvent {
void BSTEventSource_WeaponFiredEvent_RegisterSink(void* owner, void* object);

extern unsigned char WeaponUtils_WeaponFiredEventSource[];

void TESObjectWEAP_RegisterWeaponFiredEvent(void* object)
{
    BSTEventSource_WeaponFiredEvent_RegisterSink(WeaponUtils_WeaponFiredEventSource, object);
}
}   // namespace ns_TESObjectWEAP_RegisterWeaponFiredEvent

// @f4 0x14034a990
namespace ns_TESObjectWEAP_UnregisterWeaponFiredEvent {
extern unsigned char WeaponUtils_WeaponFiredEventSource[];
void BSTEventSource_WeaponFiredEvent_UnregisterSink(void*, void*);

void TESObjectWEAP_UnregisterWeaponFiredEvent(void* first)
{
    BSTEventSource_WeaponFiredEvent_UnregisterSink(WeaponUtils_WeaponFiredEventSource, first);
}
}   // namespace ns_TESObjectWEAP_UnregisterWeaponFiredEvent

// @f4 0x14034a9b0
namespace ns_TESObjectWEAP_SendWeaponFiredEvent {
// src: reasoned name

extern unsigned char WeaponUtils_WeaponFiredEventSource[];
void* BSTEventSource_WeaponFiredEvent_Notify(void*, void*);

void* TESObjectWEAP_SendWeaponFiredEvent(char* rcx)
{
    return BSTEventSource_WeaponFiredEvent_Notify(WeaponUtils_WeaponFiredEventSource, rcx);
}
}   // namespace ns_TESObjectWEAP_SendWeaponFiredEvent

// @f4 0x14034aec0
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
struct Part70{void* field00;void BGSLocalizedString_ctor();};
struct Part78{void* field00; void* field08; void* field10; void* field18; void* field20; void* field28; void* field30; void* field38;void BGSModelMaterialSwap_ctor();};
struct Partb8{void* field00; void* field08;void TESIcon_ctor();};
struct Partc8{void* field00; void* field08; void* field10;void TESEnchantableForm_ctor();};
struct Parte0{void* field00; void* field08;void BGSDestructibleObjectForm_ctor();};
struct Partf0{void* field00; void* field08;void BGSEquipType_ctor();};
struct Part108{void* field00; void* field08; void* field10;void BGSMessageIcon_ctor();};
struct Part120{void* field00; void* field08; void* field10;void BGSPickupPutdownSounds_ctor();};
struct Part138{void* field00; void* field08; void* field10;void BGSBlockBashData_ctor();};
struct Part150{void* field00; void* field08; void* field10; void* field18;void BGSKeywordForm_ctor();};
struct Part170{void* field00; void* field08; void* field10;void TESDescription_ctor();};
struct Part188{void* field00; void* field08;void BGSInstanceNamingRulesForm_ctor();};
struct Part198{void* field00; void* field08; void* field10; void* field18; void* field20; void* field28; void* field30; void* field38; void* field40; void* field48; void* field50; void* field58; void* field60; void* field68; void* field70; void* field78; void* field80; void* field88; void* field90; void* field98; void* fielda0; void* fielda8; void* fieldb0; void* fieldb8; void* fieldc0; void* fieldc8; void* fieldd0; void* fieldd8; void* fielde0; void* fielde8; void* fieldf0; void* fieldf8; void* field100; void* field108; void* field110; void* field118; void* field120; void* field128; void* field130;void TESObjectWEAP_InstanceData_ctor();};
struct Part2e8{void* field00;void BGSAttachParentArray_ctor();};
struct Form{void* vtable;unsigned long long unk08,unk10;unsigned short unk18;unsigned char type,unk1b;unsigned unk1c;unsigned long long unk020; unsigned long long unk028; unsigned long long unk030; unsigned long long unk038; unsigned long long unk040; unsigned long long unk048; unsigned long long unk050; unsigned long long unk058; unsigned long long unk060;void* vt068;Part70 part70;Part78 part78;Partb8 partb8;Partc8 partc8;Parte0 parte0;Partf0 partf0;void* vt100;Part108 part108;Part120 part120;Part138 part138;Part150 part150;Part170 part170;Part188 part188;Part198 part198;void* value2d0;unsigned long long unk2d8,unk2e0;Part2e8 part2e8;void TESBoundObject_ctor();void TESObjectWEAP_InitializeData();Form* TESObjectWEAP_ctor();};
Form* Form::TESObjectWEAP_ctor(){TESBoundObject_ctor();vt068=TESFullName_vftable;part70.BGSLocalizedString_ctor();part78.BGSModelMaterialSwap_ctor();partb8.TESIcon_ctor();partc8.TESEnchantableForm_ctor();parte0.BGSDestructibleObjectForm_ctor();partf0.BGSEquipType_ctor();vt100=BGSPreloadable_vftable;part108.BGSMessageIcon_ctor();part120.BGSPickupPutdownSounds_ctor();part138.BGSBlockBashData_ctor();part150.BGSKeywordForm_ctor();part170.TESDescription_ctor();part188.BGSInstanceNamingRulesForm_ctor();vtable=TESObjectWEAP_vftable_TESBoundObject;vt068=TESObjectWEAP_vftable_TESFullName;part78.field00=TESObjectWEAP_vftable_BGSModelMaterialSwap;partb8.field00=TESObjectWEAP_vftable_TESIcon;partc8.field00=TESObjectWEAP_vftable_TESEnchantableForm;parte0.field00=TESObjectWEAP_vftable_BGSDestructibleObjectForm;partf0.field00=TESObjectWEAP_vftable_BGSEquipType;vt100=TESObjectWEAP_vftable_BGSPreloadable;part108.field00=TESObjectWEAP_vftable_BGSMessageIcon;part120.field00=TESObjectWEAP_vftable_BGSPickupPutdownSounds;part138.field00=TESObjectWEAP_vftable_BGSBlockBashData;part150.field00=TESObjectWEAP_vftable_BaseFormComponent;part150.field08=TESObjectWEAP_vftable_IKeywordFormBase;part170.field00=TESObjectWEAP_vftable_TESDescription;part188.field00=TESObjectWEAP_vftable_BGSInstanceNamingRulesForm;part198.TESObjectWEAP_InstanceData_ctor();part198.field00=TESObjectWEAP_Data_vftable;value2d0=0;part2e8.BGSAttachParentArray_ctor();type=0x2b;TESObjectWEAP_InitializeData();return this;}
}   // namespace ns_TESObjectWEAP_ctor

// @f4 0x14034b0c0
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

void TESObjectWEAP_dtor(uint64_t *argument1)
{
  *argument1 = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESBoundObject);
  argument1[0xd] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESFullName);
  argument1[0xf] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSModelMaterialSwap);
  argument1[0x17] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESIcon);
  argument1[0x19] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESEnchantableForm);
  argument1[0x1c] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSDestructibleObjectForm);
  argument1[0x1e] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSEquipType);
  argument1[0x20] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSPreloadable);
  argument1[0x21] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSMessageIcon);
  argument1[0x24] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSPickupPutdownSounds);
  argument1[0x27] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSBlockBashData);
  argument1[0x2a] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BaseFormComponent);
  argument1[0x2b] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_IKeywordFormBase);
  argument1[0x2e] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_TESDescription);
  argument1[0x31] = reinterpret_cast<uint64_t>(TESObjectWEAP_vftable_BGSInstanceNamingRulesForm);
  TESObjectWEAP_ClearData();
  BGSAttachParentArray_dtor((uint64_t)(argument1 + 0x5d));
  argument1[0x33] = reinterpret_cast<uint64_t>(TESObjectWEAP_InstanceData_vftable);
  TESObjectWEAP_InstanceData_Clear((uint64_t)(argument1 + 0x33));
  TBO_InstanceData_dtor((uint64_t)(argument1 + 0x33));
  argument1[0x31] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  argument1[0x2e] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSKeywordForm_dtor((uint64_t)(argument1 + 0x2a));
  argument1[0x27] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSPickupPutdownSounds_dtor((uint64_t)(argument1 + 0x24));
  BGSMessageIcon_dtor((uint64_t)(argument1 + 0x21));
  argument1[0x20] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  argument1[0x1e] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  BGSDestructibleObjectForm_dtor((uint64_t)(argument1 + 0x1c));
  argument1[0x19] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  TESTexture_dtor((uint64_t)(argument1 + 0x17));
  BGSModelMaterialSwap_dtor((uint64_t)(argument1 + 0xf));
  BSFixedStringCS_dtor((uint64_t)(argument1 + 0xe));
  argument1[0xd] = reinterpret_cast<uint64_t>(BaseFormComponent_vftable);
  TESBoundObject_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_TESObjectWEAP_dtor

// @f4 0x14034b290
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
        long referenceCount;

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

    if (EmbeddedData()->referenceCount)
        _InterlockedDecrement(&EmbeddedData()->referenceCount);

    Data* data = EmbeddedData();
    DataDispatch()->destroy(data, 0);
    if (data)
        new (data) Data;
    _InterlockedIncrement(&EmbeddedData()->referenceCount);

    FirstAttachment() = 0;
    SecondAttachment() = 0;
    WeaponTemplate* weaponTemplate = 0;
    if (!TESDataHandler_bSaveLoad)
        weaponTemplate = WeaponEquipSlot_pForm;
    Template() = weaponTemplate;
    allocation.Leave();
}
}   // namespace ns_TESObjectWEAP_InitializeData

// @f4 0x14034c0b0
namespace ns_TESObjectWEAP_InitItemImpl {
// src: target RTTI descriptors identify TESForm, TESObjectWEAP and BGSMod::Attachment::Mod.
class TESForm {public:virtual ~TESForm();unsigned f8,fc,flags,f14;void* GetFile(int);void InitItem();void SetInitialized(bool);bool IsDeleted()const{return (flags>>3)&1;}};
namespace BGSMod{namespace Attachment{class Mod:public TESForm{};}}
void TESForm_AddCompileIndex(unsigned&,void*);TESForm* TESForm_GetFormByNumericID(unsigned);extern bool bForceNPCsUseAmmo_uValue_str;
struct Part {void* p;void BGSTypedFormValuePair_InitItem(TESForm*);void TESObjectWEAP_Data_Init(TESForm*);void BGSModelMaterialSwap_ClearDataComponent();void BGSModelMaterialSwap_InitializeDataComponent();};
struct Extra {virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void Resolve(TESForm*);};
class TESObjectWEAP:public TESForm {public:
void* p18;void* p20;void* p28;void* p30;void* p38;void* p40;void* p48;void* p50;void* p58;void* p60;void* p68;void* p70;Part p78;void* p80;void* p88;void* p90;void* p98;void* pa0;void* pa8;void* pb0;void* pb8;void* pc0;void* pc8;void* pd0;void* pd8;void* pe0;void* pe8;void* pf0;void* pf8;void* p100;void* p108;void* p110;void* p118;void* p120;void* p128;void* p130;void* p138;void* p140;void* p148;void* p150;void* p158;void* p160;void* p168;void* p170;void* p178;void* p180;void* p188;void* p190;Part p198;void* p1a0;void* p1a8;void* p1b0;void* p1b8;void* p1c0;void* p1c8;void* p1d0;void* p1d8;void* p1e0;void* p1e8;void* p1f0;void* p1f8;void* p200;void* p208;void* p210;void* p218;void* p220;void* p228;void* p230;void* p238;void* p240;Part p248;Part p250;void* p258;void* p260;void* p268;void* p270;void* p278;void* p280;void* p288;void* p290;void* p298;void* p2a0;unsigned flags2a8,f2ac;void* p2b0;void* p2b8;void* p2c0;void* p2c8;Extra* extra;TESObjectWEAP* parent;BGSMod::Attachment::Mod* mod;bool HasFlag19()const{return (flags2a8>>19)&1;}void CopyFromTemplate();void InitItemImpl();};
void TESObjectWEAP::InitItemImpl(){if(IsDeleted())return;
 p248.BGSTypedFormValuePair_InitItem(this);p250.BGSTypedFormValuePair_InitItem(this);
 unsigned id=0;
 if(mod){id=(unsigned)(size_t)mod;if(id){TESForm_AddCompileIndex(id,GetFile(-1));mod=dynamic_cast<BGSMod::Attachment::Mod*>(TESForm_GetFormByNumericID(id));}}
 if(parent){id=(unsigned)(size_t)parent;if(id){TESForm_AddCompileIndex(id,GetFile(-1));parent=dynamic_cast<TESObjectWEAP*>(TESForm_GetFormByNumericID(id));}}
 if(parent){if(!parent->IsDeleted())parent->InitItem();CopyFromTemplate();}
 else{if(extra)extra->Resolve(this);p198.TESObjectWEAP_Data_Init(this);if(bForceNPCsUseAmmo_uValue_str)flags2a8|=2;}
 p208=pf8;
 if(HasFlag19()){p78.BGSModelMaterialSwap_ClearDataComponent();p78.BGSModelMaterialSwap_InitializeDataComponent();}
 SetInitialized(true);
}
}   // namespace ns_TESObjectWEAP_InitItemImpl

// @f4 0x14034c250
namespace ns_TESObjectWEAP_CopyHelper {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// The member at 0x08 of the extra data; the class is not identified yet.
class UnknownCopy {
public:
    int BSFixedString_QLength();

    void* unk00;
};

// Extra data the object owns at 0x2d0 (0x40 bytes); the class is not identified yet.
class Unknown_Extra {
public:
    virtual ~Unknown_Extra();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30(Unknown_Extra* source);

    UnknownCopy unk08;
};

Unknown_Extra* BGSModelMaterialSwap_ctor(void* memory);

// The member at 0x198; the class is not identified yet.
class Unknown {
public:
    void TESObjectWEAP_InstanceData_operator_assign(Unknown* source);

    void* unk00;
};

// The object being copied; the class is not identified yet.
class LocalUnknown {
public:
    bool IsFlag3Set() const { return (unk10 >> 3) & 1; }
    bool IsFlag14Set() const { return (unk10 >> 14) & 1; }

    int TESObjectWEAP_GetMeleeAttackSpeed();
    void TESObjectWEAP_SetMeleeAttackSpeed(int value);
    void TESObjectWEAP_CopyHelper(LocalUnknown* source);

    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    Unknown unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    void* unk220;
    void* unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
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
    uint64_t unk2b8;
    uint64_t unk2c0;
    uint64_t unk2c8;
    Unknown_Extra* unk2d0;
    void* unk2d8;
    void* unk2e0;
};

// Copies the value at 0x2e0, keeps the extra data at 0x2d0 in step with the source's (creating it when bit 14 is
// set or the source has entries, deleting it otherwise), clears 0x220/0x228 unless bit 3 is set, then copies the
// member at 0x198.
void LocalUnknown::TESObjectWEAP_CopyHelper(LocalUnknown* source)
{
    unk2e0 = source->unk2e0;
    if (IsFlag14Set() || (source->unk2d0 && source->unk2d0->unk08.BSFixedString_QLength() != 0)) {
        if (!unk2d0) {
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            void* memory = MemoryManager_Instance_cbuffer.Allocate(0x40, 0, false);
            unk2d0 = memory ? BGSModelMaterialSwap_ctor(memory) : nullptr;
        }
    } else if (!IsFlag14Set() && unk2d0 && !(source->unk2d0 && source->unk2d0->unk08.BSFixedString_QLength() != 0)) {
        delete unk2d0;
        unk2d0 = nullptr;
    }
    if (unk2d0 && (source->unk2d0 && source->unk2d0->unk08.BSFixedString_QLength() != 0)) {
        unk2d0->Unk30(source->unk2d0);
    }
    if (!IsFlag3Set()) {
        unk220 = nullptr;
        unk228 = nullptr;
    }
    unk198.TESObjectWEAP_InstanceData_operator_assign(&source->unk198);
    TESObjectWEAP_SetMeleeAttackSpeed(source->TESObjectWEAP_GetMeleeAttackSpeed());
}
}   // namespace ns_TESObjectWEAP_CopyHelper

// @f4 0x14034c3d0
#pragma push_macro("OFS")
#pragma push_macro("SUB")
namespace ns_TESObjectWEAP_CopyFromTemplate {
// src: PC_PDB_2019 0x14034c3d0
class BaseFormComponent;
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
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void* vGetDesc();
    void CopyFromTemplate();
    void CopyHelper(TESObjectWEAP* apTemplate);
    char pad[0x2d8 - 8];
    TESObjectWEAP* pTemplate;
};

typedef void (*SlotFn)(void*, void*, void*);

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
    (*(SlotFn**)sub)[5](sub, pTemplate->vGetDesc(), this);
    CopyHelper(pTemplate);
}
}   // namespace ns_TESObjectWEAP_CopyFromTemplate
#pragma pop_macro("OFS")
#pragma pop_macro("SUB")

// @f4 0x14034c570
namespace ns_TESObjectWEAP_CreateInstanceData {
class TBO_InstanceData {
public:
    virtual ~TBO_InstanceData();
    uint8_t unk08[8];
};

class TESObjectWEAP {
public:
    virtual TBO_InstanceData* CreateInstanceData(TBO_InstanceData const* apCopyFrom) const;
    uint8_t unk08[0x190];
    uint8_t weaponData[0x138];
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
    TESObjectWEAP_InstanceData* instance;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x138, 0, false);
    if (memory)
        instance = TESObjectWEAP_InstanceData_ctor((TESObjectWEAP_InstanceData*)memory);
    else
        instance = 0;

    if (apCopyFrom)
        TESObjectWEAP_InstanceData_operator_assign(instance, (const TESObjectWEAP_InstanceData*)apCopyFrom);
    else
        TESObjectWEAP_InstanceData_operator_assign(instance, (const TESObjectWEAP_InstanceData*)((uint8_t*)this + 0x198));
    return (TBO_InstanceData*)instance;
}
}   // namespace ns_TESObjectWEAP_CreateInstanceData

// @f4 0x14034c600
namespace ns_TESObjectWEAP_GetDefaultKeyword {
// TESObjectWEAP_GetDefaultKeyword: the pointer at +0x788 of the object BSTSingletonImplicit_BGSDefaultObjectManager_QInstance returns.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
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

// @f4 0x14034c620
namespace ns_TESObjectWEAP_FindEmbeddedWeaponForModAndEquipSlot {
namespace BGSMod { namespace Attachment { class Mod; } }
class BGSEquipSlot;
template <class T> class BSScrapArray;

class TESObjectWEAP {
public:
    static TESObjectWEAP* FindEmbeddedWeaponForModAndEquipSlot(BGSMod::Attachment::Mod* apMod, BGSEquipSlot* apSlot, BSScrapArray<TESObjectWEAP*>* apAllMatchingA);
};

enum ForEachResult { FOREACH_STOP = 0, FOREACH_CONTINUE = 1 };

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
            if (w && func.TESObjectWEAP_lambda_17f8f1b3_operator_call(w) == FOREACH_STOP)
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

// @f4 0x14034c6e0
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
              fRumbleLeftMotorStrength(0.5f),
              fRumbleRightMotorStrength(1.0f),
              fRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              uiRumblePeriod(0),
              uiRumblePattern(0),
              ucNumProjectiles(1)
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
        float fRumbleLeftMotorStrength;       // +0x0c
        float fRumbleRightMotorStrength;      // +0x10
        float fRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t uiRumblePeriod;              // +0x24
        uint32_t uiRumblePattern;             // +0x28
        uint8_t ucNumProjectiles;             // +0x2c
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

// @f4 0x14034c870
namespace ns_TESObjectWEAP_GetProjectile {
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
void *ResolveOverrideWithFallbacks(const void *primary, const void *secondary,
                                   const void *overrideSource) {
  void *value = ResolvePreferredOverrideValue(primary, overrideSource);
  if (!value && secondary)
    value = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(secondary) + 0x160);
  return value;
}
}   // namespace ns_TESObjectWEAP_GetProjectile

// @f4 0x14034c8b0
namespace ns_TESObjectWEAP_SetOverrideProjectile {
void SetRangedData_lambda_9a19d451_BGSProjectile(__int64, __int64, int, __int64);

void TESObjectWEAP_SetOverrideProjectile(__int64 a0, __int64 a1)
{
    __int64 v1001;
    {
      __int64 v1002;
      __int64 v1003;
      {
        int v1004;
        {
          __int64 v_lh0;
          v1001 = (__int64)((__int64)(a1));
          v1002 = (__int64)((__int64)(a0) + (__int64)408);
          v1003 = (__int64)((__int64)&v_lh0);
        }
        v1004 = (unsigned int)((unsigned int)0);
        SetRangedData_lambda_9a19d451_BGSProjectile((__int64)(v1003), (__int64)(v1002), (int)((int)(v1004)), (__int64)(v1001));
      }
    }
    return;
}
}   // namespace ns_TESObjectWEAP_SetOverrideProjectile

// @f4 0x14034c8d0
namespace ns_TESObjectWEAP_GetIronSightFOV {
extern const float BGSZoomData_fDefaultFOVMult;
// src: reasoned — resolves a scalar from instance data, base data or the shared
// default.
float GetInstanceOrBaseScalar(const void *owner, const void *instance) {
  if (instance) {
    const void *data = *reinterpret_cast<void *const *>(
        static_cast<const uint8_t *>(instance) + 0x90);
    if (data)
      return *reinterpret_cast<const float *>(
          static_cast<const uint8_t *>(data) + 0x20);
  }
  const void *data = *reinterpret_cast<void *const *>(
      static_cast<const uint8_t *>(owner) + 0x228);
  if (data)
    return *reinterpret_cast<const float *>(static_cast<const uint8_t *>(data) +
                                            0x20);
  return BGSZoomData_fDefaultFOVMult;
}
}   // namespace ns_TESObjectWEAP_GetIronSightFOV

// @f4 0x14034caa0
namespace ns_TESObjectWEAP_QDefaultFOVMult {
extern float BGSZoomData_fDefaultFOVMult;

float TESObjectWEAP_QDefaultFOVMult()
{
    return BGSZoomData_fDefaultFOVMult;
}
}   // namespace ns_TESObjectWEAP_QDefaultFOVMult

// @f4 0x14034cab0
namespace ns_TESObjectWEAP_CollectSoundKeywords {
struct FoundPointerArgument {
  void *value;
};
extern void *BGSKeywordForm_GetInstanceKeywordData(void *collection, const void *key);
extern void BGSKeywordForm_ForEachKeyword_lambda_dcb01f63(void *object, const FoundPointerArgument *argument);
// src: reasoned — finds a collection entry and forwards a captured pointer.
void UpdateFoundCollectionEntry(void *owner, void *value, const void *key) {
  void *entry = BGSKeywordForm_GetInstanceKeywordData(static_cast<uint8_t *>(owner) + 0x150, key);
  if (entry) {
    FoundPointerArgument argument = {value};
    BGSKeywordForm_ForEachKeyword_lambda_dcb01f63(entry, &argument);
  }
}
}   // namespace ns_TESObjectWEAP_CollectSoundKeywords

// @f4 0x14034cbc0
namespace ns_TESObjectWEAP_Set1stPersonModel {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void* MemoryManager_Allocate(void* heap, size_t size, uint32_t alignment, bool aligned);
int BSFixedString_QLength(void* arg);
void* BGSModelMaterialSwap_ctor(void* memory);

struct Handler
{
    virtual void unk00(int flags);
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30(void* arg);
};

struct Owner
{
    uint8_t unk00[0x2d0];
    Handler* handler;
};

void TESObjectWEAP_Set1stPersonModel(Owner* owner, void* arg)
{
    if (arg != 0 && BSFixedString_QLength((uint8_t*)arg + 8) != 0)
    {
        if (owner->handler == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x40, 0, false);
            owner->handler = memory ? (Handler*)BGSModelMaterialSwap_ctor(memory) : 0;
        }
        owner->handler->unk30(arg);
    }
    else
    {
        Handler* handler = owner->handler;
        if (handler != 0)
        {
            handler->unk00(1);
            owner->handler = 0;
        }
    }
}
}   // namespace ns_TESObjectWEAP_Set1stPersonModel

// @f4 0x14034cc80
namespace ns_TESObjectWEAP_GetDecalTextureSet {
extern "C" void* BGSImpactDataSet_GetImpactData_uint(void* self);

extern "C" void* TESObjectWEAP_GetDecalTextureSet(void* self, void* unused_rdx, void* r8)
{
    void* obj;
    if (r8 != nullptr) {
        obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x58);
    } else {
        obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x1F0);
    }
    if (obj != nullptr) {
        void* result = BGSImpactDataSet_GetImpactData_uint(obj);
        if (result != nullptr) {
            return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x68);
        }
    }
    return nullptr;
}
}   // namespace ns_TESObjectWEAP_GetDecalTextureSet

// @f4 0x14034ccc0
namespace ns_TESObjectWEAP_GetImpactData {
extern void *BGSImpactDataSet_GetImpactData_uint(void *state);
// src: reasoned — resolves state from an override object or the owner's
// default.
void *ResolveOverrideOrOwnerState(void *owner, void *context,
                                  const void *overrideObject) {
  (void)context;
  void *state =
      overrideObject
          ? *reinterpret_cast<void *const *>(
                static_cast<const uint8_t *>(overrideObject) + 0x58)
          : *reinterpret_cast<void **>(static_cast<uint8_t *>(owner) + 0x1F0);
  return state ? BGSImpactDataSet_GetImpactData_uint(state) : 0;
}
}   // namespace ns_TESObjectWEAP_GetImpactData

// @f4 0x14034ccf0
namespace ns_TESObjectWEAP_GetDamagePerSecond {
// A reference-counted engine object: vtable at +0, intrusive count at +8.
// src: RTTI and the shared lock-inc/lock-dec idiom in the executable.
struct RefCounted {
    virtual ~RefCounted() {}
    volatile long refCount;
};

// Stand-in for the argument object; the referenced object lives at +0x68.
struct StandInArg {
    uint64_t f000;
    uint64_t f008;
    uint64_t f010;
    uint64_t f018;
    uint64_t f020;
    uint64_t f028;
    uint64_t f030;
    uint64_t f038;
    uint64_t f040;
    uint64_t f048;
    uint64_t f050;
    uint64_t f058;
    uint64_t f060;
    RefCounted* obj;
};

// Stand-in for the owner; the fallback object lives at +0x200.
struct StandInOwner {
    uint64_t f000;
    uint64_t f008;
    uint64_t f010;
    uint64_t f018;
    uint64_t f020;
    uint64_t f028;
    uint64_t f030;
    uint64_t f038;
    uint64_t f040;
    uint64_t f048;
    uint64_t f050;
    uint64_t f058;
    uint64_t f060;
    uint64_t f068;
    uint64_t f070;
    uint64_t f078;
    uint64_t f080;
    uint64_t f088;
    uint64_t f090;
    uint64_t f098;
    uint64_t f0a0;
    uint64_t f0a8;
    uint64_t f0b0;
    uint64_t f0b8;
    uint64_t f0c0;
    uint64_t f0c8;
    uint64_t f0d0;
    uint64_t f0d8;
    uint64_t f0e0;
    uint64_t f0e8;
    uint64_t f0f0;
    uint64_t f0f8;
    uint64_t f100;
    uint64_t f108;
    uint64_t f110;
    uint64_t f118;
    uint64_t f120;
    uint64_t f128;
    uint64_t f130;
    uint64_t f138;
    uint64_t f140;
    uint64_t f148;
    uint64_t f150;
    uint64_t f158;
    uint64_t f160;
    uint64_t f168;
    uint64_t f170;
    uint64_t f178;
    uint64_t f180;
    uint64_t f188;
    uint64_t f190;
    uint64_t f198;
    uint64_t f1a0;
    uint64_t f1a8;
    uint64_t f1b0;
    uint64_t f1b8;
    uint64_t f1c0;
    uint64_t f1c8;
    uint64_t f1d0;
    uint64_t f1d8;
    uint64_t f1e0;
    uint64_t f1e8;
    uint64_t f1f0;
    uint64_t f1f8;
    RefCounted* fallback;
};

// Context filled in by the resolver; the counted pointer lives at +8.
struct ResolveContext {
    void* first;
    RefCounted* second;
};

void BGSObjectInstance_ctor_TESForm(ResolveContext* out, void* owner, void* arg);
float CombatFormulas_CalcWeaponDamagePerSecond(int a, int b, ResolveContext* ctx, void* object);

int TESObjectWEAP_GetDamagePerSecond(StandInOwner* owner, StandInArg* arg) {
    RefCounted* object = arg ? arg->obj : owner->fallback;
    ResolveContext ctx;
    BGSObjectInstance_ctor_TESForm(&ctx, owner, arg);
    int result = (int)CombatFormulas_CalcWeaponDamagePerSecond(0, 0, &ctx, object);
    RefCounted* held = ctx.second;
    if (held && _InterlockedDecrement(&held->refCount) == 0)
        delete held;
    return result;
}
}   // namespace ns_TESObjectWEAP_GetDamagePerSecond

// @f4 0x14034cdd0
namespace ns_TESObjectWEAP_GetSoundLevelValue {
extern float AiFormulas_GetSoundLevelValue(uint32_t mode, float value);
// src: reasoned — evaluates mode and scalar parameters from instance or base
// data.
float EvaluateInstanceOrBaseScalar(const void *owner, const void *instance) {
  if (instance) {
    const uint8_t *data = static_cast<const uint8_t *>(instance);
    return AiFormulas_GetSoundLevelValue(*reinterpret_cast<const uint32_t *>(data + 0x114),
                         *reinterpret_cast<const float *>(data + 0xF0));
  }
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  return AiFormulas_GetSoundLevelValue(*reinterpret_cast<const uint32_t *>(data + 0x2AC),
                       *reinterpret_cast<const float *>(data + 0x288));
}
}   // namespace ns_TESObjectWEAP_GetSoundLevelValue

// @f4 0x14034ce10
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

class BGSAimModel;
class BGSBlockBashData;
class BGSEquipSlot;
class BGSImpactDataSet;
class BGSKeywordForm;
class BGSModelMaterialSwap;
class BGSMaterialSwap;
class BGSZoomData;
class BGSSoundDescriptorForm;
class EnchantmentItem;
class SpellItem;
class TESLevItem;
class TESAmmo;
template <class T0, class T1> class BSTArray;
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

// src: PDB 1.10.155 (BGSProjectileData: iFlags at 0, fExplosionTimer at 0x24, the size 0x90; members not named yet
// are unkNNN at their offsets)
struct BGSProjectileData
{
    unsigned int iFlags;              // 0x00
    float unk004;                     // 0x04  1.0 by InitializeData
    float unk008;                     // 0x08  1000.0 by InitializeData
    float unk00C;                     // 0x0C  1000.0 by InitializeData
    unsigned int unk010;              // 0x10
    unsigned int unk014;              // 0x14
    unsigned int unk018;              // 0x18
    unsigned int unk01C;              // 0x1C
    unsigned int unk020;              // 0x20
    float fExplosionTimer;            // 0x24
    unsigned long long unk028;        // 0x28
    unsigned long long unk030;        // 0x30
    unsigned long long unk038;        // 0x38
    unsigned long long unk040;        // 0x40
    unsigned long long unk048;        // 0x48
    unsigned long long unk050;        // 0x50
    unsigned long long unk058;        // 0x58
    unsigned long long unk060;        // 0x60
    unsigned long long unk068;        // 0x68
    unsigned long long unk070;        // 0x70
    unsigned long long unk078;        // 0x78
    unsigned long long unk080;        // 0x80
    unsigned long long unk088;        // 0x88
};

// src: PDB 1.10.155 (class BGSProjectile: TESForm at 0, its other bases up to 0xC0 are not in the shared headers
// yet and stay unnamed, Data at 0xC0)
class BGSProjectile : public TESForm
{
public:
    unsigned long long unk020;        // 0x020
    unsigned long long unk028;        // 0x028
    unsigned long long unk030;        // 0x030
    unsigned long long unk038;        // 0x038
    unsigned long long unk040;        // 0x040
    unsigned long long unk048;        // 0x048
    unsigned long long unk050;        // 0x050
    unsigned long long unk058;        // 0x058
    unsigned long long unk060;        // 0x060
    unsigned long long unk068;        // 0x068
    unsigned long long unk070;        // 0x070
    unsigned long long unk078;        // 0x078
    unsigned long long unk080;        // 0x080
    unsigned long long unk088;        // 0x088
    unsigned long long unk090;        // 0x090
    unsigned long long unk098;        // 0x098
    unsigned long long unk0A0;        // 0x0A0
    unsigned long long unk0A8;        // 0x0A8
    unsigned long long unk0B0;        // 0x0B0
    unsigned long long unk0B8;        // 0x0B8
    BGSProjectileData Data;           // 0x0C0

    // bit 2 of the flags: the projectile explodes
    bool GetHasExplosion() const { return ((Data.iFlags >> 2) & 1) != 0; }
};

// src: PC_PDB_2019 (class layout): the base of every instance data: its vtable and the reference count (0x10 bytes)
class TBO_InstanceData
{
public:
    virtual ~TBO_InstanceData();

private:
    unsigned int uiRefCount;          // 0x08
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
            BGSProjectile* pProjectile = GetProjectile(pAmmo, apData);
            // Q14: the timer test is spelled with <= (thrown unless the timer is positive): the compiler then compares
            // a zeroed register with the member, as the original does; `> 0.0f` loads the member into a register first
            if (!pProjectile || !pProjectile->GetHasExplosion() || pProjectile->Data.fExplosionTimer <= 0.0f)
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

// @f4 0x14034cee0
namespace ns_TESObjectWEAP_GetWeaponAttackType {
// addr: 0x14034cee0
// src: reasoned name

struct Source {
    char pad0[0x2a8];
    volatile unsigned int flags;
    char pad1[0x2cf - 0x2ac];
    uint8_t state;
};

struct Other {
    char pad0[0x110];
    volatile unsigned int flags;
};

int TESObjectWEAP_GetWeaponAttackType(Source* self, Other* other)
{
    uint8_t state = self->state;
    if (state < 10 || state > 11)
    {
        bool b;
        if (other)
            b = (other->flags >> 15) & 1;
        else
            b = (self->flags >> 15) & 1;
        return b != 0;
    }
    return 2;
}
}   // namespace ns_TESObjectWEAP_GetWeaponAttackType

// @f4 0x14034cf30
namespace ns_TESObjectWEAP_GetFireNodeName {
// src: reasoned name

extern unsigned char WEAPON_PROJECTILE_NODE[];

void* TESObjectWEAP_GetFireNodeName()
{
    return WEAPON_PROJECTILE_NODE;
}
}   // namespace ns_TESObjectWEAP_GetFireNodeName

// @f4 0x14034cf40
namespace ns_TESObjectWEAP_GetFireNode {
// A scene-graph object.  src: reasoned name
struct Object;

// The "ProjectileNode" name.  src: traced string
extern "C" char WEAPON_PROJECTILE_NODE[];
// The "##ProjectileNode" name.  src: traced string
extern "C" char WEAPON_PROJECTILE_NODE_BACKUP[];

// The object that owns the projectile type byte at +0x2cf.  src: reasoned name
struct ProjectileOwner {
    uint8_t m_pad000[0x2cf];  // +0x000
    uint8_t m_uc2cf;          // +0x2cf
};

// The name of an object, hashed by the node lookups.  src: reasoned name
struct ObjectName {
    const void* m_pData;  // +0x00
};

// The found node.  src: reasoned name
struct Object {
    uint8_t m_pad00[0x10];
    ObjectName m_kName;  // +0x10
};

// The recursive node search context.  src: reasoned name
struct NodeSearch {
    int32_t* m_pIndex;       // +0x00
    Object* m_pNode;         // +0x08
    const void* m_pName;     // +0x10
};

// Finds or creates the named child.  src: reasoned name
extern "C" Object* BSUtilities_GetObjectByName(Object* pOwner, const void* pName, bool bLookup, bool bCreate);

// Walks up the parent chain.  src: reasoned name
extern "C" Object* BSFlattenedBoneTree_Find_2(Object* pObject, int32_t iDepth);

// Looks the name up in the node's table and returns its index.  src: reasoned name
extern "C" int32_t BSFlattenedBoneTree_GetBoneIndex(Object* pNode, const void* pName);

// Searches the child at the index.  src: reasoned name
extern "C" bool BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(Object* pNode, int32_t iIndex, NodeSearch* pSearch);

// Builds the child at the index.  src: reasoned name
extern "C" Object* BSFlattenedBoneTree_GetOrCreateBoneNode_int(Object* pNode, int32_t iIndex, bool* pbFlag);

// Returns the projectile node for the object.
// src: reasoned name
Object* TESObjectWEAP_GetFireNode(ProjectileOwner* self, Object* pObject, Object* pNode, bool bFlag)
{
    Object* pChosen = pNode != NULL ? pNode : pObject;
    if ((self->m_uc2cf == 0x0a || self->m_uc2cf == 0x0b) && bFlag)
        return pChosen;

    bool bCreate = true;
    Object* pFound = BSUtilities_GetObjectByName(pChosen, WEAPON_PROJECTILE_NODE, bCreate, bCreate);
    if (pFound == NULL)
    {
        if (pObject != pChosen)
        {
            Object* pParent = BSFlattenedBoneTree_Find_2(pObject, 1);
            if (pParent != NULL)
            {
                int32_t iIndex = BSFlattenedBoneTree_GetBoneIndex(pParent, &pChosen->m_kName);
                int32_t iFound = -1;
                if (iIndex >= 0)
                {
                    int32_t iChild = -1;
                    NodeSearch kSearch = { &iChild, pParent, WEAPON_PROJECTILE_NODE };
                    BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(pParent, iIndex, &kSearch);
                    iFound = iChild;
                }

                bool bSearch = true;
                if (iFound >= 0)
                {
                    pFound = BSFlattenedBoneTree_GetOrCreateBoneNode_int(pParent, iFound, &bSearch);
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

// @f4 0x14034d040
namespace ns_TESObjectWEAP_GetSneakAttackMultiplier {
struct ScalarSetting {
  const char *name;
  float value;
};
extern const ScalarSetting *CombatSneakAttackMultipliersA[];
extern const float real_3f800000;
// src: reasoned — resolves one of twelve category settings with a unit default.
float GetObjectCategoryFactor(const void *object) {
  int8_t category = *(static_cast<const int8_t *>(object) + 0x2CF);
  if (static_cast<uint8_t>(category) <= 11)
    return CombatSneakAttackMultipliersA[category]->value;
  return real_3f800000;
}
}   // namespace ns_TESObjectWEAP_GetSneakAttackMultiplier

// @f4 0x14034d070
namespace ns_TESObjectWEAP_CalculateAttackDamage {
// src: reasoned — combines a stored base magnitude with an instance
// contribution.
float GetObjectBaseAndInstanceMagnitude(const void *owner,
                                        const void *instance) {
  const uint8_t *data = static_cast<const uint8_t *>(owner);
  float value =
      static_cast<float>(*reinterpret_cast<const uint16_t *>(data + 0x132));
  if (instance)
    return value + *reinterpret_cast<const float *>(
                       static_cast<const uint8_t *>(instance) + 0x170);
  if (data[0x137] == 9)
    value = *reinterpret_cast<const float *>(data + 0xE4);
  return value;
}
}   // namespace ns_TESObjectWEAP_CalculateAttackDamage

// @f4 0x14034d0b0
namespace ns_TESObjectWEAP_GetShotsPerSecond {
struct AttackTiming
{
    void* timingTable;
    float windup;
    float release;
    float recovery;
    float transition;
    float extraDelay;
    float firstPersonRate;
};

struct WeaponAttackData
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    AttackTiming* timing;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    float chargeTime;
    float attackSpeed;
    float repeatSpeed;
    float chargeMultiplier;
    float recoverySpeed;
    float reloadSpeed;
    float attackInterval;
    float firingDelay;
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
    } flags;
    uint32_t targetingFlags;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint16_t attackMode;
    uint8_t attackSubmode;
    uint8_t deliveryMode;
    uint16_t animationGroup;
    uint8_t animationVariant;
    int8_t animationType;
};

struct Weapon
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t unk0B0;
    uint64_t unk0B8;
    uint64_t unk0C0;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    WeaponAttackData attackData;
};

float TESObjectWEAP_GetShotsPerSecond(const Weapon* weapon, const WeaponAttackData* instance)
{
    float result = 0.0f;
    float rate;
    const bool useChargeTiming = instance ? instance->flags.useChargeTiming : weapon->attackData.flags.useChargeTiming;
    if (useChargeTiming)
    {
        const float chargeTime = instance ? instance->chargeTime : weapon->attackData.chargeTime;
        float timing;
        if (instance && instance->timing)
        {
            timing = instance->timing->firstPersonRate;
        }
        else
        {
            const AttackTiming* attackTiming = weapon->attackData.timing;
            timing = attackTiming ? attackTiming->firstPersonRate : 0.0f;
        }
        const float speed = instance ? instance->repeatSpeed : weapon->attackData.repeatSpeed;
        rate = timing / speed + chargeTime;
    }
    else
    {
        bool useAnimationTiming = true;
        if ((instance ? instance->attackMode : weapon->attackData.attackMode) != 1)
        {
            useAnimationTiming = instance ? instance->flags.useAnimationTiming : weapon->attackData.flags.useAnimationTiming;
        }
        if (useAnimationTiming)
        {
            float timing = 0.0f;
            const AttackTiming* attackTiming = instance ? instance->timing : 0;
            if (!attackTiming)
            {
                attackTiming = weapon->attackData.timing;
            }
            if (attackTiming)
            {
                timing = attackTiming->extraDelay;
            }
            const float speed = instance ? instance->attackSpeed : weapon->attackData.attackSpeed;
            rate = timing / speed;
        }
        else
        {
            const bool useBurstTiming = instance ? instance->flags.useBurstTiming : weapon->attackData.flags.useBurstTiming;
            if (useBurstTiming)
            {
                const float chargeTime = instance ? instance->chargeTime : weapon->attackData.chargeTime;
                const float speed = instance ? instance->repeatSpeed : weapon->attackData.repeatSpeed;
                rate = chargeTime / speed;
                if (rate > 0.0f)
                {
                    const int animationType = weapon->attackData.animationType;
                    result = static_cast<uint32_t>(animationType + 1) <= 7 ? 5.0f / rate : 20.0f / rate;
                }
                return result;
            }
            const float interval = instance ? instance->attackInterval : weapon->attackData.attackInterval;
            const float speed = instance ? instance->repeatSpeed : weapon->attackData.repeatSpeed;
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

// @f4 0x14034d280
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

struct BSTScatterTableDefaultKVStorage
{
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

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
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
    MELEE_ATTACK_SPEED_MEDIUM = 2
};

// TESForm, only the form ID.  src: modding community (layout)
class TESForm
{
public:
    virtual ~TESForm();

    unsigned int GetFormID() const { return uiFormID; }

    void* pSourceFiles;
    unsigned int uiFormFlags;
    unsigned int uiFormID;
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
    MELEE_ATTACK_SPEED eSpeed = MELEE_ATTACK_SPEED_MEDIUM;
    MeleeAttackSpeedMap.GetValue(GetFormID(), eSpeed);
    return eSpeed;
}
}   // namespace ns_TESObjectWEAP_GetMeleeAttackSpeed

// @f4 0x14034d310
namespace ns_TESObjectWEAP_SetMeleeAttackSpeed {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint32_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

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

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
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
class TESForm
{
public:
    uint32_t GetFormID() const { return iFormID; }

    uint8_t pad00[0x14];
    uint32_t iFormID;           // 14
    uint8_t pad18[0x20 - 0x18];
};

// src: PC_PDB_2019
class TESObjectWEAP : public TESForm
{
public:
    void SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed);
};

// src: PC_PDB_2019 0x14034d310
void TESObjectWEAP::SetMeleeAttackSpeed(MELEE_ATTACK_SPEED aSpeed)
{
    if (aSpeed == 2)
        MeleeAttackSpeedMap_at_8.Remove(GetFormID());
    else
        MeleeAttackSpeedMap_at_8.SetAt(GetFormID(), aSpeed);
}
}   // namespace ns_TESObjectWEAP_SetMeleeAttackSpeed

// @f4 0x14034d470
namespace ns_TESObjectWEAP_GetMeleeAttackSpeedLabel {
extern void* pMeleeAttackSpeedLabels[];

void* TESObjectWEAP_GetMeleeAttackSpeedLabel(int32_t index)
{
    return pMeleeAttackSpeedLabels[index];
}
}   // namespace ns_TESObjectWEAP_GetMeleeAttackSpeedLabel

// @f4 0x14034ddd0
namespace ns_TESObjectWEAP_GetFilledSlotsImpl {
struct TargetStruct
{
    uint8_t unk00[0x2cf];
    int8_t type_id;
};

extern "C" {
    extern uint32_t weaponToBipedObject[];
}

extern "C" uint32_t TESObjectWEAP_GetFilledSlotsImpl(TargetStruct* self)
{
    int32_t type = (int32_t)self->type_id;

    if (type != -1 && type < 0xc)
    {
        return weaponToBipedObject[type];
    }

    return 0xffffffff;
}
}   // namespace ns_TESObjectWEAP_GetFilledSlotsImpl

// @f4 0x14034de00
namespace ns_TESObjectWEAP_GetDesirability {
// GetDesirability: TESObjectWEAP, virtual function slot 73. Builds the weapon instance for
// a_extra and evaluates the value for a_actor from the instance data, falling back to the
// base weapon data when the instance has none.

class InstanceData
{
public:
    virtual ~InstanceData() throw();

    volatile long refCount;
    unsigned char pad0c[0x5c];
    void* weaponData;
};

class TESObjectWEAP;

struct WeaponInstance
{
    WeaponInstance() throw() : object(0), data(0) {}

    ~WeaponInstance() throw()
    {
        InstanceData* counted = data;
        if (counted && _InterlockedDecrement(&counted->refCount) == 0) {
            delete counted;
        }
    }

    TESObjectWEAP* object;
    InstanceData* data;
};

WeaponInstance BGSObjectInstance_ctor_TESForm(TESObjectWEAP* a_weapon, void* a_extra) throw();

class Actor;

float CombatFormulas_CalcCombatWeaponDPS(Actor* a_actor, int a_unk1, WeaponInstance* a_instance, void* a_data, void* a_unk2) throw();

class TESObjectWEAP
{
public:
    virtual void Unk_00();

    float GetDesirability(void* a_extra, Actor* a_actor);

    unsigned char pad008[0x1f8];
    void* weaponData;
};

float TESObjectWEAP::GetDesirability(void* a_extra, Actor* a_actor)
{
    WeaponInstance instance = BGSObjectInstance_ctor_TESForm(this, a_extra);
    void* data = instance.data ? instance.data->weaponData : weaponData;
    return CombatFormulas_CalcCombatWeaponDPS(a_actor, 0, &instance, data, 0);
}
}   // namespace ns_TESObjectWEAP_GetDesirability

// @f4 0x14034de90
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

class QueuedFile;
class TBO_InstanceData;
class TESAmmo;
class BGSProjectile;
class BGSImpactDataSet;
class BGSModelMaterialSwap;
class TESModel;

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

class TESObject : public TESForm
{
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
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESModel : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
};

class BGSModelMaterialSwap : public TESModel
{
public:
    uint64_t unk30;
    uint64_t unk38;
};

class TESIcon : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08;
    uint64_t unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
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
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    AMMO_DATA data;
    uint64_t ShortDesc;
    TESModel ShellCasing;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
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
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
        uint64_t unk40;
        uint64_t unk48;
        uint64_t unk50;
        BGSImpactDataSet* pImpactDataSet;
        uint64_t unk60;
        TESAmmo* pAmmo;
        uint64_t unk70;
        uint64_t unk78;
        uint64_t unk80;
        uint64_t unk88;
        uint64_t unk90;
        RangedData* pRangedData;
        uint64_t unkA0;
        uint64_t unkA8;
        uint64_t unkB0;
        uint64_t unkB8;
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
        uint64_t unk118;
        uint64_t unk120;
        uint64_t unk128;
        uint32_t unk130;
        uint16_t unk134;
        uint8_t unk136;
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
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    Data WeaponData;
    BGSModelMaterialSwap* p1stPersonModel;
    TESObjectWEAP* pTemplate;
    BGSMod::Attachment::Mod* pEmbeddedWeaponMod;
    uint64_t unk2E8;
    uint64_t unk2F0;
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

    BGSImpactDataSet* pImpactDataSet = GetImpactDataSet(pInstanceData);
    if (pImpactDataSet)
    {
        pImpactDataSet->QueueModels(arQueued, aePriority, apParent);
    }

    TESAmmo* pAmmo = GetAmmo(pInstanceData);
    if (pAmmo)
    {
        arQueued->AddRequest(&pAmmo->ShellCasing, BSModelDB::DBTraits::ArgsType(LOD_MULT_ITEMS));
    }

    BGSProjectile* pProjectile = ResolveProjectile(pAmmo, pInstanceData);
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

// @f4 0x14034e010
namespace ns_WeaponFiredEvent_ctor {
struct WeaponFiredEvent_ctor_Object
{
    uint8_t       unk00[0x28];
    volatile long refCount; // 0x28
};

struct WeaponFiredEvent_ctor_Ptr
{
    WeaponFiredEvent_ctor_Ptr(const WeaponFiredEvent_ctor_Ptr& other) : object(other.object)
    {
        WeaponFiredEvent_ctor_Object* o = other.object;
        if (o)
            _InterlockedIncrement(&o->refCount);
        object = o;
    }
    WeaponFiredEvent_ctor_Object* object;
};

// Reasoned: constructor (owner, object reference, extra).
struct WeaponFiredEvent_ctor_Entry
{
    WeaponFiredEvent_ctor_Entry(void* owner, const WeaponFiredEvent_ctor_Ptr& object, void* extra);

    void*             owner;  // 0x00
    WeaponFiredEvent_ctor_Ptr object; // 0x08
    void*             extra;  // 0x10
};

WeaponFiredEvent_ctor_Entry::WeaponFiredEvent_ctor_Entry(void* o, const WeaponFiredEvent_ctor_Ptr& p, void* e) : owner(o), object(p), extra(e)
{
}
}   // namespace ns_WeaponFiredEvent_ctor

// @f4 0x14034e040
namespace ns_WeaponFiredEvent_dtor {
// BSHandleRefObject: the low 10 bits of refCount are the count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// An object whose handle-refcounted base sits at +0x20.
struct Object {
    char pad00[0x20];
    HandleRefObject handleRef;  // 20
};

struct Holder {
    void* vftable;            // 00
    Object* object;  // 08

    void WeaponFiredEvent_dtor();
};

// Drop the reference to the held object.
void Holder::WeaponFiredEvent_dtor()
{
    if (object != NULL)
    {
        HandleRefObject* handleRef = &object->handleRef;
        if ((_InterlockedDecrement(&handleRef->refCount) & 0x3ff) == 0)
        {
            handleRef->DeleteThis();
        }
    }
}
}   // namespace ns_WeaponFiredEvent_dtor

// @f4 0x14034e070
namespace ns_WeaponUtils_HasObject {
class TESLeveledList
{
public:
    bool HasObject(unsigned int aiFormID);
};

struct Entry
{
    char pad00[0x14];
    uint32_t id;                    // 0x14
    char pad18[2];
    uint8_t type;                   // 0x1a
    char pad1b[0x68 - 0x1b];
    TESLeveledList leveledList;     // 0x68
};

struct Link
{
    char pad[8];
    Entry* entry;         // 0x08
};

struct Slot
{
    char pad[0x14];
    uint32_t id;                    // 0x14
};

struct Inner
{
    char pad[0x5f8];
    Slot* slot;           // 0x5f8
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
    bool* result;
    uint32_t* id;
};


class Owner
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual Registry* GetRegistry();      // 0x220

    bool WeaponUtils_HasObject(uint32_t id);

    char pad08[0xd0];
    Link** items;         // 0xd8
    uint32_t count;                 // 0xe0
    char pad0e4[0x1b8 - 0xe4];
    Inner* inner;         // 0x1b8
};

bool Owner::WeaponUtils_HasObject(uint32_t id)
{
    Slot* slot = inner->slot;
    if (!slot || slot->id != id)
    {
        int missing = 1;
        for (uint32_t i = 0; i < count; ++i)
        {
            Entry* entry = items[i]->entry;
            if (entry->id == id || (entry->type == 0x38 && entry->leveledList.HasObject(id)))
            {
                missing = 0;
                i = count;
            }
            else
                missing = 1;
        }
        if (missing)
        {
            bool result = false;
            Functor functor = { &result, &id };
            Registry* registry = GetRegistry();
            registry->list.BSTArray_ForEach_lambda_6f217846(&functor);
            return result;
        }
    }
    return true;
}
}   // namespace ns_WeaponUtils_HasObject

// @f4 0x14034e460
namespace ns_WeaponUtils_FindImportantWeaponSubgraphs {
class TESForm {
public:
  char pad00[0x14];
  unsigned int formID;
  char pad18[2];
  unsigned char formType;
};
class TESRace : public TESForm {};
class IRaceSubGraphDataFunctor;
struct SubgraphIdentifier;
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
  void *heap;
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
  BSTScrapSet<SubgraphIdentifier> *set;
  ScrapArray *raceKeywordBaseArray;
};

struct FindLambda {
  ScrapArray *identifierA;
  bool *bfoundData;
  BSTScrapSet<SubgraphIdentifier> *set;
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
  collector.set = &arImportantIdentifiersA;
  collector.raceKeywordBaseArray = &raceKeywordBaseArray;
  {
    FormArrayT<TESForm *> &races = BSTSingletonSDMBase_pinstanceS_TESDataHandler->raceArray;
    auto it = races.begin();
    TESForm **end = races.end();
    for (; it != end; ++it) {
      TESForm *form = *it;
      if (form && form->formType == 0x11) {
        TESRace *race = static_cast<TESRace *>(form);
        BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(&raceKeywordBaseArray, race);
        BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton->ForEachDataOfRace(
            race->formID,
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

// @f4 0x14034e670
namespace ns_TESObjectWEAP_lambda_3917b636_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_3917b636_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_3917b636_operator_call

// @f4 0x14034e6c0
namespace ns_TESObjectWEAP_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectWEAP_lambda_4b841932_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_4b841932_operator_call

// @f4 0x14034e730
namespace ns_TESObjectWEAP_lambda_b4f61d57_operator_call {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int TESObjectWEAP_lambda_b4f61d57_operator_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_b4f61d57_operator_call

// @f4 0x14034e790
namespace ns_TESObjectWEAP_lambda_8070c6ed_operator_call {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int TESObjectWEAP_lambda_8070c6ed_operator_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_8070c6ed_operator_call

// @f4 0x14034e7e0
namespace ns_TESObjectWEAP_lambda_06749956_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectWEAP_lambda_06749956_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_06749956_operator_call

// @f4 0x14034e810
namespace ns_TESObjectWEAP_lambda_2b784756_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TESObjectWEAP_lambda_2b784756_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_2b784756_operator_call

// @f4 0x14034e890
namespace ns_WeaponProperties_ModKeywords {
void BGSKeywordForm_ModKeywords();

void WeaponProperties_ModKeywords(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace ns_WeaponProperties_ModKeywords

// @f4 0x14034e8a0
namespace ns_WeaponProperties_ModDamageTypes {
class BGSModPropertyMod;
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* damageTypes;  // +0xb0
};

class TESObjectWEAP
{
public:
    char m_pad[0x248];
    DamageTypeArray* damageTypes;  // +0x248 (the weapon's own instance data starts at +0x198)
};

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void BGSTypedFormValuePair_ModValues(DamageTypeArray** list, const BGSModPropertyMod* mod, TESObjectWEAP* baseObject, DamageTypeArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vdDamageTypeValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponDamageTypeValuesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSTypedFormValuePair_ModValues(&data->damageTypes, mod, baseWeapon, baseWeapon->damageTypes, rank);
}
}   // namespace ns_WeaponProperties_ModDamageTypes

// @f4 0x14034e8d0
namespace ns_WeaponProperties_GetDamageTypes {
struct DamageTypeArray;  // list of (damage type, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb0];
    DamageTypeArray* damageTypes;  // +0xb0
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vdDamageTypeValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDamageTypeValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->damageTypes);
    return true;
}
}   // namespace ns_WeaponProperties_GetDamageTypes

// @f4 0x14034e8f0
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
    ActorValueArray* actorValues;  // +0xb8
};

class BGSModPropertyMod;

// Applies one property mod to a (form, value) pair list, using the base object's list for multiplied mods.
void BGSTypedFormValuePair_ModValues(ActorValueArray** list, const BGSModPropertyMod* mod, TESBoundObject* baseObject, ActorValueArray* baseList, unsigned char rank);

// src: reasoned name. Setter of the "vaActorValues" weapon instance property (the string sits next to it
// in the property table).
void SetWeaponActorValuesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    BGSTypedFormValuePair_ModValues(&data->actorValues, mod, baseObject, baseObject->GetBaseInstanceData()->actorValues, rank);
}
}   // namespace ns_WeaponProperties_ModActorValues

// @f4 0x14034e960
namespace ns_WeaponProperties_GetActorValues {
struct ActorValueArray;  // list of (actor value, value) pairs

class TBO_InstanceData
{
public:
    char m_pad[0xb8];
    ActorValueArray* actorValues;  // +0xb8
};

// A typed property value: type 3 holds a pointer to a (form, value) pair list.
struct BGSModPropertyValue
{
    void SetPairList(void* value)
    {
        type = 3;
        p = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "vaActorValues" weapon instance property (the string sits next to it in the property table).
bool GetWeaponActorValuesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetPairList(data->actorValues);
    return true;
}
}   // namespace ns_WeaponProperties_GetActorValues

// @f4 0x14034e980
namespace ns_WeaponProperties_ModEnchantments {
void EnchantmentItem_ModEnchantments();

void WeaponProperties_ModEnchantments(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace ns_WeaponProperties_ModEnchantments

// @f4 0x14034e990
namespace ns_WeaponProperties_ModMaterialSwaps {
void BGSMaterialSwap_ModMaterialSwaps();

void WeaponProperties_ModMaterialSwaps(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace ns_WeaponProperties_ModMaterialSwaps

// @f4 0x14034e9a0
namespace ns_WeaponProperties_ModAimModel {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (flags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int flags;       // +0x10
    unsigned int formID;      // +0x14
    char m_pad18[0x2];
    unsigned char formType;   // +0x1a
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
    BGSAimModel* aimModel;  // +0x88
};

class TESObjectWEAP;

// One property mod: its value, then the operation bits.
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "paAimModel" weapon instance property (the string sits next to it in the
// property table): only an aim model form is taken; a temporary aim model the instance owned is deleted first.
void SetWeaponAimModelProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    TESForm* form = mod->value.form;
    if (form && form->formType == BGSAimModel::kTypeID)
    {
        BGSAimModel* oldAimModel = data->aimModel;
        if (oldAimModel && oldAimModel->IsTemporary())
            delete oldAimModel;
        data->aimModel = static_cast<BGSAimModel*>(form);
    }
}
}   // namespace ns_WeaponProperties_ModAimModel

// @f4 0x14034ea00
namespace ns_WeaponProperties_ModZoomData {
class TESForm
{
public:
    virtual ~TESForm();

    bool IsTemporary() const { return (flags >> 14) & 1; }

    char m_pad[0x8];
    unsigned int flags;       // +0x10
    unsigned int formID;      // +0x14
    char m_pad18[0x2];
    unsigned char formType;   // +0x1a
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
    BGSZoomData* zoomData;  // +0x90
};

class TESObjectWEAP;

// One property mod: its value, then the operation bits.
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pzZoomData" weapon instance property (the string sits next to it in the
// property table): only a zoom data form is taken; a temporary zoom data the instance owned is deleted first.
void SetWeaponZoomDataProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    TESForm* form = mod->value.form;
    if (form && form->formType == BGSZoomData::kTypeID)
    {
        BGSZoomData* oldZoomData = data->zoomData;
        if (oldZoomData && oldZoomData->IsTemporary())
            delete oldZoomData;
        data->zoomData = static_cast<BGSZoomData*>(form);
    }
}
}   // namespace ns_WeaponProperties_ModZoomData

// @f4 0x14034ea90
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

extern "C" void WeaponProperties_GetOriginalRangedData(Cls* out, Obj* obj)
{
    if (obj == nullptr) {
        return;
    }
    Res* res = static_cast<Res*>(obj->vtable->fn2b8(obj));
    Cls* src = res->ptr98;
    if (src != nullptr) {
        out->unk00 = src->unk00;
        out->unk08 = src->unk08;
        out->unk10 = src->unk10;
        out->unk18 = src->unk18;
        out->unk20 = src->unk20;
        out->unk28 = src->unk28;
    }
}
}   // namespace ns_WeaponProperties_GetOriginalRangedData

// @f4 0x14034eb20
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
    virtual void SetSomething(uint32_t a, bool b);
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

BGSZoomData* WeaponProperties_GetOrCreateZoomData(InstanceData* data)
{
    if (!data->pZoomData)
    {
        data->pZoomData = new BGSZoomData();
    }
    else if (!data->pZoomData->IsTemporaryFlag())
    {
        data->pZoomData = new BGSZoomData(*data->pZoomData);
    }
    data->pZoomData->SetTemporary();
    data->pZoomData->SetSomething(0, true);
    return data->pZoomData;
}
}   // namespace ns_WeaponProperties_GetOrCreateZoomData

// @f4 0x14034ec10
namespace ns_WeaponProperties_ModZDCameraOffsetX {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock
{
public:
    ScaleBlock() throw();
    ~ScaleBlock() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock* BGSZoomData_Data_operator_assign(ScaleBlock* zoomData, const ScaleBlock* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetXProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock baseData;
    if (baseWeapon && baseWeapon->zoomData)
        BGSZoomData_Data_operator_assign(&baseData, &baseWeapon->zoomData->data);
    float baseValue = baseData.cameraOffsetX;
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    zoomData->data.cameraOffsetX = BGSMod_Property_Mod_StepValue_float(mod, zoomData->data.cameraOffsetX, baseValue, rank);
}
}   // namespace ns_WeaponProperties_ModZDCameraOffsetX

// @f4 0x14034ecc0
namespace ns_WeaponProperties_GetZDCameraOffsetX {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock
{
public:
    ScaleBlock() throw();
    ~ScaleBlock() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetX" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetXProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetX);
    }
    else
    {
        ScaleBlock defaults;
        value->SetFloat(defaults.cameraOffsetX);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZDCameraOffsetX

// @f4 0x14034ed20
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

struct ScaledEntry
{
    char  pad00[0x30];
    float fValue;  // 30
};

struct ScaleModifier;
float BGSMod_Property_Mod_StepValue_float(ScaleModifier* modifier, float current, float scale, uint8_t level) throw();

struct ScaleTarget;
ScaledEntry* WeaponProperties_GetOrCreateZoomData(ScaleTarget* target) throw();

void WeaponProperties_ModZDCameraOffsetY(ScaleTarget* target, ScaleModifier* modifier, ScaleOwner* owner, uint8_t level)
{
    ScaleBlock block;
    if (owner && owner->pSource)
        block = owner->pSource->block;
    float scale = block.fValue;
    ScaledEntry* entry = WeaponProperties_GetOrCreateZoomData(target);
    entry->fValue = BGSMod_Property_Mod_StepValue_float(modifier, entry->fValue, scale, level);
}
}   // namespace ns_WeaponProperties_ModZDCameraOffsetY

// @f4 0x14034edd0
namespace ns_WeaponProperties_GetZDCameraOffsetY {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock
{
public:
    ScaleBlock() throw();
    ~ScaleBlock() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetY" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetYProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetY);
    }
    else
    {
        ScaleBlock defaults;
        value->SetFloat(defaults.cameraOffsetY);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZDCameraOffsetY

// @f4 0x14034ee30
namespace ns_WeaponProperties_ModZDCameraOffsetZ {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock
{
public:
    ScaleBlock() throw();
    ~ScaleBlock() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock* BGSZoomData_Data_operator_assign(ScaleBlock* zoomData, const ScaleBlock* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom camera offset, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataCameraOffsetZProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock baseData;
    if (baseWeapon && baseWeapon->zoomData)
        BGSZoomData_Data_operator_assign(&baseData, &baseWeapon->zoomData->data);
    float baseValue = baseData.cameraOffsetZ;
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    zoomData->data.cameraOffsetZ = BGSMod_Property_Mod_StepValue_float(mod, zoomData->data.cameraOffsetZ, baseValue, rank);
}
}   // namespace ns_WeaponProperties_ModZDCameraOffsetZ

// @f4 0x14034eee0
namespace ns_WeaponProperties_GetZDCameraOffsetZ {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock
{
public:
    ScaleBlock() throw();
    ~ScaleBlock() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fZoomDataCameraOffsetZ" weapon instance property (the string sits next to it
// in the property table): reads the instance's zoom data, or the zoom data defaults when it has none.
bool GetWeaponZoomDataCameraOffsetZProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    if (data->zoomData)
    {
        value->SetFloat(data->zoomData->data.cameraOffsetZ);
    }
    else
    {
        ScaleBlock defaults;
        value->SetFloat(defaults.cameraOffsetZ);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZDCameraOffsetZ

// @f4 0x14034ef40
namespace ns_WeaponProperties_ModZoomOverlay {
// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
struct ScaleBlock
{
    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock data;   // +0x20
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "eoZoomDataOverlay" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponZoomDataOverlayProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    if (zoomData && !(mod->operationFlags & 0x1800))
        zoomData->data.overlay = mod->value.i;
}
}   // namespace ns_WeaponProperties_ModZoomOverlay

// @f4 0x14034ef70
namespace ns_WeaponProperties_GetZoomOverlay {
struct ZoomParameters
{
    float fieldOfViewMultiplier;
    uint32_t overlay;
    float cameraOffsetX;
    float cameraOffsetY;
    float cameraOffsetZ;
    float fieldOfViewOffset;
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
    ZoomParameters parameters;
};

struct WeaponInstance
{
    const ZoomForm* GetZoomForm() const
    {
        const size_t zoomFormOffset = 0x90;
        return *reinterpret_cast<const ZoomForm* const*>(
            reinterpret_cast<const char*>(this) + zoomFormOffset);
    }
};

struct PropertyValue
{
    enum Type
    {
        Float,
        Integer
    };

    Type type;
    union
    {
        uint32_t integer;
        float decimal;
        void* object;
    };

    void SetInteger(uint32_t value)
    {
        type = Integer;
        integer = value;
    }
};

void BGSZoomData_Data_ctor(ZoomParameters* parameters);
void BGSZoomData_Data_dtor(ZoomParameters* parameters);

bool WeaponProperties_GetZoomOverlay(const WeaponInstance* weapon, PropertyValue* result)
{
    const ZoomForm* zoom = weapon->GetZoomForm();
    if (zoom)
    {
        result->SetInteger(zoom->parameters.overlay);
    }
    else
    {
        ZoomParameters defaults;
        BGSZoomData_Data_ctor(&defaults);
        result->SetInteger(defaults.overlay);
        BGSZoomData_Data_dtor(&defaults);
    }
    return true;
}
}   // namespace ns_WeaponProperties_GetZoomOverlay

// @f4 0x14034efd0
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
    TESImageSpaceModifier* imageSpaceModifier;  // +0x38
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but an image space modifier clears it.
void SetWeaponZoomDataImageSpaceProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    if (zoomData && !(mod->operationFlags & 0x1800))
    {
        TESForm* form = mod->value.form;
        zoomData->imageSpaceModifier = (form && form->formType == TESImageSpaceModifier::kTypeID) ? static_cast<TESImageSpaceModifier*>(form) : 0;
    }
}
}   // namespace ns_WeaponProperties_ModZoomIS

// @f4 0x14034f010
namespace ns_WeaponProperties_GetZoomIS {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class BGSZoomData
{
public:
    char m_pad[0x38];
    TESForm* imageSpaceModifier;  // +0x38
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    BGSZoomData* zoomData;  // +0x90
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pgZoomDataImageSpace" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataImageSpaceProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    TESForm* imageSpace = data->zoomData ? data->zoomData->imageSpaceModifier : 0;
    value->SetInt(imageSpace ? imageSpace->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetZoomIS

// @f4 0x14034f050
namespace ns_WeaponProperties_ModBlockBashImpactData {
void BGSBlockBashData_ModBlockBashImpactData();

void WeaponProperties_ModBlockBashImpactData(void)
{
    BGSBlockBashData_ModBlockBashImpactData();
    return;
}
}   // namespace ns_WeaponProperties_ModBlockBashImpactData

// @f4 0x14034f060
namespace ns_WeaponProperties_ModBlockBashMaterial {
void BGSBlockBashData_ModBlockBashMaterial();

void WeaponProperties_ModBlockBashMaterial(void)
{
    BGSBlockBashData_ModBlockBashMaterial();
    return;
}
}   // namespace ns_WeaponProperties_ModBlockBashMaterial

// @f4 0x14034f070
namespace ns_WeaponProperties_GetOrCreateAimModel {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct AimModel
{
    const void* const* vtable;
    void* sourceFiles;
    uint32_t formFlags;

    bool IsRegistered() const
    {
        return (static_cast<uint8_t>(formFlags >> 14) & 1) != 0;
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

// @f4 0x14034f160
namespace ns_WeaponProperties_GetOrCreateRangedData {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* pool, int* initFlag);
void* MemoryManager_Allocate(MemoryManager* pool, size_t size, uint32_t alignment, bool aligned);

namespace TESObjectWEAP {
struct RangedData {
    void* ptr00;
    uint32_t dword08;
    uint32_t dword0C;
    uint32_t dword10;
    uint32_t dword14;
    uint32_t dword18;
    uint32_t dword1C;
    uint64_t qword20;
    uint32_t dword28;
    uint8_t byte2C;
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
    TESObjectWEAP::RangedData* result = arData.pRangedData;
    if (!result) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        result = static_cast<TESObjectWEAP::RangedData*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
        if (result) {
            result->ptr00 = nullptr;
            result->dword08 = 0;
            result->dword0C = 0x3f000000;
            result->dword10 = 0x3f800000;
            result->dword14 = 0x3ea8f5c3;
            result->dword18 = 0;
            result->dword1C = 0;
            result->qword20 = 0x3e800000;
            result->dword28 = 0;
            result->byte2C = 1;
        } else {
            result = nullptr;
        }
        arData.pRangedData = result;
    }
    return result;
}

}
}
}   // namespace ns_WeaponProperties_GetOrCreateRangedData

// @f4 0x14034f200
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

struct WeaponFiringData
{
    BGSProjectile* overrideProjectile;  // +0x00
};

class TBO_InstanceData;
class TESObjectWEAP;

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// Returns the instance's own firing data, cloning the shared one first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data) throw();

// src: reasoned name. Setter of the "ppOverrideProjectile" weapon instance property (the string sits next to it
// in the property table): a form value can only be set; anything but a projectile clears it.
void SetWeaponOverrideProjectileProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    WeaponFiringData* firingData = WeaponProperties_GetOrCreateRangedData(data);
    if (firingData && !(mod->operationFlags & 0x1800))
    {
        TESForm* form = mod->value.form;
        firingData->overrideProjectile = (form && form->formType == BGSProjectile::kTypeID) ? static_cast<BGSProjectile*>(form) : 0;
    }
}
}   // namespace ns_WeaponProperties_ModRangedOverrideProj

// @f4 0x14034f240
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
    float speed;  // +0xc8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fspeed" weapon instance property (the string sits next to it in
// the property table): mods the speed, using the base object's own speed for multiplied mods.
void WeaponProperties_ModfSpeed(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseSpeed;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseSpeed = baseObject->GetBaseInstanceData()->speed;
    else
        baseSpeed = 0.0f;
    data->speed = BGSMod_Property_Mod_StepValue_float(mod, data->speed, baseSpeed, rank);
}
}   // namespace ns_WeaponProperties_ModfSpeed

// @f4 0x14034f2d0
namespace ns_WeaponProperties_GetfSpeed {
class TBO_InstanceData
{
public:
    char m_pad[0xc8];
    float speed;  // +0xc8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "fspeed" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfSpeed(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->speed);
    return true;
}
}   // namespace ns_WeaponProperties_GetfSpeed

// @f4 0x14034f2f0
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
    float reloadSpeed;  // +0xc4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fReloadSpeed" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponReloadSpeedProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->reloadSpeed;
    else
        baseObjectValue = 0.0f;
    data->reloadSpeed = BGSMod_Property_Mod_StepValue_float(mod, data->reloadSpeed, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfReloadSpeed

// @f4 0x14034f380
namespace ns_WeaponProperties_GetfReloadSpeed {
class TBO_InstanceData
{
public:
    char m_pad[0xc4];
    float reloadSpeed;  // +0xc4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fReloadSpeed" weapon instance property (the string sits next to it in the property table).
bool GetWeaponReloadSpeedProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->reloadSpeed);
    return true;
}
}   // namespace ns_WeaponProperties_GetfReloadSpeed

// @f4 0x14034f3a0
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
    float reach;  // +0xcc
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "freach" weapon instance property (the string sits next to it in
// the property table): mods the reach, using the base object's own reach for multiplied mods.
void WeaponProperties_ModfReach(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseReach;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseReach = baseObject->GetBaseInstanceData()->reach;
    else
        baseReach = 0.0f;
    data->reach = BGSMod_Property_Mod_StepValue_float(mod, data->reach, baseReach, rank);
}
}   // namespace ns_WeaponProperties_ModfReach

// @f4 0x14034f430
namespace ns_WeaponProperties_GetfReach {
class TBO_InstanceData
{
public:
    char m_pad[0xcc];
    float reach;  // +0xcc
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "freach" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfReach(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->reach);
    return true;
}
}   // namespace ns_WeaponProperties_GetfReach

// @f4 0x14034f450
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
    float minRange;  // +0xd0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fminrange" weapon instance property (the string sits next to it in
// the property table): mods the minimum range, using the base object's own minimum range for multiplied mods.
void WeaponProperties_ModfMinRange(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseMinRange;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseMinRange = baseObject->GetBaseInstanceData()->minRange;
    else
        baseMinRange = 0.0f;
    data->minRange = BGSMod_Property_Mod_StepValue_float(mod, data->minRange, baseMinRange, rank);
}
}   // namespace ns_WeaponProperties_ModfMinRange

// @f4 0x14034f4e0
namespace ns_WeaponProperties_GetfMinRange {
class TBO_InstanceData
{
public:
    char m_pad[0xd0];
    float minRange;  // +0xd0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// Getter of the "fminrange" weapon instance property (the string sits next to it in the property table).
bool WeaponProperties_GetfMinRange(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->minRange);
    return true;
}
}   // namespace ns_WeaponProperties_GetfMinRange

// @f4 0x14034f500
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
    float maxRange;  // +0xd4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Setter of the "fmaxrange" weapon instance property (the string sits next to it in
// the property table): mods the maximum range, using the base object's own maximum range for multiplied mods.
void WeaponProperties_ModfMaxRange(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseMaxRange;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseMaxRange = baseObject->GetBaseInstanceData()->maxRange;
    else
        baseMaxRange = 0.0f;
    data->maxRange = BGSMod_Property_Mod_StepValue_float(mod, data->maxRange, baseMaxRange, rank);
}
}   // namespace ns_WeaponProperties_ModfMaxRange

// @f4 0x14034f590
namespace ns_WeaponProperties_GetfMaxRange {
class TBO_InstanceData
{
public:
    char m_pad[0xd4];
    float maxRange;  // +0xd4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fmaxrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMaxRangeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->maxRange);
    return true;
}
}   // namespace ns_WeaponProperties_GetfMaxRange

// @f4 0x14034f5b0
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
    float attackDelaySec;  // +0xd8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fattackDelaySec" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackDelaySecProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->attackDelaySec;
    else
        baseObjectValue = 0.0f;
    data->attackDelaySec = BGSMod_Property_Mod_StepValue_float(mod, data->attackDelaySec, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfAttackDelaySec

// @f4 0x14034f640
namespace ns_WeaponProperties_GetfAttackDelaySec {
class TBO_InstanceData
{
public:
    char m_pad[0xd8];
    float attackDelaySec;  // +0xd8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fattackDelaySec" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDelaySecProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->attackDelaySec);
    return true;
}
}   // namespace ns_WeaponProperties_GetfAttackDelaySec

// @f4 0x14034f660
namespace ns_WeaponProperties_ModfDamageToWeaponMult {
extern "C" float BGSMod_Property_Mod_StepValue_float(void* a, float b, float c, uint8_t d);

struct WeaponProperties_ModfDamageToWeaponMult_Struct {
    uint8_t unk00[0xdc];
    float unkdc;
};

struct WeaponProperties_ModfDamageToWeaponMult_Sub {
    uint8_t unk00[0xdc];
    float unkdc;
};

struct WeaponProperties_ModfDamageToWeaponMult_Vtbl {
    uint8_t unk00[0x2b8];
    WeaponProperties_ModfDamageToWeaponMult_Sub* (__fastcall* func2b8)(void*);
};

struct WeaponProperties_ModfDamageToWeaponMult_Obj {
    WeaponProperties_ModfDamageToWeaponMult_Vtbl* vtable;
};

extern "C" void WeaponProperties_ModfDamageToWeaponMult(WeaponProperties_ModfDamageToWeaponMult_Struct* self, void* param_rdx, WeaponProperties_ModfDamageToWeaponMult_Obj* param_r8, uint8_t param_r9b)
{
    float xmm2;
    if (param_r8 != nullptr) {
        WeaponProperties_ModfDamageToWeaponMult_Sub* result = param_r8->vtable->func2b8(param_r8);
        if (result != nullptr) {
            WeaponProperties_ModfDamageToWeaponMult_Sub* result2 = param_r8->vtable->func2b8(param_r8);
            xmm2 = result2->unkdc;
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = self->unkdc;
    float xmm0 = BGSMod_Property_Mod_StepValue_float(param_rdx, xmm1, xmm2, param_r9b);
    self->unkdc = xmm0;
}
}   // namespace ns_WeaponProperties_ModfDamageToWeaponMult

// @f4 0x14034f710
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
    float outOfRangeDamageMult;  // +0xe0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "foutofrangedamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponOutOfRangeDamageMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->outOfRangeDamageMult;
    else
        baseObjectValue = 0.0f;
    data->outOfRangeDamageMult = BGSMod_Property_Mod_StepValue_float(mod, data->outOfRangeDamageMult, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfOutOfRangeDamageMult

// @f4 0x14034f7a0
namespace ns_WeaponProperties_GetfOutOfRangeDamageMult {
class TBO_InstanceData
{
public:
    char m_pad[0xe0];
    float outOfRangeDamageMult;  // +0xe0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "foutofrangedamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponOutOfRangeDamageMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->outOfRangeDamageMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetfOutOfRangeDamageMult

// @f4 0x14034f7c0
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
    float secondaryDamage;  // +0xe4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fsecondarydamage" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSecondaryDamageProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->secondaryDamage;
    else
        baseObjectValue = 0.0f;
    data->secondaryDamage = BGSMod_Property_Mod_StepValue_float(mod, data->secondaryDamage, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfSecondaryDamage

// @f4 0x14034f850
namespace ns_WeaponProperties_GetfSecondaryDamage {
class TBO_InstanceData
{
public:
    char m_pad[0xe4];
    float secondaryDamage;  // +0xe4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fsecondarydamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSecondaryDamageProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->secondaryDamage);
    return true;
}
}   // namespace ns_WeaponProperties_GetfSecondaryDamage

// @f4 0x14034f870
namespace ns_WeaponProperties_ModfCriticalChargeBonus {
struct PropertyModifier;

struct WeaponInstance
{
    const void* methods;
    uint32_t referenceCount;
    const void* attackSound;
    const void* firstPersonAttackSound;
    const void* attackLoopSound;
    const void* failedAttackSound;
    const void* idleSound;
    const void* equipSound;
    const void* unequipSound;
    const void* fastEquipSound;
    const void* bashData;
    const void* impactData;
    const void* npcAmmoList;
    const void* ammo;
    const void* equipSlot;
    const void* spellEffect;
    const void* keywords;
    const void* aimModel;
    const void* zoomData;
    const void* rangedData;
    const void* enchantments;
    const void* materialSwaps;
    const void* damageTypes;
    const void* actorValues;
    float attackTime;
    float reloadSpeed;
    float speed;
    float reach;
    float minimumRange;
    float maximumRange;
    float attackDelay;
    float weaponDamageMultiplier;
    float distantDamageMultiplier;
    float secondaryDamage;
    float criticalChargeBonus;
};

struct WeaponTemplate
{
    typedef const WeaponInstance* (*GetInstanceMethod)(const WeaponTemplate* weapon);

    const WeaponInstance* GetBaseInstance() const
    {
        return reinterpret_cast<GetInstanceMethod>(methods[0x57])(this);
    }

    const void* const* methods;
};

float BGSMod_Property_Mod_StepValue_float(const PropertyModifier* modifier, float current, float base,
                    uint8_t rank);

void WeaponProperties_ModfCriticalChargeBonus(WeaponInstance* weapon, const PropertyModifier* modifier,
                   const WeaponTemplate* baseWeapon, uint8_t rank)
{
    const float baseBonus = baseWeapon && baseWeapon->GetBaseInstance()
        ? baseWeapon->GetBaseInstance()->criticalChargeBonus : 0.0f;
    weapon->criticalChargeBonus =
        BGSMod_Property_Mod_StepValue_float(modifier, weapon->criticalChargeBonus, baseBonus, rank);
}
}   // namespace ns_WeaponProperties_ModfCriticalChargeBonus

// @f4 0x14034f900
namespace ns_WeaponProperties_GetfCriticalChargeBonus {
class TBO_InstanceData
{
public:
    char m_pad[0xe8];
    float criticalChargeBonus;  // +0xe8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticalchargebonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalChargeBonusProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->criticalChargeBonus);
    return true;
}
}   // namespace ns_WeaponProperties_GetfCriticalChargeBonus

// @f4 0x14034f920
namespace ns_WeaponProperties_ModeHitBehavior {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int hitBehavior;  // +0x118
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
void SetWeaponHitBehaviorProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->hitBehavior = mod->value.i;
}
}   // namespace ns_WeaponProperties_ModeHitBehavior

// @f4 0x14034f940
namespace ns_WeaponProperties_GeteHitBehavior {
class TBO_InstanceData
{
public:
    char m_pad[0x118];
    int hitBehavior;  // +0x118
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ehhitbehavior" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHitBehaviorProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->hitBehavior);
    return true;
}
}   // namespace ns_WeaponProperties_GeteHitBehavior

// @f4 0x14034f960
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
    unsigned short rank;  // +0x134
};

class BGSModPropertyMod;

// Applies one property mod to an unsigned short value (set, multiply-add or add, scaled by rank).
unsigned short BGSMod_Property_Mod_StepValue_int(const BGSModPropertyMod* mod, unsigned short value, unsigned short baseValue, unsigned char modRank);

// src: reasoned name. Setter of the "irank" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponRankProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char modRank)
{
    unsigned short baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->rank;
    else
        baseObjectValue = 0;
    data->rank = BGSMod_Property_Mod_StepValue_int(mod, data->rank, baseObjectValue, modRank);
}
}   // namespace ns_WeaponProperties_ModusRank

// @f4 0x14034f9f0
namespace ns_WeaponProperties_GetusRank {
class TBO_InstanceData
{
public:
    char m_pad[0x134];
    unsigned short rank;  // +0x134
};

// A typed property value: type 0 holds a float, type 1 an int.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        float f;
        int i;
        void* p;
    };
};

// src: reasoned name. Getter of the "irank" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRankProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->rank);
    return true;
}
}   // namespace ns_WeaponProperties_GetusRank

// @f4 0x14034fa10
namespace ns_WeaponProperties_ModusAmmoCapacity {
struct FormWithInstanceData;
struct InstanceDataContext;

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

uint16_t BGSMod_Property_Mod_StepValue_int(InstanceDataContext* context, uint16_t currentFlags,
                      uint16_t sourceFlags, bool useOverride);

void WeaponProperties_ModusAmmoCapacity(FormWithInstanceData* target, InstanceDataContext* context,
                   FormWithInstanceData* source, bool useOverride)
{
    uint16_t sourceFlags;
    if (source && source->GetInstanceData())
    {
        sourceFlags = source->GetInstanceData()->instanceFlags;
    }
    else
    {
        sourceFlags = 0;
    }
    target->instanceFlags = BGSMod_Property_Mod_StepValue_int(context, target->instanceFlags, sourceFlags, useOverride);
}
}   // namespace ns_WeaponProperties_ModusAmmoCapacity

// @f4 0x14034faa0
namespace ns_WeaponProperties_GetusAmmoCapacity {
class TBO_InstanceData
{
public:
    char m_pad[0x130];
    unsigned short ammoCapacity;  // +0x130
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iammocapacity" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoCapacityProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->ammoCapacity);
    return true;
}
}   // namespace ns_WeaponProperties_GetusAmmoCapacity

// @f4 0x14034fac0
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
    float criticalDamageMult;  // +0x104
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcriticaldamagemult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponCriticalDamageMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->criticalDamageMult;
    else
        baseObjectValue = 0.0f;
    data->criticalDamageMult = BGSMod_Property_Mod_StepValue_float(mod, data->criticalDamageMult, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfCriticalDamageMult

// @f4 0x14034fb50
namespace ns_WeaponProperties_GetfCriticalDamageMult {
class TBO_InstanceData
{
public:
    char m_pad[0x104];
    float criticalDamageMult;  // +0x104
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcriticaldamagemult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCriticalDamageMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->criticalDamageMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetfCriticalDamageMult

// @f4 0x14034fb70
namespace ns_WeaponProperties_ModeType {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char weaponType;  // +0x137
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
void SetWeaponTypeProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->weaponType = (signed char)mod->value.i;
}
}   // namespace ns_WeaponProperties_ModeType

// @f4 0x14034fb90
namespace ns_WeaponProperties_GeteType {
class TBO_InstanceData
{
public:
    char m_pad[0x137];
    signed char weaponType;  // +0x137
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ewtype" weapon instance property (the string sits next to it in the property table).
bool GetWeaponTypeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->weaponType);
    return true;
}
}   // namespace ns_WeaponProperties_GeteType

// @f4 0x14034fbb0
namespace ns_WeaponProperties_ModPlayerOnly {
class TESBoundObject;
class BGSModPropertyMod;

class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 0 = player only
};

// Applies one property mod to a bool value.
bool BGSMod_Property_Mod_StepValue_bool(const BGSModPropertyMod* mod, bool value, bool baseValue);

// src: reasoned name. Setter of the "bplayeronly" weapon instance property (the string sits next to it
// in the property table): applies the mod to the player-only flag.
void SetWeaponPlayerOnlyProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (BGSMod_Property_Mod_StepValue_bool(mod, (data->flags & 1) != 0, false))
        data->flags |= 1;
    else
        data->flags &= ~1u;
}
}   // namespace ns_WeaponProperties_ModPlayerOnly

// @f4 0x14034fc00
namespace ns_WeaponProperties_GetPlayerOnly {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 0 = player only
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bplayeronly" weapon instance property (the string sits next to it in the property table).
bool GetWeaponPlayerOnlyProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((bool)(data->flags & 1));
    return true;
}
}   // namespace ns_WeaponProperties_GetPlayerOnly

// @f4 0x14034fc20
namespace ns_WeaponProperties_ModNPCUseAmmo {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNPCUseAmmo(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 1;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModNPCUseAmmo

// @f4 0x14034fc70
namespace ns_WeaponProperties_GetNPCUseAmmo {
struct WeaponProperties_GetNPCUseAmmo_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports bit 1 of the flags at 0x110 as a kind-1 result.
struct WeaponProperties_GetNPCUseAmmo_Object
{
    bool WeaponProperties_GetNPCUseAmmo(WeaponProperties_GetNPCUseAmmo_Result* result) const;

    uint8_t  unk000[0x110];
    uint32_t flags; // 0x110
};

bool WeaponProperties_GetNPCUseAmmo_Object::WeaponProperties_GetNPCUseAmmo(WeaponProperties_GetNPCUseAmmo_Result* result) const
{
    uint32_t f = flags;
    result->kind = 1;
    result->value = (f >> 1) & 1;
    return true;
}
}   // namespace ns_WeaponProperties_GetNPCUseAmmo

// @f4 0x14034fc90
namespace ns_WeaponProperties_ModJam {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModJam(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 2;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModJam

// @f4 0x14034fd00
namespace ns_WeaponProperties_ModCharge {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCharge(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 3;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModCharge

// @f4 0x14034fd50
namespace ns_WeaponProperties_GetCharge {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 3 = charging reload
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bchargingreload" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingReloadProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 8) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetCharge

// @f4 0x14034fd70
namespace ns_WeaponProperties_ModChargeAttack {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModChargeAttack(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 9;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModChargeAttack

// @f4 0x14034fdc0
namespace ns_WeaponProperties_GetChargeAttack {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 9 = charging-attack
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bChargingAttack" weapon instance property (the string sits next to it in the property table).
bool GetWeaponChargingAttackProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetChargeAttack

// @f4 0x14034fde0
namespace ns_WeaponProperties_ModCrime {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCrime(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 4;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModCrime

// @f4 0x14034fe30
namespace ns_WeaponProperties_GetCrime {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 4 = minor crime
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bminorcrime" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinorCrimeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x10) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetCrime

// @f4 0x14034fe50
namespace ns_WeaponProperties_ModFixedRange {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModFixedRange(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 5;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModFixedRange

// @f4 0x14034fea0
namespace ns_WeaponProperties_GetFixedRange {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 5 = fixed range
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bfixedrange" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFixedRangeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetFixedRange

// @f4 0x14034fec0
namespace ns_WeaponProperties_ModPreventUse {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModPreventUse(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 6;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModPreventUse

// @f4 0x14034ff30
namespace ns_WeaponProperties_ModOverrideDamage {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModOverrideDamage(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 7;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModOverrideDamage

// @f4 0x14034ffa0
namespace ns_WeaponProperties_ModEffectOnDeath {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModEffectOnDeath(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 8;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModEffectOnDeath

// @f4 0x14034fff0
namespace ns_WeaponProperties_GetEffectOnDeath {
struct Target {
    uint8_t unk00[0x110];
    uint32_t val110;
};

extern "C" uint8_t WeaponProperties_GetEffectOnDeath(Target* rcx, uint32_t* rdx)
{
    uint32_t val = rcx->val110;
    rdx[0] = 1;
    rdx[2] = (val >> 8) & 1;
    return 1;
}
}   // namespace ns_WeaponProperties_GetEffectOnDeath

// @f4 0x140350010
namespace ns_WeaponProperties_ModAlternateRumble {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAlternateRumble(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 10;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModAlternateRumble

// @f4 0x140350060
namespace ns_WeaponProperties_GetAlternateRumble {
// A game object whose state word at offset 0x110 encodes a boolean flag in bit 10.
struct FlagSource {
    uint32_t unk000;
    uint32_t unk004;
    uint32_t unk008;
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
    uint32_t unk0c0;
    uint32_t unk0c4;
    uint32_t unk0c8;
    uint32_t unk0cc;
    uint32_t unk0d0;
    uint32_t unk0d4;
    uint32_t unk0d8;
    uint32_t unk0dc;
    uint32_t unk0e0;
    uint32_t unk0e4;
    uint32_t unk0e8;
    uint32_t unk0ec;
    uint32_t unk0f0;
    uint32_t unk0f4;
    uint32_t unk0f8;
    uint32_t unk0fc;
    uint32_t unk100;
    uint32_t unk104;
    uint32_t unk108;
    uint32_t unk10c;
    uint32_t unk110; // bit 10 is the flag extracted below
};

// Output block written by the target.
struct FlagResult {
    int unk00;
    int unk04;
    int unk08;
};

bool WeaponProperties_GetAlternateRumble(FlagSource* self, FlagResult* out) {
    uint32_t state = self->unk110;
    out->unk00 = 1;
    out->unk08 = (int)((state >> 10) & 1u);
    return true;
}
}   // namespace ns_WeaponProperties_GetAlternateRumble

// @f4 0x140350080
namespace ns_WeaponProperties_ModHoldInputToPower {
struct ConditionState;
struct ConditionalRecord;

bool BGSMod_Property_Mod_StepValue_bool(const ConditionState* condition, bool currentValue, bool defaultValue, const void* context);

struct ConditionalRecord
{
    uint32_t& StateFlags()
    {
        const size_t stateFlagsOffset = 0x110;
        return *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(this) + stateFlagsOffset);
    }

    void WeaponProperties_ModHoldInputToPower(const ConditionState* condition, bool defaultValue, const void* context);
};

void ConditionalRecord::WeaponProperties_ModHoldInputToPower(const ConditionState* condition, bool defaultValue, const void* context)
{
    const uint32_t conditionPassed = 1u << 11;
    if (BGSMod_Property_Mod_StepValue_bool(condition, (StateFlags() >> 11) & 1, false, context))
        StateFlags() |= conditionPassed;
    else
        StateFlags() &= ~conditionPassed;
}
}   // namespace ns_WeaponProperties_ModHoldInputToPower

// @f4 0x1403500d0
namespace ns_WeaponProperties_GetHoldInputToPower {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 11 = hold-input-to-power
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHoldInputToPower" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHoldInputToPowerProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x800) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetHoldInputToPower

// @f4 0x1403500f0
namespace ns_WeaponProperties_ModRepeatableSingleFire {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModRepeatableSingleFire(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 16;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModRepeatableSingleFire

// @f4 0x140350140
namespace ns_WeaponProperties_GetRepeatableSingleFire {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 16 = repeatable-single-fire
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bRepeatableSingleFire" weapon instance property (the string sits next to it in the property table).
bool GetWeaponRepeatableSingleFireProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((bool)((data->flags >> 16) & 1));
    return true;
}
}   // namespace ns_WeaponProperties_GetRepeatableSingleFire

// @f4 0x140350160
namespace ns_WeaponProperties_ModNonHostile {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonHostile(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 12;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModNonHostile

// @f4 0x1403501b0
namespace ns_WeaponProperties_GetNonHostile {
// src: reasoned — exports object flag 12 into a tagged output value.
bool ExportObjectFlag12(const void *object, uint32_t *output) {
  uint32_t flags = *reinterpret_cast<const uint32_t *>(
      static_cast<const uint8_t *>(object) + 0x110);
  output[0] = 1;
  output[2] = (flags >> 12) & 1;
  return true;
}
}   // namespace ns_WeaponProperties_GetNonHostile

// @f4 0x1403501d0
namespace ns_WeaponProperties_ModBound {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBound(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 13;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModBound

// @f4 0x140350240
namespace ns_WeaponProperties_ModIgnoreResist {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModIgnoreResist(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 14;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModIgnoreResist

// @f4 0x140350290
namespace ns_WeaponProperties_GetIgnoreResist {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 14 = ignore resistance
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bignoreresist" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIgnoreResistProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x4000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetIgnoreResist

// @f4 0x1403502b0
namespace ns_WeaponProperties_ModAutomatic {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModAutomatic(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 15;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModAutomatic

// @f4 0x140350300
namespace ns_WeaponProperties_GetAutomatic {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 15 = automatic
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bautomatic" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAutomaticProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x8000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetAutomatic

// @f4 0x140350320
namespace ns_WeaponProperties_ModCantDrop {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModCantDrop(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 17;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModCantDrop

// @f4 0x140350370
namespace ns_WeaponProperties_GetCantDrop {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 17 = can't drop
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bcantdrop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCantDropProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x20000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetCantDrop

// @f4 0x140350390
namespace ns_WeaponProperties_ModHidePackpack {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHidePackpack(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 18;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModHidePackpack

// @f4 0x140350400
namespace ns_WeaponProperties_ModNonPlayable {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModNonPlayable(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 20;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModNonPlayable

// @f4 0x140350450
namespace ns_WeaponProperties_GetNonPlayable {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 20 = non-playable
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bnonplayable" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNonPlayableProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x100000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetNonPlayable

// @f4 0x140350470
namespace ns_WeaponProperties_ModusAttackDamage {
struct FieldHolder {
    uint8_t unk000[0x132];
    uint16_t value;
};

struct VirtualSource {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual FieldHolder* unk2b8();
};

uint16_t BGSMod_Property_Mod_StepValue_int(void* target, uint16_t first, uint32_t second, uint8_t flag);

void WeaponProperties_ModusAttackDamage(FieldHolder* holder, void* target, VirtualSource* source, uint8_t flag)
{
    uint32_t sourceValue;
    if (source && source->unk2b8())
        sourceValue = source->unk2b8()->value;
    else
        sourceValue = 0;

    holder->value = BGSMod_Property_Mod_StepValue_int(target, holder->value, sourceValue, flag);
}
}   // namespace ns_WeaponProperties_ModusAttackDamage

// @f4 0x140350500
namespace ns_WeaponProperties_GetusAttackDamage {
class TBO_InstanceData
{
public:
    char m_pad[0x132];
    unsigned short attackDamage;  // +0x132
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "iattackdamage" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackDamageProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackDamage);
    return true;
}
}   // namespace ns_WeaponProperties_GetusAttackDamage

// @f4 0x140350520
namespace ns_WeaponProperties_ModuiValue {
extern "C" uint32_t BGSMod_Property_Mod_StepValue_int(void* a, uint32_t b, uint32_t c, uint8_t d);

struct Cls {
    uint8_t unk00[0x10c];
    uint32_t unk10c;
};

extern "C" void WeaponProperties_ModuiValue(Cls* self, void* a2, void* a3, uint8_t a4)
{
    uint32_t r8d;
    if (a3 != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(a3);
        void* rax = reinterpret_cast<void*(*)(void*)>(vtbl[0x2b8 / 8])(a3);
        if (rax != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(a3);
            void* rax2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x2b8 / 8])(a3);
            r8d = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rax2) + 0x10c);
        } else {
            r8d = 0;
        }
    } else {
        r8d = 0;
    }
    uint32_t edx = self->unk10c;
    uint32_t eax = BGSMod_Property_Mod_StepValue_int(a2, edx, r8d, a4);
    self->unk10c = eax;
}
}   // namespace ns_WeaponProperties_ModuiValue

// @f4 0x1403505b0
namespace ns_WeaponProperties_GetuiValue {
class TBO_InstanceData
{
public:
    char m_pad[0x10c];
    int value;  // +0x10c
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ivalue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->value);
    return true;
}
}   // namespace ns_WeaponProperties_GetuiValue

// @f4 0x1403505d0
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
    float weight;  // +0xec
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fweight" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponWeightProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->weight;
    else
        baseObjectValue = 0.0f;
    data->weight = BGSMod_Property_Mod_StepValue_float(mod, data->weight, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfWeight

// @f4 0x140350660
namespace ns_WeaponProperties_GetfWeight {
class TBO_InstanceData
{
public:
    char m_pad[0xec];
    float weight;  // +0xec
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fweight" weapon instance property (the string sits next to it in the property table).
bool GetWeaponWeightProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->weight);
    return true;
}
}   // namespace ns_WeaponProperties_GetfWeight

// @f4 0x140350680
namespace ns_WeaponProperties_GetpAimModel {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    TESForm* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "paAimModel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAimModelProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->aimModel ? data->aimModel->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAimModel

// @f4 0x1403506b0
namespace ns_WeaponProperties_ModAMfAimModelMinConeDegrees {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMinConeDegreesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.minConeDegrees = BGSMod_Property_Mod_StepValue_float(mod, aimData.minConeDegrees, baseData.minConeDegrees, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelMinConeDegrees

// @f4 0x140350770
namespace ns_WeaponProperties_GetAMfAimModelMinConeDegrees {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMinConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMinConeDegreesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.minConeDegrees);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelMinConeDegrees

// @f4 0x1403507d0
namespace ns_WeaponProperties_ModAMfAimModelMaxConeDegrees {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelMaxConeDegreesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.maxConeDegrees = BGSMod_Property_Mod_StepValue_float(mod, aimData.maxConeDegrees, baseData.maxConeDegrees, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelMaxConeDegrees

// @f4 0x140350890
namespace ns_WeaponProperties_GetAMfAimModelMaxConeDegrees {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelMaxConeDegrees" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelMaxConeDegreesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.maxConeDegrees);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelMaxConeDegrees

// @f4 0x1403508f0
namespace ns_WeaponProperties_ModAMfAimModelConeIncreasePerShot {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIncreasePerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.coneIncreasePerShot = BGSMod_Property_Mod_StepValue_float(mod, aimData.coneIncreasePerShot, baseData.coneIncreasePerShot, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeIncreasePerShot

// @f4 0x1403509b0
namespace ns_WeaponProperties_GetAMfAimModelConeIncreasePerShot {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeIncreasePerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeIncreasePerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneIncreasePerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeIncreasePerShot

// @f4 0x140350a10
namespace ns_WeaponProperties_ModAMfAimModelConeDecreasePerSec {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreasePerSecProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.coneDecreasePerSec = BGSMod_Property_Mod_StepValue_float(mod, aimData.coneDecreasePerSec, baseData.coneDecreasePerSec, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeDecreasePerSec

// @f4 0x140350ad0
namespace ns_WeaponProperties_GetAMfAimModelConeDecreasePerSec {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeDecreasePerSec" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreasePerSecProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneDecreasePerSec);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeDecreasePerSec

// @f4 0x140350b30
namespace ns_WeaponProperties_ModAMuAimModelConeDecreaseDelayMs {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int BGSMod_Property_Mod_StepValue_int(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeDecreaseDelayMsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.coneDecreaseDelayMs = BGSMod_Property_Mod_StepValue_int(mod, aimData.coneDecreaseDelayMs, baseData.coneDecreaseDelayMs, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMuAimModelConeDecreaseDelayMs

// @f4 0x140350bf0
namespace ns_WeaponProperties_GetAMuAimModelConeDecreaseDelayMs {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelConeDecreaseDelayMs" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeDecreaseDelayMsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetInt(aimData.coneDecreaseDelayMs);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMuAimModelConeDecreaseDelayMs

// @f4 0x140350c50
namespace ns_WeaponProperties_ModAMfAimModelConeSneakMultiplier {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeSneakMultiplierProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.coneSneakMultiplier = BGSMod_Property_Mod_StepValue_float(mod, aimData.coneSneakMultiplier, baseData.coneSneakMultiplier, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeSneakMultiplier

// @f4 0x140350d10
namespace ns_WeaponProperties_GetAMfAimModelConeSneakMultiplier {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelConeSneakMultiplier" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelConeSneakMultiplierProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.coneSneakMultiplier);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeSneakMultiplier

// @f4 0x140350d70
namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSpringForce {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSpringForce" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSpringForceProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.recoilDiminishSpringForce = BGSMod_Property_Mod_StepValue_float(mod, aimData.recoilDiminishSpringForce, baseData.recoilDiminishSpringForce, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSpringForce

// @f4 0x140350e30
namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSpringForce {
// Accumulated values; only the one read back here is named.
struct ValueSet
{
    uint8_t leadingValues[0x18];
    float result;  // 0x18
    uint8_t trailingValues[0x24];
};

// The part of the attached record that is merged into the set.
struct AttachedRecord
{
    uint8_t headerData[0x20];
    ValueSet values;  // 0x20
};

struct ValueOwner
{
    uint8_t headerData[0x88];
    AttachedRecord* record;  // 0x88
};

// Answer written back to the caller.
struct ValueAnswer
{
    uint32_t kind;
    uint32_t reserved;
    float value;  // 0x08
};

void BGSAimModel_Data_ctor(ValueSet* values);
void BGSAimModel_Data_operator_assign(ValueSet* values, const ValueSet* source);

// Builds the value set from the owner's record (if any) and reports its result.
bool WeaponProperties_GetAMfAimModelRecoilDiminishSpringForce(ValueOwner* owner, ValueAnswer* answer)
{
    ValueSet values;
    BGSAimModel_Data_ctor(&values);
    if (owner->record)
        BGSAimModel_Data_operator_assign(&values, &owner->record->values);
    answer->kind = 0;
    answer->value = values.result;
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSpringForce

// @f4 0x140350e90
namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSightsMult {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilDiminishSightsMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilDiminishSightsMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.recoilDiminishSightsMult = BGSMod_Property_Mod_StepValue_float(mod, aimData.recoilDiminishSightsMult, baseData.recoilDiminishSightsMult, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilDiminishSightsMult

// @f4 0x140350f50
namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult {
struct Transform
{
    uint8_t unk00[0x1c];
    float height;
    uint8_t unk20[0x20];
};

struct Node
{
    uint8_t unk00[0x20];
    uint8_t bounds[1];
};

struct Vector3
{
    float x;
    float y;
    float z;
};

struct Actor
{
    uint8_t unk00[0x88];
    Node* node;

    bool WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult(Vector3* result);
};

Transform* BGSAimModel_Data_ctor(Transform* transform);
void BGSAimModel_Data_operator_assign(Transform* transform, void* bounds);

// Writes the node transform's height into the result's third component (x is cleared) and reports success.
bool Actor::WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult(Vector3* result)
{
    Transform transform;
    BGSAimModel_Data_ctor(&transform);
    if (node)
    {
        BGSAimModel_Data_operator_assign(&transform, node->bounds);
    }
    result->x = 0.0f;
    result->z = transform.height;
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilDiminishSightsMult

// @f4 0x140350fb0
namespace ns_WeaponProperties_ModAMfAimModelRecoilMaxDegPerShot {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilMaxDegPerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.recoilMaxDegPerShot = BGSMod_Property_Mod_StepValue_float(mod, aimData.recoilMaxDegPerShot, baseData.recoilMaxDegPerShot, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilMaxDegPerShot

// @f4 0x140351070
namespace ns_WeaponProperties_GetAMfAimModelRecoilMaxDegPerShot {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMaxDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMaxDegPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilMaxDegPerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilMaxDegPerShot

// @f4 0x1403510d0
namespace ns_WeaponProperties_ModAMfAimModelRecoilMinDegPerShot {
struct AimModelData
{
    float minConeDegrees;
    float maxConeDegrees;
    float coneIncreasePerShot;
    float coneDecreasePerSecond;
    uint32_t coneDecreaseDelayMs;
    float coneSneakMultiplier;
    float recoilDiminishSpringForce;
    float recoilDiminishSightsMultiplier;
    float recoilMaxDegreesPerShot;
    float recoilMinDegreesPerShot;
    float recoilHipMultiplier;
    uint32_t recoilShotsForRunaway;
    float recoilArcDegrees;
    float recoilArcRotateDegrees;
    float coneIronSightsMultiplier;
    float baseStability;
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
    AimModelData data;
};

struct Weapon;
struct WeaponAimData;
struct PropertyModifier;

AimModelData* BGSAimModel_Data_ctor(AimModelData* settings);
AimModelData* BGSAimModel_Data_operator_assign(AimModelData* settings, const AimModelData* source);
AimModel* WeaponProperties_GetOrCreateAimModel(WeaponAimData* weapon);
float BGSMod_Property_Mod_StepValue_float(const PropertyModifier* modifier, float current, float base, uint8_t rank);

void WeaponProperties_ModAMfAimModelRecoilMinDegPerShot(WeaponAimData* weapon, const PropertyModifier* modifier,
                   const Weapon* baseWeapon, uint8_t rank)
{
    AimModelData baseSettings;
    BGSAimModel_Data_ctor(&baseSettings);
    if (baseWeapon)
    {
        const size_t aimModelOffset = 0x220;
        const unsigned char* storage = reinterpret_cast<const unsigned char*>(baseWeapon);
        AimModel* baseModel = *reinterpret_cast<AimModel* const*>(storage + aimModelOffset);
        if (baseModel)
            BGSAimModel_Data_operator_assign(&baseSettings, &baseModel->data);
    }

    AimModel* model = WeaponProperties_GetOrCreateAimModel(weapon);
    AimModelData settings;
    BGSAimModel_Data_ctor(&settings);
    BGSAimModel_Data_operator_assign(&settings, &model->data);
    settings.recoilMinDegreesPerShot = BGSMod_Property_Mod_StepValue_float(modifier, settings.recoilMinDegreesPerShot,
                                                    baseSettings.recoilMinDegreesPerShot, rank);
    BGSAimModel_Data_operator_assign(&model->data, &settings);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilMinDegPerShot

// @f4 0x140351190
namespace ns_WeaponProperties_GetAMfAimModelRecoilMinDegPerShot {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilMinDegPerShot" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilMinDegPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilMinDegPerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilMinDegPerShot

// @f4 0x1403511f0
namespace ns_WeaponProperties_ModAMfAimModelRecoilHipMult {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilHipMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.recoilHipMult = BGSMod_Property_Mod_StepValue_float(mod, aimData.recoilHipMult, baseData.recoilHipMult, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilHipMult

// @f4 0x1403512b0
namespace ns_WeaponProperties_GetAMfAimModelRecoilHipMult {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilHipMult" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilHipMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilHipMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilHipMult

// @f4 0x140351310
namespace ns_WeaponProperties_ModAMuAimModelRecoilShotsForRunaway {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int BGSMod_Property_Mod_StepValue_int(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// src: reasoned name. Setter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilShotsForRunawayProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.recoilShotsForRunaway = BGSMod_Property_Mod_StepValue_int(mod, aimData.recoilShotsForRunaway, baseData.recoilShotsForRunaway, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMuAimModelRecoilShotsForRunaway

// @f4 0x1403513d0
namespace ns_WeaponProperties_GetAMuAimModelRecoilShotsForRunaway {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uAimModelRecoilShotsForRunaway" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilShotsForRunawayProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetInt(aimData.recoilShotsForRunaway);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMuAimModelRecoilShotsForRunaway

// @f4 0x140351430
namespace ns_WeaponProperties_ModAMfAimModelRecoilArcDeg {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcDegProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.recoilArcDeg = BGSMod_Property_Mod_StepValue_float(mod, aimData.recoilArcDeg, baseData.recoilArcDeg, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilArcDeg

// @f4 0x1403514f0
namespace ns_WeaponProperties_GetAMfAimModelRecoilArcDeg {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcDegProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilArcDeg);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilArcDeg

// @f4 0x140351550
namespace ns_WeaponProperties_ModAMfAimModelRecoilArcRotateDeg {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelRecoilArcRotateDegProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.recoilArcRotateDeg = BGSMod_Property_Mod_StepValue_float(mod, aimData.recoilArcRotateDeg, baseData.recoilArcRotateDeg, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelRecoilArcRotateDeg

// @f4 0x140351610
namespace ns_WeaponProperties_GetAMfAimModelRecoilArcRotateDeg {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelRecoilArcRotateDeg" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelRecoilArcRotateDegProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.recoilArcRotateDeg);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelRecoilArcRotateDeg

// @f4 0x140351670
namespace ns_WeaponProperties_ModAMfAimModelConeIronSightsMultiplier {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData;

// Returns the instance's own aim model, cloning the shared one first when needed.
BGSAimModel* WeaponProperties_GetOrCreateAimModel(TBO_InstanceData* data);

class TESObjectWEAP
{
public:
    char m_pad[0x220];
    BGSAimModel* aimModel;  // +0x220 (weaponData.aimModel, weaponData at +0x198)
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAimModelConeIronSightsMultiplier" weapon instance property (the string sits next to it
// in the property table): mods the instance's aim model, using the base weapon's aim model for multiplied mods.
void SetWeaponAimModelConeIronSightsMultiplierProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    BGSAimModelData baseData;
    BGSAimModel_Data_ctor(&baseData);
    if (baseWeapon && baseWeapon->aimModel)
        BGSAimModel_Data_operator_assign(&baseData, &baseWeapon->aimModel->data);
    BGSAimModel* aimModel = WeaponProperties_GetOrCreateAimModel(data);
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    BGSAimModel_Data_operator_assign(&aimData, &aimModel->data);
    aimData.coneIronSightsMultiplier = BGSMod_Property_Mod_StepValue_float(mod, aimData.coneIronSightsMultiplier, baseData.coneIronSightsMultiplier, rank);
    BGSAimModel_Data_operator_assign(&aimModel->data, &aimData);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelConeIronSightsMultiplier

// @f4 0x140351730
namespace ns_WeaponProperties_GetAMfAimModelConeIronSightsMultiplier {
struct AimModelData
{
    float minConeDegrees;
    float maxConeDegrees;
    float coneIncreasePerShot;
    float coneDecreasePerSecond;
    uint32_t coneDecreaseDelayMs;
    float coneSneakMultiplier;
    float recoilDiminishSpringForce;
    float recoilDiminishSightsMultiplier;
    float recoilMaxDegreesPerShot;
    float recoilMinDegreesPerShot;
    float recoilHipMultiplier;
    uint32_t recoilShotsForRunaway;
    float recoilArcDegrees;
    float recoilArcRotateDegrees;
    float coneIronSightsMultiplier;
    float baseStability;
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
    AimModelData data;
};

struct SoundDescriptor;
struct BlockBashData;
struct ImpactDataSet;
struct LeveledItem;
struct Ammo;
struct EquipSlot;
struct Spell;
struct KeywordForm;

struct WeaponInstanceData
{
    void* vtable;
    uint32_t referenceCount;
    uint32_t instanceFlags;
    SoundDescriptor* attackSound;
    SoundDescriptor* attackSound2D;
    SoundDescriptor* attackLoop;
    SoundDescriptor* attackFailSound;
    SoundDescriptor* idleSound;
    SoundDescriptor* equipSound;
    SoundDescriptor* unequipSound;
    SoundDescriptor* fastEquipSound;
    BlockBashData* blockBashData;
    ImpactDataSet* impactDataSet;
    LeveledItem* npcAddAmmoList;
    Ammo* ammo;
    EquipSlot* equipSlot;
    Spell* effect;
    KeywordForm* keywords;
    AimModel* aimModel;
};

struct AimModelQueryResult
{
    uint32_t status;
    uint32_t flags;
    float coneIronSightsMultiplier;
};

AimModelData* BGSAimModel_Data_ctor(AimModelData* settings);
AimModelData* BGSAimModel_Data_operator_assign(AimModelData* settings, const AimModelData* overrides);

bool WeaponProperties_GetAMfAimModelConeIronSightsMultiplier(const WeaponInstanceData* weapon, AimModelQueryResult* result)
{
    AimModelData settings;
    BGSAimModel_Data_ctor(&settings);
    if (weapon->aimModel)
        BGSAimModel_Data_operator_assign(&settings, &weapon->aimModel->data);

    result->status = 0;
    result->coneIronSightsMultiplier = settings.coneIronSightsMultiplier;
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelConeIronSightsMultiplier

// @f4 0x140351790
namespace ns_WeaponProperties_ModAMfAimModelBaseStability {
extern "C" void BGSAimModel_Data_ctor(void* self);
extern "C" void BGSAimModel_Data_operator_assign(void* dst, void* src);
extern "C" void* WeaponProperties_GetOrCreateAimModel(void* self);
extern "C" float BGSMod_Property_Mod_StepValue_float(void* self, float a, float b, uint8_t c);

struct Cls {
    uint8_t unk00[0x220];
    void* unk220;
};

extern "C" void WeaponProperties_ModAMfAimModelBaseStability(Cls* self, void* a2, Cls* a3, uint8_t a4)
{
    uint8_t buf60[0x40];
    uint8_t buf20[0x40];
    BGSAimModel_Data_ctor(buf60);
    if (a3 != nullptr) {
        void* p = a3->unk220;
        if (p != nullptr) {
            BGSAimModel_Data_operator_assign(buf60, reinterpret_cast<uint8_t*>(p) + 0x20);
        }
    }
    void* rbx = WeaponProperties_GetOrCreateAimModel(self);
    BGSAimModel_Data_ctor(buf20);
    BGSAimModel_Data_operator_assign(buf20, reinterpret_cast<uint8_t*>(rbx) + 0x20);
    float f1 = *reinterpret_cast<float*>(buf60 + 0x3c);
    float f2 = *reinterpret_cast<float*>(buf20 + 0x3c);
    float r = BGSMod_Property_Mod_StepValue_float(a2, f2, f1, a4);
    *reinterpret_cast<float*>(buf20 + 0x3c) = r;
    BGSAimModel_Data_operator_assign(reinterpret_cast<uint8_t*>(rbx) + 0x20, buf20);
}
}   // namespace ns_WeaponProperties_ModAMfAimModelBaseStability

// @f4 0x140351850
namespace ns_WeaponProperties_GetAMfAimModelBaseStability {
// Aim model data (the DNAM record of an AMDL form), 0x40 bytes.
struct BGSAimModelData
{
    float minConeDegrees;               // +0x00
    float maxConeDegrees;               // +0x04
    float coneIncreasePerShot;          // +0x08
    float coneDecreasePerSec;           // +0x0c
    unsigned int coneDecreaseDelayMs;   // +0x10
    float coneSneakMultiplier;          // +0x14
    float recoilDiminishSpringForce;    // +0x18
    float recoilDiminishSightsMult;     // +0x1c
    float recoilMaxDegPerShot;          // +0x20
    float recoilMinDegPerShot;          // +0x24
    float recoilHipMult;                // +0x28
    unsigned int recoilShotsForRunaway; // +0x2c
    float recoilArcDeg;                 // +0x30
    float recoilArcRotateDeg;           // +0x34
    float coneIronSightsMultiplier;     // +0x38
    float baseStability;                // +0x3c
};

// Fills the aim model data with its defaults.
BGSAimModelData* BGSAimModel_Data_ctor(BGSAimModelData* aimData);
// Copies one aim model data block into another.
BGSAimModelData* BGSAimModel_Data_operator_assign(BGSAimModelData* aimData, const BGSAimModelData* other);

class BGSAimModel
{
public:
    char m_formPad[0x20];   // TESForm base
    BGSAimModelData data;   // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x88];
    BGSAimModel* aimModel;  // +0x88
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAimModelBaseStability" weapon instance property (the string sits next to it
// in the property table): reads the weapon's aim model, or the defaults when it has none.
bool GetWeaponAimModelBaseStabilityProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    BGSAimModelData aimData;
    BGSAimModel_Data_ctor(&aimData);
    if (data->aimModel)
        BGSAimModel_Data_operator_assign(&aimData, &data->aimModel->data);
    value->SetFloat(aimData.baseStability);
    return true;
}
}   // namespace ns_WeaponProperties_GetAMfAimModelBaseStability

// @f4 0x1403518b0
namespace ns_WeaponProperties_GetpZoomData {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x90];
    TESForm* zoomData;  // +0x90
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pzZoomData" weapon instance property (the string sits next to it in the property table).
bool GetWeaponZoomDataProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->zoomData ? data->zoomData->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpZoomData

// @f4 0x1403518e0
namespace ns_WeaponProperties_ModZDfFOVMult {
void BGSZoomData_Data_dtor(void* object) throw();

// Zoom data record (the DNAM of a ZOOM form): FOV multiplier, overlay, image space id and camera offset.
class ScaleBlock
{
public:
    ScaleBlock() throw();
    ~ScaleBlock() throw() { BGSZoomData_Data_dtor(this); }

    float fovMult;              // +0x00
    unsigned int overlay;       // +0x04
    unsigned int imageSpaceID;  // +0x08
    float cameraOffsetX;        // +0x0c
    float cameraOffsetY;        // +0x10
    float cameraOffsetZ;        // +0x14
};

// Copies one zoom data record into another.
ScaleBlock* BGSZoomData_Data_operator_assign(ScaleBlock* zoomData, const ScaleBlock* other) throw();

class BGSZoomData
{
public:
    char m_formPad[0x20];       // TESForm base
    ScaleBlock data;   // +0x20
};

class TESObjectWEAP
{
public:
    char m_pad[0x228];
    BGSZoomData* zoomData;  // +0x228
};

class TBO_InstanceData;
class BGSModPropertyMod;

// Returns the instance's own zoom data, cloning the shared one first when needed.
BGSZoomData* WeaponProperties_GetOrCreateZoomData(TBO_InstanceData* data) throw();

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank) throw();

// src: reasoned name. Setter of the "fZoomDataFOVMult" weapon instance property (the string sits next to it
// in the property table): mods the instance's zoom FOV multiplier, using the base weapon's zoom data for multiplied mods.
void SetWeaponZoomDataFOVMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESObjectWEAP* baseWeapon, unsigned char rank)
{
    ScaleBlock baseData;
    if (baseWeapon && baseWeapon->zoomData)
        BGSZoomData_Data_operator_assign(&baseData, &baseWeapon->zoomData->data);
    BGSZoomData* zoomData = WeaponProperties_GetOrCreateZoomData(data);
    zoomData->data.fovMult = BGSMod_Property_Mod_StepValue_float(mod, zoomData->data.fovMult, baseData.fovMult, rank);
}
}   // namespace ns_WeaponProperties_ModZDfFOVMult

// @f4 0x140351980
namespace ns_WeaponProperties_GetZDfFOVMult {
// A temporary scale block (name bound in the shared symbol map).
struct ScaleBlock {
    ScaleBlock();
    float scale;       // 00
    char pad04[0x1c];
};
// Its destructor.
void BGSZoomData_Data_dtor(ScaleBlock* block);

struct ScaleSource {
    char pad00[0x20];
    float scale;  // 20
};

struct ScaleResult {
    void SetFloat(float value)
    {
        type = 0;
        scale = value;
    }

    uint32_t type;  // 00
    char pad04[4];
    float scale;    // 08
};

struct Object {
    char pad00[0x90];
    ScaleSource* scaleSource;  // 90

    bool WeaponProperties_GetZDfFOVMult(ScaleResult* result);
};

// The object's scale: from its scale source, or from a default scale block.
bool Object::WeaponProperties_GetZDfFOVMult(ScaleResult* result)
{
    ScaleSource* source = scaleSource;
    if (source != NULL)
    {
        result->SetFloat(source->scale);
        return true;
    }
    ScaleBlock block;
    result->SetFloat(block.scale);
    BGSZoomData_Data_dtor(&block);
    return true;
}
}   // namespace ns_WeaponProperties_GetZDfFOVMult

// @f4 0x1403519e0
namespace ns_WeaponProperties_ModHasScope {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModHasScope(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 21;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModHasScope

// @f4 0x140351a30
namespace ns_WeaponProperties_GetHasScope {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 21 = has scope
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bHasScope" weapon instance property (the string sits next to it in the property table).
bool GetWeaponHasScopeProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x200000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetHasScope

// @f4 0x140351a50
namespace ns_WeaponProperties_ModRDfFireSeconds {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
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

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// src: reasoned name. Setter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's fire time, using the base object's for multiplied mods.
void SetWeaponFireSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseValue = 0.0f;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.fireSeconds;
        }
    }
    WeaponFiringData* firing = WeaponProperties_GetOrCreateRangedData(data);
    firing->fireSeconds = BGSMod_Property_Mod_StepValue_float(mod, firing->fireSeconds, baseValue, rank);
}
}   // namespace ns_WeaponProperties_ModRDfFireSeconds

// @f4 0x140351b10
namespace ns_WeaponProperties_GetRDfFireSeconds {
// Firing settings an instance gets when a mod sets its fire time.
struct WeaponFiringData
{
    char m_pad[0x8];
    float fireSeconds;  // +0x08
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFireSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponFireSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->firingData ? data->firingData->fireSeconds : 0.0f);
    return true;
}
}   // namespace ns_WeaponProperties_GetRDfFireSeconds

// @f4 0x140351b50
namespace ns_WeaponProperties_ModRDfSightedTransitionSeconds {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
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

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// Default sighted transition time (0.25 s), used when the base object has no firing data.
extern const float real_3e800000;

// src: reasoned name. Setter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): mods the instance's sighted transition time, using the base object's for multiplied mods.
void SetWeaponSightedTransitionSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseValue = real_3e800000;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.sightedTransitionSeconds;
        }
    }
    WeaponFiringData* firing = WeaponProperties_GetOrCreateRangedData(data);
    firing->sightedTransitionSeconds = BGSMod_Property_Mod_StepValue_float(mod, firing->sightedTransitionSeconds, baseValue, rank);
}
}   // namespace ns_WeaponProperties_ModRDfSightedTransitionSeconds

// @f4 0x140351c10
namespace ns_WeaponProperties_GetRDfSightedTransitionSeconds {
// Firing settings of a weapon instance (fire time, sighted transition time).
struct WeaponFiringData
{
    char m_pad[0x20];
    float sightedTransitionSeconds;  // +0x20
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSightedTransitionSeconds" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponSightedTransitionSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->firingData ? data->firingData->sightedTransitionSeconds : 0.0f);
    return true;
}
}   // namespace ns_WeaponProperties_GetRDfSightedTransitionSeconds

// @f4 0x140351c50
namespace ns_WeaponProperties_ModRDcNumProjectiles {
class BGSProjectile;

// Firing settings of a weapon instance (0x30 bytes).
struct WeaponFiringData
{
    BGSProjectile* projectileOverride;   // +0x00
    float fireSeconds;                   // +0x08
    float firingRumbleLeftMotorStrength; // +0x0c
    float firingRumbleRightMotorStrength;// +0x10
    float firingRumbleDuration;          // +0x14
    float reloadSpeed;                   // +0x18
    float boltChargeSeconds;             // +0x1c
    float sightedTransitionSeconds;      // +0x20
    unsigned int rumblePeriodMs;         // +0x24
    unsigned int overrideDamage;         // +0x28
    unsigned char numProjectiles;        // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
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

class BGSModPropertyMod;

// Applies one property mod to an integer value (set, multiply-add or add, scaled by rank).
unsigned int BGSMod_Property_Mod_StepValue_int(const BGSModPropertyMod* mod, unsigned int value, unsigned int baseValue, unsigned char rank);

// Returns the instance's own firing data, creating it with the defaults first when needed.
WeaponFiringData* WeaponProperties_GetOrCreateRangedData(TBO_InstanceData* data);

// src: reasoned name. Setter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): mods the instance's projectile count, using the base object's for multiplied mods.
void SetWeaponNumProjectilesProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    unsigned char baseValue = 1;
    if (baseObject)
    {
        WeaponFiringData* baseFiring = baseObject->GetBaseInstanceData()->firingData;
        if (baseFiring)
        {
            WeaponFiringData firing = *baseFiring;
            baseValue = firing.numProjectiles;
        }
    }
    WeaponFiringData* firing = WeaponProperties_GetOrCreateRangedData(data);
    firing->numProjectiles = (unsigned char)BGSMod_Property_Mod_StepValue_int(mod, firing->numProjectiles, baseValue, rank);
}
}   // namespace ns_WeaponProperties_ModRDcNumProjectiles

// @f4 0x140351d10
namespace ns_WeaponProperties_GetRDcNumProjectiles {
// Firing settings of a weapon instance (fire time, projectile count).
struct WeaponFiringData
{
    char m_pad[0x2c];
    unsigned char numProjectiles;  // +0x2c
};

class TBO_InstanceData
{
public:
    char m_pad[0x98];
    WeaponFiringData* firingData;  // +0x98
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "uNumProjectiles" weapon instance property (the string sits next to it
// in the property table): 0 when the instance has no firing data.
bool GetWeaponNumProjectilesProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->firingData ? data->firingData->numProjectiles : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetRDcNumProjectiles

// @f4 0x140351d40
namespace ns_WeaponProperties_ModpAttackSound {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    BGSSoundDescriptorForm* attackSound;  // +0x10
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackSound = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpAttackSound

// @f4 0x140351d60
namespace ns_WeaponProperties_GetpAttackSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x10];
    TESForm* attackSound;  // +0x10
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackSound ? data->attackSound->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackSound

// @f4 0x140351d90
namespace ns_WeaponProperties_ModpAttackSound2D {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    BGSSoundDescriptorForm* attackSound2D;  // +0x18
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackSound2D" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackSound2DProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackSound2D = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpAttackSound2D

// @f4 0x140351db0
namespace ns_WeaponProperties_GetpAttackSound2D {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x18];
    TESForm* attackSound2D;  // +0x18
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackSound2D" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackSound2DProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackSound2D ? data->attackSound2D->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackSound2D

// @f4 0x140351de0
namespace ns_WeaponProperties_ModpAttackLoop {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    BGSSoundDescriptorForm* attackLoop;  // +0x20
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackLoop" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackLoopProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackLoop = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpAttackLoop

// @f4 0x140351e00
namespace ns_WeaponProperties_GetpAttackLoop {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x20];
    TESForm* attackLoop;  // +0x20
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackLoop" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackLoopProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackLoop ? data->attackLoop->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackLoop

// @f4 0x140351e30
namespace ns_WeaponProperties_ModpAttackFailSound {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    BGSSoundDescriptorForm* attackFailSound;  // +0x28
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psAttackFailSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAttackFailSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->attackFailSound = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpAttackFailSound

// @f4 0x140351e50
namespace ns_WeaponProperties_GetpAttackFailSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x28];
    TESForm* attackFailSound;  // +0x28
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psAttackFailSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackFailSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->attackFailSound ? data->attackFailSound->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAttackFailSound

// @f4 0x140351e80
namespace ns_WeaponProperties_ModpIdleSound {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    BGSSoundDescriptorForm* idleSound;  // +0x30
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psIdleSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponIdleSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->idleSound = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpIdleSound

// @f4 0x140351ea0
namespace ns_WeaponProperties_GetpIdleSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x30];
    TESForm* idleSound;  // +0x30
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psIdleSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponIdleSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->idleSound ? data->idleSound->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpIdleSound

// @f4 0x140351ed0
namespace ns_WeaponProperties_ModpEquipSound {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    BGSSoundDescriptorForm* equipSound;  // +0x38
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->equipSound = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpEquipSound

// @f4 0x140351ef0
namespace ns_WeaponProperties_GetpEquipSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x38];
    TESForm* equipSound;  // +0x38
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->equipSound ? data->equipSound->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpEquipSound

// @f4 0x140351f20
namespace ns_WeaponProperties_ModpUnEquipSound {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    BGSSoundDescriptorForm* unEquipSound;  // +0x40
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psUnEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponUnEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->unEquipSound = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpUnEquipSound

// @f4 0x140351f40
namespace ns_WeaponProperties_GetpUnEquipSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x40];
    TESForm* unEquipSound;  // +0x40
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psUnEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponUnEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->unEquipSound ? data->unEquipSound->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpUnEquipSound

// @f4 0x140351f70
namespace ns_WeaponProperties_ModpFastEquipSound {
class TESBoundObject;
class BGSSoundDescriptorForm;

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    BGSSoundDescriptorForm* fastEquipSound;  // +0x48
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSSoundDescriptorForm* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "psFastEquipSound" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponFastEquipSoundProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->fastEquipSound = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpFastEquipSound

// @f4 0x140351f90
namespace ns_WeaponProperties_GetpFastEquipSound {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x48];
    TESForm* fastEquipSound;  // +0x48
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "psFastEquipSound" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFastEquipSoundProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->fastEquipSound ? data->fastEquipSound->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpFastEquipSound

// @f4 0x140351fc0
namespace ns_WeaponProperties_ModpImpactDataSet {
class TESBoundObject;
class BGSImpactDataSet;

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    BGSImpactDataSet* impactDataSet;  // +0x58
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSImpactDataSet* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "piImpactDataSet" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponImpactDataSetProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->impactDataSet = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpImpactDataSet

// @f4 0x140351fe0
namespace ns_WeaponProperties_GetpImpactDataSet {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x58];
    TESForm* impactDataSet;  // +0x58
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "piImpactDataSet" weapon instance property (the string sits next to it in the property table).
bool GetWeaponImpactDataSetProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->impactDataSet ? data->impactDataSet->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpImpactDataSet

// @f4 0x140352010
namespace ns_WeaponProperties_ModpAmmo {
class TESBoundObject;
class TESAmmo;

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESAmmo* ammo;  // +0x68
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESAmmo* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "poAmmo" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponAmmoProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->ammo = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpAmmo

// @f4 0x140352030
namespace ns_WeaponProperties_GetpAmmo {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x68];
    TESForm* ammo;  // +0x68
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "poAmmo" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAmmoProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->ammo ? data->ammo->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpAmmo

// @f4 0x140352060
namespace ns_WeaponProperties_ModpNPCAddAmmoList {
class TESBoundObject;
class TESLevItem;

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESLevItem* npcAmmoList;  // +0x60
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        TESLevItem* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "pnNPCammoList" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponNPCAmmoListProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->npcAmmoList = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpNPCAddAmmoList

// @f4 0x140352080
namespace ns_WeaponProperties_GetpNPCAddAmmoList {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x60];
    TESForm* nPCAmmoList;  // +0x60
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "pnNPCammoList" weapon instance property (the string sits next to it in the property table).
bool GetWeaponNPCAmmoListProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->nPCAmmoList ? data->nPCAmmoList->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpNPCAddAmmoList

// @f4 0x1403520b0
namespace ns_WeaponProperties_ModpEquipSlot {
class TESBoundObject;
class BGSEquipSlot;

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    BGSEquipSlot* equipSlot;  // +0x70
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        BGSEquipSlot* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "ptEquipSlot" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponEquipSlotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->equipSlot = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpEquipSlot

// @f4 0x1403520d0
namespace ns_WeaponProperties_GetpEquipSlot {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x70];
    TESForm* equipSlot;  // +0x70
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "ptEquipSlot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponEquipSlotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->equipSlot ? data->equipSlot->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpEquipSlot

// @f4 0x140352100
namespace ns_WeaponProperties_ModpEffect {
class TESBoundObject;
class SpellItem;

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    SpellItem* critEffect;  // +0x78
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        SpellItem* form;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "plCritEffect" weapon instance property (the string sits next to it
// in the property table): a form value can only be set, so add and multiply mods are ignored.
void SetWeaponCritEffectProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->critEffect = mod->value.form;
}
}   // namespace ns_WeaponProperties_ModpEffect

// @f4 0x140352120
namespace ns_WeaponProperties_GetpEffect {
class TESForm
{
public:
    char m_pad[0x14];
    unsigned int formID;  // +0x14
};

class TBO_InstanceData
{
public:
    char m_pad[0x78];
    TESForm* critEffect;  // +0x78
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "plCritEffect" weapon instance property (the string sits next to it in the property table).
bool GetWeaponCritEffectProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->critEffect ? data->critEffect->formID : 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetpEffect

// @f4 0x140352150
namespace ns_WeaponProperties_ModeSoundLevel {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int soundLevel;  // +0x114
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "elSoundLevel" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponSoundLevelProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->soundLevel = mod->value.i;
}
}   // namespace ns_WeaponProperties_ModeSoundLevel

// @f4 0x140352170
namespace ns_WeaponProperties_GeteSoundLevel {
class TBO_InstanceData
{
public:
    char m_pad[0x114];
    int soundLevel;  // +0x114
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "elSoundLevel" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->soundLevel);
    return true;
}
}   // namespace ns_WeaponProperties_GeteSoundLevel

// @f4 0x140352190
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
    float soundLevelMult;  // +0xf0
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fSoundLevelMult" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponSoundLevelMultProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->soundLevelMult;
    else
        baseObjectValue = 0.0f;
    data->soundLevelMult = BGSMod_Property_Mod_StepValue_float(mod, data->soundLevelMult, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfSoundLevelMult

// @f4 0x140352220
namespace ns_WeaponProperties_GetfSoundLevelMult {
class TBO_InstanceData
{
public:
    char m_pad[0xf0];
    float soundLevelMult;  // +0xf0
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fSoundLevelMult" weapon instance property (the string sits next to it in the property table).
bool GetWeaponSoundLevelMultProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->soundLevelMult);
    return true;
}
}   // namespace ns_WeaponProperties_GetfSoundLevelMult

// @f4 0x140352240
namespace ns_WeaponProperties_ModcAccuracyBonus {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t BGSMod_Property_Mod_StepValue_int(uint64_t, uint64_t, uint64_t, uint64_t);

void WeaponProperties_ModcAccuracyBonus(int64_t argument1,uint64_t argument2,int64_t *argument3,uint8_t argument4)

{
  uint8_t value1;
  int64_t value2;

  if (argument3 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
    if (value2 != 0) {
      value2 = (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
      value1 = *(uint8_t *)(value2 + 0x136);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint8_t)(BGSMod_Property_Mod_StepValue_int((uint64_t)(argument2),(uint64_t)(*(uint8_t *)(argument1 + 0x136)),(uint64_t)(value1),(uint64_t)(argument4)));
  *(uint8_t *)(argument1 + 0x136) = value1;
  return;
}
}   // namespace ns_WeaponProperties_ModcAccuracyBonus

// @f4 0x1403522d0
namespace ns_WeaponProperties_GetcAccuracyBonus {
class TBO_InstanceData
{
public:
    char m_pad[0x136];
    unsigned char accuracyBonus;  // +0x136
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "cAccuracyBonus" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAccuracyBonusProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->accuracyBonus);
    return true;
}
}   // namespace ns_WeaponProperties_GetcAccuracyBonus

// @f4 0x1403522f0
namespace ns_WeaponProperties_ModfAttackSeconds {
extern "C" float BGSMod_Property_Mod_StepValue_float(void* a, float b, float c, uint8_t d);

struct Cls {
    uint8_t unk00[0xc0];
    float unk_c0;
};

extern "C" float WeaponProperties_ModfAttackSeconds(Cls* self, void* a, void* b, uint8_t c)
{
    float xmm2;
    if (b != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(b);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x57])(b);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(b);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x57])(b);
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0xc0);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float result = BGSMod_Property_Mod_StepValue_float(a, self->unk_c0, xmm2, c);
    self->unk_c0 = result;
    return result;
}
}   // namespace ns_WeaponProperties_ModfAttackSeconds

// @f4 0x1403523a0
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
    float attackActionPointCost;  // +0xf4
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fAttackActionPointCost" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponAttackActionPointCostProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->attackActionPointCost;
    else
        baseObjectValue = 0.0f;
    data->attackActionPointCost = BGSMod_Property_Mod_StepValue_float(mod, data->attackActionPointCost, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfAttackActionPointCost

// @f4 0x140352430
namespace ns_WeaponProperties_GetfAttackActionPointCost {
class TBO_InstanceData
{
public:
    char m_pad[0xf4];
    float attackActionPointCost;  // +0xf4
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fAttackActionPointCost" weapon instance property (the string sits next to it in the property table).
bool GetWeaponAttackActionPointCostProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->attackActionPointCost);
    return true;
}
}   // namespace ns_WeaponProperties_GetfAttackActionPointCost

// @f4 0x140352450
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
    float fullPowerSeconds;  // +0xf8
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fFullPowerSeconds" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponFullPowerSecondsProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->fullPowerSeconds;
    else
        baseObjectValue = 0.0f;
    data->fullPowerSeconds = BGSMod_Property_Mod_StepValue_float(mod, data->fullPowerSeconds, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfFullPowerSeconds

// @f4 0x1403524e0
namespace ns_WeaponProperties_GetfFullPowerSeconds {
class TBO_InstanceData
{
public:
    char m_pad[0xf8];
    float fullPowerSeconds;  // +0xf8
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fFullPowerSeconds" weapon instance property (the string sits next to it in the property table).
bool GetWeaponFullPowerSecondsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->fullPowerSeconds);
    return true;
}
}   // namespace ns_WeaponProperties_GetfFullPowerSeconds

// @f4 0x140352500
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
    float minPowerPerShot;  // +0xfc
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fMinPowerPerShot" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponMinPowerPerShotProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->minPowerPerShot;
    else
        baseObjectValue = 0.0f;
    data->minPowerPerShot = BGSMod_Property_Mod_StepValue_float(mod, data->minPowerPerShot, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfMinPowerPerShot

// @f4 0x140352590
namespace ns_WeaponProperties_GetfMinPowerPerShot {
class TBO_InstanceData
{
public:
    char m_pad[0xfc];
    float minPowerPerShot;  // +0xfc
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fMinPowerPerShot" weapon instance property (the string sits next to it in the property table).
bool GetWeaponMinPowerPerShotProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->minPowerPerShot);
    return true;
}
}   // namespace ns_WeaponProperties_GetfMinPowerPerShot

// @f4 0x1403525b0
namespace ns_WeaponProperties_ModBoltAction {
extern bool BGSMod_Property_Mod_StepValue_bool(void* stream, bool value, unsigned int mode, void* context);

void WeaponProperties_ModBoltAction(void* object, void* stream, unsigned int, void* context)
{
    uint32_t& flags = *reinterpret_cast<uint32_t*>(static_cast<char*>(object) + 0x110);
    const uint32_t mask = 1u << 22;
    if (BGSMod_Property_Mod_StepValue_bool(stream, (flags & mask) != 0, 0, context))
        flags |= mask;
    else
        flags &= ~mask;
}
}   // namespace ns_WeaponProperties_ModBoltAction

// @f4 0x140352600
namespace ns_WeaponProperties_GetBoltAction {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 22 = bolt-action
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bBoltAction" weapon instance property (the string sits next to it in the property table).
bool GetWeaponBoltActionProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x400000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetBoltAction

// @f4 0x140352620
namespace ns_WeaponProperties_ModDisableShells {
struct FlagSource;

// Holds a flag word; only the bit this function updates is named.
class FlaggedObject
{
public:
    enum
    {
        kFlagBit = 0x1000000
    };

    void WeaponProperties_ModDisableShells(FlagSource* source);

    uint8_t baseData[0x110];
    uint32_t flags;  // 0x110
};

bool BGSMod_Property_Mod_StepValue_bool(FlagSource* source, bool current, bool force);

// Asks the source whether the flag should be set, given its current value, and stores the answer.
void FlaggedObject::WeaponProperties_ModDisableShells(FlagSource* source)
{
    if (BGSMod_Property_Mod_StepValue_bool(source, (flags >> 24) & 1, false))
        flags |= kFlagBit;
    else
        flags &= ~kFlagBit;
}
}   // namespace ns_WeaponProperties_ModDisableShells

// @f4 0x140352670
namespace ns_WeaponProperties_GetDisableShells {
class TBO_InstanceData
{
public:
    char m_pad[0x110];
    unsigned int flags;  // +0x110, bit 24 = disable-shells
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "bDisableShells" weapon instance property (the string sits next to it in the property table).
bool GetWeaponDisableShellsProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt((data->flags & 0x1000000) != 0);
    return true;
}
}   // namespace ns_WeaponProperties_GetDisableShells

// @f4 0x140352690
namespace ns_WeaponProperties_ModeStaggerValue {
class TESBoundObject;

class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int staggerValue;  // +0x108
};

// One property mod: its value, then the operation bits (0x800 / 0x1000 select the
// multiply-add and add operations; neither means a plain set).
struct BGSModPropertyMod
{
    union
    {
        int i;
        float f;
        void* ptr;
    } value;
    unsigned int operationFlags;  // +0x8
};

// src: reasoned name. Setter of the "esStaggerValue" weapon instance property (the string sits next to it
// in the property table): an enum value can only be set, so add and multiply mods are ignored.
void SetWeaponStaggerValueProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    if (!(mod->operationFlags & 0x1800))
        data->staggerValue = mod->value.i;
}
}   // namespace ns_WeaponProperties_ModeStaggerValue

// @f4 0x1403526b0
namespace ns_WeaponProperties_GeteStaggerValue {
class TBO_InstanceData
{
public:
    char m_pad[0x108];
    int staggerValue;  // +0x108
};

// A typed property value: type 1 holds an integer.
struct BGSModPropertyValue
{
    void SetInt(int value)
    {
        type = 1;
        i = value;
    }

    unsigned int type;
    union
    {
        int i;
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "esStaggerValue" weapon instance property (the string sits next to it in the property table).
bool GetWeaponStaggerValueProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetInt(data->staggerValue);
    return true;
}
}   // namespace ns_WeaponProperties_GeteStaggerValue

// @f4 0x1403526d0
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
    float colorRemappingIndex;  // +0x100
};

class BGSModPropertyMod;

// Applies one property mod to a float value (set, multiply-add or add, scaled by rank).
float BGSMod_Property_Mod_StepValue_float(const BGSModPropertyMod* mod, float value, float baseValue, unsigned char rank);

// src: reasoned name. Setter of the "fcolorremappingindex" weapon instance property (the string sits next to it
// in the property table): applies the mod, using the base object's own value for multiplied mods.
void SetWeaponColorRemappingIndexProperty(TBO_InstanceData* data, const BGSModPropertyMod* mod, TESBoundObject* baseObject, unsigned char rank)
{
    float baseObjectValue;
    if (baseObject && baseObject->GetBaseInstanceData())
        baseObjectValue = baseObject->GetBaseInstanceData()->colorRemappingIndex;
    else
        baseObjectValue = 0.0f;
    data->colorRemappingIndex = BGSMod_Property_Mod_StepValue_float(mod, data->colorRemappingIndex, baseObjectValue, rank);
}
}   // namespace ns_WeaponProperties_ModfColorRemappingIndex

// @f4 0x140352760
namespace ns_WeaponProperties_GetfColorRemappingIndex {
class TBO_InstanceData
{
public:
    char m_pad[0x100];
    float colorRemappingIndex;  // +0x100
};

// A typed property value: type 0 holds a float.
struct BGSModPropertyValue
{
    void SetFloat(float value)
    {
        type = 0;
        f = value;
    }

    unsigned int type;
    union
    {
        float f;
        void* p;
    };
};

// src: reasoned name. Getter of the "fcolorremappingindex" weapon instance property (the string sits next to it in the property table).
bool GetWeaponColorRemappingIndexProperty(const TBO_InstanceData* data, BGSModPropertyValue* value)
{
    value->SetFloat(data->colorRemappingIndex);
    return true;
}
}   // namespace ns_WeaponProperties_GetfColorRemappingIndex

// @f4 0x1403529f0
namespace ns_TESObjectWEAP_lambda_9cf8ae9f_operator_call {
// src: reasoned name unknown; kept as the placeholder.

class TESLeveledList {
public:
    bool HasObject(unsigned int auiFormID);
};

// A form: its id, its type and (for leveled lists) the list at +0x68.
struct Form {
    uint8_t unk00[0x14];
    uint32_t uiFormID;
    uint8_t unk18[2];
    uint8_t ucFormType;
    uint8_t unk1b[0x68 - 0x1b];
    TESLeveledList LeveledList;
};

struct FormEntry {
    void* pKey;
    Form* pForm;
};

// Skips one form id: stops at that form, or at a leveled list that contains it.
struct ExcludeFilter {
    const uint32_t* puiExcludedID;

    uint32_t TESObjectWEAP_lambda_9cf8ae9f_operator_call(FormEntry* apEntry);
};

uint32_t ExcludeFilter::TESObjectWEAP_lambda_9cf8ae9f_operator_call(FormEntry* apEntry)
{
    Form* pForm = apEntry->pForm;
    uint32_t uiExcluded = *puiExcludedID;
    if (pForm->uiFormID != uiExcluded && (pForm->ucFormType != 0x38 || !pForm->LeveledList.HasObject(uiExcluded)))
        return 1;
    return 0;
}
}   // namespace ns_TESObjectWEAP_lambda_9cf8ae9f_operator_call

// @f4 0x140352a50
namespace ns_TESObjectWEAP_lambda_6f217846_operator_call {
uint64_t BGSMod_Container_ForEachPropertyMod_lambda_fb832080(uint64_t, uint64_t);
uint64_t BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(uint64_t, uint64_t);

bool TESObjectWEAP_lambda_6f217846_operator_call(uint64_t arg1, uint64_t arg2)
{
    struct LocalHelperState1 {
        uint64_t value1;
        uint64_t value2;
    };
    LocalHelperState1 localState1;
    uint64_t localState2;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1);
    localState1.value1 = value101;
    const uint64_t value251 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    localState1.value2 = value251;
    const uint64_t callResult421 = BGSMod_Container_ForEachPropertyMod_lambda_fb832080(arg2 + 0x10, reinterpret_cast<uintptr_t>(&localState1));
    if (!(static_cast<uint32_t>(callResult421) != 1)) {
        localState2 = reinterpret_cast<uintptr_t>(&localState1);
        BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(arg2 + 0x10, reinterpret_cast<uintptr_t>(&localState2));
    }
    const uint64_t value751 = *reinterpret_cast<const uint64_t*>(arg1);
    const uint8_t value851 = *reinterpret_cast<const uint8_t*>(value751);
    return value851 == static_cast<uint8_t>(0);
}
}   // namespace ns_TESObjectWEAP_lambda_6f217846_operator_call

// @f4 0x140352ae0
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

class TESForm;

// src: PDB 1.10.155 (class TESForm: iFormID at 0x14, cFormType at 0x1a, the size, 0x20)
class TESForm
{
public:
    unsigned char unknown000[0x14];
    unsigned int iFormID;             // 0x14
    unsigned char unknown018[0x2];
    unsigned char cFormType;          // 0x1a
    unsigned char unknown01B[0x5];
};

// src: PDB 1.10.155 (class TESBoundObject: the base and the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    unsigned char unknown020[0x48];
};

// src: PDB 1.10.155 (class TESLeveledList: the base gap, the size, 0x30; HasObject is at the shared-map address)
// src: PC_PDB_2019 0x140359dc0 (HasObject)
class TESLeveledList
{
public:
    unsigned char unknown000[0x30];

    bool HasObject(unsigned int aiFormID);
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
    TESForm* pForm = arMod.QType() == BGSMod::Property::T_FORM ? arMod.QForm() : 0;
    bresult = pForm && (pForm->iFormID == aiFormID || (pForm->cFormType == LVLI_ID && static_cast<TESLevItem*>(pForm)->HasObject(aiFormID)));
    return bresult ? BSContainer::Stop : BSContainer::Continue;
}
}   // namespace ns_TESObjectWEAP_lambda_fb832080_operator_call

// @f4 0x140352f60
namespace ns_TESObjectWEAP_lambda_f4cfbecd_operator_call {
// Search functor: stores a_item in the result slot when it matches the key's ID (null otherwise) and returns 1 to
// keep searching while nothing has been found.

struct Item
{
	bool WeaponUtils_HasObject(uint32_t a_id);
};

struct Key
{
	uint64_t unk00;  // 00
	uint32_t unk08;  // 08
	uint32_t unk0C;  // 0C
	uint32_t unk10;  // 10
	uint32_t id;     // 14
};

struct FindItemFunctor
{
	uint32_t TESObjectWEAP_lambda_f4cfbecd_operator_call(Item* a_item);  // 1 = continue

	Item** result;  // 00
	Key* key;       // 08
};

uint32_t FindItemFunctor::TESObjectWEAP_lambda_f4cfbecd_operator_call(Item* a_item)
{
	*result = a_item->WeaponUtils_HasObject(key->id) ? a_item : 0;
	return *result == 0;
}
}   // namespace ns_TESObjectWEAP_lambda_f4cfbecd_operator_call

// @f4 0x140352fb0
namespace ns_WeaponUtils_GetAnyKeywordInjured {
void BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(void* apThis, bool** appResult);

bool WeaponUtils_GetAnyKeywordInjured(void* apThis)
{
	bool bResult = false;
	bool* pResult = &bResult;
	BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(apThis, &pResult);
	return bResult;
}
}   // namespace ns_WeaponUtils_GetAnyKeywordInjured

// @f4 0x140352ff0
namespace ns_TESObjectWEAP_lambda_ebd8bfbe_operator_call {
// src: PC_PDB_2019 0x140352ff0
class BGSKeyword {
public:
    enum KeywordType { WeaponType = 17 };
    bool IsType(KeywordType) const;
};
struct Visitor { unsigned char& found; };
enum VisitResult { Stop,Continue };
VisitResult TESObjectWEAP_lambda_ebd8bfbe_operator_call(Visitor* visit,const BGSKeyword* keyword) {
    unsigned hasType = (keyword && keyword->IsType(BGSKeyword::WeaponType)) ? 1u : 0u;
    visit->found = static_cast<unsigned char>(hasType);
    return static_cast<VisitResult>(visit->found == 0);
}
}   // namespace ns_TESObjectWEAP_lambda_ebd8bfbe_operator_call

// @f4 0x140353060
namespace ns_TESObjectWEAP_lambda_be64ae6f_operator_call {
class TESForm {
public:
    void* vtable;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;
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
    FormScrapArray* list;
    void* value;

    int TESObjectWEAP_lambda_be64ae6f_operator_call(TESForm* form);
};

// Collects forms of type 0x11 into the scratch list, files them in the table and clears the list again.
int FormVisitor::TESObjectWEAP_lambda_be64ae6f_operator_call(TESForm* form)
{
    if (form && form->formType == 0x11) {
        BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(list, form);
        BGSAnimationSubGraphDataSingleton_ForEachDataOfRace(BSTSingletonSDMBase_pinstanceS_BGSAnimationSubGraphDataSingleton, form->formID, value);
        list->Clear();
    }
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_be64ae6f_operator_call

// @f4 0x1403533b0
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
    void** dst;                  // +0x00
    Holder* holder;    // +0x08
};

int TESObjectWEAP_lambda_8c043d91_operator_call(Self* self, void* key)
{
    unsigned int seed = self->holder->inner->seed14;
    bool ok = WeaponUtils_HasObject(key, seed);

    self->dst[0] = ok ? key : 0;
    return self->dst[0] == 0;
}
}   // namespace ns_TESObjectWEAP_lambda_8c043d91_operator_call

// @f4 0x140353430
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
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_ea9bc667_operator_call

// @f4 0x140353490
namespace ns_TESObjectWEAP_lambda_addf6805_operator_call {
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void DeleteThis(); // +0x08
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void* IsFadeNode(); // +0x30

    long refCount; // +0x08
};

class NiNode : public NiAVObject
{
public:
    uint8_t unk10[0x128 - 0x10];
    NiAVObject** children; // 0x128
    uint16_t capacity;     // 0x130
    uint16_t count;        // 0x132

    template <class Func>
    inline int ForEachChild(const Func& func)
    {
        int status = 1;
        for (uint32_t i = 0; status == 1 && i < count; ++i)
        {
            NiAVObject* child = children[i];
            if (child)
            {
                status = func(child);
            }
        }
        return status;
    }
};

struct NiPointerNode
{
    NiNode* ptr;

    void Assign(NiNode* next)
    {
        NiNode* old = ptr;
        if (old != next)
        {
            if (next)
            {
                _InterlockedIncrement(&next->refCount);
            }
            ptr = next;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
            {
                old->DeleteThis();
            }
        }
    }
};

struct FindFadeNodeFunctor
{
    NiPointerNode* outNode;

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
                return 0;
            }
            return 1;
        });
        if (hasFadeNodeChild)
        {
            return 0;
        }
    }
    outNode->Assign(apNode);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_addf6805_operator_call

// @f4 0x140353570
namespace ns_TESObjectWEAP_lambda_de1f74cc_operator_call {
// src: reasoned — stops iteration when the object's virtual query finds a
// value.
uint32_t StopWhenObjectHasValue(bool **found, void *object) {
  typedef void *(*Query)(void *);
  Query *methods = *static_cast<Query **>(object);
  if (methods[6](object)) {
    **found = true;
    return 0;
  }
  return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_de1f74cc_operator_call

// @f4 0x1403537c0
namespace ns_TESObjectWEAP_lambda_17f8f1b3_operator_call {
// src: PDB 1.10.155  vtable of BSTArrayAllocatorFunctor<BSScrapArrayAllocator>.
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// src: PDB 1.10.155  BGSEquipSlot::UsesSlot.
extern bool BGSEquipSlot_UsesSlot(void* aSlot, const void* aOtherSlot, bool aCheckBoth);

// Component of a form that exposes the equip slot.  src: PDB 1.10.155
struct EquipSlotComponent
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
    EquipSlotComponent equipSlot;       // +0xF0
    char reserved1[0x1E8];
    void* matchedDestructor;            // +0x2E0
};

// The array whose elements are TESForm pointers.  src: PDB 1.10.155
struct FormArray
{
    void* allocatorData;                // +0x00
    void** elements;                    // +0x08
    uint32_t capacity;                  // +0x10
    char reserved[0x4];
    BSTArrayBase base;                  // +0x18
};

// The array allocator functor passed by reference to AddUninitialized.  src: PDB 1.10.155
struct AllocatorFunctor
{
    const void* vftable;
    FormArray* allocator;
};

// Captures of the predicate lambda.  src: PDB 1.10.155
struct PredicateCaptures
{
    void** matchedFormDestructor;       // +0x00
    void** sourceFilesElements;         // +0x08
    TestedForm** foundForm;             // +0x10
    FormArray** targetArray;            // +0x18
    TestedForm** firstMismatch;         // +0x20
};

// <lambda_17f8f1b3d0dcfa383457c266680a240b>::operator()  // src: PDB 1.10.155
int TESObjectWEAP_lambda_17f8f1b3_operator_call(PredicateCaptures* self, TestedForm* apForm)
{
    void* expectedDestructor = *self->matchedFormDestructor;
    if (apForm->matchedDestructor == expectedDestructor)
    {
        void* equipSlot = apForm->equipSlot.getEquipSlot(0);
        void* sourceElements = *self->sourceFilesElements;
        if (sourceElements == nullptr ||
            (equipSlot != nullptr && BGSEquipSlot_UsesSlot(equipSlot, sourceElements, true)))
        {
            *self->foundForm = apForm;
            FormArray* array = *self->targetArray;
            if (array != nullptr)
            {
                uint32_t count = array->capacity;
                AllocatorFunctor functor;
                functor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = array;
                uint32_t index = array->base.AddUninitialized(
                    reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), count, 8);
                if (index != (uint32_t)-1)
                {
                    void** destination = array->elements + index;
                    if (destination != nullptr)
                        *destination = apForm;
                }
            }
        }
        else
        {
            if (*self->firstMismatch == nullptr)
                *self->firstMismatch = apForm;
        }
    }
    return *self->foundForm == nullptr || *self->targetArray != nullptr;
}
}   // namespace ns_TESObjectWEAP_lambda_17f8f1b3_operator_call

// @f4 0x1403538e0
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

// NiExtraData: a named, reference-counted object attached to a scene node  // src: PC_PDB_2019
// NiObjectNET: base class of scene-graph objects holding extra data  // src: PC_PDB_2019
class NiObjectNET
{
public:
    NiExtraData* GetExtraData(const BSFixedString& arName) const;   // 0x141b97a10
};

// NiAVObject: scene-graph object  // src: PC_PDB_2019
class NiAVObject : public NiObjectNET
{
};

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

    bool* pbFound;          // 0x00
    NiPoint3* pkPosition;   // 0x08
    NiMatrix3* pkRotation;  // 0x10
};

// Visits a weapon-model node and scans its connect-point parents for the shell-casing parent.  // src: PC_PDB_2019 0x1403538e0
BSVisit::BSVisitControl lambda_d3dcc05097b6353b366b2e9bbaa480d5::operator()(NiAVObject* apNode) const
{
    if (apNode != nullptr)
    {
        // Q14: capture &apNode and the three outer closure pointers in a C++11 lambda matching
        // <lambda_29ed50abf55c93a13eeecc69e36f3717>'s layout so &apNode stays live in r15 across GetExtraData.
        bool* pbIsFound = pbFound;
        NiPoint3* pkOutPosition = pkPosition;
        NiMatrix3* pkOutRotation = pkRotation;
        BSConnectPoint::ForEachParent(
            apNode,
            [&apNode, pbIsFound, pkOutPosition, pkOutRotation](const ConnectPointParentPtr&) -> BSContainer::ForEachResult
            {
                return BSContainer::kContinue;
            });
    }
    return *pbFound ? BSVisit::kStop : BSVisit::kContinue;
}
}   // namespace ns_TESObjectWEAP_lambda_d3dcc050_operator_call

// @f4 0x1403539d0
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
  long references;
  BSFixedString ParentName, Name;
  NiQuaternion Rot;
  NiPoint3 Pos;
  float fScale;
  NiNode *FindParent(NiNode *apRoot, const char *apSuffix,
                     NiNode *apAltSearchRoot) const;
};
} // namespace BSConnectPoint
template <class T> struct BSTSmartPointer {
  T *ptr;
  T *operator->() const { return ptr; }
};
// The lambda's captures, in capture order (all by reference).
struct Closure {
  NiNode *&root;
  bool &found;
  NiPoint3 &position;
  NiMatrix3 &rotation;
};
// src: PC_PDB_2019 0x1403539d0
// <lambda_29ed50abf55c93a13eeecc69e36f3717>::operator() (TESObjectWEAP.obj),
// written as a plain function over its closure (kit lambda route).
unsigned TESObjectWEAP_lambda_29ed50ab_operator_call(Closure *self,
                       const BSTSmartPointer<BSConnectPoint::Parent> &aspParent) {
  if (aspParent->Name == strCasingConnect) {
    NiNode *node = aspParent->FindParent(self->root, 0, 0);
    if (node) {
      const NiTransform &world = node->m_kWorld;
      self->found = true;
      self->position =
          world.m_Rotate.apply(aspParent->Pos) + world.m_Translate;
      aspParent->Rot.ToRotation(self->rotation);
      self->rotation = world.m_Rotate * self->rotation;
    }
  }
  return !self->found;
}
}   // namespace ns_TESObjectWEAP_lambda_29ed50ab_operator_call
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3OPS_SPECIAL_MEMBERS")
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140353c00
namespace ns_FindBoneIndex {
struct IndexQueryCapture {
  int32_t *result;
  void *owner;
  void *context;
};
extern void BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(void *owner, const void *key,
                          const IndexQueryCapture *capture);
// src: reasoned — runs an indexed lookup with a not-found sentinel and captured
// context.
int32_t FindIndexWithContext(void *owner, const void *key, void *context) {
  int32_t result = -1;
  IndexQueryCapture capture = {&result, owner, context};
  BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(owner, key, &capture);
  return result;
}
}   // namespace ns_FindBoneIndex

// @f4 0x140353c60
namespace ns_TESObjectWEAP_lambda_78d495c7_operator_call {
// src: reasoned name. Search step over an owner's 0xa0-byte entries: when the entry at index has the wanted key the
// index is the result, otherwise a nested search starting at that entry (BSFlattenedBoneTree_ForEachChild_lambda_78d495c7) fills it (-1 if none).
// Returns true to keep searching while nothing was found.

struct SearchEntry
{
    char unk00[0x90];
    void* key;             // 90
    char unk98[0xa0 - 0x98];
};

struct SearchOwner
{
    char unk000[0x148];
    SearchEntry* entries;  // 148
};

struct NestedSearchArgs
{
    int32_t* result;
    SearchOwner* owner;
    void* const* key;
};

void BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(SearchOwner* owner, int32_t index, NestedSearchArgs* args);

struct FindKeyedEntryFunctor
{
    int32_t* result;
    SearchOwner* owner;
    void* const* key;

    bool operator()(void* unused, int32_t index);
};

bool FindKeyedEntryFunctor::operator()(void* unused, int32_t index)
{
    if (owner->entries[index].key != *key) {
        int32_t found = -1;
        NestedSearchArgs args = { &found, owner, key };
        BSFlattenedBoneTree_ForEachChild_lambda_78d495c7(owner, index, &args);
        index = found;
    }
    *result = index;
    return *result < 0;
}
}   // namespace ns_TESObjectWEAP_lambda_78d495c7_operator_call

// @f4 0x140353cf0
namespace ns_TESObjectWEAP_lambda_dcb01f63_operator_call {
struct Obj { void* f0; };
uint16_t BGSKeyword_GetIndexForTypedKeyword(void* b, int kind);
void BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSKeyword(void* slot, void* b);
// Forwards b to the slot when its kind query returns a valid token.
int TESObjectWEAP_lambda_dcb01f63_operator_call(Obj* a, void* b)
{
    if (b) {
        uint16_t r = BGSKeyword_GetIndexForTypedKeyword(b, 6);
        if (r != 0xffff)
            BSTArray_BGSKeyword_BSScrapArrayAllocator_Add_BGSKeyword(a->f0, b);
    }
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_dcb01f63_operator_call

// @f4 0x140353d50
namespace ns_TESObjectWEAP_lambda_ce02c7b6_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_ce02c7b6_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_ce02c7b6_operator_call

// @f4 0x140353dd0
namespace ns_TESObjectWEAP_lambda_d376db1a_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_d376db1a_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_d376db1a_operator_call

// @f4 0x140353e50
namespace ns_TESObjectWEAP_lambda_3f3880f5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool TESObjectWEAP_lambda_3f3880f5_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_NiNode(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_TESObjectWEAP_lambda_3f3880f5_operator_call

// @f4 0x140353ee0
namespace ns_TESObjectWEAP_lambda_e1763dd9_operator_call {
struct Dispatch
{
    void** unknown000;
    void** unknown008;
};

struct Source
{
    uint8_t unknown000[0xc2];
    uint8_t unknown0c2;
};

struct Entry
{
    uint8_t unknown000[8];
    uint32_t unknown008;
};

typedef void (*Handler)(void*, Entry*, void*, void*);

extern Handler BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

int TESObjectWEAP_lambda_e1763dd9_operator_call(Dispatch* object, Source* source, Entry* entry, void* context)
{
    if (source != NULL)
    {
        uint8_t flag = source->unknown0c2;
        if (flag != 0)
        {
            if (flag != 0x2b)
                return 1;
        }
    }

    uint32_t kind = entry->unknown008 & 0x7ff;
    if (kind >= 0x5f)
        return 1;

    uint64_t index = kind;
    Handler handler = BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[index * 6];
    if (handler == NULL)
        return 1;

    handler(*object->unknown000, entry, *object->unknown008, context);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_e1763dd9_operator_call

// @f4 0x140353f90
namespace ns_TESObjectWEAP_lambda_8e7a55f0_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool TESObjectWEAP_lambda_8e7a55f0_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_8e7a55f0_operator_call

// @f4 0x140353fb0
namespace ns_TESObjectWEAP_lambda_8e7a55f0_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TESObjectWEAP_lambda_8e7a55f0_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_8e7a55f0_helper_func_cdecl

// @f4 0x140354000
namespace ns_TESObjectWEAP_lambda_810f933c_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool TESObjectWEAP_lambda_810f933c_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_810f933c_operator_call

// @f4 0x140354050
namespace ns_TESObjectWEAP_lambda_810f933c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectWEAP_lambda_810f933c_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_810f933c_helper_func_cdecl

// @f4 0x1403540b0
namespace ns_TESObjectWEAP_lambda_7673480f_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool TESObjectWEAP_lambda_7673480f_operator_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_7673480f_operator_call

// @f4 0x140354100
namespace ns_TESObjectWEAP_lambda_7673480f_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TESObjectWEAP_lambda_7673480f_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_TESObjectWEAP_lambda_7673480f_helper_func_cdecl

// @f4 0x140354180
namespace ns_TESObjectWEAP_lambda_ad2dd58e_operator_call {
class TESForm;
class FormEntryArray;

struct FormEntry {
    TESForm* form;
};

struct FormTypeCollector {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_ad2dd58e_operator_call

// @f4 0x1403541c0
namespace ns_TESObjectWEAP_lambda_0ab7c751_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TESObjectWEAP_lambda_0ab7c751_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_0ab7c751_operator_call

// @f4 0x140354240
namespace ns_TESObjectWEAP_lambda_c1c4039a_operator_call {
extern "C" int BGSMod_Container_ForEachPropertyMod_lambda_fb832080(void* p, void* v);
extern "C" void BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(void* p, void* out);

struct Self { void* f00; };
struct Other { void* unused; };

void TESObjectWEAP_lambda_c1c4039a_operator_call(Self* self, Other* other)
{
    void* v = self->f00;
    void* p = (char*)other + 0x88;
    if (BGSMod_Container_ForEachPropertyMod_lambda_fb832080(p, v) == 1) {
        void* local = v;
        BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(p, &local);
    }
}
}   // namespace ns_TESObjectWEAP_lambda_c1c4039a_operator_call

// @f4 0x140354300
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
    void** first;         // 0x00
    void** second;        // 0x08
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
    int32_t* type;        // 0x00
    bool* firstFlag;      // 0x08
    bool* secondFlag;     // 0x10
    Arguments* arguments; // 0x18
    void** object;        // 0x20
    bool* thirdFlag;      // 0x28
};

typedef void (*Handler)(void* first, void* event, void* second, bool flag);

extern "C" unsigned char BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

// Dispatches the event to the handler registered for its type.
extern "C" int32_t TESObjectWEAP_lambda_62943b9f_operator_call(Dispatcher* self, Event* event)
{
    if (*self->type != 3)
    {
        uint32_t selection = (event->flags >> 0xb) & 3;
        if (selection == 1)
            *self->firstFlag = true;
        else if (selection == 2)
            *self->secondFlag = true;
    }

    if (*self->type == 3 || ((event->flags >> 0xb) & 3) == (uint32_t)*self->type)
    {
        bool flag = *self->thirdFlag;
        Target* target = (Target*)*self->object;
        Arguments* arguments = self->arguments;
        if (target == 0 || target->type == 0 || target->type == 0x2b)
        {
            uint32_t index = event->flags & 0x7ff;
            if (index < 0x5f)
            {
                Handler handler = (Handler)((HandlerEntry*)BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA)[index].handler;
                if (handler != 0)
                    handler(*arguments->first, event, *arguments->second, flag);
            }
        }
    }
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_62943b9f_operator_call

// @f4 0x1403544a0
namespace ns_TESObjectWEAP_lambda_097ce7c2_operator_call {
extern "C" void BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(void* self, void* param);

struct TESObjectARMO_lambda_f59740d4_operator_call_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t TESObjectWEAP_lambda_097ce7c2_operator_call(TESObjectARMO_lambda_f59740d4_operator_call_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_097ce7c2_operator_call

// @f4 0x140354530
namespace ns_TESObjectWEAP_lambda_249f2ae0_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TESObjectWEAP_lambda_249f2ae0_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, slot);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_249f2ae0_operator_call

// @f4 0x140354630
namespace ns_TESObjectWEAP_lambda_78aefcec_operator_call {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(WorkSection* section, void* context);

int TESObjectWEAP_lambda_78aefcec_operator_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_78aefcec_operator_call

// @f4 0x1403546d0
namespace ns_TESObjectWEAP_lambda_9134dd72_operator_call {
// addr: 0x1403546d0
// src: reasoned

struct LookupForm
{
    char unknown000[0x10];
    uint32_t flags;

    bool IsFlag7() const { return (flags >> 7) & 1; }
};

LookupForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry
{
    uint32_t formID;
    bool unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target;

int32_t TESObjectWEAP_lambda_8da482c9_operator_call(Target* target, LookupForm* form, bool option);

struct VisitContext
{
    bool* filtered;
    Target* target;

    int32_t Visit(LookupForm* form, const Entry* entry)
    {
        int32_t result = 1;
        if (!entry->unk06 && (!*filtered || !form->IsFlag7()))
            result = TESObjectWEAP_lambda_8da482c9_operator_call(target, form, entry->unk04);
        return result;
    }
};

struct EntryVisitor
{
    VisitContext* context;

    int32_t TESObjectWEAP_lambda_9134dd72_operator_call(const Entry* entry);
};

int32_t EntryVisitor::TESObjectWEAP_lambda_9134dd72_operator_call(const Entry* entry)
{
    int32_t result = 1;
    LookupForm* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace ns_TESObjectWEAP_lambda_9134dd72_operator_call

// @f4 0x140354750
namespace ns_TESObjectWEAP_lambda_30344ac8_operator_call {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int TESObjectWEAP_lambda_78aefcec_operator_call(void* object, void* found, uint32_t* source);

int TESObjectWEAP_lambda_30344ac8_operator_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return TESObjectWEAP_lambda_78aefcec_operator_call(*object, found, source);
    return 1;
}
}   // namespace ns_TESObjectWEAP_lambda_30344ac8_operator_call

// @f4 0x140354bd0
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
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<Alloc>(&allocator),
                                           allocator.capacity, sizeof(T));
    if (index != static_cast<uint32_t>(-1)) {
        T* p = &static_cast<T*>(allocator.data)[index];
        if (p)
            *p = aP0;
    }
    return index;
}

// src: PC_PDB_2019 0x140354bd0
template unsigned int BSTArray<IKeywordFormBase const*, BSScrapArrayAllocator>::Add<TESObjectWEAP>(TESObjectWEAP* aP0);
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESObjectWEAP

// @f4 0x140354c50
namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace {
// Vtable of the scrap-array allocator functor.
extern const unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

// The keyword-form interface of a form.  src: PDB 1.10.155
class IKeywordFormBase {
public:
    void* vftable;
};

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

// The form header and the keyword-form component of a race form.  src: PDB 1.10.155
struct TESForm {
    char pad00[0x80];
};

struct BGSKeywordForm : TESForm, IKeywordFormBase {
};

class TESRace : public BGSKeywordForm {
};

// BSTArray<IKeywordFormBase const *,BSScrapArrayAllocator>::Add<TESRace *>  src: PDB 1.10.155
uint32_t BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace(KeywordFormArray* this_, TESRace* apItem)
{
    AllocatorFunctorStorage arFunctor;
    arFunctor.vftable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    arFunctor.allocator = this_;
    uint32_t uiAllocSize = this_->capacity;
    uint32_t index = this_->AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), uiAllocSize, 8);
    if (index != 0xFFFFFFFFu) {
        IKeywordFormBase const** slot =
            reinterpret_cast<IKeywordFormBase const**>(this_->data) + index;
        if (slot != nullptr)
            *slot = apItem;
    }
    return index;
}
}   // namespace ns_BSTArray_IKeywordFormBase_BSScrapArrayAllocator_Add_TESRace

// @f4 0x140354cd0
namespace ns_BSTArray_Add_Projectile_BSPointerHandleSmartPointer {
// addr: 0x140354cd0
// src: RTTI BSTArrayAllocatorFunctor<BSScrapArrayAllocator> vtable, reasoned from disassembly

class BSScrapArrayAllocator;

struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;  // 0x08
};

struct TESForm
{
    virtual void slot0();
    unsigned char pad08[0x18];
};

struct LocalProjectile : public TESForm, public BSHandleRefObject
{
};

struct ProjectileSmartPtr
{
    LocalProjectile* m_pObject;
};

struct ProjectileArray
{
    void* heap;                 // 0x00
    void* data;                 // 0x08
    uint32_t capacity;          // 0x10
    uint32_t pad14;             // 0x14
    BSTArrayBase base;          // 0x18
};

// BSTArray<NiPointer<Projectile>,BSScrapArrayAllocator>::Add<BSPointerHandleSmartPointer<...> >
uint32_t BSTArray_Add_Projectile_BSPointerHandleSmartPointer(ProjectileArray* arr, ProjectileSmartPtr* item)
{
    uint32_t capacity = arr->capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(reinterpret_cast<BSScrapArrayAllocator*>(arr));
    uint32_t index = arr->base.AddUninitialized(functor, capacity, 8);
    if (index != 0xffffffff)
    {
        LocalProjectile* tmp = item->m_pObject;
        if (tmp)
            _InterlockedIncrement(reinterpret_cast<long*>(&static_cast<BSHandleRefObject*>(tmp)->m_uiRefCount));
        LocalProjectile** element = reinterpret_cast<LocalProjectile**>(arr->data) + index;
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
    if (item->m_pObject)
    {
        BSHandleRefObject* ref = item->m_pObject;
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->m_uiRefCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }
    return index;
}
}   // namespace ns_BSTArray_Add_Projectile_BSPointerHandleSmartPointer

// @f4 0x140354da0
namespace ns_BGSMod_Property_Mod_Apply_unsigned_char {
uint8_t BGSMod_Property_Mod_StepValue_int(void* context, uint8_t a, uint8_t b);

void BGSMod_Property_Mod_Apply_unsigned_char(void* context, uint8_t* a, const uint8_t* b)
{
    *a = BGSMod_Property_Mod_StepValue_int(context, *a, *b);
}
}   // namespace ns_BGSMod_Property_Mod_Apply_unsigned_char

// @f4 0x140354dc0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED {
struct ScatterEntry {
    uint32_t key;
    uint32_t val;
    ScatterEntry* next;
};

struct OutFunctor {
    uint32_t* outVal;
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterEntry* sentinel;

    bool ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out);
};

// Removes a matching key from a scatter table bucket chain.
// src: PC_PDB_2019 0x140354dc0
bool ScatterTable::ConditionalRemoveAt(ScatterEntry* entries, uint32_t hash, const uint32_t& key, OutFunctor& out) {
    bool removed = false;
    if (entries) {
        ScatterEntry* cur = &entries[hash & (capacity - 1)];
        if (cur->next) {
            uint32_t k = key;
            ScatterEntry* prev = 0;
            do {
                if (cur->key == k) {
                    removed = true;
                    *out.outVal = cur->val;
                    ScatterEntry* next = cur->next;
                    if (next == sentinel) {
                        if (prev) {
                            prev->next = sentinel;
                        }
                        cur->next = 0;
                    } else {
                        cur->next = 0;
                        memcpy_s(cur, sizeof(ScatterEntry), next, sizeof(ScatterEntry));
                        next->next = 0;
                    }
                    ++freeCount;
                } else {
                    prev = cur;
                    cur = cur->next;
                }
            } while (!removed && cur != sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MELEE_ATTACK_SPEED

// @f4 0x140354ff0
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
uint32_t Find_WeaponFiredEvent_ArrayEqualFunctor(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, uint32_t start, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = start; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_WeaponFiredEvent_ArrayEqualFunctor

// @f4 0x140355040
namespace ns_Find_BSTEventSink_WeaponFiredEvent {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Find<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Returns the index of the first item equal to key, or -1 when there is none.
uint32_t Find_BSTEventSink_WeaponFiredEvent(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_WeaponFiredEvent

// @f4 0x140355090
namespace ns_BGSMod_Container_ForAllPropertyMods_lambda_fb832080 {
uint64_t BGSMod_Container_ForEachPropertyMod_lambda_fb832080();
uint64_t BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(uint64_t, uint64_t);

uint64_t BGSMod_Container_ForAllPropertyMods_lambda_fb832080(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    const uint64_t callResult1 = BGSMod_Container_ForEachPropertyMod_lambda_fb832080();
    if (static_cast<uint32_t>(callResult1) != 1) {
        return callResult1;
    }
    outputValue1 = arg2;
    const uint64_t callResult2 = BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult2;
}
}   // namespace ns_BGSMod_Container_ForAllPropertyMods_lambda_fb832080

// @f4 0x1403550d0
namespace ns_BSTArray_ForEach_lambda_37f12461 {
struct ElementList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int TESObjectWEAP_lambda_29ed50ab_operator_call(void* context, void** element);

// Applies a check to every element of a list; stops at the first result that is not 1.
int BSTArray_ForEach_lambda_37f12461(ElementList* list, void* context)
{
    int result = 1;
    for (void*& element : *list) {
        result = TESObjectWEAP_lambda_29ed50ab_operator_call(context, &element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_37f12461

// @f4 0x140355150
namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe {
bool BGSKeyword_IsType(void* obj, uint32_t type);

struct SmallArray {
    uint32_t capacity;
    uint32_t pad4;
    union {
        void** heap;
        void* local[1];
    };
    uint32_t count;

    bool empty() const {
        return count == 0;
    }
    void** data() {
        return (capacity & 0x80000000) ? local : heap;
    }
    void** begin() {
        return empty() ? nullptr : data();
    }
    void** end() {
        return empty() ? nullptr : data() + count;
    }
};

int BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe(SmallArray* arr, bool** out)
{
    void** it = arr->begin();
    void** end = arr->end();
    int result = 1;
    while (it != end) {
        void* item = *it;
        **out = item && BGSKeyword_IsType(item, 0x11);
        result = (**out == false);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSKeyword_BSTSmallArrayHeapAllocator_8_ForEach_lambda_ebd8bfbe

// @f4 0x140355210
namespace ns_BSTArray_ForEach_lambda_6f217846 {
namespace BSContainer {
// src: PDB 1.10.155 (BSVisit::BSVisitControl)
enum ForEachResult {
    kStop = 0,
    kContinue = 1,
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
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (BGSModTemplateItem** it = array->begin(), **itEnd = array->end(); it != itEnd; ++it)
    {
        HasObjectFunctor arFunctor = *functor;
        char* container = reinterpret_cast<char*>(*it) + 0x10;
        if (BGSMod_Container_ForEachPropertyMod_lambda_fb832080(container, &arFunctor) == BSContainer::kContinue)
        {
            void* arFunctorPtr = &arFunctor;
            BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(container, &arFunctorPtr);
        }
        result = *functor->bresult ? BSContainer::kStop : BSContainer::kContinue;
        if (result != BSContainer::kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_lambda_6f217846

// @f4 0x1403552e0
namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d90d7c4f {
// Each element is tested against two values carried by the caller's context.
int BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10(void* element, void* first, void* second);

struct MatchContext {
    void* first;
    void* second;
};

struct PointerList {
    void** entries;
    uint64_t allocator;
    uint32_t count;

    void** begin() const { return count == 0 ? 0 : entries; }
    void** end() const { return count == 0 ? 0 : entries + count; }
};

// Returns the failing test result, or 1 when every entry passed.
int BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d90d7c4f(PointerList* list, MatchContext* context) {
    int result = 1;
    for (void* element : *list) {
        result = BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10(element, context->first, context->second);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_BGSEquipSlot_BSTArrayHeapAllocator_ForEach_lambda_d90d7c4f

// @f4 0x140355360
namespace ns_BSTArray_ForEach_lambda_ea9bc667 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x8];
    int m18; // +0x18
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
};

struct Object3
{
    unsigned char m0; // +0x0
};

unsigned char BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(void*, void*, void*);

int BSTArray_ForEach_lambda_ea9bc667(Object* apArg1, Object2* apArg2)
{
    void* value;
    if (apArg1->m18 == 0)
    {
        value = 0;
    }
    else
    {
        value = apArg1->m8;
    }
    void* value2;
    if (apArg1->m18 == 0)
    {
        value2 = 0;
    }
    else
    {
        value2 = (uint8_t*)apArg1->m8 + ((unsigned __int64)(unsigned int)apArg1->m18) * 8;
    }
    void* value7 = value;
    if ((void*)value != (void*)value2)
    {
        void* cur = value;
        void* value6;
        do
        {
            int value5;
            if ((BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_BSTScrapSet(apArg2->m8, cur, cur)) == 0 && apArg2->m0->m0 == 0)
            {
                value5 = 0;
            }
            else
            {
                value5 = 1;
            }
            value6 = apArg2->m0;
            apArg2->m0->m0 = value5;
            cur = (uint8_t*)cur + 0x8;
        } while (((void*)(cur)) != (void*)value2);
        value7 = cur;
    }
    return 1;
}
}   // namespace ns_BSTArray_ForEach_lambda_ea9bc667

// @f4 0x1403553f0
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
void BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8da482c9(Target* target, Object* object, bool flag)
{
    Arguments arguments;
    arguments.flag = &flag;
    arguments.object = object;
    Arguments* pointer = &arguments;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(target, &pointer);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentAndIndex_lambda_8da482c9

// @f4 0x140355420
namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_097ce7c2 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_097ce7c2(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(object, &holderPtr);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank_lambda_097ce7c2

// @f4 0x140355450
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

struct ModContainer
{
    uint8_t* data;          // 00
    uint32_t headerOffset;  // 08

    AttachmentRange GetAttachments() const
    {
        const uint8_t* base = data;
        if (base)
        {
            const SectionHeader* header = reinterpret_cast<const SectionHeader*>(base + headerOffset);
            if (header)
            {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 2; ++i)
                {
                    uint8_t type = header->type;
                    if (type == 0)
                        return AttachmentRange(reinterpret_cast<AttachmentRecord*>(data + offset), header->size / 16);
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
    ModContainer container;     // 88
};

int ModContainer::BGSMod_Container_ForEachAttachmentMod_lambda_c1c4039a(const ModVisitor& visitor)
{
    AttachmentRange range = GetAttachments();
    int result = 1;
    for (uint32_t i = 0; result == 1 && i < range.count; ++i)
    {
        BGSMod* mod = range.records[i].mod;
        if (mod)
        {
            void* capture = visitor.capture;
            ModContainer& child = mod->container;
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

// @f4 0x140355540
namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10 {
struct ArrayAllocator // src: reasoned
{
    void* data;
    uint32_t capacity;
};

template <class T>
struct ArrayContainer : ArrayAllocator // src: reasoned
{
    uint32_t size;

    bool empty() const
    {
        return size == 0;
    }

    T* begin() const
    {
        return empty() ? nullptr : static_cast<T*>( data );
    }

    T* end() const
    {
        return empty() ? nullptr : ( static_cast<T*>( data ) + size );
    }
};

struct ConditionNode // src: reasoned
{
    uint64_t unk00[4];
    ArrayContainer<ConditionNode*> children;
    uint32_t flags;
    uint32_t unk3C;
    void* target;

    bool IsEnabled() const
    {
        return ( ( flags >> 1 ) & 1 ) == 0;
    }

    int BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10( void* arg2, void*** arg3 );
};

int ConditionNode::BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10( void* arg2, void*** arg3 )
{
    if ( !children.empty() )
    {
        if ( IsEnabled() )
        {
            int status = 1;
            ConditionNode** it = children.begin();
            ConditionNode** last = children.end();
            while ( it != last )
            {
                status = ( *it )->BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10( arg2, arg3 );
                if ( status != 1 )
                {
                    break;
                }
                ++it;
            }
            return status;
        }
        return 1;
    }
    return ( target != **arg3 ) ? 1 : 0;
}
}   // namespace ns_BGSEquipSlot_ForEachBaseSlot_lambda_ecbb2f29_lambda_2529ba10

// @f4 0x140355610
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
    int& result;
    const BSFlattenedBoneTree* tree;
    const BSFixedString& name;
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
    result = FindDescendant(tree, child, name);
    return result < 0 ? BSContainer::Continue : BSContainer::Stop;
}

// src: PC_PDB_2019 0x140355610
template<> BSContainer::ForEachResult BSFlattenedBoneTree::ForEachChild(int aBoneIndex, const FindNamedBone& arFunctor) const {
    const FlattenedBone& parent = pBoneA[aBoneIndex];
    int count = parent.uiChildCount;
    BSContainer::ForEachResult result = BSContainer::Continue;
    if (count) {
        short child = parent.iFirstChild;
        for (int i = 0; i < count; ++i) {
            const FlattenedBone& bone = pBoneA[child];
            result = arFunctor(child);
            if (result == BSContainer::Stop)
                break;
            child = bone.iNextSibling;
        }
    }
    return result;
}
}   // namespace ns_BSFlattenedBoneTree_ForEachChild_lambda_78d495c7

// @f4 0x140355730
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

struct ComponentCollection
{
    uint64_t reserved00;
    uint64_t reserved08;
    uint64_t reserved10;
    uint64_t reserved18;
    uint64_t reserved20;
    uint64_t reserved28;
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
    uint64_t reserved100;
    uint64_t reserved108;
    uint64_t reserved110;
    uint64_t reserved118;
    uint64_t reserved120;
    Component** entries;
    uint16_t capacity;
    uint16_t size;
};

struct ValueSearch
{
    bool* found;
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
        *search->found = true;
        return Stop;
    }
    return Continue;
}

VisitResult NiNode_ForEachChild_lambda_de1f74cc(ComponentCollection* collection, const ValueSearch* search)
{
    VisitResult result = Continue;
    for (uint32_t index = 0; result == Continue && index < collection->size; ++index)
    {
        Component* component = collection->entries[index];
        if (component)
        {
            result = VisitComponent(component, search);
        }
    }
    return result;
}
}   // namespace ns_NiNode_ForEachChild_lambda_de1f74cc

// @f4 0x1403557a0
namespace ns_TESContainer_ForEachContainerObject_lambda_9cf8ae9f {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

struct TESLeveledList {
    bool HasObject(uint32_t formID);
};

struct TESForm {
    void* vtable;          // 0x00
    uint32_t flags;        // 0x08
    uint32_t refCount;     // 0x0C
    uint32_t unk10;        // 0x10
    uint32_t formID;       // 0x14
    uint16_t unk18;        // 0x18
    uint8_t formType;      // 0x1A
    uint8_t unk1B;         // 0x1B
    uint8_t unk1C[0x4C];   // 0x1C
};

struct TESLevItem : TESForm {
    TESLeveledList leveledList;  // 0x68
};

struct TESContainerEntry {
    uint64_t unk00;  // 0x00
    TESForm* form;   // 0x08
};

class TESContainer {
public:
    template <class Func>
    BSContainer::ForEachResult ForEachContainerObject(Func const& arFunc);

    void* vtable;                 // 0x00
    TESContainerEntry** entries;  // 0x08
    uint32_t size;                // 0x10
};

struct FindObjectFunc {
    uint32_t* formID;

    BSContainer::ForEachResult operator()(TESForm* form) const {
        return (form->formID == *formID
                || (form->formType == 0x38
                    && static_cast<TESLevItem*>(form)->leveledList.HasObject(*formID)))
                   ? BSContainer::kStop
                   : BSContainer::kContinue;
    }
};

// src: PC_PDB_2019 0x1403557a0
template <class Func>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(Func const& arFunc)
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (uint32_t i = 0; i < size; ++i) {
        result = arFunc(entries[i]->form);
        if (result == BSContainer::kStop)
            i = size;
    }
    return result;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<FindObjectFunc>(FindObjectFunc const&);
}   // namespace ns_TESContainer_ForEachContainerObject_lambda_9cf8ae9f

// @f4 0x140355830
namespace ns_TESDataHandler_ForEachFormOfType_lambda_17f8f1b3 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int TESObjectWEAP_lambda_17f8f1b3_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_17f8f1b3(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && TESObjectWEAP_lambda_17f8f1b3_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_17f8f1b3

// @f4 0x1403558a0
namespace ns_TESDataHandler_ForEachFormOfType_lambda_8c043d91 {
enum ENUM_FORM_ID {};
namespace BSContainer {enum ForEachResult {Stop,Continue};}
class TESForm {public:unsigned FormID()const{return *reinterpret_cast<const unsigned*>(reinterpret_cast<const char*>(this)+20);}};
class TESNPC:public TESForm {};class TESObjectWEAP:public TESForm {};
namespace WeaponUtils {bool HasObject(TESNPC&,unsigned);}
class WeaponOwnerMatch {public:TESNPC*& found;TESObjectWEAP*const& weapon;};template<class T>class BSTArrayConstIterator {const T* item;public:BSTArrayConstIterator():item(0){}explicit BSTArrayConstIterator(const T*p):item(p){}const T& operator*()const{return *item;}bool operator!=(const T*end)const{return item!=end;}BSTArrayConstIterator& operator++(){++item;return *this;}};
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {public:BSTArrayConstIterator<T> begin()const{if(size==0)return BSTArrayConstIterator<T>();return BSTArrayConstIterator<T>(static_cast<const T*>(this->data));}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}};
class TESDataHandler {public:
 const BSTArray<TESForm*>& Forms(ENUM_FORM_ID type)const{return reinterpret_cast<const BSTArray<TESForm*>*>(reinterpret_cast<const char*>(this)+104)[type];}
 template<class F>void ForEachFormOfType(ENUM_FORM_ID,const F&);
};
// src: PC_PDB_2019 0x1403558a0
// lambda_8c043d9193f81a921979c7ae59cfeb7c capture equivalent WeaponOwnerMatch.
template<>void TESDataHandler::ForEachFormOfType<WeaponOwnerMatch>(ENUM_FORM_ID type,const WeaponOwnerMatch&functor){
 auto callback=[&functor](TESForm*form)->BSContainer::ForEachResult {
  TESNPC*npc=static_cast<TESNPC*>(form);
  BSContainer::ForEachResult result=BSContainer::Continue;
  if(npc){
   functor.found=WeaponUtils::HasObject(*npc,functor.weapon->FormID())?npc:0;
   result=static_cast<BSContainer::ForEachResult>(functor.found==0);
  }
  return result;
 };
 const BSTArray<TESForm*>& forms=Forms(type);BSTArrayConstIterator<TESForm*> current=forms.begin();TESForm*const*finish=forms.end();
 for(;current!=finish;++current){if(callback(*current)==BSContainer::Stop)break;}
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_8c043d91

// @f4 0x140355940
namespace ns_TESDataHandler_ForEachFormOfType_lambda_8cecbd2a {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int TESObjectWEAP_lambda_8cecbd2a_operator_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType_lambda_8cecbd2a(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && TESObjectWEAP_lambda_8cecbd2a_operator_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_8cecbd2a

// @f4 0x140355a60
namespace ns_TESDataHandler_ForEachFormOfType_lambda_f4cfbecd {
// TESDataHandler::ForEachFormOfType<<lambda_f4cfbecd6b50c89926aaa3e725d0cecb> >
// src: PC_PDB_2019 0x140355a60
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }
enum ENUM_FORM_ID { kNONE = 0 };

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
        return BSContainer::kContinue;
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
        if (arFunc(*it) == BSContainer::kStop)
            break;
    }
}
}   // namespace ns_TESDataHandler_ForEachFormOfType_lambda_f4cfbecd

// @f4 0x140355b10
namespace ns_BGSKeywordForm_ForEachKeyword_lambda_dcb01f63 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* data;
    uint32_t capacity;
};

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

// src: PC_PDB_2019 BaseFormComponent
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual void Unknown20();
    virtual void Unknown28();
    virtual void Unknown30();
};

// src: PC_PDB_2019 IKeywordFormBase
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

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

// @f4 0x140355c40
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_01fbb2e5 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_01fbb2e5(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_01fbb2e5

// @f4 0x140355c60
namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_78aefcec {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_lambda_78aefcec(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(owner, &saved);
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachMod_lambda_78aefcec

// @f4 0x140355c80
namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry {
    uint32_t formId;
    uint32_t unk04;
};

struct TableOwner {
    void* unk00;
    void* unk08;
    void* unk10;
    RecordTable* table;
};

int TESObjectWEAP_lambda_78aefcec_operator_call(void* context, void* record, TableEntry* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8(void* object, void* contextPtr)
{
    TableOwner* owner = (TableOwner*)object;
    void** context = (void**)contextPtr;
    RecordTable* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index;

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
                    entries = (TableEntry*)(table->payload + offset);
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
    for (index = 0; index < count; ++index)
    {
        TableEntry* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (TESObjectWEAP_lambda_78aefcec_operator_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_30344ac8

// @f4 0x140355d50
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

struct Source {
    uint8_t* data;
    uint32_t offset;
};

struct Context {
    char* flags;
    void* target;
};

struct Object {
    uint8_t pad[0x10];
    uint32_t flags;
};

struct Owner {
    uint8_t pad[0x18];
    Source* source;
};

extern Object* BGSObjectInstanceExtra_GetModFromID(uint32_t id);
extern int TESObjectWEAP_lambda_8da482c9_operator_call(void* target, Object* object, uint8_t arg);

// Visits each item of a packed table until a visitor stops it.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72(Owner* self, Context** context)
{
    Source* source = self->source;
    if (!source)
        return;
    uint8_t* data = source->data;
    Item* items;
    uint32_t count;
    bool found = false;
    if (data) {
        Header* header = reinterpret_cast<Header*>(data + source->offset);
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
        Object* object = BGSObjectInstanceExtra_GetModFromID(item->id);
        if (object) {
            Context* current = *context;
            if (!item->skip && (!*current->flags || !(static_cast<bool>(object->flags >> 7 & 1)))) {
                if (!TESObjectWEAP_lambda_8da482c9_operator_call(current->target, object, item->arg))
                    return;
            }
        }
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ForEachModIndexData_lambda_9134dd72

// @f4 0x140355e40
namespace ns_TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf {
struct Item {
    uint8_t pad0[0x14];
    int id;
};

struct Entry {
    Item* item;
    uint64_t a;
    uint64_t b;
};

struct Tree {
    uint8_t pad0[0x18];
    Entry* entries;
    uint8_t pad20[0x9];
    uint8_t count;
};

Tree* TESLeveledList_GetFormAsLeveledList(Item* item);
int TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf(Tree* tree, int** key);

int TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf(Tree* tree, int** key)
{
    int result = 1;
    for (uint32_t i = 0; i < tree->count; i++)
    {
        if (result != 1)
        {
            break;
        }
        Item* item = tree->entries[i].item;
        if (item)
        {
            Tree* sub = TESLeveledList_GetFormAsLeveledList(item);
            if (sub)
            {
                result = TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf(sub, key);
            }
            else
            {
                result = (tree->entries[i].item->id != **key) ? 1 : 0;
            }
        }
    }
    return result;
}
}   // namespace ns_TESLeveledList_ForEachNonListFormRecursive_lambda_0f2050cf

// @f4 0x140356380
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSConnectPoint_ForEachParent_lambda_29ed50ab {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

class NiObjectNET {
public:
    NiExtraData* GetExtraData(const BSFixedString& name) const;
};

class NiAVObject : public NiObjectNET {};

template<class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* apCurrent) : current(apCurrent) {}
    const T& operator*() const { return *current; }
    BSTArrayConstIterator& operator++() { ++current; return *this; }
    bool operator!=(const BSTArrayConstIterator& other) const { return current != other.current; }
private:
    const T* current;
};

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
    T* ptr;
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
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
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

// @f4 0x140356420
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_62943b9f {
struct RecordTable {
    uint8_t* payload;
    uint32_t length;
    uint32_t unk0c;
};

struct TableEntry {
    uint64_t unk00;
    uint64_t unk08;
};

int TESObjectWEAP_lambda_62943b9f_operator_call(void* context, TableEntry* entry);

int BGSMod_Container_ForEachPropertyMod_lambda_62943b9f(RecordTable* table, void* context)
{
    uint32_t count = 0;
    TableEntry* entries = 0;
    uint32_t index = 0;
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
        if (index >= count)
            break;
        result = TESObjectWEAP_lambda_62943b9f_operator_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_62943b9f

// @f4 0x1403564d0
namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fb832080 {
namespace BSContainer {
    enum ForEachResult {
        FER_STOP = 0,
        FER_CONTINUE = 1
    };
}

class TESLeveledList {
public:
    bool HasObject(unsigned int auiFormID);
};

class TESLevItem : public TESForm {
public:
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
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
        unsigned int uiBufferSize;

        uint8_t* GetHeaders() const {
            return pBuffer ? (pBuffer + uiBufferSize) : 0;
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
        return bFound ? BSContainer::FER_STOP : BSContainer::FER_CONTINUE;
    }
};

// src: PC_PDB_2019 0x1403564d0
template <>
BSContainer::ForEachResult BGSMod::Container::ForEachPropertyMod<WeaponModHasFormFunctor>(
    const WeaponModHasFormFunctor& arFunctor) {
    BGSMod::Property::Mod* pMods;
    unsigned int uiModCount = GetBuffer<BGSMod::Property::Mod>(1, pMods);
    BSContainer::ForEachResult eResult = BSContainer::FER_CONTINUE;
    unsigned int i = 0;
    while (eResult == BSContainer::FER_CONTINUE) {
        if (i >= uiModCount) {
            break;
        }
        eResult = arFunctor(pMods[i]);
        ++i;
    }
    return eResult;
}
}   // namespace ns_BGSMod_Container_ForEachPropertyMod_lambda_fb832080

// @f4 0x140356700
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
class BGSAimModel : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT_BGSAimModel_TESForm_DefaultFormIDResolver_BGSAimModel(FormReference<BGSAimModel>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSAimModel*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_BGSAimModel_TESForm_DefaultFormIDResolver_BGSAimModel
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSAimModel_DEFINED")

// @f4 0x140356780
namespace ns_TESForm_InitItemTT_BGSZoomData_TESForm_DefaultFormIDResolver_BGSZoomData {
class BGSZoomData : public TESForm
{
};

struct PluginFile;

union ZoomDataReference
{
    uint32_t formId;
    BGSZoomData* data;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId);
PluginFile* TESForm_GetFile(TESForm* owner, int32_t masterIndex);
void TESForm_AddCompileIndex(uint32_t* formId, PluginFile* file);

bool TESForm_InitItemTT_BGSZoomData_TESForm_DefaultFormIDResolver_BGSZoomData(ZoomDataReference* reference, uint32_t* formId, TESForm* owner)
{
    *formId = reference->formId;
    if (*formId && owner)
    {
        TESForm_AddCompileIndex(formId, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(*formId);
        BGSZoomData* zoom = dynamic_cast<BGSZoomData*>(form);
        const bool found = zoom != 0 ? true : false;
        reference->data = zoom;
        return found;
    }
    return true;
}
}   // namespace ns_TESForm_InitItemTT_BGSZoomData_TESForm_DefaultFormIDResolver_BGSZoomData

// @f4 0x140356800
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

bool TESForm_InitItemTT_TESAmmo_TESForm_DefaultFormIDResolver_TESAmmo(FormReference<TESAmmo>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESAmmo*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESAmmo_TESForm_DefaultFormIDResolver_TESAmmo
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESAmmo_DEFINED")

// @f4 0x140356880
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

bool TESForm_InitItemTT_TESLevItem_TESForm_DefaultFormIDResolver_TESLevItem(FormReference<TESLevItem>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESLevItem*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace ns_TESForm_InitItemTT_TESLevItem_TESForm_DefaultFormIDResolver_TESLevItem
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESLevItem_DEFINED")

// @f4 0x140356900
namespace ns_BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect {
struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 identifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
  bool operator<=(const SubgraphIdentifier &other) const { return identifier <= other.identifier; }
  bool operator==(const SubgraphIdentifier &other) const { return identifier == other.identifier; }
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
  const unsigned size = apNode->size;
  unsigned lo = 0, hi = size;
  while (lo < hi) {
    const unsigned mid = (lo + hi) >> 1;
    if (arKey <= apNode->keys[mid].key)
      hi = mid;
    else
      lo = mid + 1;
  }
  if (hi < size && apNode->keys[hi].key == arKey) {
    if (!abRequireUnique) {
      arPreviousValue.countAdded = 0;
      return true;
    }
    arPreviousValue.countAdded = 0;
    return false;
  }
  Node *child = apNode->children[hi];
  EntryAccum accum;
  accum.right = 0;
  if (child) {
    bool ok = InsertEntry(child, aruiHeightModified, accum, arKey, arValue, arPreviousValue, abRequireUnique);
    if (!aruiHeightModified)
      return ok;
  } else {
    accum.entry.key = arKey;
    aruiHeightModified = 1;
  }
  if (size < Capacity) {
    apNode->BSTBTreePolicy_ShiftRight_SubgraphIdentifier(hi, size);
    new (apNode->keys + hi) Entry(accum.entry);
    apNode->children[hi + 1] = accum.right;
    apNode->size = size + 1;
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

// @f4 0x140356c10
namespace ns_BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet {
struct SubgraphIdentifier;
extern SubgraphIdentifier *SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier *);
struct SubgraphIdentifier {
  unsigned __int64 identifier;
  SubgraphIdentifier() { SubgraphIdentifier_ctor_BSSubGraphDataTypes(this); }
};
struct BSTObjectArenaScrapAlloc {
    void* arena;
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
    Node *oldRoot = arpNode;
    unsigned uiheightModified = 0;
    PreviousValueInvokedDetect<NoOpFunctor> pvhid(arPreviousValue);
    bool inserted = BSTBTreePolicy_InsertEntry_SubgraphIdentifier_PreviousValueInvokedDetect(this, oldRoot, uiheightModified, &accum,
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
        root->children[0] = oldRoot;
        root->keys[0] = accum.entry;
        root->children[1] = accum.right;
        arpNode = root;
    }
    uiActiveEntry += pvhid.countAdded;
    return inserted;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet

// @f4 0x140356d10
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_SubgraphIdentifier_BSTScrapSet(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier

// @f4 0x140356db0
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
bool IsInArray_WeaponFiredEvent_ArrayEqualFunctor(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key, BSTEventSinkWeaponFiredEventEqualFunctor& equal)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (equal(static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i], key)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_WeaponFiredEvent_ArrayEqualFunctor

// @f4 0x140356e10
namespace ns_IsInArray_BSTEventSink_WeaponFiredEvent {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray_BSTEventSink_WeaponFiredEvent(BSTEventSinkWeaponFiredEventPtrArray& array, BSTEventSinkWeaponFiredEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkWeaponFiredEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_WeaponFiredEvent

// @f4 0x140356e70
#pragma push_macro("SCATTER_TABLE_COUNTS_DECLARED")
namespace ns_BSTScatterTableBase_KillTable_MELEE_ATTACK_SPEED {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

#ifndef SCATTER_TABLE_COUNTS_DECLARED
#define SCATTER_TABLE_COUNTS_DECLARED
struct ScatterTableCounts {
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
};
#endif

void BSTScatterTableBase_KillTable_MELEE_ATTACK_SPEED(unsigned char* table, void (*destroy)(void* key, void* value), bool releaseStorage)
{
    ScatterTableCounts& counts = *reinterpret_cast<ScatterTableCounts*>(table + 4);
    unsigned char*& entries = *reinterpret_cast<unsigned char**>(table + 32);
    if (entries) {
        unsigned char* entry = entries;
        for (uint32_t remaining = counts.capacity; remaining--; entry += 16) {
            void*& next = *reinterpret_cast<void**>(entry + 8);
            if (next) {
                destroy(entry, entry + 4);
                next = nullptr;
            }
        }
        if (releaseStorage) {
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

// @f4 0x140356f30
namespace ns_BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor {
struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_MELEE_ATTACK_SPEED(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MELEE_ATTACK_SPEED(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_2(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor

// @f4 0x1403570a0
namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_NoOpFunctor {
void BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier(void* first, void* second, void* third, void* fourth, uint8_t fifth);

void BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_NoOpFunctor(void* first, void* second, void* third, void* fourth)
{
    BSTBTreePolicy_InsertEntryAtRoot_SubgraphIdentifier(first, second, third, fourth, 1);
}
}   // namespace ns_BSTBTreePolicy_SetAtIfNotPresentImpl_SubgraphIdentifier_NoOpFunctor

// @f4 0x1403570c0
namespace ns_BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableKernel {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint32_t value, uint32_t seed);
bool BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(void* map, void* table, uint32_t hash, uint32_t* key, uint64_t a3, uint64_t a4);
void BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED(void* map);
}

struct Map {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* table;
};

// BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableKernel: insert with retry after growing.
void BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableKernel(Map* map, uint32_t* key, uint64_t a3, uint64_t a4)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    uint32_t h = hash;
    while (!BSTScatterTableKernel_SetAt_MELEE_ATTACK_SPEED_NoOpPreviousValueFunctor(map, map->table, h, key, a3, a4)) {
        BSTScatterTableBase_Rehash_MELEE_ATTACK_SPEED(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_uint_MELEE_ATTACK_SPEED_BSTScatterTableKernel

// @f4 0x140357260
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
    float f0c;
    float f10;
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
            ranged->f0c = 0.5f;
            ranged->f10 = 1.0f;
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

// @f4 0x140357580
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

struct WeaponInstanceData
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
void SetRangedData_lambda_74d39317_unsigned_char(const SetProjectileCount& arSetValueFunc, WeaponInstanceData& arData, uint8_t aDefaultValue, uint8_t aSetValue)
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

// @f4 0x140357790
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

struct WeaponInstanceData {
    uint64_t unk00[19];
    RangedData* pRangedData;
};

struct SetProjectileFunctor {
    void operator()(RangedData& data, BGSProjectile* value) const {
        data.pOverrideProjectile = value;
    }
};

// src: PC_PDB_2019 0x140357790
void SetRangedData_lambda_9a19d451_BGSProjectile(const SetProjectileFunctor& arSetValueFunc, WeaponInstanceData& arData, BGSProjectile* aDefaultValue, BGSProjectile* aSetValue) {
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

// @f4 0x140357890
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
              fRumbleLeftMotorStrength(0.5f),
              fRumbleRightMotorStrength(1.0f),
              fRumbleDuration(0.33f),
              fReloadSeconds(0.0f),
              fBoltChargeSeconds(0.0f),
              fSightedTransitionSeconds(0.25f),
              uiRumblePeriod(0),
              uiRumblePattern(0),
              ucNumProjectiles(1)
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
        float fRumbleLeftMotorStrength;       // +0x0c
        float fRumbleRightMotorStrength;      // +0x10
        float fRumbleDuration;                // +0x14
        float fReloadSeconds;                 // +0x18
        float fBoltChargeSeconds;             // +0x1c
        float fSightedTransitionSeconds;      // +0x20
        uint32_t uiRumblePeriod;              // +0x24
        uint32_t uiRumblePattern;             // +0x28
        uint8_t ucNumProjectiles;             // +0x2c
    };

};

enum WEAPON_RUMBLE_PATTERN
{
    WEAPON_RUMBLE_PATTERN_CONSTANT = 0
};

// src: PC_PDB_2019 (TESObjectWEAP::InstanceData, only the field used here)
struct WeaponInstanceData
{
    char m_unk00[0x98];
    TESObjectWEAP::RangedData* pRangedData;   // +0x98
};

// stands in for the lambda of the caller: stores the rumble pattern
struct SetRumblePatternFunc
{
    void operator()(TESObjectWEAP::RangedData& arRangedData, WEAPON_RUMBLE_PATTERN aValue) const { arRangedData.uiRumblePattern = aValue; }
};

// src: PC_PDB_2019 0x140357890 (`anonymous namespace'::SetRangedData<lambda, WEAPON_RUMBLE_PATTERN>)
void SetRangedData_lambda_bd6032ff_WEAPON_RUMBLE_PATTERN(const SetRumblePatternFunc& arSetValueFunc, WeaponInstanceData& arData, WEAPON_RUMBLE_PATTERN aDefaultValue, WEAPON_RUMBLE_PATTERN aSetValue)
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

// @f4 0x140357bb0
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
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t TESObjectWEAP_lambda_addf6805_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_addf6805(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = TESObjectWEAP_lambda_addf6805_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_addf6805(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_addf6805

// @f4 0x140357c70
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
    NiAVObject** _data;
    uint8_t unknown010[0x2];
    uint16_t _freeIdx;
};

class NiNode : public NiAVObject
{
public:
    uint8_t unknown008[0x118];
    NiTObjectArray children;
};

class Visitor;

uint32_t TESObjectWEAP_lambda_d3dcc050_operator_call(Visitor* visitor, NiNode* node);

uint32_t BSVisit_TraverseScenegraphNodes_lambda_d3dcc050(NiAVObject* object, Visitor* visitor)
{
    uint32_t result = 0;
    if (object)
    {
        NiNode* node = object->IsNode();
        if (node)
        {
            result = TESObjectWEAP_lambda_d3dcc050_operator_call(visitor, node);
            if (result == 2)
            {
                result = 0;
            }
            else
            {
                uint32_t count = node->children._freeIdx;
                for (uint32_t i = 0; i < count && result != 1; ++i)
                {
                    NiAVObject* child = node->children._data[i];
                    if (child)
                        result = BSVisit_TraverseScenegraphNodes_lambda_d3dcc050(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNodes_lambda_d3dcc050

// @f4 0x140357d50
namespace ns_BSPointerHandleSmartPointer_ctor_TESObjectWEAP {
extern "C" {
    void BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_TESObjectWEAP(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSPointerHandleSmartPointer_ctor_TESObjectWEAP(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    BSPointerHandleManagerInterface_Projectile_HandleManager_GetSmartPointer_TESObjectWEAP(unk_arg1, self);
    return self;
}
}   // namespace ns_BSPointerHandleSmartPointer_ctor_TESObjectWEAP

// @f4 0x140357d80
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
ArrayStorage<BSScrapArrayAllocator>* BSScrapArray_NiPointer_Projectile_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSScrapArray_NiPointer_Projectile_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357df0
namespace ns_BSScrapArray_NiPoint2_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSScrapArray_NiPoint2_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSScrapArray_NiPoint2_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSScrapArray_NiPoint2_ctor

// @f4 0x140357e20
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

// @f4 0x140357e40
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
ArrayStorage<BSScrapArrayAllocator>* BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_ctor(ArrayStorage<BSScrapArrayAllocator>* storage, uint32_t count)
{
    storage->allocator.heap = 0;
    storage->allocator.data = 0;
    storage->allocator.capacity = 0;
    BSTArrayBase_ctor(&storage->array);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocate(&storage->allocator);
    BSTArrayBase_InitialReserve(&storage->array, allocate, count, 8);
    return storage;
}
}   // namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_ctor
#pragma pop_macro("F4_ARRAY_STORAGE_DECLARED")
#pragma pop_macro("F4_BS_SCRAP_ARRAY_ALLOCATOR_DECLARED")

// @f4 0x140357eb0
namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_ctor {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls* BSTArray_NiPoint2_BSScrapArrayAllocator_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls* Cls::BSTArray_NiPoint2_BSScrapArrayAllocator_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_ctor

// @f4 0x140357f20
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

struct EventSourceState {
    EventLockState lock;
    EventSinkList sinks;
    EventSinkList pendingRegistrations;
    EventSinkList pendingRemovals;
    int8_t notifying;

    void Initialize()
    {
        lock.Reset();
        sinks.Initialize();
        pendingRegistrations.Initialize();
        pendingRemovals.Initialize();
        notifying = 0;
    }
};
#endif

// Initialize the event lock, its three sink lists and the notification state.
EventSourceState* BSTEventSource_WeaponFiredEvent_ctor(EventSourceState* source)
{
    source->Initialize();
    return source;
}
}   // namespace ns_BSTEventSource_WeaponFiredEvent_ctor
#pragma pop_macro("F4_EVENT_SOURCE_STATE_DECLARED")

// @f4 0x140358100
namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_ctor {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char ConcreteFormFactory_TESObjectWEAP_43_vftable[];
extern unsigned char ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_vftable[];

uint64_t ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteFormFactory_TESObjectWEAP_43_vftable);
    IFormFactory_RegisterFormFactory(0x2b, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace ns_ConcreteBoundObjectFormFactory_TESObjectWEAP_43_12_1_ctor

// @f4 0x140358150
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_ctor {
class TESForm;
class TESObjectWEAP;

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

struct VtableObject {
    void* vtable;
};

void TESObjectWEAP_InstanceData_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* TESObjectWEAP_Data_ctor(VtableObject* object)
{
    TESObjectWEAP_InstanceData_ctor(object);
    object->vtable = &TESObjectWEAP_Data_vftable;
    return object;
}
}   // namespace ns_TESObjectWEAP_Data_ctor

// @f4 0x1403582c0
namespace ns_BSTScrapSet_Entry_ctor_SubgraphIdentifier {
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* apThis);

void* BSTScrapSet_Entry_ctor_SubgraphIdentifier(void* apThis)
{
	SubgraphIdentifier_ctor_BSSubGraphDataTypes(apThis);
	return apThis;
}
}   // namespace ns_BSTScrapSet_Entry_ctor_SubgraphIdentifier

// @f4 0x140358310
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

// @f4 0x1403583a0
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

// @f4 0x1403583e0
namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_dtor {
extern "C" void BSScrapArrayAllocator_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

typedef void (*FUN_VTABLE_DTOR)(void*);

struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Element {
    RefCounted* ptr;
};

struct Array {
    uint64_t unk00;
    Element* data;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t size;
};

extern "C" void BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_dtor(Array* self)
{
    Element* data = self->data;
    if (data != nullptr) {
        uint32_t size = self->size;
        if (size != 0) {
            Element* p = data;
            for (uint32_t i = 0; i < size; ++i) {
                RefCounted* obj = p->ptr;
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
        self->size = 0;
    }
    BSTArrayBase_dtor(&self->size);
}
}   // namespace ns_BSTArray_NiPointer_Projectile_BSScrapArrayAllocator_dtor

// @f4 0x140358460
namespace ns_BSTArray_NiPoint2_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_NiPoint2_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_NiPoint2_BSScrapArrayAllocator_dtor()
{
    if (data) {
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

// BSSpinLock
struct BSSpinLock {
    uint32_t owningThread;
    uint32_t lockCount;
};

// BSTEventSource<WeaponFiredEvent>
struct WeaponFiredEventSource {
    BSSpinLock lock;
    WeaponFiredEventSinkPtrArray sinks;
    WeaponFiredEventSinkPtrArray pendingRegisters;
    WeaponFiredEventSinkPtrArray pendingUnregisters;
    bool notifying;

    void BSTEventSource_WeaponFiredEvent_dtor();  // ~BSTEventSource  // src: modding community (Buffout 4 PDB)
};

// Destroys the three sink lists in reverse order of declaration.
void WeaponFiredEventSource::BSTEventSource_WeaponFiredEvent_dtor()
{
    pendingUnregisters.Destroy();
    pendingRegisters.Destroy();
    sinks.Destroy();
}
}   // namespace ns_BSTEventSource_WeaponFiredEvent_dtor

// @f4 0x140358590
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

void BSTScatterTableBase_dtor_MELEE_ATTACK_SPEED(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_MELEE_ATTACK_SPEED(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_MELEE_ATTACK_SPEED

// @f4 0x1403586b0
namespace ns_ConcreteFormFactory_TESObjectWEAP_43_dtor {
class TESForm;
class TESObjectWEAP;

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

// @f4 0x1403587b0
namespace ns_NiPointer_Projectile_operator_assign_TESObjectWEAP {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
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

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_Projectile_operator_assign_TESObjectWEAP(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_Projectile_operator_assign_TESObjectWEAP(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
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

// @f4 0x140358890
namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectWEAP {
extern int (*imp_stricmp)(const char *, const char *);

bool BGSMod_Property_Bridge_Entry_operator_eq_TESObjectWEAP(const void *object, const char *other) {
  const char *first = *reinterpret_cast<char *const *>(
      static_cast<const char *>(object) + 0x10);
  return first && other ? imp_stricmp(first, other) == 0 : false;
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_eq_TESObjectWEAP

// @f4 0x1403588e0
namespace ns_TESObjectWEAP_RangedData_operator_ne {
unsigned char TESObjectWEAP_RangedData_operator_eq();

bool TESObjectWEAP_RangedData_operator_ne()
{
    unsigned char result = TESObjectWEAP_RangedData_operator_eq();
    return result == 0;
}
}   // namespace ns_TESObjectWEAP_RangedData_operator_ne

// @f4 0x1403589c0
namespace ns_TESForm_DefaultFormIDResolver_BGSAimModel_operator_call {
// src: RTTI
class BGSAimModel : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSAimModel.
BGSAimModel* TESForm_DefaultFormIDResolver_BGSAimModel_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSAimModel*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSAimModel_operator_call

// @f4 0x1403589f0
namespace ns_TESForm_DefaultFormIDResolver_BGSZoomData_operator_call {
// src: RTTI
class BGSZoomData : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSZoomData.
BGSZoomData* TESForm_DefaultFormIDResolver_BGSZoomData_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSZoomData*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_BGSZoomData_operator_call

// @f4 0x140358a20
namespace ns_TESForm_DefaultFormIDResolver_TESAmmo_operator_call {
// src: RTTI
class TESAmmo : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESAmmo.
TESAmmo* TESForm_DefaultFormIDResolver_TESAmmo_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESAmmo*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESAmmo_operator_call

// @f4 0x140358a50
namespace ns_TESForm_DefaultFormIDResolver_TESLevItem_operator_call {
// src: RTTI
class TESLevItem : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESLevItem.
TESLevItem* TESForm_DefaultFormIDResolver_TESLevItem_operator_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESLevItem*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace ns_TESForm_DefaultFormIDResolver_TESLevItem_operator_call

// @f4 0x140358a90
namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESObjectWEAP {
extern "C" void BGSMod_Property_Bridge_Entry_operator_call_TESObjectWEAP(void* self, void* a2, void* a3, void* a4, uint8_t a5)
{
    typedef void (*TargetFn)(void*, void*, void*, uint8_t);
    TargetFn fn = *reinterpret_cast<TargetFn*>(self);
    if (fn != nullptr) {
        fn(a2, a3, a4, a5);
    }
}
}   // namespace ns_BGSMod_Property_Bridge_Entry_operator_call_TESObjectWEAP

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
struct UintMELEE_ATTACK_SPEEDEntry {
    uint32_t key;
    uint32_t value;
    UintMELEE_ATTACK_SPEEDEntry* next;

    // BSTScatterTableEntry::`scalar deleting destructor'  // src: modding community (Buffout 4 PDB)
    UintMELEE_ATTACK_SPEEDEntry* BSTScatterTableEntry_scalar_deleting_dtor_MELEE_ATTACK_SPEED(uint32_t flags);
};

// Destroys the entry (it only clears its link) and frees it when bit 0 of flags is set.
UintMELEE_ATTACK_SPEEDEntry* UintMELEE_ATTACK_SPEEDEntry::BSTScatterTableEntry_scalar_deleting_dtor_MELEE_ATTACK_SPEED(uint32_t flags)
{
    next = nullptr;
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

class Counted
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;     // 0x08
};

struct Target
{
    char pad00[0x20];
    Counted counted;  // 0x20
};

struct Ref
{
    ~Ref()
    {
        if (ptr)
        {
            Counted* c = &ptr->counted;
            if (((_InterlockedExchangeAdd(&c->refCount, -1) - 1) & 0x3ff) == 0)
                c->Destroy();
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

// @f4 0x140358f70
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Add {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Add(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Add

// @f4 0x140358fd0
namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add {
uint32_t BSTArrayBase_AddUninitialized( void* base, void* functor, uint32_t capacity, uint32_t elemSize );

struct BSTArrayBase // src: RTTI
{
    struct IAllocatorFunctor // src: RTTI
    {
        virtual bool Allocate( uint32_t num, uint32_t elemSize ) = 0;
        virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize ) = 0;
    };

    uint32_t size;
};

template <class Allocator>
struct BSTArrayAllocatorFunctor : BSTArrayBase::IAllocatorFunctor // src: RTTI
{
    Allocator* allocator;

    BSTArrayAllocatorFunctor( Allocator* alloc ) : allocator( alloc ) {}
    virtual bool Allocate( uint32_t num, uint32_t elemSize );
    virtual bool Resize( uint32_t needCapacity, uint32_t copyCount, uint32_t arg3, uint32_t arg4, uint32_t elemSize );
};

class BSScrapArrayAllocator // src: RTTI
{
public:
    void* heap;
    void* data;
    uint32_t capacity;
};

template <class T>
struct ScrapArray : BSScrapArrayAllocator // src: reasoned
{
    BSTArrayBase base;

    uint32_t BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add( const T& item );
};

template <class T>
uint32_t ScrapArray<T>::BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add( const T& item )
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor( this );
    uint32_t idx = BSTArrayBase_AddUninitialized( &base, &functor, capacity, sizeof( T ) );
    if ( idx != static_cast<uint32_t>( -1 ) )
    {
        T* entries = static_cast<T*>( data );
        new ( &entries[idx] ) T( item );
    }
    return idx;
}

template struct ScrapArray<uint64_t>;
}   // namespace ns_BSTArray_TESObjectWEAP_BSScrapArrayAllocator_Add

// @f4 0x140359040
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

// @f4 0x140359080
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

// @f4 0x1403590c0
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

// @f4 0x140359100
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_SubgraphIdentifier {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_SubgraphIdentifier(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_SubgraphIdentifier

// @f4 0x140359150
namespace ns_BSTScatterTableHeapAllocator_Allocate_MELEE_ATTACK_SPEED {
extern unsigned char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MELEE_ATTACK_SPEED(void*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, static_cast<uint64_t>(count) * 16, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MELEE_ATTACK_SPEED

// @f4 0x1403591a0
namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_BGSObjectInstanceExtra {
struct Object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9(void* context, ArgList* args, void* value, bool flag);

void BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_BGSObjectInstanceExtra(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank_lambda_e1763dd9(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_BGSObjectInstanceExtra

// @f4 0x140359200
namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_Mod {
extern "C" unsigned char BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA[];

typedef void(__fastcall* SetFunc)(void*, const void*, const void*, unsigned char);

// BGSMod::Property::Bridge<TESObjectWEAP::InstanceData>::ApplyMods  // src: PDB 1.10.155
void BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_Mod(void* apThis, void* apData, const char* apMods,
                   const void* apObj, unsigned int auiCount)
{
    unsigned int count = auiCount;
    const void* obj = apObj;
    if (count != 0)
    {
        for (__int64 i = count; i != 0; --i)
        {
            unsigned int target = *(const unsigned int*)(apMods + 8);
            target &= 0x7ff;
            if (target < 0x5f)
            {
                unsigned __int64 index = (unsigned __int64)target * 6;
                SetFunc setter = ((SetFunc*)BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_PropertyA)[index];
                if (setter != nullptr)
                    setter(apData, apMods, obj, 1);
            }
            apMods += 16;
        }
    }
    if (apData != nullptr)
    {
        void** vtable = *(void***)apData;
        ((void(__fastcall*)(void*, const void*))vtable[0x12])(apData, obj);
    }
}
}   // namespace ns_BGSMod_Property_Bridge_TESObjectWEAP_InstanceData_ApplyMods_Mod

// @f4 0x1403592b0
namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Clear {
struct BSTEventSinkWeaponFiredEvent;  // BSTEventSink<WeaponFiredEvent>

// BSTArray<BSTEventSink<WeaponFiredEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkWeaponFiredEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkWeaponFiredEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSTEventSink_WeaponFiredEvent_BSTArrayHeapAllocator_Clear
