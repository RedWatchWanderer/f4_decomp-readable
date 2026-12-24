// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <stdlib.h>
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <string.h>
#include <intrin.h>
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "Setting.h"

// @f4 0x1405ae800
namespace ns_TESNPC_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[0x15];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad30[0x38];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// An actor form's base data.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESActorBaseData : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBaseData();
    virtual ~TESActorBaseData();
    uint8_t pad08[0x60];
};
// A form's inventory.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESContainer : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESContainer();
    virtual ~TESContainer();
    uint8_t pad08[0x10];
};
// A form's spells.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESSpellList : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESSpellList();
    virtual ~TESSpellList();
    uint8_t pad08[0x8];
};
// A form's skin.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSSkinForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSSkinForm();
    virtual ~BGSSkinForm();
    uint8_t pad08[0x8];
};
// A form's attack data.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSAttackDataForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttackDataForm();
    virtual ~BGSAttackDataForm();
    uint8_t pad08[0x8];
};
// A form's perks.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSPerkRankArray : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSPerkRankArray();
    virtual ~BGSPerkRankArray();
    uint8_t pad08[0x10];
};
// A form's race.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESRaceForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    TESRaceForm();
    virtual ~TESRaceForm();
    uint8_t pad08[0x8];
};
// A form's override packages.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class BGSOverridePackCollection : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSOverridePackCollection();
    virtual ~BGSOverridePackCollection();
    uint8_t pad08[0x30];
};

// A form's AI settings.  src: PC_PDB_2019 (class name); size src: reasoned (from the offsets)
class TESAIForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound names)
    TESAIForm();
    virtual ~TESAIForm();
    void SetAggression(unsigned char aggression, bool modified);
    void SetConfidence(unsigned char confidence, bool modified);
    void SetEnergyLevel(unsigned char energyLevel, bool modified);
    uint8_t pad08[0x20];
};
// Something that has actor values.  src: PC_PDB_2019 (class name)
class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
};

// The base of the actor forms.  src: PC_PDB_2019 (class name); bases src: the game's vtables
class TESActorBase : public TESBoundAnimObject, public TESActorBaseData, public TESContainer, public TESSpellList,
                     public TESAIForm, public TESFullName, public ActorValueOwner, public BGSDestructibleObjectForm,
                     public BGSSkinForm, public BGSKeywordForm, public BGSAttackDataForm, public BGSPerkRankArray,
                     public BGSPropertySheet {
public:
    // src: PC_PDB_2019 (bound name)
    TESActorBase();
    virtual ~TESActorBase();
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
class MenuOpenCloseEvent;
// The mod attach points of a form.  src: PC_PDB_2019 (class name)
class BGSAttachParentArray {
public:
    // src: PC_PDB_2019 (bound name)
    BGSAttachParentArray();
    uint8_t pad00[0x18];
};

class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESRace;
class TESObjectARMO;
class TESFurniture;
class BGSOutfit;
class TESFaction;
class BGSHeadPart;

// A non-player character.  src: PC_PDB_2019 (class name, bases and field names)
class TESNPC : public TESActorBase, public TESRaceForm, public BGSOverridePackCollection, public BGSForcedLocRefType,
               public BGSNativeTerminalForm, public BSTEventSink<MenuOpenCloseEvent> {
public:
    // src: PC_PDB_2019 (bound name)
    TESNPC();
    virtual ~TESNPC();
    // src: PC_PDB_2019 (bound name)
    virtual void InitializeData();
    struct HeadRelatedData;

    BGSAttachParentArray AttachParents;     // +220
    // The NPC's data record.  src: PC_PDB_2019 (struct name); layout src: reasoned
    struct NPC_DATA {
        NPC_DATA() : value(0), value2(0), flag(true) {}
        uint32_t value;
        uint16_t value2;
        bool flag;
    } data;                                 // +238
    TESClass* pCl;                          // +240
    HeadRelatedData* pHeadRelatedData;      // +248
    BGSListForm* pGiftFilter;               // +250
    TESCombatStyle* pCombatStyle;           // +258
    unsigned int iFileOffset;               // +260
    TESRace* pOriginalRace;                 // +268
    TESNPC* pFaceNPC;                       // +270
    float MorphWeight[3];                   // +278  NiPoint3
    float fHeight;                          // +284
    float fHeightMax;                       // +288
    TESNPC* pSoundCreature;                 // +290
    BGSLocalizedString ShortName;           // +298
    TESObjectARMO* pFarSkin;                // +2A0
    TESFurniture* pPowerArmorFurn;          // +2A8
    BGSOutfit* pDefOutfit;                  // +2B0
    BGSOutfit* pSleepOutfit;                // +2B8
    BGSListForm* pDefaultPackList;          // +2C0
    TESFaction* pCrimeFaction;              // +2C8
    BGSHeadPart** pHeadPartsA;              // +2D0
    void* pMorphRegionSliderValuesA;        // +2D8
    void* pFacialBoneRegionSliderValues;    // +2E0
    unsigned char uiNumHeadParts;           // +2E8
    unsigned char ucSoundLevel;             // +2E9
    unsigned char uiBodyTintColorR;         // +2EA
    unsigned char uiBodyTintColorG;         // +2EB
    unsigned char uiBodyTintColorB;         // +2EC
    unsigned char uiBodyTintColorA;         // +2ED
    void* pRelationshipA;                   // +2F0
    void* pMorphSliderValues;               // +2F8
    void* pTintingData;                     // +300
};

// Builds an empty non-player character with the default data and AI settings.
// src: PC_PDB_2019 0x1405ae800
TESNPC::TESNPC()
    : pHeadRelatedData(0), pFarSkin(0), pHeadPartsA(0), uiNumHeadParts(0), pMorphSliderValues(0)
{
    formType = 0x2d;
    InitializeData();
    SetAggression(0, false);
    SetConfidence(2, false);
    SetEnergyLevel(50, false);
    iFileOffset = 0;
    pRelationshipA = 0;
}
}   // namespace ns_TESNPC_ctor

// @f4 0x1405aece0
namespace ns_TESNPC_InitializeData {
struct Unk40 {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
};

struct Unk200 {
    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    Unk40 unk140;
    Unk40 unk180;
    Unk40 unk1C0;
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& arOther);

    void* pData;
};

class BGSLocalizedString : public BSFixedStringCS {
public:
    BGSLocalizedString(const char* apString);
    ~BGSLocalizedString();
};

class ActorValueInfo {
public:
    bool QFlag1() const { return ((uiFlags >> 1) & 1) != 0; }

    Unk40 unk000;
    Unk40 unk040;
    Unk40 unk080;
    Unk40 unk0C0;
    Unk40 unk100;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    uint32_t unk168;
    uint32_t uiFlags;
    int32_t eType;
};

class BGSPropertySheet {
public:
    void SetPropertyValue(const ActorValueInfo& arInfo, float afValue);

    void* unk00;
    void* pProperties;
};

class ActorValue {
public:
    ActorValueInfo* unk000;
    ActorValueInfo* unk008;
    Unk40 unk010;
    Unk40 unk050;
    Unk40 unk090;
    ActorValueInfo* unk0D0;
    ActorValueInfo* unk0D8;
    Unk40 unk0E0;
    Unk40 unk120;
    Unk40 unk160;
    Unk40 unk1A0;
    Unk40 unk1E0;
    ActorValueInfo* unk220;
    ActorValueInfo* unk228;
    ActorValueInfo* unk230;
    ActorValueInfo* unk238;
};

template <class T>
class BSTSingletonImplicit {
public:
    static T& QInstance();
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    class iterator {
    public:
        iterator(T* apItem) : pItem(apItem) {}
        T& operator*() const { return *pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }

        T* pItem;
    };

    bool QEmpty() const { return size == 0; }
    iterator begin() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(QEmpty() ? 0 : static_cast<T*>(this->data) + size); }
};

class TESDataHandler {
public:
    Unk200 unk000;
    Unk200 unk200;
    Unk200 unk400;
    Unk200 unk600;
    Unk40 unk800;
    Unk40 unk840;
    Unk40 unk880;
    Unk40 unk8C0;
    Unk40 unk900;
    Unk40 unk940;
    void* unk980;
    void* unk988;
    void* unk990;
    BSTArray<ActorValueInfo*> kActorValueInfos;
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;

// the default morph weight: one third each
extern const NiPoint3 kDefaultMorphWeight;

// Copies a point one float at a time through references, as the function's code does
inline void CopyPoint(NiPoint3& arDest, const NiPoint3& arSrc)
{
    arDest.x = arSrc.x;
    arDest.y = arSrc.y;
    arDest.z = arSrc.z;
}

// Q14: the constant 100.0f in the image (__real@42c80000), which the shared symbol map does not name yet
extern const float real_42c80000;

// the empty string literal "" the static below is built from (the terminator of another literal in the image)
extern const char string_2[];
extern uint32_t BGSLocalizedString_QEmptyString_local_static_guard;
extern BGSLocalizedString BGSLocalizedString_QEmptyString_empty;
void atexit_BGSLocalizedString_QEmptyString_empty();

class TESClass;
class BGSListForm;
class TESCombatStyle;
class TESRace;
class TESObjectARMO;
class TESFurniture;
class BGSOutfit;
class TESFaction;
class BGSHeadPart;
class BGSRelationship;

// Q14: stand-in for the part of TESActorBase that lies before its BGSPropertySheet base
class TESActorBaseStart {
public:
    virtual void InitializeData();

    Unk40 unk008;
    Unk40 unk048;
    Unk40 unk088;
    Unk40 unk0C8;
    Unk40 unk108;
    Unk40 unk148;
    void* unk188;
    void* unk190;
    void* unk198;
};

class TESNPC : public TESActorBaseStart, public BGSPropertySheet {
public:
    struct HeadRelatedData {
        static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

        void* unk00;
    };

    virtual void InitializeData();

    void ClearHeadParts();
    void ResetMorphSliderValues();

    Unk40 unk1B0;
    Unk40 unk1F0;
    void* unk230;
    void* unk238;
    TESClass* pCl;
    HeadRelatedData* pHeadRelatedData;
    BGSListForm* pGiftFilter;
    TESCombatStyle* pCombatStyle;
    uint32_t iFileOffset;
    TESRace* pOriginalRace;
    TESNPC* pFaceNPC;
    NiPoint3 MorphWeight;
    float fHeight;
    float fHeightMax;
    TESNPC* pSoundCreature;
    BGSLocalizedString ShortName;
    TESObjectARMO* pFarSkin;
    TESFurniture* pPowerArmorFurn;
    BGSOutfit* pDefOutfit;
    BGSOutfit* pSleepOutfit;
    BGSListForm* pDefaultPackList;
    TESFaction* pCrimeFaction;
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    uint8_t uiNumHeadParts;
    uint8_t ucSoundLevel;
    uint8_t uiBodyTintColorR;
    uint8_t uiBodyTintColorG;
    uint8_t uiBodyTintColorB;
    uint8_t uiBodyTintColorA;
    void* pRelationshipA;
    void* pMorphSliderValues;
    void* pTintingData;
};

// src: PC_PDB_2019 0x1405aece0
void TESNPC::InitializeData()
{
    fHeight = 1.0f;
    fHeightMax = 1.0f;
    CopyPoint(MorphWeight, kDefaultMorphWeight);
    if (pHeadRelatedData) {
        delete pHeadRelatedData;
        pHeadRelatedData = 0;
    }
    pCl = 0;
    pGiftFilter = 0;
    pCombatStyle = 0;
    ClearHeadParts();
    pOriginalRace = 0;
    pFaceNPC = 0;
    ucSoundLevel = 1;
    pSoundCreature = 0;
    pPowerArmorFurn = 0;
    pDefOutfit = 0;
    pSleepOutfit = 0;
    pDefaultPackList = 0;
    pCrimeFaction = 0;
    // Q14: the function-local static "empty" written out by hand, because the shared symbol map has no name for its
    // guard yet
    if (!(BGSLocalizedString_QEmptyString_local_static_guard & 1)) {
        BGSLocalizedString_QEmptyString_local_static_guard |= 1;
        new (&BGSLocalizedString_QEmptyString_empty) BGSLocalizedString(string_2);
        atexit(atexit_BGSLocalizedString_QEmptyString_empty);
    }
    ShortName = BGSLocalizedString_QEmptyString_empty;
    uiBodyTintColorR = 0;
    uiBodyTintColorG = 0;
    uiBodyTintColorB = 0;
    uiBodyTintColorA = 0;
    pMorphSliderValues = 0;
    ResetMorphSliderValues();
    pTintingData = 0;
    pMorphRegionSliderValuesA = 0;
    pFacialBoneRegionSliderValues = 0;
    BSTArray<ActorValueInfo*>& rInfos = BSTSingletonSDMBase_pinstanceS_17->kActorValueInfos;
    for (BSTArray<ActorValueInfo*>::iterator it = rInfos.begin(), itEnd = rInfos.end(); it != itEnd; ++it) {
        ActorValueInfo* pInfo = *it;
        if (pInfo && pInfo->eType == 1 && !pInfo->QFlag1())
            SetPropertyValue(*pInfo, 0.0f);
    }
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk0D8, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk008, 0.0f);
    SetPropertyValue(*BSTSingletonImplicit<ActorValue>::QInstance().unk238, real_42c80000);
}
}   // namespace ns_TESNPC_InitializeData

// @f4 0x1405aef10
namespace ns_TESNPC_ClearData {
// TESNPC_ClearData: TESNPC, virtual function slot 8 (src: pack). Frees the NPC's owned arrays and blocks and
// removes its entries from two global hash tables (one keyed by form ID, one keyed by the form pointer).

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);

extern void BSTArrayBase_dtor(BSTArrayBase* base);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

struct HeapObject {
    static void operator delete(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

struct PlainArray : HeapObject, BSTArrayHeapAllocator, BSTArrayBase {
    ~PlainArray()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

void BGSCharacterTint_Entries_Clear(void* list);

struct ClearedArray : PlainArray {
    ~ClearedArray() { BGSCharacterTint_Entries_Clear(this); }
};

struct Part1 {
    uint64_t unk00;
};
void BSTScatterTableBase_dtor_TESNPC(void* part);
void BSTScatterTableBase_dtor_TESNPC_2(void* part);

struct Block1 : HeapObject {
    uint64_t unk00;
    char part[8];
    ~Block1() { BSTScatterTableBase_dtor_TESNPC(part); }
};

struct Block2 : HeapObject {
    uint64_t unk00;
    char part[8];
    ~Block2() { BSTScatterTableBase_dtor_TESNPC_2(part); }
};

void BSFixedStringCS_dtor(void* value);

struct FormIDEntry {
    uint32_t key;
    uint64_t value;
    FormIDEntry* next;
};

struct PointerEntry {
    void* key;
    void* value;
    PointerEntry* next;
};

template <class Entry>
struct ScatterTable {
    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    Entry* sentinel;
    uint64_t pad20;
    Entry* entries;
};

extern ScatterTable<FormIDEntry> AltActivateTextMap_2;
extern ScatterTable<PointerEntry> FacialBoneMorphIntensityMap_2;

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);

void TESNPC_ClearHeadParts_void(void* npc);
void TESNPC_ResetMorphSliderValues(void* npc);

struct NPC_TESNPC_ClearData {
    char pad00[0x14];
    uint32_t formID;            // +0x14
    char pad18[0x70 - 0x18];
    uint32_t flags;             // +0x70
    char pad74[0x248 - 0x74];
    void* block248;             // +0x248
    char pad250[0x290 - 0x250];
    PlainArray* array290;       // +0x290
    char pad298[0x2d8 - 0x298];
    PlainArray* array2d8;       // +0x2d8
    Block2* block2e0;           // +0x2e0
    bool flag2e8;               // +0x2e8
    char pad2e9[0x2f0 - 0x2e9];
    PlainArray* array2f0;       // +0x2f0
    Block1* block2f8;           // +0x2f8
    ClearedArray* array300;     // +0x300
};

void TESNPC_ClearData(NPC_TESNPC_ClearData* npc)
{
    void* block = npc->block248;
    if (block) {
        HeapObject::operator delete(block);
        npc->block248 = 0;
    }
    TESNPC_ClearHeadParts_void(npc);
    npc->flag2e8 = false;
    if ((bool)((npc->flags >> 8) & 1)) {
        delete npc->array290;
        npc->array290 = 0;
    }

    {
        uint32_t key = npc->formID;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        ScatterTable<FormIDEntry>& table = AltActivateTextMap_2;
        if (table.entries) {
            FormIDEntry* entry = &table.entries[hash & (table.capacity - 1)];
            if (entry->next) {
                FormIDEntry* prev = 0;
                do {
                    if (entry->key == key)
                        goto found1;
                    prev = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
                goto done1;
            found1:
                FormIDEntry* tail = entry->next;
                if (tail == table.sentinel) {
                    if (prev)
                        prev->next = table.sentinel;
                    entry->next = 0;
                    BSFixedStringCS_dtor(&entry->value);
                } else {
                    entry->next = 0;
                    BSFixedStringCS_dtor(&entry->value);
                    memcpy_s(entry, sizeof(FormIDEntry), tail, sizeof(FormIDEntry));
                    tail->next = 0;
                }
                ++table.free;
            }
        }
    done1:;
    }

    PlainArray* a = npc->array2f0;
    if (a) {
        delete a;
        npc->array2f0 = 0;
    }
    delete npc->array300;
    npc->array300 = 0;
    delete npc->block2f8;
    npc->block2f8 = 0;
    delete npc->array2d8;
    npc->array2d8 = 0;
    delete npc->block2e0;
    npc->block2e0 = 0;
    TESNPC_ResetMorphSliderValues(npc);

    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, npc, 0);
        ScatterTable<PointerEntry>& table = FacialBoneMorphIntensityMap_2;
        if (table.entries) {
            PointerEntry* entry = &table.entries[hash & (table.capacity - 1)];
            if (entry->next) {
                PointerEntry* prev = 0;
                do {
                    if (entry->key == npc)
                        goto found2;
                    prev = entry;
                    entry = entry->next;
                } while (entry != table.sentinel);
                return;
            found2:
                PointerEntry* tail = entry->next;
                if (tail == table.sentinel) {
                    if (prev)
                        prev->next = table.sentinel;
                    entry->next = 0;
                } else {
                    entry->next = 0;
                    memcpy_s(entry, sizeof(PointerEntry), tail, sizeof(PointerEntry));
                    tail->next = 0;
                }
                ++table.free;
            }
        }
    }
}
}   // namespace ns_TESNPC_ClearData

// @f4 0x1405b12f0
namespace ns_TESNPC_CopyHeadData {
// TESNPC_CopyHeadData: TESNPC copy of another NPC's owned data (src: pack; sits next to TESNPC virtual slot 8).
// Copies or frees each owned block to follow the source NPC, then optionally records the source.

extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* manager, int* state);

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* alloc);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern void BSTArrayBase_dtor(BSTArrayBase* base);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* alloc);

struct HeapObject {
    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void* operator new[](size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ((MemoryManager*)MemoryManager_Instance_cbuffer)->Allocate(size, 0, false);
    }
    static void operator delete(void* p)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(p, false);
    }
};

struct BGSCharacterTint {
    struct Entry;
};

void BGSCharacterTint_Entries_Clear(void* list);

template <class T>
class BSTArray : public HeapObject, public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
        if (data)
            size = 0;
        size = 0;
    }
    ~BSTArray()
    {
        BGSCharacterTint_Entries_Clear(this);
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

void CopyCharacterTints(BSTArray<BGSCharacterTint::Entry*>* dst, BSTArray<BGSCharacterTint::Entry*>* src);

struct Block24 : HeapObject {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    Block24() : a(0), b(0), c(0) {}
};

struct ListEntry {
    char data[0x28];
    ListEntry* next;
};

void BSTScatterTableKernel_NoOpFunctor_u_int_BGSCharacterMorph_Transform(void* entry, void* value);

struct TableBlock : HeapObject {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;          // +0x0c
    uint32_t free;              // +0x10
    uint32_t good;              // +0x14
    void* sentinel;             // +0x18
    uint64_t unk20;
    ListEntry* entries;         // +0x28
};

extern char BSTScatterTableKernel_deadbeef_128[];
extern char BSTScatterTableKernel_deadbeef_127[];

void BSTScatterTableBase_dtor_TESNPC(void* part);
void BSTScatterTableBase_dtor_TESNPC_2(void* part);

struct Block1 : TableBlock {
    Block1()
    {
        capacity = 0;
        free = 0;
        good = 0;
        sentinel = BSTScatterTableKernel_deadbeef_128;
        entries = 0;
    }
    ~Block1() { BSTScatterTableBase_dtor_TESNPC(&unk08); }
};

struct Block2 : TableBlock {
    Block2()
    {
        capacity = 0;
        free = 0;
        good = 0;
        sentinel = BSTScatterTableKernel_deadbeef_127;
        entries = 0;
    }
    ~Block2() { BSTScatterTableBase_dtor_TESNPC_2(&unk08); }
    void Clear()
    {
        ListEntry* entry = entries;
        if (entry) {
            uint32_t count = capacity;
            while (count) {
                --count;
                if (entry->next) {
                    BSTScatterTableKernel_NoOpFunctor_u_int_BGSCharacterMorph_Transform(entry, entry->data + 4);
                    entry->next = 0;
                }
                ++entry;
            }
        } else {
            capacity = 0;
        }
        free = capacity;
        good = capacity;
    }
};

struct Pointer8 : HeapObject {
    void* p;
};

void TESNPC_ClearHeadParts_void(void* npc);
void BSTHashMapBase_CopyTo_TESNPC(Block1* src, Block1* dst);
void BSTHashMapBase_CopyTo_TESNPC_2(Block2* src, Block2* dst);

extern char* pPlayer_2;

struct NPC_TESNPC_CopyHeadData {
    char pad00[0x248];
    Block24* block248;          // +0x248
    char pad250[0x270 - 0x250];
    NPC_TESNPC_CopyHeadData* source;  // +0x270
    char pad278[0x2d0 - 0x278];
    Pointer8* list2d0;          // +0x2d0
    void* array2d8;             // +0x2d8
    Block2* block2e0;           // +0x2e0
    uint8_t count2e8;           // +0x2e8
    uint8_t pad2e9;
    uint8_t byte2ea;            // +0x2ea
    uint8_t byte2eb;            // +0x2eb
    uint8_t byte2ec;            // +0x2ec
    uint8_t byte2ed;            // +0x2ed
    char pad2ee[0x2f8 - 0x2ee];
    Block1* block2f8;           // +0x2f8
    BSTArray<BGSCharacterTint::Entry*>* tints;  // +0x300
};

void TESNPC_CopyHeadData(NPC_TESNPC_CopyHeadData* npc, NPC_TESNPC_CopyHeadData* other, bool setSource)
{
    TESNPC_ClearHeadParts_void(npc);

    Block24* src = other->block248;
    if (src && (src->a || src->b || src->c)) {
        if (!npc->block248)
            npc->block248 = new Block24;
        *npc->block248 = *other->block248;
    } else {
        Block24* block = npc->block248;
        if (block) {
            delete block;
            npc->block248 = 0;
        }
    }

    npc->byte2ea = other->byte2ea;
    npc->byte2eb = other->byte2eb;
    npc->byte2ec = other->byte2ec;
    npc->byte2ed = other->byte2ed;
    npc->count2e8 = other->count2e8;
    if (npc->count2e8) {
        npc->list2d0 = new Pointer8[npc->count2e8];
        for (uint32_t i = 0; i < npc->count2e8; ++i)
            npc->list2d0[i] = other->list2d0[i];
    }

    if (other->block2f8) {
        if (!npc->block2f8)
            npc->block2f8 = new Block1;
        BSTHashMapBase_CopyTo_TESNPC(other->block2f8, npc->block2f8);
    } else {
        Block1* block = npc->block2f8;
        if (block) {
            delete block;
            npc->block2f8 = 0;
        }
    }

    if (other->tints) {
        if (!npc->tints)
            npc->tints = new BSTArray<BGSCharacterTint::Entry*>;
        CopyCharacterTints(npc->tints, other->tints);
    } else {
        delete npc->tints;
        npc->tints = 0;
    }

    if (other->block2e0) {
        Block2* block = npc->block2e0;
        if (!block)
            npc->block2e0 = new Block2;
        else {
            ListEntry* entry = block->entries;
            if (entry) {
                uint32_t count = block->capacity;
                while (count) {
                    --count;
                    if (entry->next) {
                        BSTScatterTableKernel_NoOpFunctor_u_int_BGSCharacterMorph_Transform(entry, entry->data + 4);
                        entry->next = 0;
                    }
                    ++entry;
                }
            } else {
                block->capacity = 0;
            }
            block->free = block->capacity;
            block->good = block->capacity;
        }
        BSTHashMapBase_CopyTo_TESNPC_2(other->block2e0, npc->block2e0);
    } else {
        delete npc->block2e0;
        npc->block2e0 = 0;
    }

    if (setSource) {
        char* player = pPlayer_2;
        if (!player || npc != *(NPC_TESNPC_CopyHeadData**)(player + 0xe0))
            npc->source = other;
    }
}
}   // namespace ns_TESNPC_CopyHeadData

// @f4 0x1405b2250
namespace ns_TESNPC_ScaleSkinBones_TESNPC_2 {
class BSFixedString;
class HandleManager;
class NiAVObject;
class TESObjectREFR;

class NiPoint3 {
public:
    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO_2;
extern const uint32_t BSTScatterTableKernel_deadbeef_79;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

protected:
    volatile long refCount;
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }
};

class TESObjectREFR {
public:
    void DecRefCount() { handleRefObject.DecRefCount(); }

private:
    unsigned char formState[0x20];
    BSHandleRefObject handleRefObject;
};

template <class T>
class NiPointer {
public:
    NiPointer() : pointer(0) {}

    T* pointer;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
protected:
    uint32_t value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T>& handle, NiPointer<T>& pointer);
};

struct BSTDefaultScatterTable;
struct BSTScatterTableDefaultKVStorage;
template <class Key> struct BSTScatterTableDefaultHashPolicy;
template <class Key, class Value, class Storage> struct BSTScatterTableEntry;
template <class Entry> struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<Key, Value, Storage> Entry;
};

template <class Traits>
class BSTScatterTableBase {
protected:
    typedef typename Traits::Entry Entry;
    BSTScatterTableBase()
        : capacity(0), freeCount(0), freeIndex(0), endOfChain(reinterpret_cast<const Entry*>(&BSTScatterTableKernel_deadbeef_79)), entries(0) {}
    ~BSTScatterTableBase();

private:
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    const Entry* endOfChain;
    uint64_t tableState;
    Entry* entries;
};

struct BSTHashMapHeader {
    uint64_t hashMapState;
};

template <class Key, class Value, class Table>
class BSTHashMap : private BSTHashMapHeader,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                       BSTScatterTableDefaultHashPolicy<Key>,
                       BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >, 8> > {};

class TESNPC {
    typedef BSPointerHandle<TESObjectREFR> ReferenceHandle;
    typedef BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> BoneScaleMap;

public:
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const NiPoint3* weight) const;
    void ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const BoneScaleMap* scales, bool applyToChildren) const;
    void FillBoneScaleMap(NiAVObject* root, BoneScaleMap*& scales, const NiPoint3* weight) const;
    const NiPoint3& GetWeight(const TESObjectREFR& reference, NiPoint3& weight) const;
};

// src: PC_PDB_2019 0x1405b2250
void TESNPC::ScaleSkinBones(ReferenceHandle reference, NiAVObject* root, const NiPoint3* weight) const {
    BoneScaleMap scaleMap;
    NiPointer<TESObjectREFR> resolvedReference;
    BoneScaleMap* scales = &scaleMap;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(reference, resolvedReference);
    TESObjectREFR* const object = resolvedReference.pointer;

    if (!weight && object) {
        NiPoint3 referenceWeight;
        referenceWeight = NiPoint3_ZERO_2;
        GetWeight(*object, referenceWeight);
        FillBoneScaleMap(root, scales, &referenceWeight);
    } else {
        FillBoneScaleMap(root, scales, weight);
    }
    ScaleSkinBones(reference, root, scales, false);
    if (object)
        object->DecRefCount();
}
}   // namespace ns_TESNPC_ScaleSkinBones_TESNPC_2

// @f4 0x1405b26d0
namespace ns_TESNPC_ScaleSkinBone {
// src: PC_PDB_2019 0x1405b26d0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member, method and parameter names, bases, virtual slots and layouts of
// the stand-in types; untouched ranges are gaps named by their offset)

class NiAVObject;
class NiNode;
class NiSwitchNode;
class BSFadeNode;
class BSMultiBoundNode;
class BSGeometry;
class NiTriStrips;
class BSTriShape;
class BSDynamicTriShape;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class NiGeometry;
class NiTriBasedGeom;
class NiTriShape;
class NiParticles;
class NiParticleSystem;
class BSLines;
class NiLight;
class bhkNiCollisionObject;
class bhkBlendCollisionObject;
class bhkRigidBody;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class NiCloningProcess;
class NiStream;
class NiObjectGroup;
class NiControllerManager;
class NiUpdateData;
class PerformOpFunc;
class NiAlphaProperty;
class NiCullingProcess;
class NiRTTI;
class NiTimeController;
class NiExtraDataContainer;

namespace BSStringPool
{
    class Entry;
}

// src: PDB 1.10.155 (members, the constructor from a string, the destructor and its parameter); a private
// stand-in because the shared BSFixedString header declares no members
class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    BSStringPool::Entry* pData;
};

// src: PDB 1.10.155 (member, the assignment and its parameter)
template <class TObject>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(TObject* apObject) : m_pObject(apObject) { Acquire(apObject); }
    ~NiPointer() { Release(m_pObject); }

    TObject* operator->() const { return m_pObject; }
    TObject* getPtr() const { return m_pObject; }
    operator TObject*() const { return m_pObject; }

protected:
    TObject* Acquire(TObject* apObject)
    {
        if (apObject)
            apObject->IncRefCount();
        return apObject;
    }

    void Release(TObject* apObject)
    {
        if (apObject)
            apObject->DecRefCount();
    }

    TObject* m_pObject;
};

// src: PDB 1.10.155 (class, members, the assignment and its parameter)
class NiPoint4
{
public:
    const NiPoint4& operator=(const NiPoint4& arRhs)
    {
        float fw = arRhs.w;
        float fz = arRhs.z;
        float fy = arRhs.y;
        float fx = arRhs.x;
        x = fx;
        y = fy;
        z = fz;
        w = fw;
        return *this;
    }

    // align(16): measured need; the function differs on both unit flag sets without it
    __declspec(align(16)) float x;
    float y;
    float z;
    float w;
};

// src: PDB 1.10.155 (class, the copy constructor and its parameter, static members and the entry array; the size, 0x30)
class NiMatrix3
{
public:
    NiMatrix3(const NiMatrix3& aRhs)
    {
        _mm_store_ps(&m_pEntry[0].x, _mm_load_ps(&aRhs.m_pEntry[0].x));
        _mm_store_ps(&m_pEntry[1].x, _mm_load_ps(&aRhs.m_pEntry[1].x));
        _mm_store_ps(&m_pEntry[2].x, _mm_load_ps(&aRhs.m_pEntry[2].x));
    }

    static const NiMatrix3 ZERO;
    static const NiMatrix3 IDENTITY;

    NiPoint4 m_pEntry[3];
};

// src: PDB 1.10.155 (class, members m_Rotate, m_Translate and m_fScale; the size, 0x40)
class NiTransform
{
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 (base over the shared NiRefObject, virtual slots 2 to 39)
// src: PDB 1.10.155 (base, the destructor, members; the size, 0x28)
class NiObjectNET : public NiObject
{
public:
    virtual ~NiObjectNET();

    BSFixedString m_kName;
    NiPointer<NiTimeController> m_spControllers;
    NiExtraDataContainer* pExtra;
};

// src: PDB 1.10.155 (base, virtual slots 40 to 57, members m_pkParent, m_kLocal and m_kWorld; the size, 0x120)
class NiAVObject : public NiObjectNET
{
public:
    virtual ~NiAVObject();
    virtual void UpdateControllers(NiUpdateData&);
    virtual void PerformOp(PerformOpFunc&);
    virtual void AttachProperty(NiAlphaProperty*);
    virtual void SetMaterialNeedsUpdate(bool);
    virtual void SetDefaultMaterialNeedsUpdateFlag(bool);
    virtual void SetAppCulled(bool);
    virtual NiAVObject* GetObjectByName(const BSFixedString&);
    virtual void SetSelectiveUpdateFlags(bool&, bool, bool&);
    virtual void UpdateDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateSelectedDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateRigidDownwardPass(NiUpdateData&, unsigned int);
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData*);
    virtual void UpdateTransformAndBounds(NiUpdateData&);
    virtual void UpdateTransforms(NiUpdateData&);
    virtual void PreAttachUpdate(NiNode*, NiUpdateData&);
    virtual void PostAttachUpdate();
    virtual void OnVisible(NiCullingProcess&);

    NiNode* m_pkParent;
    NiTransform m_kLocal;
    NiTransform m_kWorld;
    unsigned char unknown0b0[0x70];
};

// src: PDB 1.10.155 (members, the destructor, GetSize and GetAt and its parameter)
template <class T, class TInterface>
class NiTArray
{
public:
    virtual ~NiTArray();

    unsigned int GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int uiIndex) const { return m_pBase[uiIndex]; }

protected:
    T* m_pBase;
    unsigned short m_usMaxSize;
    unsigned short m_usSize;
    unsigned short m_usESize;
    unsigned short m_usGrowBy;
};

template <class T>
class NiTNewInterface;

// src: PDB 1.10.155 (base)
template <class T>
class NiTObjectArray : public NiTArray<T, NiTNewInterface<T> >
{
};

// src: PDB 1.10.155 (base, virtual slots 58 to 66 with their parameters, overload pairs in descending slot
// order, member m_kChildren; the size, 0x140)
class NiNode : public NiAVObject
{
public:
    virtual ~NiNode();
    virtual void AttachChild(NiAVObject*, bool);
    virtual void InsertChildAt(unsigned int, NiAVObject*);
    virtual void DetachChild(NiAVObject*);
    virtual void DetachChild(NiAVObject*, NiPointer<NiAVObject>&);
    virtual void DetachChildAt(unsigned int);
    virtual void DetachChildAt(unsigned int, NiPointer<NiAVObject>&);
    virtual void SetAt(unsigned int, NiAVObject*);
    virtual void SetAt(unsigned int, NiAVObject*, NiPointer<NiAVObject>&);
    virtual void UpdateUpwardPass(NiUpdateData&);

    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;
    unsigned char unknown138[0x8];
};

class BSFlattenedBoneRef;

// The identity rotation constant (src: PDB 1.10.155, the static member NiMatrix3::IDENTITY), which the shared
// map does not name
extern const NiMatrix3 NiMatrix3_IDENTITY;

// src: PDB 1.10.155 (class, base over NiNode, the nested FlattenedBone struct and its members, GetBoneByName
// and SetBoneRotate and their parameters, members iBoneCount, iExpandedBoneCount and pBoneA; the size, 0x180)
class BSFlattenedBoneTree : public NiNode
{
public:
    struct FlattenedBone
    {
        NiTransform Local;
        NiTransform World;
        short iParent;
        short iFirstChild;
        unsigned short uiChildCount;
        short iNextSibling;
        NiPointer<NiNode> spGBNode;
        BSFixedString Name;
        bool bDeferredAttach;
        unsigned char unknown099[0x7];
    };

    static bool GetBoneByName(NiAVObject* apRoot, const BSFixedString& arName, BSFlattenedBoneRef& arOutRef);
    void SetBoneRotate(int aiBone, const NiMatrix3& kRot);

    int iBoneCount;
    int iExpandedBoneCount;
    FlattenedBone* pBoneA;
    unsigned char unknown150[0x30];
};

// src: PDB 1.10.155 (class, members spBaseObj and iBone, the default constructor, GetRotate and SetRotate
// and their parameters; the size, 0x10)
class BSFlattenedBoneRef
{
public:
    BSFlattenedBoneRef() : spBaseObj(), iBone(-1) {}

    const NiMatrix3& GetRotate() const
    {
        const NiMatrix3* pRotate = &NiMatrix3_IDENTITY;
        if (spBaseObj)
        {
            if (iBone >= 0)
            {
                const BSFlattenedBoneTree::FlattenedBone& rBone = static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->pBoneA[iBone];
                if (rBone.spGBNode)
                    pRotate = &rBone.spGBNode->m_kLocal.m_Rotate;
                else
                    pRotate = &rBone.Local.m_Rotate;
            }
            else
                pRotate = &spBaseObj->m_kLocal.m_Rotate;
        }
        return *pRotate;
    }

    void SetRotate(const NiMatrix3& arRotate) const
    {
        if (spBaseObj)
        {
            if (iBone >= 0)
                static_cast<BSFlattenedBoneTree*>(spBaseObj.getPtr())->SetBoneRotate(iBone, arRotate);
            else
                spBaseObj->m_kLocal.m_Rotate = arRotate;
        }
    }

    NiPointer<NiAVObject> spBaseObj;
    int iBone;
};

// src: PDB 1.10.155 (class BSUtilities: GetFlattenedBoneTree and NonUniformScaleAVObject and their parameters)
class BSUtilities
{
public:
    static BSFlattenedBoneTree* GetFlattenedBoneTree(NiAVObject* apObj);
    static void NonUniformScaleAVObject(NiMatrix3& arRot, float afXMult, float afYMult, float afZMult);
};

// src: PDB 1.10.155 (class TESNPC: ScaleSkinBone and its parameters)
class TESNPC
{
public:
    static void ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale);
};

// Scale the named bone's rotation by the given scale's Y and Z (its X stays): on a flattened bone tree the bone
// is reached by name through the tree's bone reference, and without one through the object's own named child.
void TESNPC::ScaleSkinBone(NiAVObject* apRoot, const char* apBoneName, NiPoint3& arkScale)
{
    BSFixedString cboneName(apBoneName);
    BSFlattenedBoneTree* pBoneTree = BSUtilities::GetFlattenedBoneTree(apRoot);
    if (pBoneTree && pBoneTree->iBoneCount != 0)
    {
        for (unsigned int uiBone = 0; uiBone < static_cast<unsigned int>(pBoneTree->iBoneCount); ++uiBone)
        {
            BSFlattenedBoneRef foundBone;
            if (BSFlattenedBoneTree::GetBoneByName(pBoneTree, cboneName, foundBone))
            {
                NiMatrix3 rot = foundBone.GetRotate();
                BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
                foundBone.SetRotate(rot);
            }
        }
    }
    else
    {
        NiAVObject* pBone = apRoot->GetObjectByName(cboneName);
        if (pBone)
        {
            NiMatrix3 rot = pBone->m_kLocal.m_Rotate;
            BSUtilities::NonUniformScaleAVObject(rot, 1.0f, arkScale.y, arkScale.z);
            pBone->m_kLocal.m_Rotate = rot;
        }
    }
}
}   // namespace ns_TESNPC_ScaleSkinBone

// @f4 0x1405b3000
namespace ns_TESNPC_GetRootBehaviorGraphName_TESRace_SEX_BSFixedString_bool {
template <unsigned N> class BSStaticStringT {
public:
  char buffer[N];
  char *data;
  uint16_t length;
  uint16_t capacity;
  BSStaticStringT() : data(0), length(0), capacity(0) {}
  ~BSStaticStringT() {
    if (data)
      data = 0;
  }
  const char *c_str() const { return data ? data : ""; }
};
class BSFixedString {
public:
  void *data;
  BSFixedString();
  BSFixedString(const char *apString);
  ~BSFixedString();
  BSFixedString &operator=(const BSFixedString &aRhs);
  BSFixedString &operator=(BSFixedString &&aRhs);
  unsigned int QLength() const;
  const char *QString() const;
};
class TESModel {
public:
  virtual ~TESModel();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual const char *GetModel() const;
  char pad[0x28];
};
class TESRace {
public:
  char pad[0x2e8];
  TESModel behaviorGraph[2];
  BSFixedString rootBehaviorGraphName[2];
};
enum SEX { SEX_MALE, SEX_FEMALE };
namespace FilePathUtilities {
bool SplitPath(const char *apFilePath, BSStaticStringT<260> &arsDirName,
               BSStaticStringT<260> &arsFileName);
}
namespace AnimationSystemUtils {
bool GetPotentialFirstPersonProject(const char *apRaceFormProject,
                                    BSFixedString &arFirstPersonProject);
bool GetRootBehaviorFilenameFromProject(const char *apRootDir,
                                        const char *apProjectFilename,
                                        BSStaticStringT<260> &arsFilePath);
}
class TESNPC {
public:
  static bool GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                       BSFixedString &arOutFileName,
                                       bool abFirst);
};
// src: PC_PDB_2019 0x1405b3000
bool TESNPC::GetRootBehaviorGraphName(const TESRace &arRace, SEX aeSex,
                                      BSFixedString &arOutFileName,
                                      bool abFirst) {
  bool result = false;
  if (!abFirst) {
    arOutFileName = arRace.rootBehaviorGraphName[aeSex];
    result = arOutFileName.QLength() != 0;
  }
  if (!result) {
    BSFixedString firstPersonProject;
    const char *project;
    if (abFirst && AnimationSystemUtils::GetPotentialFirstPersonProject(
                       arRace.behaviorGraph[aeSex].GetModel(),
                       firstPersonProject))
      project = firstPersonProject.QString();
    else
      project = arRace.behaviorGraph[aeSex].GetModel();
    BSStaticStringT<260> rootgraphname;
    BSStaticStringT<260> rootdir;
    BSStaticStringT<260> filename;
    FilePathUtilities::SplitPath(project, rootdir, filename);
    if (AnimationSystemUtils::GetRootBehaviorFilenameFromProject(
            rootdir.c_str(), filename.c_str(), rootgraphname)) {
      arOutFileName = BSFixedString(rootgraphname.c_str());
      result = true;
    }
  }
  return result;
}
}   // namespace ns_TESNPC_GetRootBehaviorGraphName_TESRace_SEX_BSFixedString_bool

// @f4 0x1405b3990
namespace ns_TESNPC_AddRelationship {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct PendingList;
void BSTArrayHeapAllocator_ctor(PendingList* list);
void BSTArrayBase_ctor(void* base);

// A heap-allocated BSTArray of pending items.  src: modding community (BSTArray)
struct PendingList {
    PendingList() {
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(&size);
    }

    void* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
    uint32_t unk14;
};

void AddUnique_BGSRelationship_BSTArrayHeapAllocator(PendingList* list, void* const* item);

struct PendingOwner {
    void TESNPC_AddRelationship(void* item);

    uint8_t unk00[0x2f0];
    PendingList* pending;
};

// Queues item, creating the pending list on first use.
void PendingOwner::TESNPC_AddRelationship(void* item) {
    if (!pending) {
        void* memory = GetMemoryManager().Allocate(sizeof(PendingList), 0, false);
        pending = memory ? new (memory) PendingList() : 0;
    }
    AddUnique_BGSRelationship_BSTArrayHeapAllocator(pending, &item);
}
}   // namespace ns_TESNPC_AddRelationship

// @f4 0x1405b3f00
namespace ns_TESNPC_ClearUniqueActor {
// src: modding community, TESForm layout and record flags
class TESFile;
class TESForm {
public:
    virtual ~TESForm();

    TESFile** sourceFiles;
    enum RecordFlag : uint32_t {
        kTemporary = 1u << 14
    };

    uint32_t formFlags;
    uint32_t formID;

    bool IsTemporary() const
    {
        return (formFlags & kTemporary) != 0;
    }
};

// src: RTTI, lock type
class BSReadWriteLock {
public:
    void UnlockWrite();
};

// src: reasoned name, chained bucket with a key and mapped form
struct FormEditorIDEntry {
    const char* editorID;
    TESForm* form;
    FormEditorIDEntry* next;
};

extern uint32_t UniqueActorMap_uiSize;
extern uint32_t UniqueActorMap_uiFree;
extern FormEditorIDEntry* UniqueActorMap_pTerminator;
extern FormEditorIDEntry* UniqueActorMap_pTable;
extern BSReadWriteLock UniqueActorLock;

const char* TESObjectREFR_GetOriginalObjectReference(TESForm* form);
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* editorID, uint32_t seed);

// src: reasoned name, scopes a write lock around the lookup table update
class FormEditorIDWriteGuard {
public:
    explicit FormEditorIDWriteGuard(BSReadWriteLock& lock) : lock(lock)
    {
        BSReadWriteLock_LockForWrite(&lock);
    }

    ~FormEditorIDWriteGuard()
    {
        lock.UnlockWrite();
    }

private:
    BSReadWriteLock& lock;
};

// src: reasoned name, removes a form's editor ID from the lookup table
void RemoveFormEditorID(TESForm* form)
{
    if (!form || form->IsTemporary() || !form->formID) {
        return;
    }

    const char* editorID = TESObjectREFR_GetOriginalObjectReference(form);
    FormEditorIDWriteGuard guard(UniqueActorLock);

    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, editorID, 0);

        if (UniqueActorMap_pTable) {
            FormEditorIDEntry* entry = &UniqueActorMap_pTable[(UniqueActorMap_uiSize - 1) & hash];
            if (entry->next) {
                FormEditorIDEntry* end = UniqueActorMap_pTerminator;
                FormEditorIDEntry* previous = nullptr;
                do {
                    if (entry->editorID == editorID) {
                        FormEditorIDEntry* next = entry->next;
                        if (next == end) {
                            if (previous) {
                                previous->next = end;
                            }
                            entry->next = nullptr;
                        } else {
                            entry->next = nullptr;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
                            next->next = nullptr;
                        }
                        ++UniqueActorMap_uiFree;
                        break;
                    }

                    previous = entry;
                    entry = entry->next;
                } while (entry != end);
            }
        }
    }
}
}   // namespace ns_TESNPC_ClearUniqueActor

// @f4 0x1405b4000
namespace ns_TESNPC_GetUniqueActor {
// src: RTTI (class key)
class Actor;
// src: RTTI (class key)
class TESNPC;

// A lock that many readers or one writer can hold.  src: modding community (Buffout 4 PDB)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForRead  // src: modding community (Buffout 4 PDB)
    void LockForRead();
    // BSReadWriteLock::UnlockRead  // src: modding community (Buffout 4 PDB)
    void UnlockRead();

    uint32_t writerThread;
    long lockCount;
};

// Holds a read lock for its lifetime.  src: modding community (Buffout 4 PDB)
struct BSAutoReadLock {
    explicit BSAutoReadLock(BSReadWriteLock& lock) : lock(lock) { lock.LockForRead(); }
    ~BSAutoReadLock() { lock.UnlockRead(); }

    BSReadWriteLock& lock;
};

// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the unique-actor hash table.  src: reasoned (key, value, next: 24 bytes)
struct UniqueActorEntry {
    const TESNPC* key;
    Actor* value;
    UniqueActorEntry* next;
};

// A hash table from actor base to its unique actor.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct UniqueActorMap {
    UniqueActorEntry* Find(const TESNPC* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        UniqueActorEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    UniqueActorEntry* sentinel;
    uint64_t pad20;
    UniqueActorEntry* entries;
};

// The actor of each unique actor base.  src: reasoned (read by GetUniqueActor)
extern UniqueActorMap UniqueActorMap_2;
// The lock of the unique actor table.  src: reasoned (held while they are read)
extern BSReadWriteLock UniqueActorLock;

// An actor base.  src: RTTI
class TESNPC {
public:
    static Actor* GetUniqueActor(TESNPC* npc);
};

// The one actor made from a unique actor base, or none.  src: modding community (Buffout 4 PDB)
Actor* TESNPC::GetUniqueActor(TESNPC* npc)
{
    Actor* result = 0;
    if (npc) {
        BSAutoReadLock locker(UniqueActorLock);
        UniqueActorEntry* entry = UniqueActorMap_2.Find(npc);
        if (entry) {
            result = entry->value;
        }
    }
    return result;
}
}   // namespace ns_TESNPC_GetUniqueActor

// @f4 0x1405b52e0
namespace ns_TESNPC_AddHeadPart {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class BGSHeadPart;

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown_Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown_Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSHeadPart**>(data);
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSHeadPart**>(data) + size;
        }
        return last;
    }
};

// The sex of a character.  src: PC_PDB_2019 SEX
enum SEX {
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// Whether a head part type allows only one part per character.  src: PC_PDB_2019
bool IsSelectedValue(int aiValue);

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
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
    char cFlags;
    int eType;
    Unknown_HeapArray ExtraParts;
};

// A race.  src: PC_PDB_2019 TESRace
class TESRace {
public:
    bool GetHasDefaultHeadPart(SEX aeSex, BGSHeadPart* apPart);
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    bool AddHeadPart(BGSHeadPart* apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts);
    SEX GetSex();
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    TESRace* pFormRace;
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
    uint64_t unk220;
    uint64_t unk228;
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
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Adds a head part (and, when asked, its extra parts) to the character's head parts.  src: PC_PDB_2019 0x1405b52e0
bool TESNPC::AddHeadPart(BGSHeadPart* apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts)
{
    if (apPart) {
        if (abIgnoreIfRaceDefault) {
            TESRace* pRace = pFormRace;
            if (pRace->GetHasDefaultHeadPart(GetSex(), apPart)) {
                return false;
            }
        }
        if (abAddExtraParts) {
            for (BGSHeadPart** it = apPart->ExtraParts.begin(), **last = apPart->ExtraParts.end(); it != last; ++it) {
                AddHeadPart(*it, true, false, true);
            }
        }
        Unknown_Array temparray(uiNumHeadParts + 1);
        temparray.Add(apPart);
        for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
            if (!abEnsureUnique || !IsSelectedValue(apPart->eType) || pHeadPartsA[i]->eType != apPart->eType) {
                BGSHeadPart* const& item = pHeadPartsA[i];
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
                functor.allocator = &temparray;
                uint32_t index = temparray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), temparray.uiAllocSize, sizeof(BGSHeadPart*));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (index != (uint32_t)-1) {
                    BGSHeadPart** slot = temparray.Data() + index;
                    if (slot) {
                        *slot = item;
                    }
                }
            }
        }
        ClearHeadParts();
        if (temparray.size) {
            unsigned int count = uiNumHeadParts;
            CopyHeadPartsFrom(temparray.Data(), temparray.size, pHeadPartsA, count);
            uiNumHeadParts = static_cast<unsigned char>(count);
        }
        return true;
    }
    return false;
}
}   // namespace ns_TESNPC_AddHeadPart

// @f4 0x1405b5560
namespace ns_TESNPC_RemoveHeadPart {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

class BGSHeadPart;

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    explicit Unknown_Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown_Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<BGSHeadPart**>(data);
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<BGSHeadPart**>(data) + size;
        }
        return last;
    }
};

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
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
    Unknown_HeapArray ExtraParts;
};

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    void RemoveHeadPart(BGSHeadPart* apHeadPart, bool abRemoveExtraParts);
    void ClearHeadParts();
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk198;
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
    uint64_t unk220;
    uint64_t unk228;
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
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Removes a head part (and, when asked, its extra parts) from the character's head parts.  src: PC_PDB_2019 0x1405b5560
void TESNPC::RemoveHeadPart(BGSHeadPart* apHeadPart, bool abRemoveExtraParts)
{
    if (apHeadPart) {
        if (abRemoveExtraParts) {
            for (BGSHeadPart** it = apHeadPart->ExtraParts.begin(), **last = apHeadPart->ExtraParts.end(); it != last; ++it) {
                RemoveHeadPart(*it, true);
            }
        }
        Unknown_Array temparray(uiNumHeadParts);
        for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
            if (apHeadPart != pHeadPartsA[i]) {
                temparray.Add(pHeadPartsA[i]);
            }
        }
        if (temparray.size != uiNumHeadParts) {
            ClearHeadParts();
            if (temparray.size) {
                unsigned int count = uiNumHeadParts;
                CopyHeadPartsFrom(temparray.Data(), temparray.size, pHeadPartsA, count);
                uiNumHeadParts = static_cast<unsigned char>(count);
            }
        }
    }
}
}   // namespace ns_TESNPC_RemoveHeadPart

// @f4 0x1405b81b0
namespace ns_TESNPC_CopyFromTemplateForms {
class BaseFormComponent;
class TESForm;
class TESActorBase;
class TESNPC;
class TESRace;
class TESClass;
class TESCombatStyle;
class TESFaction;
class TESFurniture;
class TESLevItem;
class TESObjectARMO;
class BGSVoiceType;
class BGSAttackDataMap;
class BGSOutfit;
class BGSListForm;
struct NPCHeadData;

// Component and form layout from their constructors and secondary vtables.
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm* owner);
    virtual void CopyComponent(BaseFormComponent* source);
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
};

class BSFixedStringCS {
public:
    BSFixedStringCS& operator=(const BSFixedStringCS& source);

private:
    const char* text;
};

class CreatureSounds {
public:
    void Copy(CreatureSounds* source);
};

class BGSSoundTagComponent : public BaseFormComponent {};

namespace BGSMod {
namespace Template {
class Items : public BaseFormComponent {
    uint8_t itemArray[0x18];
};
}
}

class TESForm {
public:
    struct VTable {
        uintptr_t beforeAddChange[0x68 / 8];
        bool (*AddChange)(TESForm*, int32_t);
        uintptr_t beforeObjectTemplateItems[(0x220 - 0x70) / 8];
        BGSMod::Template::Items* (*GetObjectTemplateItems)(TESForm*);
        uintptr_t beforeSoundTag[1];
        BGSSoundTagComponent* (*GetSoundTag)(TESForm*);
        uintptr_t beforeAutoCalc[(0x260 - 0x238) / 8];
        bool (*GetAutoCalc)(TESForm*);
        void (*SetAutoCalc)(TESForm*, bool);
        uintptr_t beforeCombatStyle[(0x340 - 0x270) / 8];
        TESCombatStyle* (*GetCombatStyle)(TESForm*);
        void (*SetCombatStyle)(TESForm*, TESCombatStyle*);
    };

    const VTable* Virtuals() const { return *reinterpret_cast<const VTable* const*>(this); }
    virtual ~TESForm();

    uint64_t sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFlags;
    uint8_t formType;
    uint8_t field1B[5];
};

class TESBoundObject : public TESForm {
public:
    void CopyBoundData(TESBoundObject* source);

    int16_t bounds[2][3];
    BGSMod::Template::Items objectTemplate;
    uint8_t previewTransform[0x10];
    BGSSoundTagComponent soundTag;
};

class TESBoundAnimObject : public TESBoundObject {};

void SetFormComponentWord7(void* data, uint16_t value);
void SetFormComponentWord8(void* data, uint16_t value);
void SetFormComponentWord9(void* data, uint16_t value);
void SetFormComponentWord10(void* data, uint16_t value);

class TESActorBaseData : public BaseFormComponent {
public:
    enum TEMPLATE_USE_FLAG {
        kTraits,
        kStats,
        kFactions,
        kSpellList,
        kAIData,
        kAIPackages,
        kModelAnimation,
        kBaseData,
        kInventory,
        kScript,
        kDefaultPackageList,
        kAttackData,
        kKeywords,
        kTemplateUseFlagCount
    };

    virtual void CopyFromTemplateForms(TESActorBase** templates);
    bool GetUsesTemplate() const;
    bool QCopiedTemplate();
    void SetCopiedTemplate(bool copied);
    bool GetTemplateUseFlag(TEMPLATE_USE_FLAG flag) const;
    static TESForm* GetLeveledTemplateForFlagInHierarchy(TESActorBase* actor, TEMPLATE_USE_FLAG flag);
    void SetTemplateForm(TESForm* form, TEMPLATE_USE_FLAG flag);
    void SetVoiceType(BGSVoiceType* voice);
    void SetFlags(int32_t flags);
    void SetFlagBit(int32_t flag, bool value, bool notify);
    void SetXPValueOffset(int16_t offset);
    void SetLevel(uint16_t value) { SetFormComponentWord7(this, value); }
    void SetCalcLevelMin(uint16_t value) { SetFormComponentWord8(this, value); }
    void SetCalcLevelMax(uint16_t value) { SetFormComponentWord9(this, value); }
    TESActorBaseData& GetActorBaseData() { return *this; }

    uint32_t actorFlags;
    int16_t xpValueOffset;
    uint16_t level;
    uint16_t calcLevelMin;
    uint16_t calcLevelMax;
    uint16_t dispositionBase;
    uint16_t templateUseFlags;
    uint16_t bleedoutOverride;
    uint8_t beforeDeathItem[6];
    TESLevItem* deathItem;
    BGSVoiceType* voiceType;
    uint8_t remainingActorData[0x38];

protected:
    bool HasCreatureSounds() const { return (actorFlags >> 8) & 1; }
    bool UsesPlayerLevel() const { return (actorFlags >> 7) & 1; }
    void CopyFactions(const TESActorBaseData& source);
};

class TESContainer : public BaseFormComponent { uint8_t items[0x10]; };
class TESSpellList : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t spellData;
};
class TESAIForm : public BaseFormComponent {
public:
    void CopyAIData(TESAIForm* source);
    void CopyAIPackageList(TESAIForm* source);
    uint8_t aiAndPackageData[0x20];
};
class TESFullName : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    BSFixedStringCS fullName;
};
class ActorValueOwner { public: virtual ~ActorValueOwner(); };
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t destructionData;
};
class BGSSkinForm : public BaseFormComponent { public: TESObjectARMO* skin; };
class IKeywordFormBase { public: virtual ~IKeywordFormBase(); };
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t keywords[0x10];
};
class BGSAttackDataForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    void SetAttackDataMap(BGSAttackDataMap* map);
    BGSAttackDataMap* attackDataMap;
};
class BGSPerkRankArray : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t perks[0x10];
};
class BGSPropertySheet : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source, TESForm* owner);
    uint64_t properties;
};

class TESActorBase : public TESBoundAnimObject,
                     public TESActorBaseData,
                     public TESContainer,
                     public TESSpellList,
                     public TESAIForm,
                     public TESFullName,
                     public ActorValueOwner,
                     public BGSDestructibleObjectForm,
                     public BGSSkinForm,
                     public BGSKeywordForm,
                     public BGSAttackDataForm,
                     public BGSPerkRankArray,
                     public BGSPropertySheet {};

class TESRace : public TESForm {
public:
    uint8_t beforeAttackData[0x78];
    BGSAttackDataForm attackData;
};

class TESRaceForm : public BaseFormComponent { public: TESRace* race; };
class BGSOverridePackCollection : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint8_t overridePackages[0x30];
};
class BGSForcedLocRefType : public BaseFormComponent { uint64_t forcedLocRefType; };
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    virtual void CopyComponent(BaseFormComponent* source);
    uint64_t terminal;
};
class MenuOpenCloseEvent;
template <class Event> class BSTEventSource;
template <class Event> class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual uint32_t ProcessEvent(const Event&, BSTEventSource<Event>*);
};

class BGSAttachParentArray : public BaseFormComponent {
    uint8_t attachKeywords[0x10];
};

class TESNPC : public TESActorBase,
               public TESRaceForm,
               public BGSOverridePackCollection,
               public BGSForcedLocRefType,
               public BGSNativeTerminalForm,
               public BSTEventSink<MenuOpenCloseEvent> {
public:
    virtual void CopyFromTemplateForms(TESActorBase** templates);
    void UpdateAttachPointsFromRace(TESRace* oldRace);
    void CopyHeadData(const TESNPC* source, bool copyMorphs);
    void AutoCalcSkillsAttributes();
    TESClass* GetClass() const { return npcClass; }
    void SetClass(TESClass* value)
    {
        npcClass = value;
        Virtuals()->AddChange(this, 0x400);
    }

    BGSAttachParentArray attachParents;
    uint32_t npcData;
    uint16_t npcValue;
    uint8_t inventoryFlags;
    TESClass* npcClass;
    NPCHeadData* headData;
    BGSListForm* aiPackageList;
    TESCombatStyle* combatStyle;
    uint8_t faceData[0x18];
    NiPoint3 weight;
    float heightMin;
    float heightMax;
    union {
        CreatureSounds* creatureSounds;
        TESNPC* soundCreature;
    };
    BSFixedStringCS shortName;
    TESObjectARMO* farSkin;
    TESFurniture* furniture;
    BGSOutfit* defaultOutfit;
    BGSOutfit* sleepingOutfit;
    BGSListForm* defaultPackList;
    TESFaction* crimeFaction;
    uint8_t headPartData[0x19];
    uint8_t traitFlags;

private:
    static void CopyTemplateSkin(TESActorBaseData& data, TESObjectARMO*& skin,
                                 TESObjectARMO*& farSkin, uint16_t& npcValue, const TESNPC& source)
    {
        TESObjectARMO* templateSkin = source.skin;
        const uint16_t disposition = data.dispositionBase;
        skin = templateSkin;
        farSkin = source.farSkin;
        npcValue = source.npcValue;
        SetFormComponentWord10(&data, disposition);
    }

    void RecalculateSkillsIfReady()
    {
        if (Virtuals()->GetAutoCalc(this) && race && GetClass()) {
            if (Virtuals()->GetAutoCalc(this)) {
                AutoCalcSkillsAttributes();
            }
            Virtuals()->AddChange(this, 0x208);
        }
    }

    void SetSoundCreature(TESNPC* source);
    CreatureSounds* GetOrCreateCreatureSounds();
};

struct NPCTemplateResolver {
    TESNPC* npc;
    TESNPC*& source;
    TESActorBase**& templates;

    // Selects the template for the requested flag and resolves its own template if needed.
    TESNPC* lambda_7de9b697_operator_call(TESActorBaseData::TEMPLATE_USE_FLAG flag);
};

namespace TESObjectREFR_Events {
void SendResolveNPCTemplatesEvent(uint32_t formID);
}

extern "C" BaseFormComponent* TESForm_GetFormComponent_TESForm_2(TESForm* form, uint32_t componentType);
extern void* GetInitializedRegistryObject25();
extern "C" __declspec(thread) uint32_t etMemContextS_2;  // Current heap context.

class ScopedNPCHeapContext {
public:
    ScopedNPCHeapContext() : previous(etMemContextS_2) { etMemContextS_2 = 0x62; }
    ~ScopedNPCHeapContext() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

// src: PC_PDB_2019 0x1405b81b0
void TESNPC::CopyFromTemplateForms(TESActorBase** templates)
{
    ScopedNPCHeapContext heapContext;
    if ((!GetUsesTemplate() && !templates) || QCopiedTemplate()) {
        return;
    }

    TESObjectREFR_Events::SendResolveNPCTemplatesEvent(formID);
    TESNPC* source = 0;
    NPCTemplateResolver resolve = {this, source, templates};

    if ((source = resolve.lambda_7de9b697_operator_call(kInventory)) && GetTemplateUseFlag(kInventory)) {
        const uint32_t containerComponent = 'TNCC';
        BaseFormComponent* container = TESForm_GetFormComponent_TESForm_2(this, containerComponent);
        BaseFormComponent* sourceContainer = TESForm_GetFormComponent_TESForm_2(source, containerComponent);
        container->CopyComponent(sourceContainer);
        furniture = source->furniture;
        defaultOutfit = source->defaultOutfit;
        sleepingOutfit = source->sleepingOutfit;
        inventoryFlags = source->inventoryFlags;
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kBaseData)) && GetTemplateUseFlag(kBaseData)) {
        TESFullName::CopyComponent(static_cast<TESFullName*>(source));
        shortName = source->shortName;
        SetFlags(actorFlags ^ ((source->actorFlags ^ actorFlags) & 0x90284a));
        BGSNativeTerminalForm::CopyComponent(static_cast<BGSNativeTerminalForm*>(source));
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kTraits)) && GetTemplateUseFlag(kTraits)) {
        deathItem = source->deathItem;
        SetVoiceType(source->voiceType);
        SetFlagBit(1, (source->actorFlags >> 0) & 1, true);
        SetFlagBit(0x80000, (source->actorFlags >> 19) & 1, true);

        TESRace* oldRace = race;
        race = source->race;
        if (oldRace != race && oldRace && oldRace->attackData.attackDataMap == attackDataMap) {
            SetAttackDataMap(race->attackData.attackDataMap);
        }
        UpdateAttachPointsFromRace(oldRace);

        heightMin = source->heightMin;
        heightMax = source->heightMax;
        weight = source->weight;
        CopyTemplateSkin(GetActorBaseData(), skin, farSkin, npcValue, *source);
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(source));

        if (source->HasCreatureSounds() && source->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(source->HasCreatureSounds() ? source->creatureSounds : nullptr);
        } else {
            SetSoundCreature(source->HasCreatureSounds() ? 0 : source->soundCreature);
        }

        traitFlags = source->traitFlags;
        soundTag.CopyComponent(source->Virtuals()->GetSoundTag(source), this);
        CopyBoundData(source);
        CopyHeadData(source, true);
        attachParents.CopyComponent(&source->attachParents, this);
        objectTemplate.CopyComponent(source->Virtuals()->GetObjectTemplateItems(source), this);
    }

    if (!creatureSounds) {
        if (source->HasCreatureSounds() && source->creatureSounds) {
            CreatureSounds* sounds = GetOrCreateCreatureSounds();
            sounds->Copy(source->HasCreatureSounds() ? source->creatureSounds : nullptr);
        } else {
            SetSoundCreature(source->HasCreatureSounds() ? 0 : source->soundCreature);
        }
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kKeywords)) && GetTemplateUseFlag(kKeywords)) {
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(source));
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kStats)) && GetTemplateUseFlag(kStats)) {
        SetClass(source->GetClass());
        SetLevel(source->level);
        SetFlagBit(0x80, (source->actorFlags >> 7) & 1, true);
        SetCalcLevelMin(source->calcLevelMin);
        SetCalcLevelMax(source->calcLevelMax);
        SetXPValueOffset(source->xpValueOffset);
        BGSPropertySheet::CopyComponent(static_cast<BGSPropertySheet*>(source), this);
        if (UsesPlayerLevel()) {
            Virtuals()->SetAutoCalc(this, true);
        } else {
            Virtuals()->SetAutoCalc(this, source->Virtuals()->GetAutoCalc(source));
        }
        SetFlagBit(0x40000, (source->actorFlags >> 18) & 1, true);
        bleedoutOverride = source->bleedoutOverride;
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kFactions)) && GetTemplateUseFlag(kFactions)) {
        CopyFactions(*source);
        crimeFaction = source->crimeFaction;
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kSpellList)) && GetTemplateUseFlag(kSpellList)) {
        TESSpellList::CopyComponent(static_cast<TESSpellList*>(source));
        BGSPerkRankArray::CopyComponent(static_cast<BGSPerkRankArray*>(source));
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kAIData)) && GetTemplateUseFlag(kAIData)) {
        CopyAIData(source);
        Virtuals()->SetCombatStyle(this, source->Virtuals()->GetCombatStyle(source));
        aiPackageList = source->aiPackageList;
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kAIPackages)) && GetTemplateUseFlag(kAIPackages)) {
        CopyAIPackageList(source);
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kDefaultPackageList)) && GetTemplateUseFlag(kDefaultPackageList)) {
        defaultPackList = source->defaultPackList;
        BGSOverridePackCollection::CopyComponent(&static_cast<BGSOverridePackCollection&>(*source));
    }

    if ((source = resolve.lambda_7de9b697_operator_call(kAttackData)) && GetTemplateUseFlag(kAttackData)) {
        if (source->attackDataMap != source->race->attackData.attackDataMap) {
            BGSAttackDataForm::CopyComponent(&static_cast<BGSAttackDataForm&>(*source));
        } else {
            SetAttackDataMap(source->attackDataMap);
        }
    }
    if (!attackDataMap) {
        SetAttackDataMap(race->attackData.attackDataMap);
    }

    RecalculateSkillsIfReady();

    for (unsigned flagIndex = 0; flagIndex < kTemplateUseFlagCount; ++flagIndex) {
        const TEMPLATE_USE_FLAG flag = static_cast<TEMPLATE_USE_FLAG>(flagIndex);
        if (GetTemplateUseFlag(flag)) {
            if (TESForm* form = GetLeveledTemplateForFlagInHierarchy(this, flag)) {
                SetTemplateForm(form, flag);
            }
        }
    }

    if (!Virtuals()->GetCombatStyle(this)) {
        Virtuals()->SetCombatStyle(this, static_cast<TESCombatStyle*>(GetInitializedRegistryObject25()));
    }
    SetCopiedTemplate(true);
}
}   // namespace ns_TESNPC_CopyFromTemplateForms

// @f4 0x1405b91a0
namespace ns_TESNPC_InitWornObject {
extern const unsigned BGSEquipIndex_DEFAULT;
class BGSEquipIndex {
public:
  unsigned index;
  BGSEquipIndex() : index(BGSEquipIndex_DEFAULT) {}
  BGSEquipIndex(unsigned value) : index(value) {}
};
class BGSEquipSlot;
struct EquipSlotData {
  BGSEquipSlot *slot;
  void *slotData;
};
struct EquipSlots : BSTArrayHeapAllocator, BSTArrayBase {};
class TESForm;
class TBO_InstanceData;
extern BGSEquipSlot *BGSEquipType_GetEquipSlotForForm(TESForm *, const TBO_InstanceData *);
class TESRace {
public:
  char raceData[0x5d8];
  EquipSlots EquipSlotArray;
  BGSEquipIndex GetEquipIndexForForm(TESForm *object,
                                     const TBO_InstanceData *data) const {
    return GetEquipIndex(BGSEquipType_GetEquipSlotForForm(object, data));
  }
  BGSEquipIndex GetEquipIndex(BGSEquipSlot *slot) const {
    unsigned found = ~0u;
    for (unsigned i = 0; i < EquipSlotArray.size && found == ~0u; ++i) {
      if (static_cast<const EquipSlotData *>(EquipSlotArray.data)[i].slot ==
          slot)
        found = i;
    }
    return BGSEquipIndex(found);
  }
};
class TESForm {
public:
  enum { Armor = 29, Light = 34, Weapon = 43, Ammo = 44 };
  char header[0x1a];
  unsigned char cFormType;
};

class TESObjectLIGH : public TESForm {};
class TESObjectWEAP : public TESForm {};
class TESAmmo : public TESForm {};
class BSIntrusiveRefCounted {
public:
  long refCount;
  long DecRef() {
    long remaining = _InterlockedExchangeAdd(&refCount, -1) - 1;
    return remaining;
  }
};
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
  virtual ~TBO_InstanceData();
};
class TESObjectARMO : public TESForm {
public:
  class InstanceData : public TBO_InstanceData {
  public:
    char properties[0x46];
    unsigned short usIndex;
  };
  char armorComponents[0x250 - sizeof(TESForm)];
  InstanceData data;
};
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Release(T *ptr) {
    if (!ptr->DecRef())
      delete ptr;
  }
};
template <class T, class Policy> class BSTSmartPointer {
public:
  T *pointer;
  ~BSTSmartPointer() {
    T *old = pointer;
    if (old)
      Policy::Release(old);
  }
  operator T *() const { return pointer; }
};
class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData, BSTSmartPointerIntrusiveRefCount>
      spInstanceData;
  BGSObjectInstance(TESForm *, TBO_InstanceData *);
};
template <class T> class BGSObjectInstanceT : public BGSObjectInstance {
public:
  BGSObjectInstanceT(const BGSObjectInstance &source)
      : BGSObjectInstance(source.pObject, source.spInstanceData) {}
};
class BipedAnim;
extern void BipedAnim_SetBipedAmmo(BipedAnim *, TESAmmo *);

extern void BipedAnim_SetBipedWeapon(BipedAnim *,
                          const BGSObjectInstanceT<TESObjectWEAP> &,
                          BGSEquipIndex);
extern void BipedAnim_SetBipedTorch(BipedAnim *, TESObjectLIGH *, BGSEquipIndex);
typedef BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> BipedPtr;
extern void TESObjectARMO_AddToBiped(const BGSObjectInstanceT<TESObjectARMO> &, TESRace *,
                          const BipedPtr &, int, unsigned short);

class TESNPC {
public:
  char actorBaseState[0x70];
  unsigned actorFlags;
  char npcState[0x144];
  TESRace *race;
  bool InitWornObject(const BipedPtr &aspBipedAnim,
                      const BGSObjectInstance &arObject);
};

// src: PC_PDB_2019 0x1405b91a0
bool TESNPC::InitWornObject(const BipedPtr &aspBipedAnim,
                            const BGSObjectInstance &arObject) {
  bool initialized = false;
  if (arObject.pObject) {
    switch (arObject.pObject->cFormType) {
    case TESForm::Armor: {
      BGSObjectInstanceT<TESObjectARMO> armor(arObject);
      unsigned short index =
          armor.spInstanceData
              ? static_cast<TESObjectARMO::InstanceData *>(
                    armor.spInstanceData.pointer)
                    ->usIndex
              : static_cast<TESObjectARMO *>(armor.pObject)->data.usIndex;
      TESObjectARMO_AddToBiped(armor, race, aspBipedAnim, actorFlags & 1, index);
      initialized = true;
      break;
    }
    case TESForm::Light: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      BipedAnim_SetBipedTorch(aspBipedAnim.pointer,
                    static_cast<TESObjectLIGH *>(arObject.pObject), index);
      initialized = true;
      break;
    }
    case TESForm::Weapon: {
      BGSEquipIndex index =
          race ? race->GetEquipIndexForForm(arObject.pObject,
                                            arObject.spInstanceData)
               : BGSEquipIndex();
      BipedAnim_SetBipedWeapon(aspBipedAnim.pointer,
                    BGSObjectInstanceT<TESObjectWEAP>(arObject), index);
      initialized = true;
      break;
    }
    case TESForm::Ammo:
      BipedAnim_SetBipedAmmo(aspBipedAnim.pointer,
                    static_cast<TESAmmo *>(arObject.pObject));
      initialized = true;
      break;
    }
  }
  return initialized;
}
}   // namespace ns_TESNPC_InitWornObject

// @f4 0x1405b9b30
namespace ns_TESNPC_AddUniqueHeadType {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 BSScrapArrayAllocator
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase and BSTArrayBase::InitialReserve.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const Unknown_Functor& functor, uint32_t count, uint32_t itemSize);

// The engine's memory manager.  src: f4decomp_symbols.json
class MemoryManager {
public:
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void GlobalFree(void* apMemory);
};

// The memory manager and its init state.  src: f4decomp_symbols.json
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void MemoryManager::GlobalFree(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
}

class BGSHeadPart;

namespace BSContainer {
    // What a ForEach functor tells the loop.  src: PC_PDB_2019 BSContainer::ForEachResult
    enum ForEachResult {
        Stop = 0,
        Continue = 1
    };
}

// A BSTArray of head parts on the scrap heap.  src: PC_PDB_2019 (BSScrapArray layout)
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Array()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    explicit Unknown_Array(uint32_t count)
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, functor, count, sizeof(BGSHeadPart*));
    }
    ~Unknown_Array()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(pBuffer); }

    void Add(BGSHeadPart* const& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(BGSHeadPart*));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            BGSHeadPart** slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BGSHeadPart** begin() const
    {
        BGSHeadPart** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = Data();
        }
        return first;
    }
    BGSHeadPart** end() const
    {
        BGSHeadPart** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return last;
    }

    template <class F>
    void ForEach(const F& functor) const
    {
        for (BGSHeadPart** it = begin(), **last = end(); it != last; ++it) {
            if (functor(*it) != BSContainer::Continue) {
                break;
            }
        }
    }
};

// A BSTArray of head parts on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    BGSHeadPart** Data() const { return static_cast<BGSHeadPart**>(data); }

    uint32_t GetItemIndex(BGSHeadPart* const& item) const
    {
        uint32_t index = 0xffffffff;
        for (int32_t i = 0; static_cast<uint32_t>(i) < size && index == 0xffffffff; ++i) {
            if (Data()[i] == item) {
                index = i;
            }
        }
        return index;
    }
};

// A head part.  src: PC_PDB_2019 BGSHeadPart
class BGSHeadPart {
public:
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
    uint8_t cFlags;
    uint32_t eType;
    Unknown_HeapArray ExtraParts;
};

namespace TESNPCHelper {
    // Flattens head parts into one array.  src: PC_PDB_2019 TESNPCHelper::MergeHeadPartsFunctor
    struct MergeHeadPartsFunctor {
        MergeHeadPartsFunctor(Unknown_Array& arHeadPartA, uint32_t& aruiUsedFlags) : pHeadPartA(&arHeadPartA), puiUsedFlags(&aruiUsedFlags) {}

        BSContainer::ForEachResult operator()(BGSHeadPart* apHeadPart) const;

        Unknown_Array* pHeadPartA;
        uint32_t* puiUsedFlags;
    };
}

// A non-player character.  src: PC_PDB_2019 TESNPC
class TESNPC {
public:
    void AddUniqueHeadType(BGSHeadPart* apHeadPart);
    void CopyHeadPartsFrom(BGSHeadPart* const* apHeadParts, unsigned int auiCount, BGSHeadPart**& arpHeadParts, unsigned int& aruiCount);

    // Frees an array of head parts; returns the count left.
    static unsigned int FreeHeadParts(BGSHeadPart**& arpHeadParts, unsigned int auiCount)
    {
        if (arpHeadParts) {
            MemoryManager::GlobalFree(arpHeadParts);
            arpHeadParts = nullptr;
            auiCount = 0;
        }
        return auiCount;
    }

    // Frees the head parts.  src: f4decomp_symbols.json (TESNPC::ClearHeadParts)
    void ClearHeadParts()
    {
        uiNumHeadParts = static_cast<unsigned char>(FreeHeadParts(pHeadPartsA, uiNumHeadParts));
    }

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
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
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
    uint64_t unk198;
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
    uint64_t unk220;
    uint64_t unk228;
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
    BGSHeadPart** pHeadPartsA;
    void* pMorphRegionSliderValuesA;
    void* pFacialBoneRegionSliderValues;
    unsigned char uiNumHeadParts;
};

// Adds a head part, replacing the one of the same type and its extra parts, then rebuilds the merged head part list.
// src: PC_PDB_2019 0x1405b9b30
void TESNPC::AddUniqueHeadType(BGSHeadPart* apHeadPart)
{
    BGSHeadPart* existing = nullptr;
    for (uint32_t i = 0; existing == nullptr && i < uiNumHeadParts; ++i) {
        BGSHeadPart* headPart = pHeadPartsA[i];
        if (headPart && apHeadPart->eType == headPart->eType) {
            existing = headPart;
        }
    }

    Unknown_Array temparray(uiNumHeadParts);
    for (uint32_t i = 0; i < uiNumHeadParts; ++i) {
        if (existing) {
            if (existing == pHeadPartsA[i] || existing->ExtraParts.GetItemIndex(pHeadPartsA[i]) != 0xffffffff) {
                continue;
            }
        }
        temparray.Add(pHeadPartsA[i]);
    }
    temparray.Add(apHeadPart);

    uint32_t uiusedFlags = 0;
    Unknown_Array flattenedHeadPartsA;
    temparray.ForEach(TESNPCHelper::MergeHeadPartsFunctor(flattenedHeadPartsA, uiusedFlags));

    ClearHeadParts();
    if (flattenedHeadPartsA.size) {
        unsigned int count = uiNumHeadParts;
        CopyHeadPartsFrom(flattenedHeadPartsA.Data(), flattenedHeadPartsA.size, pHeadPartsA, count);
        uiNumHeadParts = static_cast<unsigned char>(count);
    }
}
}   // namespace ns_TESNPC_AddUniqueHeadType

// @f4 0x1405ba2e0
namespace ns_TESNPC_ReplaceInvalidFacePresets {
class TESNPC;
class TESRace;
class ScrapHeap;
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void*, bool aligned);

protected:
    static void UpdateInitState(char* storage, unsigned* initializationState);
};

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy;

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

template <class Entry>
struct BSTScatterTableHeapAllocator;

template <class Key, class Value, class Storage, class Hash, class Allocator, unsigned Alignment>
struct BSTScatterTableTraits;

template <class Traits>
struct BSTScatterTableBase {
protected:
    ~BSTScatterTableBase();

private:
    unsigned char unmodeledScatterState[0x28];
};

typedef BSTScatterTableDefaultKVStorage FacePresetStorage;
typedef BSTScatterTableEntry<unsigned, float, FacePresetStorage> FacePresetEntry;
typedef BSTScatterTableTraits<unsigned, float, FacePresetStorage, BSTScatterTableDefaultHashPolicy<unsigned>,
                              BSTScatterTableHeapAllocator<FacePresetEntry>, 8> FacePresetTraits;

struct BSTObjectArenaScrapAllocBase {
    BSTObjectArenaScrapAllocBase();
    ~BSTObjectArenaScrapAllocBase();

private:
    ScrapHeap* heap;
};

struct BSTObjectArenaScrapAlloc : BSTObjectArenaScrapAllocBase {
    void* Allocate(unsigned bytes) const;
};

class BGSCharacterMorph {
public:
    struct Group;
};

template <class Key, class Value, class Entry, class Allocator, unsigned NodeSize, unsigned Flags>
class BSTBTreePolicy : private Allocator {
    enum { kEntriesPerNode = 6 };

public:
    BSTBTreePolicy() : entriesUsed(0), capacity(kEntriesPerNode), root(nullptr), freeNodes(nullptr) {
        Node* node = new (this->Allocate(NodeSize)) Node;
        node->size = 0;
        node->children[0] = nullptr;
        root = node;
    }
    ~BSTBTreePolicy();

private:
    struct Node {
        Entry entries[kEntriesPerNode];
        Node* children[kEntriesPerNode + 1];
        unsigned size;
    };

    unsigned entriesUsed;
    unsigned capacity;
    Node* root;
    Node* freeNodes;
};

template <class T>
class BSTScrapSet {
public:
    struct Entry {
        T value;
    };

private:
    BSTBTreePolicy<T, T, Entry, BSTObjectArenaScrapAlloc, 128, 0> tree;
};

typedef BSTScrapSet<const BGSCharacterMorph::Group*> UsedMorphGroups;

enum SEX : int;

class BitFlags32 {
public:
    bool Test(unsigned bit) const { return (static_cast<unsigned char>(bits >> bit) & 1u) != 0; }

private:
    unsigned bits;
};

class TESRace {
public:
    unsigned char unmodeledRaceData[0x1a0];
    enum { kFaceGenHeadBit = 1 };
    BitFlags32 raceFlags;
};

struct ReplaceFacePresetsVisitor {
    TESRace** race;
    SEX* sex;
    bool* useDefaultPresets;
    UsedMorphGroups* usedGroups;
    TESNPC* actor;
};

struct Table : BSTScatterTableBase<FacePresetTraits> {
    // The table traversal takes the visitor state as an opaque pointer.
    void ForEachRemovable(void* visitor);
    void ForEachRemovable(TESNPC* actor, TESRace*& race, SEX& sex, bool& useDefaultPresets,
                         UsedMorphGroups& usedGroups);
};

struct FacePresetData {
    unsigned char unmodeledMorphData[8];
    Table presets;

    static void operator delete(void* data) { MemoryManager::GetSingleton().Deallocate(data, false); }
};

inline void Table::ForEachRemovable(TESNPC* actor, TESRace*& race, SEX& sex, bool& useDefaultPresets,
                                           UsedMorphGroups& usedGroups) {
    ReplaceFacePresetsVisitor visitor = {&race, &sex, &useDefaultPresets, &usedGroups, actor};
    ForEachRemovable(&visitor);
}

class TESNPC {
public:
    SEX GetSex();
    void ReplaceInvalidFacePresets(bool useDefaultPresets);

private:
    unsigned char unmodeledActorData[0x1b8];
    TESRace* race;
    unsigned char unmodeledCustomizationData[0x138];
    FacePresetData* facePresetData;
};

// src: PC_PDB_2019 0x1405ba2e0
void TESNPC::ReplaceInvalidFacePresets(bool useDefaultPresets) {
    if (!facePresetData) {
        return;
    }

    TESRace* currentRace = race;
    if (!currentRace) {
        return;
    }

    if (currentRace->raceFlags.Test(TESRace::kFaceGenHeadBit)) {
        SEX sex = GetSex();
        UsedMorphGroups usedGroups;
        facePresetData->presets.ForEachRemovable(this, currentRace, sex, useDefaultPresets, usedGroups);
        return;
    }

    delete facePresetData;
    facePresetData = nullptr;
}
}   // namespace ns_TESNPC_ReplaceInvalidFacePresets

// @f4 0x1405c0390
namespace ns_TESNPC_SetAlternateHeadPartList {
class BGSHeadPart;
class TESNPC {
public:
  static void SetAlternateHeadPartList(const TESNPC *apNPC,
                                       BGSHeadPart **apList, unsigned auiCount);
};
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct Allocation : BSTArrayHeapAllocator {
  Allocation() { BSTArrayHeapAllocator_ctor(this); }
};
struct Count : BSTArrayBase {
  Count() { BSTArrayBase_ctor(this); }
};
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(MemoryManager *, size_t, unsigned, bool);

struct HeadParts : Allocation, Count {
  static void *operator new(size_t n) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(reinterpret_cast<char *>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, n, 0, false);
  }
};
struct Entry {
  const TESNPC *key;
  HeadParts *value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, unsigned __int64, unsigned);
__declspec(noalias) extern bool BSTScatterTableKernel_SetAt_TESNPC_5(void *, Entry *, unsigned, const TESNPC *const &,
                          HeadParts *const &, void *);
extern void BSTScatterTableBase_Rehash_TESNPC_4(void *);
extern void *BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(HeadParts *, unsigned);
struct HeadPartTable {
  unsigned allocator, capacity;
  struct Availability {
    unsigned freeCount, freeIndex;
  } availability;
  Entry *sentinel;
  void *context;
  Entry *entries;
  static unsigned Hash(const TESNPC *key) {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<unsigned __int64>(key), 0);
    return hash;
  }
  bool Get(const TESNPC *key, HeadParts *&value) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        while (e && e->key != key) {
          e = e->next;
          if (!e)
            break;
          if (e == sentinel) {
            e = 0;
            break;
          }
        }
        found = e;
      }
    }
    bool exists = found != 0;
    if (exists)
      value = found->value;
    return exists;
  }
};
extern HeadPartTable TESNPC_AlternateHeadPartListMap_at_8;
// src: PC_PDB_2019 0x1405c0390
void TESNPC::SetAlternateHeadPartList(const TESNPC *apNPC, BGSHeadPart **apList,
                                      unsigned auiCount) {
  if (!apNPC)
    return;
  const TESNPC *const npc = apNPC;
  HeadPartTable &table = TESNPC_AlternateHeadPartListMap_at_8;
  HeadParts *parray = 0;
  table.Get(npc, parray);
  if (auiCount) {
    if (!parray) {
      parray = new HeadParts;
      HeadParts *value = parray;
      const TESNPC *const &key = apNPC;
      unsigned crc;
      struct NoOpPreviousValueFunctor {
      } previous;
      BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, reinterpret_cast<size_t>(npc), 0);
      unsigned hash = crc;
      while (!BSTScatterTableKernel_SetAt_TESNPC_5(&table, table.entries, hash, key, value, &previous))
        BSTScatterTableBase_Rehash_TESNPC_4(&table);
    } else if (parray->data) {
      parray->Deallocate();
      parray->size = 0;
    }
    for (unsigned i = 0; i < auiCount; ++i, ++apList) {
      struct Functor {
        const void *vtable;
        BSTArrayHeapAllocator *allocator;
      };
      extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[], BSTArrayBase_IAllocatorFunctor_vftable[];
      Functor f = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, parray};
      unsigned slot = parray->AddUninitialized(
          reinterpret_cast<BSTArrayBase::IAllocatorFunctor &>(f),
          parray->capacity, sizeof(*apList));
      f.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
      if (slot != ~0u)
        new (static_cast<BGSHeadPart **>(parray->data) + slot)
            BGSHeadPart *(*apList);
    }
  } else if (parray) {
    unsigned hash = HeadPartTable::Hash(npc);
    if (table.entries) {
      Entry *cursor = table.entries + (hash & (table.capacity - 1));
      if (cursor->next) {
        Entry *previous = 0;
        do {
          if (cursor->key == npc) {
            parray = cursor->value;
            Entry *next = cursor->next;
            if (next == table.sentinel) {
              if (previous)
                previous->next = table.sentinel;
              cursor->next = 0;
            } else {
              cursor->next = 0;
              memcpy_s(cursor, sizeof(*cursor), next, sizeof(*next));
              next->next = 0;
            }
            ++table.availability.freeCount;
            break;
          }
          previous = cursor;
          cursor = cursor->next;
        } while (cursor != table.sentinel);
      }
    }
    if (parray)
      BSTArray_BGSHeadPart_BSTArrayHeapAllocator_scalar_deleting_dtor(parray, 1);
  }
}
}   // namespace ns_TESNPC_SetAlternateHeadPartList

// @f4 0x1405c0fc0
namespace ns_TESNPC_GetOrCreateCreatureSounds {
// src: PC_PDB_2019 0x1405c0fc0
// Returns the NPC's creature sounds, creating an empty set (and marking the NPC as having its own) when needed.

class MemoryManager
{
public:
    void* Allocate(size_t aSize, unsigned int auiAlignment, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, unsigned int* apState);

    friend class CreatureSounds;
};

extern MemoryManager MemoryManager_Instance_cbuffer;   // the engine memory manager
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation state

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* apAllocator);   // BSTArrayHeapAllocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* apBase);                 // BSTArrayBase's constructor

class CreatureSounds
{
public:
    static void* operator new(size_t aSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager::UpdateInitState((char*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer.Allocate(aSize, 0, false);
    }

    CreatureSounds()
    {
        BSTArrayHeapAllocator_ctor(&kSoundsAlloc);
        BSTArrayBase_ctor(&kSoundsBase);
        bInheritedSounds = false;
    }

    BSTArrayHeapAllocator kSoundsAlloc;
    BSTArrayBase kSoundsBase;
    uint32_t pad14;
    bool bInheritedSounds;
};

class TESActorBaseData
{
public:
    void SetFlag(unsigned int auiFlag, bool abSet, bool abChanged);
    bool GetUsesOwnSounds() const { return (iActorBaseFlags >> 8) & 1; }

    void* vtable;
    uint32_t iActorBaseFlags;
};

class TESNPC
{
public:
    CreatureSounds* GetOrCreateCreatureSounds();
    bool HasOwnCreatureSounds() const { return actorData.GetUsesOwnSounds() && pCreatureSounds != 0; }

    uint8_t unk000[0x68];
    TESActorBaseData actorData;
    uint8_t unk078[0x290 - 0x78];
    CreatureSounds* pCreatureSounds;
};

CreatureSounds* TESNPC::GetOrCreateCreatureSounds()
{
    if (!actorData.GetUsesOwnSounds() || !pCreatureSounds)
    {
        actorData.SetFlag(0x100, true, true);
        pCreatureSounds = new CreatureSounds;
    }
    return pCreatureSounds;
}
}   // namespace ns_TESNPC_GetOrCreateCreatureSounds

// @f4 0x1405c20b0
namespace ns_lambda_33965105_operator_call {
// src: symbol map (??0BSFixedString@@QEAA@PEBD@Z)
class BSFixedString
{
public:
    BSFixedString(const char* string) throw();
    ~BSFixedString() throw();

    const char* data;
};

struct Entry
{
    void* vtable;
    BSFixedString name;     // 0x08
    char pad10[0x0c];
    uint32_t type;          // 0x1c
};

extern void* BSTSingletonSDMBase_pinstanceS_24;

Entry* TESRace_GetMorphPreset(void* source);
float TESNPC_GetMorphSliderValue(void* table, uint32_t type);
const char* TESNPC_GetMorphNameForSlider(void* table, uint32_t id, float value);
int BSFixedString_QLength(const BSFixedString* name);
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* manager, void* a, void* b, const BSFixedString* name, float value);

struct Functor
{
    void** source;
    void* table;
    void** first;
    void** second;

    int lambda_33965105_operator_call(uint32_t id, float value);
};

int Functor::lambda_33965105_operator_call(uint32_t id, float value)
{
    Entry* entry = TESRace_GetMorphPreset(*source);
    if (entry) {
        float v = TESNPC_GetMorphSliderValue(table, entry->type);
        BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_24, *first, *second, &entry->name, v);
    } else {
        BSFixedString name(TESNPC_GetMorphNameForSlider(table, id, value));
        if (BSFixedString_QLength(&name))
            BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_24, *first, *second, &name, value < 0.0f ? -value : value);
    }
    return 1;
}
}   // namespace ns_lambda_33965105_operator_call

// @f4 0x1405c63a0
namespace ns_BipedAnim_ForEachBipedObject_lambda_b806f3b0 {
// addr: 0x1405c63a0
// src: public PC_PDB_2019 0x1405c63a0

class NiAVObject_1405c63a0
{
public:
    virtual ~NiAVObject_1405c63a0();
    virtual void DeleteThis();

    void IncRefCount()
    {
        _InterlockedIncrement(&m_uiRefCount);
    }

    void DecRefCount()
    {
        uint32_t uiNewCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiNewCount == 0)
        {
            DeleteThis();
        }
    }

    bool IsCulledFlagSet() const
    {
        return (uiFlags >> 6) & 1;
    }

    volatile long m_uiRefCount; // +0x08
    uint32_t m_uiPad0C;         // +0x0c
    uint32_t uiFlags;           // +0x10
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject) throw() : m_pObject(apObject)
    {
        if (m_pObject)
        {
            m_pObject->IncRefCount();
        }
    }

    ~NiPointer() throw()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BIPOBJECT
{
    char m_pad00[0x18];
    NiAVObject_1405c63a0* pPart;        // +0x18
    char m_pad20[0x10];
    NiAVObject_1405c63a0* pPartClone;   // +0x30
    char m_pad38[0x20];
};

// BSTObjectArena<NiAVObject*, BSTObjectArenaScrapAlloc, 6>::Reserve
void* BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(void* apArena);

struct CollectBipedObjectsFunctor
{
    NiAVObject_1405c63a0** ppTarget;    // +0x00
    NiAVObject_1405c63a0** ppOutMatch;  // +0x08
    void* pArena;                       // +0x10

    void operator()(const BIPOBJECT& arObject) const
    {
        if (!arObject.pPart)
        {
            return;
        }
        NiAVObject_1405c63a0* pTarget = *ppTarget;
        if (pTarget && arObject.pPart == pTarget)
        {
            if (*ppOutMatch == 0)
            {
                *ppOutMatch = arObject.pPartClone;
            }
            return;
        }
        if (arObject.pPart->IsCulledFlagSet())
        {
            return;
        }
        NiPointer<NiAVObject_1405c63a0> spClone(arObject.pPartClone);
        void* pSlot = BSTObjectArena_NiAVObject_BSTObjectArenaScrapAlloc_6_Reserve(pArena);
        if (pSlot)
        {
            *static_cast<NiAVObject_1405c63a0**>(pSlot) = spClone;
        }
    }
};

class BipedAnim
{
public:
    char m_pad00[0x10];
    BIPOBJECT object[44];     // +0x10

    void BipedAnim_ForEachBipedObject_lambda_b806f3b0(const CollectBipedObjectsFunctor& arVisitor) const;
};

void BipedAnim::BipedAnim_ForEachBipedObject_lambda_b806f3b0(const CollectBipedObjectsFunctor& arVisitor) const
{
    for (size_t i = 0; i < 44; ++i)
    {
        arVisitor(object[i]);
    }
}
}   // namespace ns_BipedAnim_ForEachBipedObject_lambda_b806f3b0

// @f4 0x1405c6650
namespace ns_NiNode_ForEachChild_lambda_eff6b177 {
class NiRTTI;
class NiNode;
class NiExtraData;
class BSTriShape;
struct BSTDefaultScatterTable;

namespace BSSkin
{
class Instance;
}

template <class K, class V, class Table>
class BSTHashMap;

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 (NiObject: GetRTTI, the IsNode pair, then the type queries; IsTriShape at slot 10 is a reasoned name)
class NiObject : public NiRefObject
{
public:
    virtual const NiRTTI* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual BSTriShape* IsTriShape();   // slot 10 (+0x50)
};

class NiObjectNET : public NiObject
{
public:
    NiExtraData* GetExtraData(const BSFixedString& akKey) const;
};

class NiAVObject : public NiObjectNET
{
};

// src: PC_PDB_2019 (NiTObjectArray<NiPointer<NiAVObject> > at NiNode +0x120)
template <class T>
class NiTObjectArray
{
public:
    virtual ~NiTObjectArray();

    unsigned short GetSize() const { return m_usSize; }
    const T& GetAt(unsigned int auiIndex) const { return m_pBase[auiIndex]; }

    T* m_pBase;                   // 0x08
    unsigned short m_usMaxSize;   // 0x10
    unsigned short m_usSize;      // 0x12
    unsigned short m_usESize;     // 0x14
    unsigned short m_usGrowBy;    // 0x16
};

class BSGeometry : public NiAVObject
{
public:
    char cPad010[0x130];
    NiPointer<BSSkin::Instance> spSkinInstance;   // 0x140
};

class BSTriShape : public BSGeometry
{
public:
    unsigned short GetNumVertices() const { return usNumVertices; }

    char cPad148[0x1c];
    unsigned short usNumVertices;   // 0x164
};

class BSFaceGenBaseMorphExtraData
{
public:
    void ResetAllBaseVertices(BSTriShape* apGeometry);
};

class TESNPC
{
public:
    static void ScaleSkinBones(BSSkin::Instance* apSkinInstance, const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMap,
                               const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>* apBoneScaleMapPrev, const NiPoint3* apScale);
};

namespace BSGraphics
{
namespace Utility
{
unsigned char* GetCustomizationRemapExtraData(BSTriShape* apGeometry);
bool ApplyExtraDataRemapBones(BSTriShape* apGeometry, bool& abScaleBones);
bool CreateCustomizationRemapData(BSTriShape* apSource, BSTriShape* apSkinned, unsigned char* apRemapData);
void BakeSkinningToSkinnedGeometry(BSTriShape* apSource, BSTriShape* apSkinned, unsigned char* apRemapData);
}
}

extern const BSFixedString BSFaceGenBaseMorphExtraData_sTag;   // the base-morph extra data's name (no map name)

// The closure of the inner lambda (captures the shape and the skinned geometry by reference).
struct lambda_3566300ad7e65a34460ec788c255b07d
{
    lambda_3566300ad7e65a34460ec788c255b07d(BSTriShape*& arpShape, BSTriShape*& arpSkinnedGeometry)
        : rpShape(arpShape), rpSkinnedGeometry(arpSkinnedGeometry)
    {
    }

    BSTriShape*& rpShape;
    BSTriShape*& rpSkinnedGeometry;
};

struct lambda_eff6b177c3625158bbdc37e2ee7911d3;

class NiNode : public NiAVObject
{
public:
    // Calls the functor on every child until it says stop.
    template <class F>
    BSContainer::ForEachResult ForEachChild(const F& aFunctor) const;

    BSContainer::ForEachResult ForEachChild(const lambda_3566300ad7e65a34460ec788c255b07d& aFunctor) const;   // NiNode::ForEachChild<lambda_3566...>

    char cPad010[0x110];
    NiTObjectArray<NiPointer<NiAVObject> > m_kChildren;   // 0x120
};

// The closure of the TESNPC.cpp lambda this visit runs (captures the root node, an unused value and the bone scale map by reference).
struct lambda_eff6b177c3625158bbdc37e2ee7911d3
{
    BSContainer::ForEachResult operator()(NiAVObject* apChild) const
    {
        BSTriShape* pShape = apChild->IsTriShape();
        if (pShape && pShape->spSkinInstance)
        {
            BSTriShape* pSkinnedGeometry = 0;
            // Q14: the root is read into a local here; calling through rpRoot directly loads it after the closure stores.
            NiNode* pRoot = rpRoot;
            pRoot->ForEachChild(lambda_3566300ad7e65a34460ec788c255b07d(pShape, pSkinnedGeometry));
            if (pSkinnedGeometry)
            {
                unsigned char* pRemapData = BSGraphics::Utility::GetCustomizationRemapExtraData(pSkinnedGeometry);
                if (pRemapData)
                {
                    bool bScaleBones = false;
                    if (BSGraphics::Utility::ApplyExtraDataRemapBones(pSkinnedGeometry, bScaleBones))
                    {
                        if (bScaleBones)
                            TESNPC::ScaleSkinBones(pSkinnedGeometry->spSkinInstance, rpBoneScaleMap, 0, 0);
                        BSGraphics::Utility::BakeSkinningToSkinnedGeometry(pShape, pSkinnedGeometry, pRemapData);
                    }
                }
                else
                {
                    MemoryManager::AutoScrapBuffer kBuffer(pShape->GetNumVertices() * 12u, 8);
                    unsigned char* pData = static_cast<unsigned char*>(kBuffer.pPtr);
                    if (BSGraphics::Utility::CreateCustomizationRemapData(pShape, pSkinnedGeometry, pData))
                        BSGraphics::Utility::BakeSkinningToSkinnedGeometry(pShape, pSkinnedGeometry, pData);
                }
            }
            if (pShape)
            {
                BSFaceGenBaseMorphExtraData* pMorphData = reinterpret_cast<BSFaceGenBaseMorphExtraData*>(pShape->GetExtraData(BSFaceGenBaseMorphExtraData_sTag));
                if (pMorphData)
                    pMorphData->ResetAllBaseVertices(pShape);
            }
        }
        return BSContainer::kContinue;
    }

    NiNode*& rpRoot;
    void*& rpCapture08;   // captured by the closure but not read in this body (type unknown)
    const BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable>*& rpBoneScaleMap;
};

template <class F>
BSContainer::ForEachResult NiNode::ForEachChild(const F& aFunctor) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    unsigned int i = 0;
    while (eResult == BSContainer::kContinue && i < m_kChildren.GetSize())
    {
        NiAVObject* pChild = m_kChildren.GetAt(i);
        if (pChild)
            eResult = aFunctor(pChild);
        ++i;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1405c6650
template BSContainer::ForEachResult NiNode::ForEachChild<lambda_eff6b177c3625158bbdc37e2ee7911d3>(
    const lambda_eff6b177c3625158bbdc37e2ee7911d3& aFunctor) const;
}   // namespace ns_NiNode_ForEachChild_lambda_eff6b177

// @f4 0x1405c85a0
namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterMorph_Transform {
// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource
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
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData_void_u_int(SaveSource* a_source, void* a_data, uint32_t a_size);
void BGSCharacterMorph_Transform_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_BGSCharacterMorph_Transform(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSCharacterMorph_Transform_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterMorph_Transform

// @f4 0x1405c8620
namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterTint_Entry {

// Scrap-heap backed temporary buffer: the size is set first, then the storage is allocated.
struct ScrapBuffer
{
    ScrapBuffer(uint32_t a_size) :
        size(a_size)
    {
        BSStreamer_ScrapAllocator_Allocate();
    }
    ~ScrapBuffer() { BSStreamer_ScrapAllocator_Free(); }

    void BSStreamer_ScrapAllocator_Allocate();
    void BSStreamer_ScrapAllocator_Free();

    void* data;      // 00
    uint32_t size;   // 08
};

// Scrap buffer plus a write position and the format version it was filled with.
struct VersionedBuffer
{
    VersionedBuffer(uint32_t a_size) :
        buffer(a_size)
    {}

    ScrapBuffer buffer;   // 00
    void* current;        // 10
    uint16_t version;     // 18
};

struct SaveSource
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
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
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
    uint64_t unk2A0;
    uint64_t unk2A8;
    uint16_t version;    // 2B0
    uint16_t unk2B2;
    uint32_t unk2B4;
    uint32_t dataSize;   // 2B8
};

bool TESFile_GetChunkData_void_u_int(SaveSource* a_source, void* a_data, uint32_t a_size);
void BGSCharacterTint_Entry_LoadFrom(void* a_target, VersionedBuffer* a_buffer);

bool TESFile_GetChunkDataStructStream_BGSCharacterTint_Entry(SaveSource* a_source, void* a_target)
{
    VersionedBuffer buffer(a_source->dataSize);
    buffer.current = buffer.buffer.data;
    buffer.version = a_source->version;
    const bool result = TESFile_GetChunkData_void_u_int(a_source, buffer.buffer.data, buffer.buffer.size);
    if (result) {
        BGSCharacterTint_Entry_LoadFrom(a_target, &buffer);
    }
    return result;
}
}   // namespace ns_TESFile_GetChunkDataStructStream_BGSCharacterTint_Entry

// @f4 0x1405c9620
namespace ns_RemoveAllEqual_TESNPC {
// src: PC_PDB_2019 (BSTArrayIterator<T>: a pointer to the element)
template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apItem) : pItem(apItem) {}
    ~BSTArrayIterator() {}
    bool operator!=(const BSTArrayIterator& arRhs) const { return pItem != arRhs.pItem; }
    BSTArrayIterator& operator++()
    {
        ++pItem;
        return *this;
    }
    T& operator*() const { return *pItem; }

    T* pItem;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    uint32_t QSize() const { return size; }
    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + size); }

    // Empties the array, keeping its block.
    void clear()
    {
        if (Allocator::data)
            size = 0;
    }

    // Removes elements from the index on, moving the ones after them down.
    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (size == auiCount)
            clear();
        else
        {
            MoveItems(Allocator::data, auiIndex, auiIndex + auiCount, size - auiIndex - auiCount, sizeof(T));
            size -= auiCount;
        }
    }

    // Removes the element and returns an iterator to the element now in its place.
    iterator RemoveAt(const iterator& arIter)
    {
        const uint32_t uiIndex = (uint32_t)(arIter.pItem - static_cast<T*>(Allocator::data));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(Allocator::data) + uiIndex);
    }
};

class BGSHeadPart;

// src: PC_PDB_2019 (ArrayEqualFunctor<T, Key>: an element equals the key)
template <class T, class Key>
struct ArrayEqualFunctor
{
    bool operator()(const T& arItem, const Key& arKey) const { return arItem == arKey; }
};

// Removes every element the functor finds equal to the key; returns how many were removed.
// src: PC_PDB_2019 0x1405c9620
template <class T, class Functor, class Allocator, class Key>
unsigned int RemoveAllEqual(BSTArray<T, Allocator>& arArray, const Key& arKey, const Functor& arFunctor)
{
    const unsigned int uiOldSize = arArray.QSize();
    typename BSTArray<T, Allocator>::iterator it = arArray.begin();
    while (it != arArray.end())
    {
        if (arFunctor(*it, arKey))
            it = arArray.RemoveAt(it);
        else
            ++it;
    }
    return uiOldSize - arArray.QSize();
}

template unsigned int RemoveAllEqual<BGSHeadPart*, ArrayEqualFunctor<BGSHeadPart*, BGSHeadPart*>, BSScrapArrayAllocator, BGSHeadPart*>(
    BSTArray<BGSHeadPart*, BSScrapArrayAllocator>&, BGSHeadPart* const&, const ArrayEqualFunctor<BGSHeadPart*, BGSHeadPart*>&);
}   // namespace ns_RemoveAllEqual_TESNPC

// @f4 0x1405c9bc0
namespace ns_BSTScatterTableKernel_SetAt_TESNPC_3 {
struct MorphXform { uint32_t v[9]; };
extern "C" void BGSCharacterMorph_Transform_operator_assign(MorphXform* dst, const MorphXform* src);
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_TESNPC(ScatterEntry* dst, ScatterEntry* next, const uint32_t* key, const MorphXform* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_TESNPC_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterEntry {
    uint32_t key;
    MorphXform value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const uint32_t& newKey, const MorphXform& newValue) {
        key = newKey; for (int i = 0; i < 9; ++i) value.v[i] = newValue.v[i]; next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const MorphXform* value);
};

// src: PC_PDB_2019 0x1405c9bc0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint32_t* key, const MorphXform* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BGSCharacterMorph_Transform_operator_assign(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_TESNPC_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_TESNPC(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_TESNPC(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_TESNPC_3

// @f4 0x1405cb4d0
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_ctor {
// The constructor of ConcreteObjectFormFactory<TESNPC, 45, 13, 0>: its ConcreteFormFactory part stores the name
// and registers the factory for form type 45 (0x2d); then it sets its own vtable.  src: RTTI (the vtables it stores)

class TESNPC;  // src: RTTI

// The base of every form factory: holds the factory's name.  src: RTTI (IFormFactory)
class __declspec(novtable) IFormFactory_1405cb4d0 {
public:
    IFormFactory_1405cb4d0(const char* a_name) : name(a_name) {}
    virtual ~IFormFactory_1405cb4d0();

    const char* name;  // 08
};

void IFormFactory_RegisterFormFactory(uint8_t a_formType, IFormFactory_1405cb4d0* a_factory);  // registers the factory for a form type

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public IFormFactory_1405cb4d0 {
public:
    ConcreteFormFactory(const char* a_name) : IFormFactory_1405cb4d0(a_name) { IFormFactory_RegisterFormFactory(FORM_TYPE, this); }
    virtual ~ConcreteFormFactory();
};

// A form factory for object forms.  src: RTTI
template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
class ConcreteObjectFormFactory : public ConcreteFormFactory<T, FORM_TYPE> {
public:
    ConcreteObjectFormFactory(const char* a_name);
    virtual ~ConcreteObjectFormFactory();
};

template <class T, uint32_t FORM_TYPE, uint32_t A, uint32_t B>
ConcreteObjectFormFactory<T, FORM_TYPE, A, B>::ConcreteObjectFormFactory(const char* a_name)
    : ConcreteFormFactory<T, FORM_TYPE>(a_name)
{
}

template ConcreteObjectFormFactory<TESNPC, 45, 13, 0>::ConcreteObjectFormFactory(const char* a_name);
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_ctor

// @f4 0x1405cb880
namespace ns_TESActorBase_ctor {
// Reference: FNV tesobjectclot.cpp and local task-0981 component adapters. src: this target RTTI/vtables identify TESActorBase and each component.
// Inline constructor adapters invoke the separately verified original component constructors; novtable avoids duplicating their vptr initialization.
struct TESForm;struct BGSKeyword;struct TBO_InstanceData;template<class T>struct BSScrapArray;
struct __declspec(novtable) BaseFormComponent {virtual ~BaseFormComponent();virtual unsigned int GetFormComponentType()const;virtual void InitializeDataComponent();virtual void ClearDataComponent();virtual void InitComponent();virtual void CopyComponent(BaseFormComponent*,TESForm*);virtual void CopyComponent(BaseFormComponent*);};
struct __declspec(novtable) TESBoundAnimObject:BaseFormComponent {virtual ~TESBoundAnimObject();unsigned __int64 field8,field10;unsigned short field18;unsigned char formType,field1b;unsigned int field1c;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
void TESBoundAnimObject_ctor();TESBoundAnimObject(){TESBoundAnimObject_ctor();}};
struct __declspec(novtable) BGSModelMaterialSwap:BaseFormComponent {virtual ~BGSModelMaterialSwap();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
void BGSModelMaterialSwap_ctor();BGSModelMaterialSwap(){BGSModelMaterialSwap_ctor();}};
struct __declspec(novtable) TESIcon:BaseFormComponent {virtual ~TESIcon();
unsigned __int64 field8;
void TESIcon_ctor();TESIcon(){TESIcon_ctor();}};
struct __declspec(novtable) BGSMessageIcon:BaseFormComponent {virtual ~BGSMessageIcon();
unsigned __int64 field8;
unsigned __int64 field10;
void BGSMessageIcon_ctor();BGSMessageIcon(){BGSMessageIcon_ctor();}};
struct __declspec(novtable) TESWeightForm:BaseFormComponent {virtual ~TESWeightForm();
unsigned __int64 field8;
void TESWeightForm_ctor();TESWeightForm(){TESWeightForm_ctor();}};
struct __declspec(novtable) TESValueForm:BaseFormComponent {virtual ~TESValueForm();
unsigned __int64 field8;
void TESValueForm_ctor();TESValueForm(){TESValueForm_ctor();}};
struct __declspec(novtable) BGSDestructibleObjectForm:BaseFormComponent {virtual ~BGSDestructibleObjectForm();
unsigned __int64 field8;
void BGSDestructibleObjectForm_ctor();BGSDestructibleObjectForm(){BGSDestructibleObjectForm_ctor();}};
struct __declspec(novtable) BGSEquipType:BaseFormComponent {virtual ~BGSEquipType();
unsigned __int64 field8;
void BGSEquipType_ctor();BGSEquipType(){BGSEquipType_ctor();}};
struct BGSPropertySheet:BaseFormComponent {virtual ~BGSPropertySheet();void* field8;BGSPropertySheet():field8(0){}};
struct BGSOpenCloseForm:BaseFormComponent {virtual ~BGSOpenCloseForm();BGSOpenCloseForm(){}};
struct __declspec(novtable) IKeywordFormBase {virtual ~IKeywordFormBase();virtual bool HasKeyword(const BGSKeyword*,const TBO_InstanceData*)const;virtual void CollectAllKeywords(BSScrapArray<const BGSKeyword*>&,const TBO_InstanceData*)const;};
// BGSKeywordForm is a vptr-prefix view, not a complete class-size declaration.
// KeywordComponent holds the complete verified 0x20-byte layout and invokes its original constructor.
struct __declspec(novtable) BGSKeywordForm {virtual ~BGSKeywordForm();};
struct __declspec(novtable) KeywordComponent:BGSKeywordForm,IKeywordFormBase {void* keywords;unsigned int numKeywords,field1c;void BGSKeywordForm_ctor();KeywordComponent(){BGSKeywordForm_ctor();}};
struct LocalizedString {void* value;void BGSLocalizedString_ctor_void();void BGSLocalizedString_SetString(unsigned int);LocalizedString(){BGSLocalizedString_ctor_void();}};
struct TESFullName:BaseFormComponent {virtual ~TESFullName();LocalizedString name;TESFullName(){}};
struct __declspec(novtable) TESActorBaseData:BaseFormComponent {virtual ~TESActorBaseData();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
unsigned __int64 field28;
unsigned __int64 field30;
unsigned __int64 field38;
unsigned __int64 field40;
unsigned __int64 field48;
unsigned __int64 field50;
unsigned __int64 field58;
unsigned __int64 field60;
void TESActorBaseData_ctor();TESActorBaseData(){TESActorBaseData_ctor();}};
struct __declspec(novtable) TESContainer:BaseFormComponent {virtual ~TESContainer();
unsigned __int64 field8;
unsigned __int64 field10;
void TESContainer_ctor();TESContainer(){TESContainer_ctor();}};
struct __declspec(novtable) TESSpellList:BaseFormComponent {virtual ~TESSpellList();
unsigned __int64 field8;
void TESSpellList_ctor();TESSpellList(){TESSpellList_ctor();}};
struct __declspec(novtable) TESAIForm:BaseFormComponent {virtual ~TESAIForm();
unsigned __int64 field8;
unsigned __int64 field10;
unsigned __int64 field18;
unsigned __int64 field20;
void TESAIForm_ctor();TESAIForm(){TESAIForm_ctor();}};
struct __declspec(novtable) BGSSkinForm:BaseFormComponent {virtual ~BGSSkinForm();
unsigned __int64 field8;
void BGSSkinForm_ctor();BGSSkinForm(){BGSSkinForm_ctor();}};
struct __declspec(novtable) BGSAttackDataForm:BaseFormComponent {virtual ~BGSAttackDataForm();
unsigned __int64 field8;
void BGSAttackDataForm_ctor();BGSAttackDataForm(){BGSAttackDataForm_ctor();}};
struct __declspec(novtable) BGSPerkRankArray:BaseFormComponent {virtual ~BGSPerkRankArray();
unsigned __int64 field8;
unsigned __int64 field10;
void BGSPerkRankArray_ctor();BGSPerkRankArray(){BGSPerkRankArray_ctor();}};
struct ActorValueOwner {virtual ~ActorValueOwner();ActorValueOwner(){}};
struct TESActorBase:TESBoundAnimObject,TESActorBaseData,TESContainer,TESSpellList,TESAIForm,TESFullName,ActorValueOwner,BGSDestructibleObjectForm,BGSSkinForm,KeywordComponent,BGSAttackDataForm,BGSPerkRankArray,BGSPropertySheet {TESActorBase();virtual ~TESActorBase();};
TESActorBase::TESActorBase(){}
}   // namespace ns_TESActorBase_ctor

// @f4 0x1405cc600
namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor {
// The destructor of ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESNPC, 45>::ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor();
}   // namespace ns_ConcreteBoundObjectFormFactory_TESNPC_45_13_0_dtor

// @f4 0x1405cc660
namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_dtor {
// The destructor of ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    void ConcreteObjectFormFactory_TESNPC_45_13_0_dtor();
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The same code as the destructor, under its own address (the destructor's name belongs to another copy of it).
template <class T, uint32_t FORM_TYPE>
void ConcreteFormFactory<T, FORM_TYPE>::ConcreteObjectFormFactory_TESNPC_45_13_0_dtor()
{
    this->ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory();
}

template void ConcreteFormFactory<TESNPC, 45>::ConcreteObjectFormFactory_TESNPC_45_13_0_dtor();
}   // namespace ns_ConcreteObjectFormFactory_TESNPC_45_13_0_dtor

// @f4 0x1429d6400
namespace ns_init_bDisableGearedUp {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace ns_init_bDisableGearedUp

// @f4 0x1429d6460
namespace ns_init_bWarnWhenReplacingInvalidHeadParts {
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
}   // namespace ns_init_bWarnWhenReplacingInvalidHeadParts

// @f4 0x1429d64f0
namespace ns_init_fAttributeClassPrimaryBonus {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace ns_init_fAttributeClassPrimaryBonus

// @f4 0x1429d6560
namespace ns_init_fAttributeClassSecondaryBonus {
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
}   // namespace ns_init_fAttributeClassSecondaryBonus

// @f4 0x1429d65f0
namespace ns_init_fDefaultNPCWeightMax {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace ns_init_fDefaultNPCWeightMax

// @f4 0x1429d6660
namespace ns_init_fDefaultNPCWeightMin {
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
}   // namespace ns_init_fDefaultNPCWeightMin

// @f4 0x1429d6750
namespace ns_init_iAVDAutoCalcSkillMax {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace ns_init_iAVDAutoCalcSkillMax

// @f4 0x1429d67b0
namespace ns_init_iAVDSkillStart {
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);
}   // namespace ns_init_iAVDSkillStart

// @f4 0x1429d6810
namespace ns_init_iAVDSkillsLevelUp {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace ns_init_iAVDSkillsLevelUp

// @f4 0x1429d6870
namespace ns_init_iAVDhmsLevelUp {
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
}   // namespace ns_init_iAVDhmsLevelUp

// @f4 0x1429d68d0
namespace ns_init_iBrowMorphCount {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace ns_init_iBrowMorphCount

// @f4 0x1429d6930
namespace ns_init_iEyeMorphCount {
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
}   // namespace ns_init_iEyeMorphCount

// @f4 0x1429d6990
namespace ns_init_iLipMorphCount {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace ns_init_iLipMorphCount

// @f4 0x1429d69f0
namespace ns_init_iNoseMorphCount {
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
}   // namespace ns_init_iNoseMorphCount

// @f4 0x142b6e700
namespace ns_atexit_bDisableGearedUp {
// src: PC_PDB_2019 0x1429d6400: bDisableGearedUp. One definition, two functions: its dynamic initializer 0x1429d6400 and its atexit
// destructor 0x142b6e700.
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
}   // namespace ns_atexit_bDisableGearedUp

// @f4 0x142b6e740
namespace ns_atexit_bWarnWhenReplacingInvalidHeadParts {
// src: PC_PDB_2019 0x1429d6460: bWarnWhenReplacingInvalidHeadParts. One definition, two functions: its dynamic initializer 0x1429d6460 and its atexit
// destructor 0x142b6e740.
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
}   // namespace ns_atexit_bWarnWhenReplacingInvalidHeadParts

// @f4 0x142b6e790
namespace ns_atexit_fAttributeClassPrimaryBonus {
// src: PC_PDB_2019 0x1429d64f0: fAttributeClassPrimaryBonus. One definition, two functions: its dynamic initializer 0x1429d64f0 and its atexit
// destructor 0x142b6e790.
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
}   // namespace ns_atexit_fAttributeClassPrimaryBonus

// @f4 0x142b6e7d0
namespace ns_atexit_fAttributeClassSecondaryBonus {
// src: PC_PDB_2019 0x1429d6560: fAttributeClassSecondaryBonus. One definition, two functions: its dynamic initializer 0x1429d6560 and its atexit
// destructor 0x142b6e7d0.
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);
}   // namespace ns_atexit_fAttributeClassSecondaryBonus

// @f4 0x142b6e810
namespace ns_atexit_fDefaultNPCWeightMax {
// src: PC_PDB_2019 0x1429d65f0: fDefaultNPCWeightMax. One definition, two functions: its dynamic initializer 0x1429d65f0 and its atexit
// destructor 0x142b6e810.
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);
}   // namespace ns_atexit_fDefaultNPCWeightMax

// @f4 0x142b6e850
namespace ns_atexit_fDefaultNPCWeightMin {
// src: PC_PDB_2019 0x1429d6660: fDefaultNPCWeightMin. One definition, two functions: its dynamic initializer 0x1429d6660 and its atexit
// destructor 0x142b6e850.
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
}   // namespace ns_atexit_fDefaultNPCWeightMin

// @f4 0x142b6e890
namespace ns_atexit_iAVDAutoCalcSkillMax {
// src: PC_PDB_2019 0x1429d6750: iAVDAutoCalcSkillMax. One definition, two functions: its dynamic initializer 0x1429d6750 and its atexit
// destructor 0x142b6e890.
SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
}   // namespace ns_atexit_iAVDAutoCalcSkillMax

// @f4 0x142b6e8d0
namespace ns_atexit_iAVDSkillStart {
// src: PC_PDB_2019 0x1429d67b0: iAVDSkillStart. One definition, two functions: its dynamic initializer 0x1429d67b0 and its atexit
// destructor 0x142b6e8d0.
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);
}   // namespace ns_atexit_iAVDSkillStart

// @f4 0x142b6e910
namespace ns_atexit_iAVDSkillsLevelUp {
// src: PC_PDB_2019 0x1429d6810: iAVDSkillsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6810 and its atexit
// destructor 0x142b6e910.
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
}   // namespace ns_atexit_iAVDSkillsLevelUp

// @f4 0x142b6e950
namespace ns_atexit_iAVDhmsLevelUp {
// src: PC_PDB_2019 0x1429d6870: iAVDhmsLevelUp. One definition, two functions: its dynamic initializer 0x1429d6870 and its atexit
// destructor 0x142b6e950.
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
}   // namespace ns_atexit_iAVDhmsLevelUp

// @f4 0x142b6e990
namespace ns_atexit_iBrowMorphCount {
// src: PC_PDB_2019 0x1429d68d0: iBrowMorphCount. One definition, two functions: its dynamic initializer 0x1429d68d0 and its atexit
// destructor 0x142b6e990.
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
}   // namespace ns_atexit_iBrowMorphCount

// @f4 0x142b6e9d0
namespace ns_atexit_iEyeMorphCount {
// src: PC_PDB_2019 0x1429d6930: iEyeMorphCount. One definition, two functions: its dynamic initializer 0x1429d6930 and its atexit
// destructor 0x142b6e9d0.
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
}   // namespace ns_atexit_iEyeMorphCount

// @f4 0x142b6ea10
namespace ns_atexit_iLipMorphCount {
// src: PC_PDB_2019 0x1429d6990: iLipMorphCount. One definition, two functions: its dynamic initializer 0x1429d6990 and its atexit
// destructor 0x142b6ea10.
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
}   // namespace ns_atexit_iLipMorphCount

// @f4 0x142b6ea50
namespace ns_atexit_iNoseMorphCount {
// src: PC_PDB_2019 0x1429d69f0: iNoseMorphCount. One definition, two functions: its dynamic initializer 0x1429d69f0 and its atexit
// destructor 0x142b6ea50.
SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
}   // namespace ns_atexit_iNoseMorphCount

// @f4 0x142b6ea90
namespace ns_atexit_sActorFactory {
// Destroys the global ConcreteFormFactory<TESNPC, 45>: clears the factory slot of form type 45 (0x2d), then
// destroys the base part.  src: RTTI (the vtable it stores)

void IFormFactory_UnregisterFormFactory(uint8_t a_formType);  // clears the form factory registered for a form type

// The base of every form factory. Its out-of-line destructor (0x140151af0) has no bound name yet, so this stand-in
// only forwards to it.  src: RTTI (IFormFactory)
class __declspec(novtable) FormFactoryBase {
public:
    virtual ~FormFactoryBase() { IFormFactory_dtor(); }

    void IFormFactory_dtor();  // the base destructor's body
};

class TESNPC;  // src: RTTI

// The factory for one form class and its form type.  src: RTTI
template <class T, uint32_t FORM_TYPE>
class ConcreteFormFactory : public FormFactoryBase {
public:
    virtual ~ConcreteFormFactory();
};

template <class T, uint32_t FORM_TYPE>
ConcreteFormFactory<T, FORM_TYPE>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(FORM_TYPE);
}

// The global factory for TESNPC (form type 45).
extern ConcreteFormFactory<TESNPC, 45> sActorFactory;

// Destroys the global factory at shutdown.
void atexit_sActorFactory()
{
    sActorFactory.ConcreteFormFactory<TESNPC, 45>::~ConcreteFormFactory();
}
}   // namespace ns_atexit_sActorFactory
