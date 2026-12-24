// Functions of shared/tesforms/character/TESRace in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "NiRefObject.h"
#include <new>

// @f4 0x140606ba0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TESRace_CalculateMeleeAttackTime {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// Average melee attack length for a race holding a weapon, from the attack animations the race can play.

class BSFixedString {
public:
    ~BSFixedString();
    void* pData;
};

class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BGSAttackData : public NiRefObject {
public:
    BSFixedString strEventName;   // 0x10
    uint32_t uiPad18;
    float fDamageMult;            // 0x1c
    float fAttackChance;          // 0x20
    float fAttackSpeedMult;       // 0x24
    uint32_t uiFlags;             // 0x28
};

class BGSAttackDataMap : public NiRefObject {
public:
    bool FindAttackData(const BSFixedString& arEventName, NiPointer<BGSAttackData>& arspAttackData) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    ~BSTArray()
    {
        if (data) {
            T* pItems = static_cast<T*>(data);
            uint32_t uiSize = size;
            for (uint32_t i = 0; i < uiSize; ++i)
                pItems[i].~T();
            Allocator::Deallocate();
            size = 0;
        }
    }
    template <class U>
    void Add(const U& arItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, capacity, sizeof(T));
        if (uiIndex != (uint32_t)-1)
            new (&static_cast<T*>(data)[uiIndex]) T(arItem);
    }
    uint32_t GetSize() const { return size; }
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

namespace AnimationClipDataSingleton {
    struct ClipInfo {
        uint8_t unk00[0x30];
        float fDuration;
    };
    class AnimationClipData {
    public:
        bool GetEventTime(const BSFixedString& arEventName, float& arfTime) const;
        void* pUnk00;
        ClipInfo* pClipInfo;
        void* pUnk10;
    };
}

namespace InteractionUtils {
    struct InteractionCombatData {
        AnimationClipDataSingleton::AnimationClipData ClipData;
        BSFixedString strAttackEvent;
        void* pUnk20;
    };
}

enum SEX { SEX_MALE = 0, SEX_FEMALE = 1 };

class TESRace;

namespace InteractionUtils {
    bool CollectCombatData(const TESRace& arRace, SEX aeSex, const IKeywordFormBase* apKeywordForm,
                           const BSScrapArray<const IKeywordFormBase*>& arEquipment,
                           BSScrapArray<InteractionCombatData>& arCombatData);
}

class TESRaceBase_ {
public:
    virtual ~TESRaceBase_();
    uint8_t unk08[0x70];
};

class BGSKeywordForm_ {
public:
    virtual ~BGSKeywordForm_();
};

class BGSKeywordForm : public BGSKeywordForm_, public IKeywordFormBase {
public:
    void* pKeywords;
    uint32_t uiNumKeywords;
};

class BGSAttackDataForm {
public:
    virtual ~BGSAttackDataForm();
    NiPointer<BGSAttackDataMap> spAttackDataMap;
};

class TESObjectWEAPBase_ {
public:
    virtual ~TESObjectWEAPBase_();
    uint8_t unk08[0x148];
};

class TESObjectWEAP : public TESObjectWEAPBase_, public BGSKeywordForm {
};

class TESRace : public TESRaceBase_, public BGSKeywordForm, public BGSAttackDataForm {
public:
    float CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const;
};

extern BSFixedString FixedStrings_strAttackWinStart;
extern float real_bf800000;

// src: PC_PDB_2019 0x140606ba0
float TESRace::CalculateMeleeAttackTime(const TESObjectWEAP* apWeapon) const
{
    float fTotal = 0.0f;
    BSScrapArray<const IKeywordFormBase*> equipmentArray;
    equipmentArray.Add(apWeapon);

    BSScrapArray<InteractionUtils::InteractionCombatData> attackArray;
    InteractionUtils::CollectCombatData(*this, SEX_MALE, this, equipmentArray, attackArray);

    uint32_t uiCount = 0;
    for (uint32_t i = 0; i < attackArray.GetSize(); ++i) {
        InteractionUtils::InteractionCombatData& rData = attackArray[i];
        NiPointer<BGSAttackData> spattackData;
        if (spAttackDataMap->FindAttackData(rData.strAttackEvent, spattackData)
            && !(0.0f >= spattackData->fDamageMult)
            && !(static_cast<uint8_t>(spattackData->uiFlags >> 2) & 1)
            && !(static_cast<uint8_t>(spattackData->uiFlags >> 1) & 1)) {
            float fattackLength = rData.ClipData.pClipInfo->fDuration;
            rData.ClipData.GetEventTime(FixedStrings_strAttackWinStart, fattackLength);
            fTotal += fattackLength;
            ++uiCount;
        }
    }

    if (uiCount)
        return fTotal / uiCount;
    return real_bf800000;
}
}   // namespace ns_TESRace_CalculateMeleeAttackTime
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
