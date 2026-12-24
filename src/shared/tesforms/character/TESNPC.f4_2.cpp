// Functions of shared/tesforms/character/TESNPC in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSScrapArray.h"
#include <new>

// @f4 0x1405b58e0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESNPC_CalculateBodyTintColor {
#define BSTARRAY_SPECIAL_MEMBERS

namespace BGSCharacterTint {
namespace Template {
class Groups;
struct Entry {
    char description[0x18];
    unsigned eSlot;
};
} // namespace Template
class Entry {
  public:
    virtual ~Entry();
    Template::Entry *pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

class PaletteEntry : public Entry {
  public:
    unsigned uiTintingColor;
};

class EntryArray : public BSTArrayHeapAllocator, public BSTArrayBase {
  public:
    EntryArray() { size = 0; }
    void Clear() {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
    struct iterator {
        Entry **p;
        iterator(Entry **v) : p(v) {}
        bool operator!=(const iterator &v) const { return p != v.p; }
        iterator &operator++() {
            ++p;
            return *this;
        }
        Entry *operator*() const { return *p; }
    };
    iterator begin() const { return !size ? 0 : static_cast<Entry **>(data); }
    iterator end() const { return !size ? 0 : static_cast<Entry **>(data) + size; }
    ~EntryArray() { Clear(); }
};

class Entries : public EntryArray {
  public:
    Entry *GetFirstEntryForSlot(unsigned slot) {
        for (auto it = begin(), last = end(); it != last; ++it) {
            Entry *e = *it;
            if (e->pTemplate && e->pTemplate->eSlot == slot) {
                return e;
            }
        }
        return 0;
    }

    void RemoveAll() {
        iterator first = begin();
        iterator last = end();
        for (; first != last; ++first)
            delete *first;
        Clear();
    }
    ~Entries() { RemoveAll(); }
};
} // namespace BGSCharacterTint
using BGSCharacterTint::Entries;
using BGSCharacterTint::Entry;

class NiColorA {
  public:
    float r, g, b, a;
    void Set(unsigned char red, unsigned char green, unsigned char blue, unsigned char alpha) {
        const float scale = 1.f / 255.f;
        r = red * scale;
        g = green * scale;
        b = blue * scale;
        a = alpha * scale;
    }
};

class TESRace {
  public:
    char raceData[0x698];
    struct FaceData {
        const BGSCharacterTint::Template::Groups *groups;
    };
    FaceData *pFaceRelatedData[2];
};

class PlayerCharacter {
  public:
    char actorState[0xd00];
    Entries *pTintingData;
};
extern PlayerCharacter *pPlayer_2;
extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
enum SEX : int;
class TESActorBase : public TESForm {
  public:
    char components[0x1b8 - sizeof(TESForm)];
};

class TESNPC : public TESActorBase {
  public:
    TESRace *pRace;
    char npcData[0x2ea - 0x1c0];
    unsigned char uiBodyTintColorR, uiBodyTintColorG, uiBodyTintColorB, uiBodyTintColorA;
    char tintData[0x300 - 0x2ee];
    Entries *pTintingData;

    void CalculateBodyTintColor(NiColorA &, Entry *, bool, bool);
};
extern bool BSFaceGenManager_CheckNPCUsesPreCalcFace(TESNPC *);
extern void BGSCharacterTint_Entries_CopyFrom(Entries *, const Entries &);
extern SEX TESActorBase_GetSex(const TESActorBase *);
extern void BGSCharacterTint_Entries_MakeContiguous(Entries *, const BGSCharacterTint::Template::Groups *);

// src: PC_PDB_2019 0x1405b58e0
void TESNPC::CalculateBodyTintColor(NiColorA &arResult, Entry *apSkinToneTintingEntry, bool abForceCalculate,
                                    bool abAllowCheckout) {
    bool isPlayer = GetFormID() == 7;
    if (abForceCalculate || isPlayer || !BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str || !BSFaceGenManager_CheckNPCUsesPreCalcFace(this)) {
        Entries tintingArray;
        Entry *tint = 0;
        if (apSkinToneTintingEntry) {
            tint = apSkinToneTintingEntry;
        } else {
            if (pPlayer_2 && isPlayer)
                BGSCharacterTint_Entries_CopyFrom(&tintingArray, *pPlayer_2->pTintingData);
            else if (pTintingData)
                BGSCharacterTint_Entries_CopyFrom(&tintingArray, *pTintingData);
            TESRace *race = pRace;
            TESRace::FaceData *face = race ? race->pFaceRelatedData[TESActorBase_GetSex(this)] : 0;
            BGSCharacterTint_Entries_MakeContiguous(&tintingArray, face ? face->groups : 0);
            tint = tintingArray.GetFirstEntryForSlot(12);
        }

        if (tint) {
            unsigned color = static_cast<BGSCharacterTint::PaletteEntry *>(tint)->uiTintingColor;
            static const float inv255 = 1.f / 255.f;
            NiColorA tintColor = {float((unsigned char)color) * inv255,
                                  float((unsigned char)((unsigned short)color >> 8)) * inv255,
                                  float((unsigned char)(color >> 16)) * inv255, 1};
            uiBodyTintColorR = (unsigned char)(tintColor.r * 255.f);
            uiBodyTintColorG = (unsigned char)(tintColor.g * 255.f);
            uiBodyTintColorB = (unsigned char)(tintColor.b * 255.f);
            uiBodyTintColorA = (unsigned char)(tint->cTintingValue * .01f * 255.f);
        } else {
            uiBodyTintColorR = 128;
            uiBodyTintColorG = 128;
            uiBodyTintColorB = 128;
            uiBodyTintColorA = 255;
        }
    }
    arResult.Set(uiBodyTintColorR, uiBodyTintColorG, uiBodyTintColorB, uiBodyTintColorA);
}
}   // namespace ns_TESNPC_CalculateBodyTintColor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1405ba4f0
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESNPC_FillCharGenPresetList {
#define BSTARRAY_SPECIAL_MEMBERS

// src: modding community (BSTArray<T, Allocator>: the allocator, then the element count)
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct iterator
    {
        iterator(T* apEntry) : pEntry(apEntry) {}
        bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
        iterator& operator++()
        {
            ++pEntry;
            return *this;
        }
        T& operator*() const { return *pEntry; }

        T* pEntry;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->data) + size); }
    uint32_t QSize() const { return size; }

    template <class U>
    uint32_t push_back(const U& arItem)
    {
        const uint32_t uiIndex = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (static_cast<T*>(this->QBuffer()) + uiIndex) T(arItem);
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// src: PC_PDB_2019 (the engine's array quicksort; out-of-line instances bound in the shared symbol map)
template <class T, class F, class A>
unsigned int ArrayPartitionRecursive(BSTArray<T, A>& arArray, F& aFunc, unsigned int auiLow, unsigned int auiHigh);

template <class T, class F, class A>
void ArrayQuickSortRecursive(BSTArray<T, A>& arArray, F& aFunc, unsigned int auiLow, unsigned int auiHigh)
{
    if (auiLow < auiHigh)
    {
        const unsigned int uiPivot = ArrayPartitionRecursive(arArray, aFunc, auiLow, auiHigh);
        if (uiPivot > auiLow)
            ArrayQuickSortRecursive(arArray, aFunc, auiLow, uiPivot - 1);
        if (uiPivot < arArray.QSize() - 1)
            ArrayQuickSortRecursive(arArray, aFunc, uiPivot + 1, auiHigh);
    }
}

// src: reasoned name (the sort entry point: the whole array when it has two or more elements)
template <class T, class F, class A>
void ArrayQuickSort(BSTArray<T, A>& arArray, F& aFunc)
{
    if (arArray.QSize() > 1)
        ArrayQuickSortRecursive(arArray, aFunc, 0, arArray.QSize() - 1);
}

class TESRace;

// src: PC_PDB_2019 (enum SEX)
enum SEX
{
    SEX_NONE = -1,
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// src: PC_PDB_2019 (class TESNPC; only the members used here)
class TESNPC
{
public:
    SEX GetSex();
    // src: reasoned names (TESRaceForm's race at +0x1b8; actor base flag bit 2 marks a character-creation preset)
    TESRace* GetRace() const { return pFormRace; }
    bool IsCharGenFacePreset() const { return static_cast<bool>((uiActorBaseFlags >> 2) & 1); }

    static void FillCharGenPresetList(TESRace* apRace, SEX aeSex, BSScrapArray<TESNPC*>& arOutList);

    char pad00[0x70];
    uint32_t uiActorBaseFlags;   // 0x70
    char pad74[0x1b8 - 0x74];
    TESRace* pFormRace;          // 0x1b8
};

// src: PC_PDB_2019 (TESDataHandler; the NPC form array)
class TESDataHandler
{
public:
    // src: reasoned name (the form array of type NPC_)
    BSTArray<TESNPC*>& GetNPCArray() { return NPCArray; }

    char pad000[0x4a0];
    BSTArray<TESNPC*> NPCArray;   // 0x4a0
};

// src: PC_PDB_2019 (PlayerCharacter; its base object, TESObjectREFR::data.pObjectReference)
class PlayerCharacter
{
public:
    // src: reasoned name
    TESNPC* GetBaseObject() const { return pObjectReference; }

    char pad000[0xe0];
    TESNPC* pObjectReference;   // 0xe0
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;    // TESDataHandler singleton
extern PlayerCharacter* pPlayer_2;   // the player

int PresetIndexSortFunction(TESNPC* const& arA, TESNPC* const& arB);

// src: PC_PDB_2019 0x1405ba4f0
void TESNPC::FillCharGenPresetList(TESRace* apRace, SEX aeSex, BSScrapArray<TESNPC*>& arOutList)
{
    bool bRequirePreset = true;
    for (;;)
    {
        BSTArray<TESNPC*>& npcs = BSTSingletonSDMBase_pinstanceS_17->GetNPCArray();
        for (BSTArray<TESNPC*>::iterator it = npcs.begin(), itEnd = npcs.end(); it != itEnd; ++it)
        {
            TESNPC* pNPC = *it;
            if (pNPC && pNPC->GetRace() == apRace && pNPC->GetSex() == aeSex && (!bRequirePreset || pNPC->IsCharGenFacePreset()) &&
                pNPC != pPlayer_2->GetBaseObject())
                arOutList.push_back(pNPC);
        }
        if (arOutList.QSize() != 0 || !bRequirePreset)
            break;
        bRequirePreset = false;
    }

    ArrayQuickSort(arOutList, PresetIndexSortFunction);
}
}   // namespace ns_TESNPC_FillCharGenPresetList
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
