// Functions of game/interface/PipboyInventoryData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <Windows.h>
#include <intrin.h>

// @f4 0x140c0c100
namespace ns_PipboyInventoryData_SortItems {
class BSFixedString {
public:
    uintptr_t InternedKey() const { return reinterpret_cast<uintptr_t>(entry); }
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }
private:
    const char* entry;
};

namespace BSCRC32 {
void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

class BSBinarySerializer;
namespace Json { class Value; }
class PipboyValue {
public:
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value&) const;
    virtual void SerializeChanges(BSBinarySerializer&, bool);
    virtual uint8_t GetType() const;
    virtual void OnValueChanged();
private:
    uint32_t id;
    bool dirtyToGame;
    bool dirtyToPipboy;
    PipboyValue* parent;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    void SetValue(const T& newValue)
    {
        if (value != newValue) {
            value = newValue;
            OnValueChanged();
        }
    }
private:
    T value;
};

class PipboyObject : public PipboyValue {
private:
    struct MemberEntry {
        BSFixedString key;
        PipboyValue* value;
        MemberEntry* next;
    };

    MemberEntry* FindMember(const BSFixedString& key)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, key.InternedKey(), 0);
        MemberEntry* match = nullptr;
        if (entries) {
            MemberEntry* entry = &entries[(capacity - 1) & hash];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        match = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return match;
    }

    char objectState[0xC];
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t freeIndex;
    MemberEntry* chainEnd;
    uint64_t allocatorState;
    MemberEntry* entries;

public:
    template <class T>
    PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& key)
    {
        PipboyPrimitiveValue<T>* value = nullptr;
        MemberEntry* entry = FindMember(key);
        if (entry)
            value = static_cast<PipboyPrimitiveValue<T>*>(entry->value);
        return value;
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    uint32_t size() const { return elements.size; }
private:
    Allocator allocator;
    BSTArrayBase elements;
};

class BSScopedCriticalSection {
public:
    explicit BSScopedCriticalSection(CRITICAL_SECTION* section) : lock(section)
    {
        EnterCriticalSection(lock);
    }
    ~BSScopedCriticalSection()
    {
        if (lock)
            LeaveCriticalSection(lock);
    }
private:
    CRITICAL_SECTION* lock;
};

class PipboyInventoryData {
public:
    enum SORT_ON_FIELD : int;
    void SortItems(SORT_ON_FIELD field);
private:
    void RepopulateSortedIds();
    char dataSource[0x60];
    CRITICAL_SECTION lock;
    char inventoryState[0x60];
    PipboyObject* inventory;
    char itemState[0x60];
    BSTArray<PipboyObject*> itemEntries;
};

struct ItemEntrySorter {
    PipboyInventoryData::SORT_ON_FIELD field;
};

extern "C" ItemEntrySorter ItemSorter_G;
extern "C" BSFixedString PipboyInventoryData_SortModeKeySC;
extern "C" uint32_t ArrayPartitionRecursive_PipboyInventoryData(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter, uint32_t first, uint32_t last);
extern "C" void ArrayQuickSortRecursive_PipboyInventoryData(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter, uint32_t first, uint32_t last);

static inline void SortRange(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter, uint32_t first, uint32_t last)
{
    if (first < last) {
        const uint32_t pivot = ArrayPartitionRecursive_PipboyInventoryData(items, sorter, first, last);
        if (pivot != 0)
            ArrayQuickSortRecursive_PipboyInventoryData(items, sorter, first, pivot - 1);
        if (pivot < items.size() - 1)
            ArrayQuickSortRecursive_PipboyInventoryData(items, sorter, pivot + 1, last);
    }
}

static inline void SortArray(BSTArray<PipboyObject*>& items, const ItemEntrySorter& sorter)
{
    const uint32_t count = items.size();
    if (count > 1)
        SortRange(items, sorter, 0, count - 1);
}

// src: PC_PDB_2019 0x140c0c100
void PipboyInventoryData::SortItems(SORT_ON_FIELD field)
{
    ItemSorter_G.field = field;
    SortArray(itemEntries, ItemSorter_G);

    BSScopedCriticalSection guard(&lock);
    inventory->GetPrimitiveMember<int>(PipboyInventoryData_SortModeKeySC)->SetValue(static_cast<int>(field));
    RepopulateSortedIds();
}
}   // namespace ns_PipboyInventoryData_SortItems

// @f4 0x140c0c4a0
namespace ns_PipboyInventoryData_GetItemIconID {
// PipboyInventoryData_GetItemIconID: sorts an object into a display category from its form type and keywords
// (reasoned; the address is kept as the name).

struct Keyword;

struct InstanceData
{
    virtual ~InstanceData();
    long refCount;
};

struct InstancePtr
{
    InstanceData* ptr;
    ~InstancePtr()
    {
        InstanceData* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0)
            delete p;
    }
};

struct KeywordForm
{
    virtual void V00();
    virtual bool HasKeyword(const Keyword* keyword, const InstanceData* data);
};

struct Form
{
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V0a();
    virtual void V0b();
    virtual void V0c();
    virtual void V0d();
    virtual void V0e();
    virtual void V0f();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V1a();
    virtual void V1b();
    virtual void V1c();
    virtual void V1d();
    virtual void V1e();
    virtual void V1f();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V2a();
    virtual void V2b();
    virtual void V2c();
    virtual void V2d();
    virtual void V2e();
    virtual void V2f();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V3a();
    virtual void V3b();
    virtual void V3c();
    virtual void V3d();
    virtual void V3e();
    virtual void V3f();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V4a();
    virtual void V4b();
    virtual void V4c();
    virtual void V4d();
    virtual void V4e();
    virtual void V4f();
    virtual void V50();
    virtual void V51();
    virtual void V52();
    virtual void V53();
    virtual void V54();
    virtual void V55();
    virtual void V56();
    virtual InstanceData* GetBaseInstanceData();
    char pad08[0x12];
    unsigned char formType;
};

struct ArmorForm : Form { char pad[0x210 - sizeof(Form)]; KeywordForm keywords; bool HasKeyword(const Keyword* keyword) { return keywords.HasKeyword(keyword, 0); } };
struct WeaponForm : Form { char pad[0x158 - sizeof(Form)]; KeywordForm keywords; bool HasKeyword(const Keyword* keyword, const InstanceData* data) { return keywords.HasKeyword(keyword, data); } };
struct AlchemyForm : Form { char pad[0x80 - sizeof(Form)]; KeywordForm keywords; bool HasKeyword(const Keyword* keyword) { return keywords.HasKeyword(keyword, 0); } };
struct MiscForm : Form { char pad[0x130 - sizeof(Form)]; KeywordForm keywords; bool HasKeyword(const Keyword* keyword) { return keywords.HasKeyword(keyword, 0); } };

struct ObjectInstance
{
    Form* object;
    InstancePtr data;
};

struct ExtraHolder
{
    char pad[0x18];
    void* extra;
};

struct DefaultObjects
{
    char pad[0xc20];
    Keyword* kwC20;
    Keyword* kwC28;
    Keyword* kwC30;
    Keyword* kwC38;
    Keyword* kwC40;
    Keyword* kwC48;
    Keyword* kwC50;
    Keyword* kwC58;
    Keyword* kwC60;
    Keyword* kwC68;
};

DefaultObjects* BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
InstanceData* ExtraDataList_GetInstanceData(void*);
ObjectInstance BGSObjectInstance_ctor_TESForm_TBO_InstanceData(Form*, InstanceData*);

extern Keyword* HardcoreSleepEffectKeyword_DO_pForm;
extern Keyword* HardcoreHungerEffectKeyword_DO_pForm;
extern Keyword* HardcoreThirstEffectKeyword_DO_pForm;
extern Keyword* HardcoreDiseaseEffectKeyword_DO_pForm;
extern Keyword* HardcoreAdrenalineEffectKeyword_DO_pForm;
extern Form* StimpakObject_pForm;
extern Form* SuperStimpakObject_pForm;
extern Form* StealthBoyObject_pForm;
extern Keyword* KeywordBasicPistol_DO_pForm;
extern Keyword* KeywordLaserType_DO_pForm;
extern Keyword* KeywordPlasmaType_DO_pForm;
extern Keyword* KeywordShotgun_DO_pForm;
extern Keyword* KeywordBasicRifle_DO_pForm;
extern Keyword* KeywordAssaultRifle_DO_pForm;
extern Keyword* KeywordGaussRifle_DO_pForm;
extern Keyword* KeywordLaserMusket_DO_pForm;
extern Keyword* Keyword1HMeleeWeap_DO_pForm;
extern Keyword* Keyword2HMeleeWeap_DO_pForm;
extern Keyword* KeywordH2HWeap_DO_pForm;
extern Keyword* KeywordMissileLauncher_DO_pForm;
extern Keyword* KeywordFatman_DO_pForm;
extern Keyword* KeywordMinigun_DO_pForm;
extern Keyword* KeywordGatlingLaser_DO_pForm;
extern Keyword* KeywordCryolator_DO_pForm;
extern Keyword* KeywordFlamer_DO_pForm;
extern Keyword* KeywordFlareGun_DO_pForm;
extern Keyword* KeywordGammaGun_DO_pForm;
extern Keyword* KeywordJunkJet_DO_pForm;
extern Keyword* KeywordRailwayRifle_DO_pForm;
extern Keyword* KeywordSyringer_DO_pForm;
extern Keyword* KeywordBroadsider_DO_pForm;
extern Keyword* KeywordAlienBlaster_DO_pForm;
extern Keyword* KeywordRipper_DO_pForm;
extern Keyword* KeywordShishkebab_DO_pForm;
extern Keyword* KeywordBottlecapMine_DO_pForm;
extern Keyword* KeywordCryoGrenade_DO_pForm;
extern Keyword* KeywordCryoMine_DO_pForm;
extern Keyword* KeywordPulseGrenade_DO_pForm;
extern Keyword* KeywordPulseMine_DO_pForm;
extern Keyword* KeywordPlasmaGrenade_DO_pForm;
extern Keyword* KeywordPlasmaMine_DO_pForm;
extern Keyword* KeywordMolotovCocktail_DO_pForm;
extern Keyword* KeywordNukaGrenade_DO_pForm;

int PipboyInventoryData_GetItemIconID(Form* form, ExtraHolder* holder)
{
    int result = 0x3b;
    if (form) {
        switch (form->formType) {
        case 0x2b: {
            WeaponForm* weapon = form->formType == 0x2b ? static_cast<WeaponForm*>(form) : 0;
            ObjectInstance generic = BGSObjectInstance_ctor_TESForm_TBO_InstanceData(weapon, holder ? ExtraDataList_GetInstanceData(holder->extra) : 0);
            ObjectInstance inst = BGSObjectInstance_ctor_TESForm_TBO_InstanceData(generic.object, generic.data.ptr);
            InstanceData* data = inst.data.ptr;
            if (!data)
                data = inst.object ? inst.object->GetBaseInstanceData() : 0;
            if (weapon->HasKeyword(KeywordMissileLauncher_DO_pForm, data))
                result = 0xf;
            else if (weapon->HasKeyword(KeywordFatman_DO_pForm, data))
                result = 0x10;
            else if (weapon->HasKeyword(KeywordMinigun_DO_pForm, data))
                result = 0x11;
            else if (weapon->HasKeyword(KeywordGatlingLaser_DO_pForm, data))
                result = 0x12;
            else if (weapon->HasKeyword(KeywordCryolator_DO_pForm, data))
                result = 0x13;
            else if (weapon->HasKeyword(KeywordFlamer_DO_pForm, data))
                result = 0x14;
            else if (weapon->HasKeyword(KeywordFlareGun_DO_pForm, data))
                result = 0x15;
            else if (weapon->HasKeyword(KeywordGammaGun_DO_pForm, data))
                result = 0x16;
            else if (weapon->HasKeyword(KeywordJunkJet_DO_pForm, data))
                result = 0x17;
            else if (weapon->HasKeyword(KeywordRailwayRifle_DO_pForm, data))
                result = 0x18;
            else if (weapon->HasKeyword(KeywordSyringer_DO_pForm, data))
                result = 0x19;
            else if (weapon->HasKeyword(KeywordBroadsider_DO_pForm, data))
                result = 0x1a;
            else if (weapon->HasKeyword(KeywordAlienBlaster_DO_pForm, data))
                result = 0x1b;
            else if (weapon->HasKeyword(KeywordRipper_DO_pForm, data))
                result = 0x1c;
            else if (weapon->HasKeyword(KeywordShishkebab_DO_pForm, data))
                result = 0x1d;
            else if (weapon->HasKeyword(KeywordBottlecapMine_DO_pForm, data))
                result = 0x20;
            else if (weapon->HasKeyword(KeywordCryoGrenade_DO_pForm, data))
                result = 0x22;
            else if (weapon->HasKeyword(KeywordCryoMine_DO_pForm, data))
                result = 0x21;
            else if (weapon->HasKeyword(KeywordPulseGrenade_DO_pForm, data))
                result = 0x26;
            else if (weapon->HasKeyword(KeywordPulseMine_DO_pForm, data))
                result = 0x25;
            else if (weapon->HasKeyword(KeywordPlasmaGrenade_DO_pForm, data))
                result = 0x24;
            else if (weapon->HasKeyword(KeywordPlasmaMine_DO_pForm, data))
                result = 0x23;
            else if (weapon->HasKeyword(KeywordMolotovCocktail_DO_pForm, data))
                result = 0x27;
            else if (weapon->HasKeyword(KeywordNukaGrenade_DO_pForm, data))
                result = 0x28;
            else if (weapon->HasKeyword(KeywordShotgun_DO_pForm, data))
                result = 0x5;
            else if (weapon->HasKeyword(KeywordAssaultRifle_DO_pForm, data))
                result = 0x7;
            else if (weapon->HasKeyword(KeywordGaussRifle_DO_pForm, data))
                result = 0x8;
            else if (weapon->HasKeyword(KeywordLaserMusket_DO_pForm, data))
                result = 0x9;
            else if (weapon->HasKeyword(KeywordLaserType_DO_pForm, data))
                result = weapon->HasKeyword(KeywordBasicRifle_DO_pForm, data) ? 10 : 3;
            else if (weapon->HasKeyword(KeywordPlasmaType_DO_pForm, data))
                result = weapon->HasKeyword(KeywordBasicRifle_DO_pForm, data) ? 11 : 4;
            else if (weapon->HasKeyword(Keyword1HMeleeWeap_DO_pForm, data))
                result = 0xc;
            else if (weapon->HasKeyword(Keyword2HMeleeWeap_DO_pForm, data))
                result = 0xd;
            else if (weapon->HasKeyword(KeywordH2HWeap_DO_pForm, data))
                result = 0xe;
            else if (weapon->HasKeyword(KeywordBasicPistol_DO_pForm, data))
                result = 0x2;
            else if (weapon->HasKeyword(KeywordBasicRifle_DO_pForm, data))
                result = 0x6;
            else if (weapon->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC20, data))
                result = 0x1f;
            else
                result = weapon->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC28, data) ? 0x1e : 2;
            break;
        }
        case 0x1d: {
            ArmorForm* armor = form->formType == 0x1d ? static_cast<ArmorForm*>(form) : 0;
            if (armor->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC58))
                result = 0x2c;
            else if (armor->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC60))
                result = 0x2d;
            else
                result = armor->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC68) ? 0x2f : 0x2b;
            break;
        }
        case 0x44:
            result = 0x1e;
            break;
        case 0x30: {
            AlchemyForm* alch = form->formType == 0x30 ? static_cast<AlchemyForm*>(form) : 0;
            if (form == SuperStimpakObject_pForm || form == StimpakObject_pForm)
                result = 0x37;
            else if (form == StealthBoyObject_pForm)
                result = 0x3a;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC30))
                result = 0x36;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC38))
                result = 0x39;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC40))
                result = 0x38;
            else if (alch->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC50))
                result = 0x2a;
            else if (alch->HasKeyword(HardcoreDiseaseEffectKeyword_DO_pForm))
                result = 0x32;
            else if (alch->HasKeyword(HardcoreHungerEffectKeyword_DO_pForm))
                result = 0x34;
            else if (alch->HasKeyword(HardcoreSleepEffectKeyword_DO_pForm))
                result = 0x33;
            else if (alch->HasKeyword(HardcoreThirstEffectKeyword_DO_pForm))
                result = 0x35;
            else
                result = alch->HasKeyword(HardcoreAdrenalineEffectKeyword_DO_pForm) ? 0x31 : 0x36;
            break;
        }
        case 0x1e:
            result = 0x2e;
            break;
        case 0x2c:
            result = 0x30;
            break;
        case 0x23: {
            MiscForm* misc = form->formType == 0x23 ? static_cast<MiscForm*>(form) : 0;
            if (misc->HasKeyword(BSTSingletonImplicit_BGSDefaultObjectManager_QInstance()->kwC48))
                result = 0x29;
            break;
        }
        }
    }
    return result;
}
}   // namespace ns_PipboyInventoryData_GetItemIconID
