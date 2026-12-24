// Functions of game/interface/menus/RobotModMenu in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include "BSReadWriteLock.h"
#include "BSHandleRefObject.h"
#include "BSPointerHandle.h"
#include "BSExtraData.h"

// @f4 0x140baafc0
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RobotModMenu_ShouldShowModSlot_BGSKeyword_u_char {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;

namespace BSContainer {
enum ForEachResult { STOP, CONTINUE };
}

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long refCount;
};

class TESObjectREFR {
public:
    void IncRefCount() { handleRefObject.IncRefCount(); }
    void DecRefCount() { handleRefObject.DecRefCount(); }

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    BSHandleRefObject handleRefObject;
};

template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(0) {}

    uint32_t handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() {}
};

template <class T>
class NiPointer;

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle<TESObjectREFR>& handle, NiPointer<TESObjectREFR>& smartPointer);

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    NiPointer(const BSPointerHandle<T>& handle) : m_pObject(0) { BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this); }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)   // Q14: the pointer is stored before and after counting
    {
        T* object = other.m_pObject;
        if (object)
            object->IncRefCount();
        m_pObject = object;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArray() {}
    explicit BSTArray(uint32_t capacity) { InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), capacity, sizeof(T)); }
    ~BSTArray()
    {
        if (this->data) {
            DestroyItems(static_cast<T*>(this->data), size);
            this->Deallocate();
            size = 0;
        }
    }

    static void DestroyItems(T* items, uint32_t count)
    {
        for (uint32_t i = 0; i < count; ++i)
            items[i].~T();
    }
    T& operator[](uint32_t index) { return static_cast<T*>(this->data)[index]; }
    uint32_t QSize() const { return size; }
    T* begin()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data);
    }
    T* end()
    {
        if (!size)
            return 0;
        return static_cast<T*>(this->data) + size;
    }
    uint32_t Add(const T& item)
    {
        uint32_t index = AddUninitialized(BSTArrayAllocatorFunctor<Allocator>(this), this->capacity, sizeof(T));
        if (index != 0xffffffff)
            new (&(*this)[index]) T(item);
        return index;
    }
    template <class F>
    void ForEach(F& function)
    {
                T* position = begin();
        T*& it = position;   // Q14: the walk goes through a reference
        for (T* last = end(); it != last; ++it) {
            if (function(*it) != BSContainer::CONTINUE)
                break;
        }
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t capacity) : BSTArray<T, BSScrapArrayAllocator>(capacity) {}
};

namespace BuildABot {
struct ModChoice;

struct ModTreeNode {
    uint64_t unk00[4];
    BSTArray<ModChoice*> choices;
    uint64_t unk38[2];
    uint32_t selected;
};

BSPointerHandle<TESObjectREFR> QBuildRobot();
}

class RobotModMenu;

// The functions below take the variables of ShouldShowModSlot they work on.
struct FindNode {
    const BGSKeyword*& keyword;
    unsigned char& index;
    BuildABot::ModTreeNode*& node;
    FindNode(const BGSKeyword*& a, unsigned char& b, BuildABot::ModTreeNode*& c) : keyword(a), index(b), node(c) {}
};

struct EvalContainer;
struct AddModChoices;
BSContainer::ForEachResult lambda_5eb30346_operator_call(const EvalContainer* function, NiPointer<TESObjectREFR>& container);
void lambda_7a8aad27_operator_call(const AddModChoices* function, BuildABot::ModChoice* choice);

struct EvalContainer {
    RobotModMenu* menu;
    NiPointer<TESObjectREFR>& robot;
    bool& result;
    const BGSKeyword*& keyword;
    BuildABot::ModTreeNode*& node;
    EvalContainer(RobotModMenu* a, NiPointer<TESObjectREFR>& b, bool& c, const BGSKeyword*& d, BuildABot::ModTreeNode*& e)
        : menu(a), robot(b), result(c), keyword(d), node(e) {}
    BSContainer::ForEachResult operator()(NiPointer<TESObjectREFR>& container) const { return lambda_5eb30346_operator_call(this, container); }
};

struct AddModChoices {
    RobotModMenu* menu;
    NiPointer<TESObjectREFR>& robot;
    BuildABot::ModChoice*& currentSelectedMod;
    bool& result;
    AddModChoices(RobotModMenu* a, NiPointer<TESObjectREFR>& b, BuildABot::ModChoice*& c, bool& d)
        : menu(a), robot(b), currentSelectedMod(c), result(d) {}
    void operator()(BuildABot::ModChoice* choice) const { lambda_7a8aad27_operator_call(this, choice); }
};

class BuildABotManager;
extern BuildABotManager* BuildABot_pModRootNode;
void BuildABot_ForEachModSlot_lambda_7eea1bc8(BuildABotManager* manager, const FindNode& function);

class RobotModMenu {
protected:
    bool ShouldShowModSlot(const BGSKeyword* apKeyword, unsigned char aIndex);

    uint64_t unk000[28];
    NiPointer<TESObjectREFR> spInventoryRef;
};

// src: PC_PDB_2019 0x140baafc0
bool RobotModMenu::ShouldShowModSlot(const BGSKeyword* apKeyword, unsigned char aIndex)
{
    NiPointer<TESObjectREFR> sprobot(BuildABot::QBuildRobot());
    bool bretVal = false;
    BSScrapArray<NiPointer<TESObjectREFR> > containerToEvalA(1);
    containerToEvalA.Add(spInventoryRef);

    BuildABot::ModTreeNode* pnode = 0;
    FindNode findNode(apKeyword, aIndex, pnode);
    BuildABot_ForEachModSlot_lambda_7eea1bc8(BuildABot_pModRootNode, findNode);

    BuildABot::ModChoice* pcurrentSelectedMod = pnode && pnode->selected < pnode->choices.QSize() ? pnode->choices[pnode->selected] : 0;
    EvalContainer evalContainer(this, sprobot, bretVal, apKeyword, pnode);
    containerToEvalA.ForEach(evalContainer);

    if (!bretVal && pnode) {
        AddModChoices addModChoices(this, sprobot, pcurrentSelectedMod, bretVal);
        for (BuildABot::ModChoice* choice : pnode->choices) {
            if (choice)
                addModChoices(choice);
        }
    }
    return bretVal;
}
}   // namespace ns_RobotModMenu_ShouldShowModSlot_BGSKeyword_u_char
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bacd80
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RobotModMenu_onUpdateItemCard {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BSFixedStringCS : public BSFixedString {
public:
    explicit BSFixedStringCS(const char* text);
};

namespace Scaleform {
namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        bool RemoveElements(void*, unsigned, int);
        bool SetMember(void*, const char*, const Value&, bool);
        bool Invoke(void*, Value*, const char*, const Value*, uint64_t, bool);
        void ObjectRelease(Value*, void*);
    };

    enum ValueType {
        Undefined = 0, Null = 1, UInt = 4, Number = 5, Array = 9,
        DisplayObject = 10, Managed = 0x40, TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(Undefined) {}
    explicit Value(unsigned value) : pObjectInterface(nullptr), Type(UInt) {
        mValue.UIValue = value;
    }
    ~Value() {
        ReleaseManaged();
        Type = Undefined;
    }

    unsigned GetType() const { return Type & TypeMask; }
    bool IsDisplayObject() const { return GetType() == DisplayObject; }
    bool IsManaged() const { return (Type & Managed) != 0; }
    bool GetMember(const char* key, Value* value) const {
        return pObjectInterface->GetMember(mValue.pData, key, value, IsDisplayObject());
    }
    void SetMember(const char* key, const Value& value) {
        pObjectInterface->SetMember(mValue.pData, key, value, IsDisplayObject());
    }
    void Invoke(const char* method) {
        pObjectInterface->Invoke(mValue.pData, nullptr, method, nullptr, 0, IsDisplayObject());
    }
    void SetNumber(double value) {
        ReleaseManaged();
        Type = Number;
        mValue.NValue = value;
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    union {
        void* pData;
        unsigned UIValue;
        double NValue;
    } mValue;
    uint64_t DataAux;

private:
    void ReleaseManaged() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue.pData);
            pObjectInterface = nullptr;
        }
    }
};

class Movie {
public:
    void CreateArray(Value*);
};
}
}

template <class T>
struct BSTArrayConstIterator {
    explicit BSTArrayConstIterator(const T* current) : pCurrent(current) {}
    ~BSTArrayConstIterator() {}
    bool operator!=(const BSTArrayConstIterator& other) const { return pCurrent != other.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() {
        ++pCurrent;
        return *this;
    }

    const T* pCurrent;
};

template <class T>
struct BSTArrayIterator : BSTArrayConstIterator<T> {
    explicit BSTArrayIterator(T* current) : BSTArrayConstIterator<T>(current) {}
    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    typedef BSTArrayConstIterator<T> const_iterator;
    typedef BSTArrayIterator<T> iterator;

    BSTArray() {}
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }

    T& operator[](unsigned index) { return static_cast<T*>(this->data)[index]; }
    const T& operator[](unsigned index) const { return static_cast<const T*>(this->data)[index]; }
    iterator begin() { return iterator(FirstElement()); }
    iterator end() { return iterator(PastLastElement()); }
    const_iterator begin() const { return const_iterator(FirstElement()); }
    const_iterator end() const { return const_iterator(PastLastElement()); }

private:
    T* FirstElement() const {
        T* first = nullptr;
        if (size)
            first = static_cast<T*>(this->data);
        return first;
    }
    T* PastLastElement() const {
        T* last;
        if (!size)
            last = nullptr;
        else
            last = static_cast<T*>(this->data) + size;
        return last;
    }

public:
    __forceinline T* AppendUninitialized() {
        unsigned index;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            index = AddUninitialized(allocator, this->capacity, sizeof(T));
        }
        return &(*this)[index];
    }

    __forceinline T* InsertAt(unsigned index) {
        bool inserted;
        {
            BSTArrayAllocatorFunctor<Allocator> allocator(this);
            inserted = InsertUninitialized(allocator, this->data, this->capacity, index, sizeof(T));
        }
        return inserted ? &(*this)[index] : nullptr;
    }
};

struct ResistValue {
    ResistValue(unsigned type, float amount) : First(type), Second(amount) {}
    unsigned CompareDamageSet() const {
        if (First > 0)
            return 1;
        return 0;
    }
    unsigned First;
    float Second;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

typedef BSScrapArray<ResistValue> ResistArray;

static __forceinline ResistValue* InsertDamagePosition(ResistArray& values, unsigned type)
{
    unsigned found = UINT32_MAX;
    if (!values.size) {
        found = 0;
    } else {
        int lower = 0;
        int upper = values.size - 1;
        while (lower <= upper && found == UINT32_MAX) {
            int middle = lower + ((upper - lower) >> 1);
            unsigned current = values[static_cast<unsigned>(middle)].First;
            if (type <= current) {
                if (current > type)
                    upper = middle - 1;
                else
                    found = static_cast<unsigned>(middle);
            } else {
                lower = middle + 1;
            }
        }
        if (found == UINT32_MAX) {
            found = static_cast<unsigned>(lower);
            if (lower == -1)
                return nullptr;
        }
    }
    return values.InsertAt(found);
}

class ActorValueInfo : public TESForm {
public:
    bool IsHidden() const { return (uFlags & 2) != 0; }

    unsigned char actorValueData[0x14c];
    unsigned uFlags;
    unsigned eAVType;
};

class ActorValueOwner {
public:
    virtual ~ActorValueOwner();
    virtual float GetActorValue(const ActorValueInfo*);
};

class BSHandleRefObject : public NiRefObject {
public:
    void DecRefCount() {
        const long remaining = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((remaining & 0x3ff) == 0)
            DeleteThis();
    }
};

class ExtraDataList {
public:
    TBO_InstanceData* GetInstanceData() const;
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    const ExtraDataList& GetExtraList() const { return *spExtraList; }

    unsigned char referenceInterfaces[0x28];
    ActorValueOwner actorValueOwner;
    unsigned char referenceData[0xa0];
    ExtraDataList* spExtraList;
    float GetCarryWeight();
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {};
template <class T, class Handle> class BSPointerHandle {
public:
    unsigned value;
    ~BSPointerHandle() {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > RobotHandle;
struct RobotPointer;
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const RobotHandle&, RobotPointer&);

struct RobotPointer {
    explicit RobotPointer(const RobotHandle& handle) : pointer(nullptr) {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, *this);
    }
    ~RobotPointer() {
        if (pointer)
            pointer->BSHandleRefObject::DecRefCount();
    }
    TESObjectREFR* operator->() const { return pointer; }
    TESObjectREFR* pointer;
};

namespace BuildABot {
    RobotHandle QBuildRobot();
    bool QModPreviewQueued();
}

namespace InventoryUserUIUtils {
    unsigned GetNumDamagePositions();
}

namespace IUUIIUtils {
    void AddItemCardInfoEntry(Scaleform::GFx::Value&, Scaleform::GFx::Value&,
                              const BSFixedStringCS&, Scaleform::GFx::Value&, float, float, float);
}

class TESBoundObject : public TESForm {};

struct RobotInstanceData {
    BSTArray<TESBoundObject*>* GetForcedInventory() const { return pForcedInventory; }

    unsigned char instanceHeader[0x10];
    BSTArray<TESBoundObject*>* pForcedInventory;
};

class TESObjectWEAP;
struct WeaponCount {
    TESObjectWEAP* First;
    unsigned Second;
};

typedef BSTArray<WeaponCount> WeaponArray;

struct CollectWeapons {
    WeaponArray (*weapons)[2];
    unsigned* compareIdx;
    unsigned* weaponCount;
    ResistArray (*damageValuesPerType)[2];
};

struct CollectResistance {
    RobotPointer* sprobot;
    ResistArray* compareResistInfo;
};

int lambda_69949924_operator_call(const CollectWeapons*, TESForm*);
int lambda_544ecaf4_operator_call(const CollectResistance*, ActorValueInfo*);

class TESDataHandler {
public:
    unsigned char precedingFormArrays[0x998];
    BSTArray<ActorValueInfo*> actorValues;
};

class ActorValue {
public:
    unsigned char precedingActorValues[0xd8];
    ActorValueInfo* pCARRY_WEIGHT;
};

template <class T> class BSTSingletonImplicit {
public:
    static T& QInstance();
};

extern unsigned S3_RobotModMenu;
extern bool BuildABot_ItemCardUpdateQueued;
extern const RobotInstanceData* BuildABot_spOriginalInstanceData;
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_17;
extern float BuildABot_OriginalCarryWeight;
extern float BuildABot_OriginalHealth;
extern BSFixedStringCS strCarryWeightCS;
extern const char* sItemCardCarryWt_uValue_str;
extern BSFixedStringCS PipboyInventoryData_ItemCardDamageKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardDefenseRatingKeySC;
extern BSFixedStringCS PipboyInventoryData_ItemCardHealthKeySC;
extern BSFixedStringCS PipboyInventoryData_DamageTypeKeySC;
extern const char string_639[];
extern const char string_640[];

const char* BSFixedString_QString(const BSFixedString*);
void atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS();
int atexit_atonexit(void (*)());

class RobotModMenu {
protected:
    void onUpdateItemCard();

    unsigned char menuInterfaces[0x20];
    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    unsigned char examineMenuData[0x480];
    Scaleform::GFx::Value ItemInfoList;
    unsigned char robotMenuData[0x360];
    BSTArray<ResistValue> CachedResistInfo;
};

// src: PC_PDB_2019 0x140bacd80
void RobotModMenu::onUpdateItemCard()
{
    using Scaleform::GFx::Value;
    using InventoryUserUIUtils::GetNumDamagePositions;
    using IUUIIUtils::AddItemCardInfoEntry;

    RobotPointer sprobot(BuildABot::QBuildRobot());
    const unsigned actorReferenceForm = 0x41;
    TESObjectREFR* robot = sprobot.pointer->cFormType == actorReferenceForm ? sprobot.pointer : nullptr;

    if (!(S3_RobotModMenu & 1))
        S3_RobotModMenu |= 1;

    if (BuildABot::QModPreviewQueued() || ItemInfoList.GetType() == Value::Undefined) {
        BuildABot_ItemCardUpdateQueued = true;
    } else {
        Value infoObj;
        Value entryVal;
        Value newEntryParam;
        ItemInfoList.GetMember(string_639, &infoObj);
        if (infoObj.GetType() == Value::Array)
            infoObj.pObjectInterface->RemoveElements(infoObj.mValue.pData, 0, -1);
        else
            pUIMovie->CreateArray(&infoObj);

        if (infoObj.GetType() != Value::Null) {
            const RobotInstanceData* currentData[2];
            const RobotInstanceData* installed =
                reinterpret_cast<const RobotInstanceData*>(sprobot->GetExtraList().GetInstanceData());
            currentData[1] = BuildABot_spOriginalInstanceData;
            currentData[0] = installed;
            WeaponArray weapons[2];
            ResistArray damageValuesPerType[2];
            ResistArray compareResistInfo;

            for (unsigned set = 0; set < 2; ++set) {
                ResistArray& damage = damageValuesPerType[set];
                if (GetNumDamagePositions() + 1 != 0) {
                    unsigned type = 1;
                    do {
                        if (type - 1 < GetNumDamagePositions()) {
                            if (ResistValue* value = InsertDamagePosition(damage, type))
                                new (value) ResistValue(type, 0.0f);
                        } else {
                            if (ResistValue* value = damage.AppendUninitialized())
                                new (value) ResistValue(1, 0.0f);
                        }
                        ++type;
                    } while (type - 1 < GetNumDamagePositions() + 1);
                }
            }

            if (GetNumDamagePositions() != 0) {
                unsigned type = 1;
                do {
                    if (ResistValue* value = InsertDamagePosition(compareResistInfo, type))
                        new (value) ResistValue(type, 0.0f);
                    ++type;
                } while (type - 1 < GetNumDamagePositions());
            }

            for (unsigned compareIdx = 0; compareIdx < 2; ++compareIdx) {
                unsigned weaponCount;
                if (currentData[compareIdx]) {
                    weaponCount = 0;
                    if (BSTArray<TESBoundObject*>* inventory = currentData[compareIdx]->GetForcedInventory()) {
                        const CollectWeapons collect = {&weapons, &compareIdx, &weaponCount, &damageValuesPerType};
                        for (TESBoundObject* item : *inventory)
                            if (lambda_69949924_operator_call(&collect, item) != 1)
                                break;
                    }
                }
            }

            const CollectResistance collect = {&sprobot, &compareResistInfo};
            const unsigned resistanceValueType = 4;
            for (ActorValueInfo* actorValue : BSTSingletonSDMBase_pinstanceS_17->actorValues) {
                if (actorValue && actorValue->eAVType == resistanceValueType && !actorValue->IsHidden())
                    if (!lambda_544ecaf4_operator_call(&collect, actorValue))
                        break;
            }

            // Q14: Keep buffer selection separate from iterator construction.
            float damageTotal = 0.0f;
            float comparisonDamage = 0.0f;
            ResistValue* damageBuffer = static_cast<ResistValue*>(damageValuesPerType[0].QBuffer());
            const unsigned damageCount = damageValuesPerType[0].size;
            {
                ResistValue* damageStart = damageBuffer;
                if (!damageCount)
                    damageStart = nullptr;
                ResistArray::iterator damage(damageStart);
                const ResistArray::iterator end = damageValuesPerType[0].end();
                for (; damage != end; ++damage)
                    damageTotal += (*damage).Second;
            }
            for (const ResistValue& damage : damageValuesPerType[currentData[1] != nullptr])
                comparisonDamage += damage.Second;

            for (unsigned index = 0; index < damageValuesPerType[0].size; ++index) {
                const bool sameWeapon = weapons[0].size > 0 && weapons[1].size > 0 &&
                    weapons[0][0].First == weapons[1][0].First;
                if (index == 0 && !sameWeapon) {
                    const unsigned damageSet = damageValuesPerType[0][0].CompareDamageSet();
                    ResistArray& damage = damageValuesPerType[damageSet];
                    const unsigned firstType = damage[0].First;
                    const float firstDamage = damage[0].Second;
                    damage[0].First = damage[GetNumDamagePositions()].First;
                    damage[0].Second = damage[GetNumDamagePositions()].Second;
                    damage[GetNumDamagePositions()].First = firstType;
                    damage[GetNumDamagePositions()].Second = firstDamage;
                }
                entryVal.SetNumber(damageValuesPerType[0][index].Second);
                AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData_ItemCardDamageKeySC, entryVal,
                                     damageValuesPerType[0][index].Second - damageValuesPerType[1][index].Second,
                                     damageTotal, comparisonDamage);
                newEntryParam.SetMember(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), Value(damageValuesPerType[0][index].First));
            }

            float cachedResistanceTotal = 0.0f;
            for (const ResistValue& resistance : CachedResistInfo)
                cachedResistanceTotal += resistance.Second;

            float resistanceTotal = 0.0f;
            const unsigned resistanceCount = compareResistInfo.size;
            ResistValue* resistanceBuffer = static_cast<ResistValue*>(compareResistInfo.QBuffer());
            if (currentData[1]) {
                ResistValue* resistanceStart = resistanceBuffer;
                if (!resistanceCount)
                    resistanceStart = nullptr;
                ResistArray::iterator resistance(resistanceStart);
                const ResistArray::iterator end = compareResistInfo.end();
                for (; resistance != end; ++resistance)
                    resistanceTotal += (*resistance).Second;
            } else {
                for (const ResistValue& resistance : CachedResistInfo)
                    resistanceTotal += resistance.Second;
            }

            ResistValue* resistanceStart = resistanceBuffer;
            if (!resistanceCount)
                resistanceStart = nullptr;
            ResistArray::iterator position(resistanceStart);
            const ResistArray::iterator end = compareResistInfo.end();
            for (; position != end; ++position) {
                const ResistValue& resistance = *position;
                const unsigned type = resistance.First;
                float difference = resistance.Second;
                for (const ResistValue& cached : CachedResistInfo)
                    if (cached.First == type)
                        difference -= cached.Second;
                entryVal.SetNumber(resistance.Second);
                AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData_ItemCardDefenseRatingKeySC, entryVal,
                                     difference, resistanceTotal, cachedResistanceTotal);
                newEntryParam.SetMember(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), Value(type));
            }

            const float carryWeight = robot->GetCarryWeight();
            const float comparisonCarryWeight = BuildABot_spOriginalInstanceData ? BuildABot_OriginalCarryWeight : carryWeight;
            entryVal.SetNumber(carryWeight);
            if (!(S3_RobotModMenu & 2)) {
                S3_RobotModMenu |= 2;
                new (&strCarryWeightCS) BSFixedStringCS(sItemCardCarryWt_uValue_str);
                atexit_atonexit(atexit_RobotModMenu_onUpdateItemCard_strCarryWeightCS);
            }
            AddItemCardInfoEntry(infoObj, newEntryParam, strCarryWeightCS, entryVal,
                                 carryWeight - comparisonCarryWeight, carryWeight, comparisonCarryWeight);

            const ActorValueInfo* carryWeightValue = BSTSingletonImplicit<ActorValue>::QInstance().pCARRY_WEIGHT;
            const float maxCarryWeight = robot->actorValueOwner.GetActorValue(carryWeightValue);
            const float comparisonMaxCarryWeight = BuildABot_spOriginalInstanceData ? BuildABot_OriginalHealth : maxCarryWeight;
            entryVal.SetNumber(maxCarryWeight);
            AddItemCardInfoEntry(infoObj, newEntryParam, PipboyInventoryData_ItemCardHealthKeySC, entryVal,
                                 maxCarryWeight - comparisonMaxCarryWeight, maxCarryWeight, comparisonMaxCarryWeight);
        }

        MenuObj.Invoke(string_640);
    }
}
}   // namespace ns_RobotModMenu_onUpdateItemCard
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140bade50
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_RobotModMenu_ShowBaseBotConfirm {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class TESForm;
class TESBoundObject;
class BGSInventoryList;
class HandleManager;

class BGSTypedFormValuePair {
public:
    union SharedVal {
        uint32_t i;
        float f;
    };
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        T* pItems = static_cast<T*>(this->data);
        if (pItems) {
            uint32_t uiCount = this->size;
            if (uiCount) {
                size_t ulCount = uiCount;
                T* pIter = pItems;
                do {
                    pIter->~T();
                    ++pIter;
                    --ulCount;
                } while (ulCount);
            }
            this->Deallocate();
            this->size = 0;
        }
    }
    BSTArray() {}
    BSTArray(const BSTArray& arOther);
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }
    NiPointer& operator=(T* apObj) {
        if (m_pObject != apObj) {
            if (apObj) {
                apObj->IncRefCount();
            }
            if (m_pObject) {
                m_pObject->DecRefCount();
            }
            m_pObject = apObj;
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T** operator&() { return &m_pObject; }

    T* m_pObject;
};

class BaseExtraList {
public:
    BSExtraData* GetExtraData(uint8_t acType) const;
    uint8_t pad00[0x18];
};

class BGSInventoryList {
public:
    uint8_t pad00[0x08];
    BaseExtraList Extra;     // 0x08
    BSReadWriteLock Lock;    // 0x20
};

class TESObjectREFR {
public:
    void IncRefCount() { Ref.IncRefCount(); }
    void DecRefCount() {
        Ref.DecRefCount();
    }
    uint8_t pad00[0x20];
    BSHandleRefObject Ref;               // 0x20
    uint8_t pad30[0xd0];
    BGSInventoryList* pInventoryList;    // 0x100
};


struct HandleTableEntry {
    NiPointer<TESObjectREFR> spPointer;
    uint32_t iHandleEntryBits;
    uint32_t pad0c;
};
extern HandleTableEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut) {
    uint32_t iBits = arHandle.iBits;
    if (iBits != 0) {
        uint32_t iIndex = iBits & 0x1fffff;
        HandleTableEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) ||
            (rEntry.iHandleEntryBits & 0x3e00000) != (iBits & 0x3e00000) ||
            !arOut.m_pObject ||
            (arOut.m_pObject->Ref.m_uiRefCount >> 11) != iIndex) {
            arOut = 0;
        }
    } else {
        arOut = 0;
    }
    return arOut.m_pObject != 0;
}

template <class Mgr>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR> {
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& arHandle) {
        Mgr::GetSmartPointer(arHandle, *this);
    }
};
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) {
        pLock->LockForRead();
    }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }
    BSReadWriteLock* pLock;
};

namespace BuildABot {
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QBuildRobot();
}

struct ModIndexChain {
    bool** ppFlag;
    void* pMods;
    bool* pFlag;
    void** ppMods;
};

void BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(BSExtraData* apExtra, void* apFunctor);
void BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26(void* apFunctor, void* apPairList);

struct GlobalFormData {
    uint8_t pad00[0x50];
    BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* pRequired;
};
extern GlobalFormData* RobotWorkBench_DefaultBotRecipe_pForm;
extern const char* sMustBuildBaseBot_uValue_str;
extern const char* sBuildBaseBot_uValue_str;
extern const char* sCannotBuildBaseBot_uValue_str;
extern const char* sFavoriteComponents_uValue_str;
extern const char* sRequiredComponents_uValue_str;
extern const char string_624[];

namespace UIUtils {
    void PlayMenuSound(const char* apSound);
}

class ExamineMenu;
namespace ExamineConfirmMenu {
    class ICallback {
    public:
        ICallback(ExamineMenu* apMenu) : pThisMenu(apMenu) {}
        virtual ~ICallback() {}
        ExamineMenu* pThisMenu;
    };
    struct InitData {
        InitData(const char* apTitle, const char* apBody, bool abFlag);
        uint8_t pad[0x20];
    };
    struct InitDataBuild {
        InitDataBuild(
            const char* apTitle,
            const char* apItemName,
            const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>& arReq,
            const BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed);
        uint8_t pad[0x40];
    };
    struct InitDataScrap {
        InitDataScrap(
            const char* apTitle,
            const char* apBody,
            const char* apBtn,
            const BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator>& arReq);
        uint8_t pad[0x40];
    };
}

class WorkbenchMenuBase {
public:
    struct ModChoiceData {
        ~ModChoiceData();
        uint8_t pad[0x38];
    };
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void v60();
    virtual void v68();
    virtual void v70();
    virtual void v78();
    virtual void v80();
    virtual void v88();
    virtual void v90();
    virtual void v98();
    virtual void va0();
    virtual void va8();
    virtual void vb0();
    virtual void vb8();
    virtual void vc0();
    virtual void vc8();
    virtual void vd0();
    virtual void vd8();
    virtual void ve0();
    virtual void ve8();
    virtual void vf0();
    virtual void vf8();
    virtual void v100();
    virtual void v108();
    virtual void v110();
    virtual void v118();
    virtual void v120();
    virtual void v128();
    virtual void v130();
    virtual void v138();
    virtual void v140();
    virtual void v148();
    virtual void v150();
    virtual void v158();
    virtual void v160();
    virtual void v168();
    virtual void v170();
    virtual void v178();
    virtual const char* GetBuildName();

    bool GenerateBestRecipe(
        BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>* apRequired,
        const BGSInventoryList& arInv,
        BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed);
    uint8_t pad08[0x248];
    uint8_t Inventory[0x40]; // 0x250
};

class RobotModMenu;

class ExamineMenu : public WorkbenchMenuBase {
protected:
    void ShowConfirmMenu(ExamineConfirmMenu::InitData* apData, ExamineConfirmMenu::ICallback* apCallback);
};

namespace {
class BaseBotConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    BaseBotConfirmCallback(ExamineMenu* apMenu) : ICallback(apMenu) {}
};

class FavoriteMissingComponentsConfirmCallback : public ExamineConfirmMenu::ICallback {
public:
    FavoriteMissingComponentsConfirmCallback(ExamineMenu* apMenu, const BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator>& arMissing)
        : ICallback(apMenu), MissingItems(arMissing) {}
    BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator> MissingItems;
};
}

class RobotModMenu : public ExamineMenu {
public:
    void ShowBaseBotConfirm(bool ModBuildConfirm);
};

__forceinline ExamineConfirmMenu::InitData* MakeBuildData(
    void* apMem,
    RobotModMenu* apMenu,
    GlobalFormData* apGlobal,
    const BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> >& arConsumed)
{
    const BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator>& rReq = *apGlobal->pRequired;
    const char* pTitle = sBuildBaseBot_uValue_str;
    return reinterpret_cast<ExamineConfirmMenu::InitData*>(
        new (apMem) ExamineConfirmMenu::InitDataBuild(pTitle, reinterpret_cast<WorkbenchMenuBase*>(apMenu)->GetBuildName(), rReq, arConsumed));
}

// src: PC_PDB_2019 0x140bade50
void RobotModMenu::ShowBaseBotConfirm(bool ModBuildConfirm) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprobot(BuildABot::QBuildRobot());

    BGSInventoryList* pInv = sprobot->pInventoryList;
    BSExtraData* pExtra = 0;
    {
        BSAutoReadLock lock(pInv->Lock);
        pExtra = pInv->Extra.GetExtraData(0x35);
    }

    BSTArray<WorkbenchMenuBase::ModChoiceData, BSTArrayHeapAllocator> Mods;
    bool bFound = false;
    ModIndexChain chain;
    chain.pMods = &Mods;
    chain.pFlag = &bFound;
    chain.ppMods = &chain.pMods;
    chain.ppFlag = &chain.pFlag;
    BGSObjectInstanceExtra_ForEachModIndexData_lambda_c3fe7db8(pExtra, &chain);

    BSScrapArray<BSTTuple<TESBoundObject*, uint32_t> > totalConsumedItems;
    GlobalFormData* pGlobal = RobotWorkBench_DefaultBotRecipe_pForm;
    bool bRecipeOk = false;
    BSTArray<BSTTuple<TESBoundObject*, uint32_t>, BSTArrayHeapAllocator> requiredCopy;

    if (pGlobal) {
        bRecipeOk = GenerateBestRecipe(pGlobal->pRequired, *reinterpret_cast<const BGSInventoryList*>(&this->Inventory), totalConsumedItems);
        void* pRequiredCopyPtr = &requiredCopy;
        BGSTypedFormValuePair_ForEachPair_lambda_e45f1b26(&pRequiredCopyPtr, pGlobal->pRequired);
    }

    if (ModBuildConfirm) {
        if (bRecipeOk) {
            UIUtils::PlayMenuSound("UIMenuCancel");
            void* pMem = MemoryManager::Instance().Allocate(0x20, 0, false);
            ExamineConfirmMenu::InitData* pData = pMem ? new (pMem) ExamineConfirmMenu::InitData(sMustBuildBaseBot_uValue_str, string_624, false) : 0;
            ShowConfirmMenu(pData, 0);
        } else {
            void* pCbMem = MemoryManager::Instance().Allocate(0x28, 0, false);
            FavoriteMissingComponentsConfirmCallback* pFavCb = pCbMem ? new (pCbMem) FavoriteMissingComponentsConfirmCallback(this, requiredCopy) : 0;
            void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
            ExamineConfirmMenu::InitData* pScrap = pDataMem ? reinterpret_cast<ExamineConfirmMenu::InitData*>(
                new (pDataMem) ExamineConfirmMenu::InitDataScrap(sCannotBuildBaseBot_uValue_str, sFavoriteComponents_uValue_str, sRequiredComponents_uValue_str, requiredCopy)) : 0;
            ShowConfirmMenu(pScrap, pFavCb);
        }
    } else if (bRecipeOk) {
        void* pCbMem = MemoryManager::Instance().Allocate(0x10, 0, false);
        BaseBotConfirmCallback* pBotCb = pCbMem ? new (pCbMem) BaseBotConfirmCallback(this) : 0;
        void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
        ExamineConfirmMenu::InitData* pBuild = pDataMem ? MakeBuildData(pDataMem, this, pGlobal, totalConsumedItems) : 0;
        ShowConfirmMenu(pBuild, pBotCb);
    } else {
        void* pCbMem = MemoryManager::Instance().Allocate(0x28, 0, false);
        FavoriteMissingComponentsConfirmCallback* pFavCb = pCbMem ? new (pCbMem) FavoriteMissingComponentsConfirmCallback(this, requiredCopy) : 0;
        void* pDataMem = MemoryManager::Instance().Allocate(0x40, 0, false);
        ExamineConfirmMenu::InitData* pScrap = pDataMem ? reinterpret_cast<ExamineConfirmMenu::InitData*>(
            new (pDataMem) ExamineConfirmMenu::InitDataScrap(sCannotBuildBaseBot_uValue_str, sFavoriteComponents_uValue_str, sRequiredComponents_uValue_str, requiredCopy)) : 0;
        ShowConfirmMenu(pScrap, pFavCb);
    }

    UIUtils::PlayMenuSound("UIMenuPopUpGeneric");
}
}   // namespace ns_RobotModMenu_ShowBaseBotConfirm
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
