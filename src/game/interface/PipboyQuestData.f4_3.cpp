// Functions of game/interface/PipboyQuestData in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new.h>
#include <stdlib.h>
#include <stddef.h>

// @f4 0x140c35950
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PipboyQuestData_GenerateMiscQuest {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace Json { class Value; }
class BSBinarySerializer;
class PipboyObject;
class PipboyArray;
class TESQuest;
class BGSQuestObjective;
extern const char string_2; // empty string literal

// src: PC_PDB_2019 0x140c35950 (member layout)
class PipboyValue
{
public:
    enum SERIALIZATION_DATA_TYPE { SERIALIZATION_DATA_TYPE_UNKNOWN };
    PipboyValue(PipboyValue* parent);
    virtual ~PipboyValue();
    virtual void ClearDirtyToGame();
    virtual void Serialize(Json::Value& value) const = 0;
    virtual void SerializeChanges(BSBinarySerializer& serializer, bool changed);
    virtual SERIALIZATION_DATA_TYPE GetType() const = 0;

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    uint8_t unknown00e[2];
    PipboyValue* pParentValue;
};

// src: PDB 1.10.155 (the value member and the constructor)
template<class StoredType>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    PipboyPrimitiveValue(StoredType value, PipboyValue* parent)
        : PipboyValue(parent), Value(value) {}
    virtual ~PipboyPrimitiveValue() {}
    void Serialize(Json::Value& value) const;
    SERIALIZATION_DATA_TYPE GetType() const;

    StoredType Value;
};

// src: PC_PDB_2019 0x140c35950 (class layout)
class BSFixedString
{
public:
    BSFixedString(const char* text);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    void* pData;
};

// src: PC_PDB_2019 0x140c35950 (class layout)
class BSFixedStringCS
{
public:
    BSFixedStringCS(const char* text);
    BSFixedStringCS(const BSFixedStringCS& other);
    ~BSFixedStringCS();
    static const BSFixedStringCS& QEmptyString();

    void* pData;
};

// The canonical empty fixed string, as the game's inline helper defines it. Our helper: the PDB has no
// function of this name.
inline const BSFixedString& BSShaderDataEmptyPath()
{
    static BSFixedString empty(&string_2);
    return empty;
}

// src: PDB 1.10.155 (the constructor, Serialize, GetType and AddMember)
class PipboyObject : public PipboyValue
{
public:
    PipboyObject(PipboyValue* parent);
    void Serialize(Json::Value& value) const;
    SERIALIZATION_DATA_TYPE GetType() const;
    template<class MemberType> PipboyPrimitiveValue<MemberType>& CreateMember(const BSFixedString& key, const MemberType& member);
    friend class PipboyQuestData;

private:
    void AddMember(const BSFixedString& key, PipboyValue* member);
};

// src: PC_PDB_2019 0x140c35950 (class layout)
class PipboyArray : public PipboyValue
{
public:
    PipboyArray(PipboyValue* parent);
    void Serialize(Json::Value& value) const;
    SERIALIZATION_DATA_TYPE GetType() const;
    template<class ElementType> ElementType& CreateElement();

    uint8_t unknown018[0x60];
    bool bNewlyCreated;
    uint8_t unknown079[7];
};

// src: PDB 1.10.155 (the members and the size, 0x8)
struct QUEST_DATA
{
    float fQuestDelayTime;
    unsigned short usFlags;
    unsigned char ucPriority;
    unsigned char ucQuestType;
};

// src: PDB 1.10.155 (the quest data member at 0xf0 and the size, 0x2f0)
class TESQuest
{
public:
    uint8_t unknown000[0xf0];
    QUEST_DATA data;
    uint8_t unknown0f8[0x2f0 - 0xf8];
};

// src: PDB 1.10.155 (the owner-quest member at 8)
class BGSQuestObjective
{
public:
    uint8_t unknown000[8];
    TESQuest* pOwnerQuest;
};

enum QUEST_OBJECTIVE_STATE { QUEST_OBJECTIVE_STATE_UNKNOWN };

// src: PC_PDB_2019 0x140c35950 (class layout)
class BGSInstancedQuestObjective
{
public:
    BGSQuestObjective* QObjective() const { return pObjective; }
    unsigned int QInstanceID() const { return uiInstanceID; }
    TESQuest* QOwner() const { return pObjective->pOwnerQuest; }

    BGSQuestObjective* pObjective;
    unsigned int uiInstanceID;
    QUEST_OBJECTIVE_STATE eInstanceState;
};

// src: PDB 1.10.155 (IsValidForJournal)
class QuestMenuUtils
{
public:
    static bool IsValidForJournal(const BGSInstancedQuestObjective& objective);
};

// src: PDB 1.10.155 (GenerateCRC)
class BSCRC32
{
public:
    static void GenerateCRC(unsigned int& crc, const void* data, unsigned int size, unsigned int seed);
};

// src: PDB 1.10.155 (begin and end over the kit's allocator and base)
template<class ElementType, class ArrayAllocator>
class BSTArray : public ArrayAllocator, public BSTArrayBase
{
public:
    ElementType* begin() { if (!size) return nullptr; return static_cast<ElementType*>(ArrayAllocator::QBuffer()); }
    ElementType* end() { if (!size) return nullptr; return static_cast<ElementType*>(ArrayAllocator::QBuffer()) + size; }
};

// src: PDB 1.10.155 (the tuple template and its two members)
template<class TFirst, class TSecond>
struct BSTTuple
{
    TFirst First;
    TSecond Second;
};

// Our helper: the PDB has no function of this name.
inline unsigned int HashKey(const BSTTuple<TESQuest*, unsigned __int64>& key)
{
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, &key, sizeof(key), 0);
    return hash;
}

// Our stand-in: the PDB's is a template instance; only the table pointer at 0x20 and the two placeholder
// methods are modelled.
class BSTScatterTableKernel
{
public:
    struct NoOpPreviousValueFunctor {};
    struct Entry
    {
        BSTTuple<TESQuest*, unsigned __int64> key;
        BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* value;
        Entry* next;
    };
    bool SetAt(Entry* table, unsigned int hash, const BSTTuple<TESQuest*, unsigned __int64>& key, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* const& value, NoOpPreviousValueFunctor& functor);
    void BSTScatterTableBase_Rehash_PipboyQuestData();

    uint8_t unknown000[0x20];
    Entry* pTable;
};

// src: PDB 1.10.155 (the virtual destructor)
class BSTHashMapBase
{
public:
    virtual ~BSTHashMapBase();
};

// Our stand-in: the PDB's is a template instance over the default scatter table.
template<class TMapKey, class TMapValue, class TTable>
class BSTHashMap : public BSTHashMapBase, public TTable
{
};

// src: PDB 1.10.155 (the objectives list at 0x7d8)
class PlayerCharacter
{
public:
    uint8_t unknown000[0x7d8];
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator> listObjectives;
};

// src: PDB 1.10.155 (the pointer member and operator->)
template<class ReferencedType>
class NiPointer
{
public:
    ReferencedType* operator->() const { return pPtr; }

    ReferencedType* pPtr;
};

extern NiPointer<PlayerCharacter> pPlayer;
extern BSTTuple<TESQuest*, unsigned __int64> PipboyQuestData_MiscQuestKeySC;                 // PipboyQuestData::MiscQuestKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_TextKeySC;            // PipboyQuestData::TextKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_SWFFileKeySC;            // PipboyQuestData::SWFFileKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_FormIDKeySC;            // PipboyQuestData::FormIDKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_InstanceKeySC;            // PipboyQuestData::InstanceKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_ActiveKeySC;            // PipboyQuestData::ActiveKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_EnableKeySC;            // PipboyQuestData::EnableKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_TypeKeySC;            // PipboyQuestData::TypeKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_ObjectiveArrayKeySC;            // PipboyQuestData::ObjectiveArrayKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_SortValKeySC;            // PipboyQuestData::SortValKeySC, src: PC_PDB_2019 (static member)
extern BSFixedString PipboyQuestData_DescriptionKeySC;            // PipboyQuestData::DescriptionKeySC, src: PC_PDB_2019 (static member)
extern const char* sMiscQuestName_uValue_str;
extern int BSFixedStringCS_QEmptyString_local_static_guard;
extern BSFixedStringCS BSFixedStringCS_QEmptyString_empty;
void atexit_BSFixedStringCS_QEmptyString_empty();

// The empty-string accessor, written out as the compiler generates its first-use
// construction (guard, construction, exit registration), because the ordinary
// function-local static form does not bind here.
// src: PDB 1.10.155 (BSFixedStringCS::QEmptyString)
inline const BSFixedStringCS& BSFixedStringCS::QEmptyString()
{
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1;
        new (&BSFixedStringCS_QEmptyString_empty) BSFixedStringCS(&string_2);
        atexit(atexit_BSFixedStringCS_QEmptyString_empty);
    }
    return BSFixedStringCS_QEmptyString_empty;
}


// src: PC_PDB_2019 0x140c35950 (class layout)
class PipboyQuestData
{
public:
    PipboyObject* GenerateMiscQuest();

private:
    void AddObjectiveToQuest(const BGSInstancedQuestObjective& objective, PipboyArray* objectives);

    uint8_t unknown000[0xa8];
    unsigned int uiSortIndex;
    uint8_t unknown0ac[4];
    PipboyArray& rQuestArray;
    BSTHashMap<BSTTuple<TESQuest*, unsigned __int64>, BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>*, BSTScatterTableKernel> ObjectivesByQuest;
};

// src: PC_PDB_2019 0x140c35950
PipboyObject* PipboyQuestData::GenerateMiscQuest()
{
    void* storage = MemoryManager::Instance().Allocate(sizeof(BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>), 0, false);
    BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>* questObjectives = storage ? new (storage) BSTArray<BGSInstancedQuestObjective, BSTArrayHeapAllocator>() : nullptr;

    unsigned int hash = HashKey(PipboyQuestData_MiscQuestKeySC);
    {
        BSTScatterTableKernel::NoOpPreviousValueFunctor functor;
        while (!ObjectivesByQuest.SetAt(ObjectivesByQuest.pTable, hash, PipboyQuestData_MiscQuestKeySC, questObjectives, functor))
            ObjectivesByQuest.BSTScatterTableBase_Rehash_PipboyQuestData();
    }

    PipboyObject* object = &rQuestArray.CreateElement<PipboyObject>();
    object->CreateMember<BSFixedStringCS>(PipboyQuestData_TextKeySC, BSFixedStringCS(sMiscQuestName_uValue_str));
    object->CreateMember<BSFixedString>(PipboyQuestData_SWFFileKeySC, BSShaderDataEmptyPath());
    // Each primitive is placement-constructed in its allocation only when one succeeded.
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(0, object) : nullptr;
        object->AddMember(PipboyQuestData_FormIDKeySC, value);
    }
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(0, object) : nullptr;
        object->AddMember(PipboyQuestData_InstanceKeySC, value);
    }
    {
        PipboyPrimitiveValue<bool>* value = (PipboyPrimitiveValue<bool>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<bool>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<bool>(false, object) : nullptr;
        object->AddMember(PipboyQuestData_ActiveKeySC, value);
    }
    {
        PipboyPrimitiveValue<bool>* value = (PipboyPrimitiveValue<bool>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<bool>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<bool>(true, object) : nullptr;
        object->AddMember(PipboyQuestData_EnableKeySC, value);
    }
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(6, object) : nullptr;
        object->AddMember(PipboyQuestData_TypeKeySC, value);
    }
    {
        PipboyPrimitiveValue<unsigned int>* value = (PipboyPrimitiveValue<unsigned int>*)MemoryManager::Instance().Allocate(sizeof(PipboyPrimitiveValue<unsigned int>), 0, false);
        value = value ? new (value) PipboyPrimitiveValue<unsigned int>(0xffffffff, object) : nullptr;
        object->AddMember(PipboyQuestData_SortValKeySC, value);
    }
    object->CreateMember<BSFixedStringCS>(PipboyQuestData_DescriptionKeySC, BSFixedStringCS::QEmptyString());
    void* arrayStorage = MemoryManager::Instance().Allocate(sizeof(PipboyArray), 0, false);
    PipboyArray* objectivesArray = arrayStorage ? new (arrayStorage) PipboyArray(object) : nullptr;
    object->AddMember(PipboyQuestData_ObjectiveArrayKeySC, objectivesArray);

    for (BGSInstancedQuestObjective* it = pPlayer->listObjectives.begin(); it != pPlayer->listObjectives.end(); ++it)
    {
        BGSInstancedQuestObjective objective = *it;
        if (QuestMenuUtils::IsValidForJournal(objective))
        {
            TESQuest* quest = objective.QOwner();
            if ((!quest && objective.QInstanceID() == 0) || quest->data.ucQuestType == 6)
                AddObjectiveToQuest(objective, objectivesArray);
        }
    }

    return object;
}
}   // namespace ns_PipboyQuestData_GenerateMiscQuest
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
