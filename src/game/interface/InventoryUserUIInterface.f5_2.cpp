// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include <intrin.h>
#include <new>

// @f4 0x140aed830
#pragma push_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_InventoryUserUIUtils_PopulateItemCardInfo_Helper {
// Q14: opts in to the shared header's inline DecRef (kit 2026-12-15.2), which gives the lock dec forms of the listing
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS


namespace Scaleform {
class RefCountVImpl {
public:
    void AddRef();
};
template<class T> class Ptr {
public:
    explicit Ptr(T* object) { if (object) object->AddRef(); value = object; }
    ~Ptr() { if (value) value->Release(); }
    T* operator->() const { return value; }
    T* value;
};

namespace GFx {
class Value;
class Movie : public RefCountVImpl {
public:
    void CreateArray(Value* value);
    void Release();
};
class Value {
public:
    class ObjectInterface {
    public:
        bool GetMember(void* object, const char* name, Value* result, bool displayObject) const;
        bool SetMember(void* object, const char* name, const Value& value, bool displayObject);
        bool HasMember(void* object, const char* name, bool displayObject) const;
        bool RemoveElements(void* object, unsigned index, int count);
        void ObjectAddRef(Value* value, void* object);
        void ObjectRelease(Value* value, void* object);

        void* vtable;
        Movie* movie;
    };
    ObjectInterface* objectInterface;
    enum Kind { Undefined, Boolean = 2, Int = 3, String = 6, UInt = 4, Number = 5, Display = 10, Managed = 0x40, Mask = 0x8f } type;
    union { void* object; bool boolean; const char* text; double number; uint32_t integer; } data;
    uint64_t auxiliary;
    Value() : objectInterface(0), type(Undefined) {}
    explicit Value(double number) : objectInterface(0), type(Number) { data.number = number; }
    explicit Value(uint32_t number) : objectInterface(0), type(UInt) { data.integer = number; }
    explicit Value(bool value) : objectInterface(0), type(Boolean) { data.boolean = value; }
    explicit Value(int value) : objectInterface(0), type(Int) { data.integer = value; }
    explicit Value(const char* value) : objectInterface(0), type(String) { data.text = value; }
    Value(const Value& other)
        : objectInterface(0), type(other.type), data(other.data), auxiliary(other.auxiliary) {
        if (IsManaged()) {
            objectInterface = other.objectInterface;
            objectInterface->ObjectAddRef(this, data.object);
        }
    }
    ~Value() { Release(); }
    bool IsManaged() const { return (type & Managed) != 0; }
    bool IsDisplay() const { return (type & Mask) == Display; }
    void Release();
    void Set(const char* text, const Value& input);
    bool Read(const char* name, Value& output);
    void ClearElements();
};
} }

typedef BSFixedString FixedString;
typedef Scaleform::GFx::Value MovieValue;
using Scaleform::GFx::Movie;

static_assert(sizeof(MovieValue) == 32, "GFx value layout");
extern const char string_617[]; // ItemCardInfoList
extern const char string_618[]; // showAsDescription
extern const char string_619[]; // %u/%u
extern const char string_620[]; // components
extern const char string_621[]; // precision
extern const char string_139[]; // -
extern const char string_6[]; // %u
extern const char string_2[]; // empty string

inline void Scaleform::GFx::Value::Release() {
    if (IsManaged()) {
        objectInterface->ObjectRelease(this, data.object);
        objectInterface = 0;
    }
    type = Undefined;
}
inline void Scaleform::GFx::Value::Set(const char* text, const MovieValue& input) {
    objectInterface->SetMember(data.object, text, input, IsDisplay());
}
inline bool Scaleform::GFx::Value::Read(const char* name, MovieValue& output) {
    return objectInterface->GetMember(data.object, name, &output, IsDisplay());
}
inline void Scaleform::GFx::Value::ClearElements() { objectInterface->RemoveElements(data.object, 0, -1); }

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// Q14: offset access for fields the shared headers do not declare yet (keyword lists, effect lists, weapon flags); to be replaced by header fields
template<class T, class O>
inline T& Field(O* object, size_t offset) {
    return *reinterpret_cast<T*>(reinterpret_cast<char*>(object)+offset);
}


class TESEnchantableForm { public: virtual ~TESEnchantableForm(); void* enchantment; };
// Q14: stand-in instance data; slots +0x08..+0x30 are placeholders up to the enchantment list getter at +0x38
class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
    virtual void vfunc_08();
    virtual void vfunc_10();
    virtual void vfunc_18();
    virtual void vfunc_20();
    virtual void vfunc_28();
    virtual void vfunc_30();
    virtual void* GetEnchantmentsStandIn();   // +0x38
};
typedef TBO_InstanceData InstanceData;

struct Instance {
    TESForm* form;
    InstanceData* data;
};
inline void Drop(Instance& instance) {
    TBO_InstanceData* data = instance.data;
    if (data && data->DecRef() == 0)
        delete data;
}

class BGSObjectInstance : public Instance {
public:
    BGSObjectInstance(TESForm* form, TBO_InstanceData* data);
    ~BGSObjectInstance() { Drop(*this); }
};

class BGSInventoryItem {
public:
    TESForm* form;
    class Stack {
    public:
        void* vtable;
        uint64_t state;
        Stack* next;
        void* extra;
    };
    Stack* stack;

    TBO_InstanceData* GetInstanceData(unsigned stackID) const;
    const Stack* GetStackAt(unsigned stackID) const;
    int GetInventoryValue(unsigned stackID, bool inspectOwnership) const;
};
typedef BGSInventoryItem::Stack Stack;
static_assert(sizeof(BGSInventoryItem) == 16, "Inventory item layout");

template<class T, class U>
struct BSTTuple {
    T item;
    U index;
};

typedef BSTTuple<const BGSInventoryItem*, unsigned> ComparedItem;
typedef BSTTuple<unsigned, float> Stat;
struct Component { TESForm* form; unsigned count; };
struct Effect { float magnitude; uint32_t area,duration; void* setting; };
template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    ~BSTArray() {
        if (this->data) {
            this->Deallocate();
            this->size = 0;
        }
    }
    // Q14: reverse bounds of the stand-in array (last element, one before the first)
    T* rbegin() const { return !this->size ? 0 : static_cast<T*>(this->data) + (this->size - 1); }
    T* rend() const { return !this->size ? 0 : static_cast<T*>(this->data) - 1; }
    // Q14: stand-in iterator (a plain aggregate around the element pointer) for range-for loops
    struct iterator {
        iterator(T* p) : ptr(p) {}
        T* ptr;
        bool operator==(const iterator& rhs) const { return ptr == rhs.ptr; }
        bool operator!=(const iterator& rhs) const { return !(*this == rhs); }
        T& operator*() const { return *ptr; }
        iterator& operator++() { ++ptr; return *this; }
    };
    iterator begin() const { return iterator(!this->size ? 0 : static_cast<T*>(this->data)); }
    iterator end() const { return iterator(!this->size ? 0 : static_cast<T*>(this->data) + this->size); }
    T* QBegin() const { return !this->size ? 0 : static_cast<T*>(this->data); } // Q14: element pointer for the in-place walks
    T* QEnd() const { return !this->size ? 0 : static_cast<T*>(this->data) + this->size; }
};

template<class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

class DynamicMemoryManagementPol;
// src: PC_PDB_2019 (BSStringT layout: pString, sLen, sMaxLen)
template<class Char, int Length, class Policy> class BSStringT {
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    ~BSStringT() {
        Char* text = pString; // Q14: buffer read once for its release
        if (text)
            MemoryManager::Instance().Deallocate(text, false);
    }
    Char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
template<> BSTArray<BSString, BSScrapArrayAllocator>::~BSTArray();

static_assert(sizeof(BSScrapArray<ComparedItem>) == 32, "Comparison array layout");
static_assert(sizeof(Stat) == 8, "Damage and resistance entry layout");

// Q14: stand-in for the player actor; slots after TESForm's are placeholders up to the weight adjustment at +0x3c8
struct Actor : public TESForm {
    virtual void vfunc_250();
    virtual void vfunc_258();
    virtual void vfunc_260();
    virtual void vfunc_268();
    virtual void vfunc_270();
    virtual void vfunc_278();
    virtual void vfunc_280();
    virtual void vfunc_288();
    virtual void vfunc_290();
    virtual void vfunc_298();
    virtual void vfunc_2a0();
    virtual void vfunc_2a8();
    virtual void vfunc_2b0();
    virtual void vfunc_2b8();
    virtual void vfunc_2c0();
    virtual void vfunc_2c8();
    virtual void vfunc_2d0();
    virtual void vfunc_2d8();
    virtual void vfunc_2e0();
    virtual void vfunc_2e8();
    virtual void vfunc_2f0();
    virtual void vfunc_2f8();
    virtual void vfunc_300();
    virtual void vfunc_308();
    virtual void vfunc_310();
    virtual void vfunc_318();
    virtual void vfunc_320();
    virtual void vfunc_328();
    virtual void vfunc_330();
    virtual void vfunc_338();
    virtual void vfunc_340();
    virtual void vfunc_348();
    virtual void vfunc_350();
    virtual void vfunc_358();
    virtual void vfunc_360();
    virtual void vfunc_368();
    virtual void vfunc_370();
    virtual void vfunc_378();
    virtual void vfunc_380();
    virtual void vfunc_388();
    virtual void vfunc_390();
    virtual void vfunc_398();
    virtual void vfunc_3a0();
    virtual void vfunc_3a8();
    virtual void vfunc_3b0();
    virtual void vfunc_3b8();
    virtual void vfunc_3c0();
    virtual float AdjustItemWeight(TESForm* apObject, const Stack* apStack, float afWeight, void* apUnused);   // +0x3c8
};
// Q14: stand-in for the bound object's own virtual slots after TESForm's (+0x258 magic item, +0x2b8 default instance data)
class TESBoundObject : public TESForm {
public:
    virtual void vfunc_250();
    virtual void* GetMagicItemStandIn();   // +0x258
    virtual void vfunc_260();
    virtual void vfunc_268();
    virtual void vfunc_270();
    virtual void vfunc_278();
    virtual void vfunc_280();
    virtual void vfunc_288();
    virtual void vfunc_290();
    virtual void vfunc_298();
    virtual void vfunc_2a0();
    virtual void vfunc_2a8();
    virtual void vfunc_2b0();
    virtual TBO_InstanceData* GetDefaultInstanceDataStandIn();   // +0x2b8
};
struct CompareLambda { const BGSInventoryItem*& target; unsigned& index; CompareLambda(const BGSInventoryItem*& t, unsigned& i) : target(t), index(i) {} };
struct CachedInstance { Instance value; bool ready; CompareLambda func; CachedInstance(const CompareLambda& f) : ready(false), func(f) {} };
struct EffectContext { bool* skill; Movie** movie; MovieValue* row; TESForm** source; MovieValue* array; };
struct ComponentContext { Movie** movie; MovieValue* array; };
struct RowContext { MovieValue* value; MovieValue* array; MovieValue* row; };

float TESWeightForm_GetFormWeight(TESForm*,InstanceData*);
void IUUIIUtils_AddItemCardInfoEntry(MovieValue*,MovieValue*,FixedString*,MovieValue*,float,float,float);
int lambda_594ce6ab_operator_call(EffectContext*,Effect*);
int lambda_ca715b8d_operator_call(ComponentContext*,TESForm*,unsigned);
int lambda_8372f29c_operator_call(RowContext*,TESForm*,unsigned);
int lambda_f530f1fc_operator_call(RowContext*,Effect*);
void BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(void*,RowContext*);
const char* ActorValueInfo_QAbbreviation(void*);
float EffectItem_GetMagnitude(Effect*);
const char* BSFixedString_QString(FixedString*);
FixedString* BSFixedStringCS_ctor_char(FixedString*, const char*);
void BSFixedStringCS_dtor(FixedString*);
TESForm* PowerArmor_GetBatteryKeyword();
TESForm* PowerArmor_GetArmorKeyword();
FixedString* BSFixedStringCS_QEmptyString();
float ExtraDataList_GetHealthPerc(void*);
int FormatTextBuffer(char*,size_t,const char*,...);
extern float PowerArmor_fNewBatteryCapacity_uValue_str;
extern unsigned uAmmoWeightPrecision_uValue_str;
extern Actor* pPlayer_2;
extern TESForm* ObjectTypeSyringerAmmo_DO_pForm;
extern FixedString PipboyInventoryData_DamageTypeKeySC,PipboyInventoryData_ItemCardWeightKeySC,PipboyInventoryData_ItemCardValueKeySC,PipboyInventoryData_ItemCardAccuracyKeySC,PipboyInventoryData_ItemCardRangeKeySC,PipboyInventoryData_ItemCardAttackSpeedKeySC,PipboyInventoryData_ItemCardRoFKeySC,PipboyInventoryData_ItemCardDamageKeySC,PipboyInventoryData_ItemCardHealthKeySC,PipboyInventoryData_ItemCardDefenseRatingKeySC,PipboyInventoryData_ItemCardChargeKeySC;
extern void* BSTSingletonSDMBase_pinstanceS_26;
void* ExtraDataList_GetLegendaryMod(void*);
void TESDescription_GetDescription(void*,BSString*,unsigned);
void* ExtraDataList_GetInstanceData(void*);
void* ExtraDataList_GetEnchantment(void*);
float ExtraDataList_GetHealth(void*,TESForm*);
unsigned TESHealthForm_GetFormHealth(TESForm*,void*);
bool PowerArmor_QActorInPowerArmor(Actor*);
void* InterfaceStrings_QPowerArmorModMenu();
bool UI_GetMenuOpen_BSFixedString(void*,void*);
inline bool IsPowerArmorModMenuOpen() { void* ui = BSTSingletonSDMBase_pinstanceS_26; return UI_GetMenuOpen_BSFixedString(ui, InterfaceStrings_QPowerArmorModMenu()); }
void PipboyInventoryUtils_FillResistTypeInfo(const BGSInventoryItem*, const Stack*, BSScrapArray<Stat>*, float);
extern const float real_3f800000; // 1.0
extern const float real_7f7fffff; // maximum finite float
extern const float real_3f000000; // 0.5
void PipboyInventoryUtils_FillDamageTypeInfo(const BGSInventoryItem*, const Stack*, BSScrapArray<Stat>*);
bool PipboyInventoryUtils_DoSlotsOverlap(TESForm*,TESForm*);
bool TESAmmo_GetReloadsWithAmmoRef(void*);
unsigned TESObjectREFR_GetInventoryObjectCount(Actor*,void*);
Instance* BSTCachedCalculation_lambda_6e506556_operator_call(CachedInstance*);
int TESObjectWEAP_GetMeleeAttackSpeed(TESForm*);
const char* TESObjectWEAP_GetMeleeAttackSpeedLabel(int);
float CombatFormulas_GetWeaponDisplayRateOfFire(TESForm*,InstanceData*);
float CombatFormulas_GetWeaponDisplayRange(Instance*);
float CombatFormulas_GetWeaponDisplayAccuracy(Instance*,unsigned);
namespace detail {template<class C, bool CaseSensitive> class BSFixedString { public: const char* text; };}
const char* GetTextAfterLocalizationId(const detail::BSFixedString<char,true>&);

struct KeywordList {
    virtual ~KeywordList();
    virtual bool Has(TESForm*,void*);
};
inline InstanceData* DefaultData(TESForm* form) {
    return static_cast<TESBoundObject*>(form)->GetDefaultInstanceDataStandIn();
}
inline void Number(MovieValue& value,double number) {
    value.Release(); value.type=MovieValue::Number; value.data.number=number;
}
inline void Text(MovieValue& value,const char* text) {
    value.Release(); value.type=MovieValue::String; value.data.text=text;
}
// Q14: type-erased iterator holder used by the engine's C++03 FOREACH loops
struct auto_any_base { operator bool() const { return false; } };
template <typename T> struct auto_any : auto_any_base {
    auto_any(const T& t) : item(t) {}
    mutable T item;
};
template <typename T> inline auto_any<T> contain(const T& t) { return t; }
template <typename T> inline T& auto_any_cast(const auto_any_base& a) {
    return static_cast<const auto_any<T>&>(a).item;
}

namespace InventoryUserUIUtils {
// src: PC_PDB_2019 0x140aed830
void PopulateItemCardInfo_Helper(Scaleform::GFx::Value& arMenuObj, const BGSInventoryItem& arItem,
                                 unsigned aItemStackID, BSScrapArray<ComparedItem>& aComparisonItems,
                                 bool aForceArmorCompare) {
    Scaleform::Ptr<Movie> movie(arMenuObj.objectInterface->movie);
    MovieValue array(arMenuObj);
    bool hasComparison=aComparisonItems.size!=0;
    TESForm* form=arItem.form;
    MovieValue row;
    MovieValue value;
    BGSObjectInstance instance(form, arItem.GetInstanceData(aItemStackID));
    if ((array.type & MovieValue::Mask)!=9) arMenuObj.Read(string_617,array);
    if ((array.type & MovieValue::Mask)==9) array.ClearElements();
    else movie->CreateArray(&array);
    if (form) {
        const float notCompared = real_7f7fffff;
        const float unitScale = real_3f800000;
        switch (form->cFormType) {
        case 0x1d: {
            BSScrapArray<Stat> armor;
            const Stack* stack=arItem.GetStackAt(aItemStackID);
            PipboyInventoryUtils_FillResistTypeInfo(&arItem, stack, &armor, unitScale);
            bool powered=Field<KeywordList>(form,0x210).Has(PowerArmor_GetArmorKeyword(),0);
            bool wearing=PowerArmor_QActorInPowerArmor(pPlayer_2) || IsPowerArmorModMenuOpen();
            bool ignoreComparison=powered!=wearing;
            BSScrapArray<Stat> previous;
            if (const auto_any_base& cur = contain(aComparisonItems.begin())) {} else
            if (const auto_any_base& end = contain(aComparisonItems.end())) {} else
            for (; auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur) != auto_any_cast<BSScrapArray<ComparedItem>::iterator>(end); ++auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur))
                if (bool once = false) {} else
                for (const ComparedItem& selection = *auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur); !once; once = true) {
                const BGSInventoryItem* current=selection.item;
                unsigned selected=selection.index;
                if (PipboyInventoryUtils_DoSlotsOverlap(form,current->form))
                    PipboyInventoryUtils_FillResistTypeInfo(current, current->GetStackAt(selected), &previous, unitScale);
            }
            if (const auto_any_base& cur = contain(armor.begin())) {} else
            if (const auto_any_base& end = contain(armor.end())) {} else
            for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                if (bool once = false) {} else
                for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) {
                float delta=entry.index;
                unsigned kind=entry.item;
                if (const auto_any_base& cur = contain(previous.begin())) {} else
                if (const auto_any_base& end = contain(previous.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& old = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true)
                    if (old.item==kind) delta-=old.index;
                if (ignoreComparison) delta=0;
                Number(value,entry.index);
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardDefenseRatingKeySC,&value,delta,notCompared,notCompared);
                row.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(kind));
            }
            const Stack* selected=arItem.GetStackAt(aItemStackID);
            if (Field<KeywordList>(form,0x210).Has(PowerArmor_GetArmorKeyword(),0) && selected) {
                float health=ExtraDataList_GetHealth(selected->extra,form);
                if (health>=0) {
                    unsigned maximum=TESHealthForm_GetFormHealth(form,ExtraDataList_GetInstanceData(selected->extra));
                    char text[260]="\0";
                    FormatTextBuffer(text,sizeof(text),string_619,static_cast<unsigned>(health),maximum);
                    Text(value,text);
                    IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardHealthKeySC,&value,0,notCompared,notCompared);
                }
            }
            void* data=selected ? ExtraDataList_GetInstanceData(selected->extra) : 0;
            if (!data) data=DefaultData(form);
            if (data) {
                RowContext visit={&value,&array,&row};
                BSTArray<Component>* modifiers=Field<BSTArray<Component>*>(data,0x38);
                if (modifiers)
                    for (auto it=modifiers->QBegin(),end=modifiers->QEnd();it!=end;it++)
                        if (!lambda_8372f29c_operator_call(&visit,it->form,it->count)) break;
            }
            void* extra=selected ? selected->extra : 0;
            RowContext enchantVisit={&value,&array,&row};
            void* current=instance.data; // Q14: read before the cast
            TESEnchantableForm* ench=dynamic_cast<TESEnchantableForm*>(instance.form);
            if (ench) {
                if (!current && extra) current=ExtraDataList_GetInstanceData(extra);
                if (current) {
                    void* set=static_cast<TBO_InstanceData*>(current)->GetEnchantmentsStandIn();
                    if (set) BSTArray_EnchantmentItem_BSTArrayHeapAllocator_ForEach_lambda_e5574e48(set,&enchantVisit);
                }
                void* enchantment=ench->enchantment;
                if (!enchantment && extra) enchantment=ExtraDataList_GetEnchantment(extra);
                if (enchantment) {
                    RowContext visit={&value,&array,&row};
                    BSTArray<Effect*>& effects=Field<BSTArray<Effect*> >(enchantment,0x98);
                    for (auto it=effects.QBegin(),end=effects.QEnd();it!=end;it++)
                        if (lambda_f530f1fc_operator_call(&visit,*it)!=1) break;
                }
            }
            {
                void* source=ExtraDataList_GetLegendaryMod(stack->extra);
                if (source) {
                    BSString legendaryDesc;
                    TESDescription_GetDescription(&Field<char>(source,0x30),&legendaryDesc,0);
                    FixedString label;
                    IUUIIUtils_AddItemCardInfoEntry(&array,&row,BSFixedStringCS_ctor_char(&label,legendaryDesc.pString ? legendaryDesc.pString : string_2),&value,0,notCompared,notCompared);
                    BSFixedStringCS_dtor(&label);
                    row.Set(string_618, MovieValue(true));
                }
            }
            break;
        }
        case 0x23: {
            MovieValue components;
            if (arMenuObj.Read(string_620,components)) components.ClearElements();
            else movie->CreateArray(&components);
            BSTArray<Component>* list=Field<BSTArray<Component>*>(form,0x158);
            ComponentContext visit={&movie.value,&components};
            if (list)
                for (auto it=list->QBegin(),end=list->QEnd();it!=end;it++)
                    if (!lambda_ca715b8d_operator_call(&visit,it->form,it->count)) break;
            if (arMenuObj.objectInterface->HasMember(arMenuObj.data.object,string_620,arMenuObj.IsDisplay()))
                arMenuObj.Set(string_620,components);
            else {
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,BSFixedStringCS_QEmptyString(),&value,0,notCompared,notCompared);
                row.Set(string_620,components);
            }
            break;
        }
        case 0x2b: {
            BGSObjectInstance weapon(instance.form, instance.data);
            InstanceData* weaponData=weapon.data ? weapon.data : (weapon.form ? DefaultData(weapon.form) : 0);
            void* ammo=weaponData ? Field<void*>(weaponData,0x68) : Field<void*>(form,0x200);
            const BGSInventoryItem* other=0;
            unsigned otherIndex=0;
            bool thrown=static_cast<uint8_t>(Field<uint8_t>(form,0x2cf)-10)<=1;
            if (const auto_any_base& cur = contain(aComparisonItems.begin())) {} else
            if (const auto_any_base& end = contain(aComparisonItems.end())) {} else
            for (; auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur) != auto_any_cast<BSScrapArray<ComparedItem>::iterator>(end); ++auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur))
                if (bool once = false) {} else
                for (const ComparedItem& selection = *auto_any_cast<BSScrapArray<ComparedItem>::iterator>(cur); !once; once = true) {
                TESForm* candidate=selection.item->form;
                if (candidate) {
                    if ((thrown && static_cast<uint8_t>(Field<uint8_t>(candidate,0x2cf)-10)<=1) ||
                        (!thrown && !(static_cast<uint8_t>(Field<uint8_t>(candidate,0x2cf)-10)<=1))) {
                    other=selection.item;
                    otherIndex=selection.index;
                    }
                }
            }
            TESForm* otherForm=other ? other->form : 0;
            CachedInstance comparison(CompareLambda(other, otherIndex));
            InstanceData* oldData;
            if (other) {
                Instance* old=BSTCachedCalculation_lambda_6e506556_operator_call(&comparison);
                oldData=old->data ? old->data : (old->form ? DefaultData(old->form) : 0);
            } else {
                oldData=0;
            }
            if (ammo) {
                char text[260]="\0";
                if (TESAmmo_GetReloadsWithAmmoRef(ammo) && Field<void*>(pPlayer_2,0xd80)) {
                    FormatTextBuffer(text,sizeof(text),string_139);
                } else {
                    FormatTextBuffer(text,sizeof(text),string_6,TESObjectREFR_GetInventoryObjectCount(pPlayer_2,ammo));
                }
                Text(value,text);
                FixedString name;
                const char* ammoName=GetTextAfterLocalizationId(Field<detail::BSFixedString<char,true> >(ammo,0x178));
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,BSFixedStringCS_ctor_char(&name,ammoName),&value,0,notCompared,notCompared);
                BSFixedStringCS_dtor(&name);
                row.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(10u));
            }
            if (static_cast<unsigned>(Field<int8_t>(form,0x2cf)+1)<=7) {
                int speed=TESObjectWEAP_GetMeleeAttackSpeed(form);
                float delta=otherForm ? static_cast<float>(speed-TESObjectWEAP_GetMeleeAttackSpeed(otherForm)) : 0;
                Text(value,TESObjectWEAP_GetMeleeAttackSpeedLabel(speed));
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardAttackSpeedKeySC,&value,delta,notCompared,notCompared);
            } else {
                float rate=CombatFormulas_GetWeaponDisplayRateOfFire(form,weaponData);
                float delta=otherForm && oldData ? rate-CombatFormulas_GetWeaponDisplayRateOfFire(otherForm,oldData) : 0;
                Number(value,rate);
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardRoFKeySC,&value,delta,notCompared,notCompared);
                float range=CombatFormulas_GetWeaponDisplayRange(&weapon);
                delta=otherForm ? range-CombatFormulas_GetWeaponDisplayRange(BSTCachedCalculation_lambda_6e506556_operator_call(&comparison)) : 0;
                Number(value,range);
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardRangeKeySC,&value,delta,notCompared,notCompared);
                float accuracy=CombatFormulas_GetWeaponDisplayAccuracy(&weapon,0);
                delta=otherForm ? accuracy-CombatFormulas_GetWeaponDisplayAccuracy(BSTCachedCalculation_lambda_6e506556_operator_call(&comparison),0) : 0;
                Number(value,accuracy);
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardAccuracyKeySC,&value,delta,notCompared,notCompared);
            }
            {
                BSScrapArray<Stat> damage;
                const Stack* stack=arItem.GetStackAt(aItemStackID);
                PipboyInventoryUtils_FillDamageTypeInfo(&arItem,stack,&damage);
                BSScrapArray<Stat> previous;
                if (other) PipboyInventoryUtils_FillDamageTypeInfo(other,other->GetStackAt(otherIndex),&previous);
                float total=0,oldTotal=0;
                if (const auto_any_base& cur = contain(damage.begin())) {} else
                if (const auto_any_base& end = contain(damage.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) total+=entry.index;
                if (const auto_any_base& cur = contain(previous.begin())) {} else
                if (const auto_any_base& end = contain(previous.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) oldTotal+=entry.index;
                if (const auto_any_base& cur = contain(damage.begin())) {} else
                if (const auto_any_base& end = contain(damage.end())) {} else
                for (; auto_any_cast<BSScrapArray<Stat>::iterator>(cur) != auto_any_cast<BSScrapArray<Stat>::iterator>(end); ++auto_any_cast<BSScrapArray<Stat>::iterator>(cur))
                    if (bool once = false) {} else
                    for (const Stat& entry = *auto_any_cast<BSScrapArray<Stat>::iterator>(cur); !once; once = true) {
                    unsigned kind=entry.item;
                    Number(value,entry.index);
                    IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardDamageKeySC,&value,total-oldTotal,total,oldTotal);
                    row.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(kind));
                }
                {
                    void* source=ExtraDataList_GetLegendaryMod(stack->extra);
                    if (source) {
                        BSString legendaryDesc;
                        TESDescription_GetDescription(&Field<char>(source,0x30),&legendaryDesc,0);
                        FixedString label;
                        IUUIIUtils_AddItemCardInfoEntry(&array,&row,BSFixedStringCS_ctor_char(&label,legendaryDesc.pString ? legendaryDesc.pString : string_2),&value,0,notCompared,notCompared);
                        BSFixedStringCS_dtor(&label);
                        row.Set(string_618, MovieValue(true));
                    }
                }
            }
            if (comparison.ready) {Drop(comparison.value);comparison.ready=false;}
            break;
        }
        case 0x2c:
            if (Field<KeywordList>(form,0x138).Has(PowerArmor_GetBatteryKeyword(),0)) {
                char text[260]="\0";
                const Stack* stack=arItem.GetStackAt(aItemStackID);
                float charge;
                if (stack) {
                    charge=ExtraDataList_GetHealthPerc(stack->extra);
                    if (!(charge>=0)) charge=unitScale;
                } else {
                    charge=0;
                }
                FormatTextBuffer(text,sizeof(text),string_619,static_cast<unsigned>(charge*PowerArmor_fNewBatteryCapacity_uValue_str),static_cast<unsigned>(PowerArmor_fNewBatteryCapacity_uValue_str));
                Text(value,text);
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardChargeKeySC,&value,0,notCompared,notCompared);
                row.Set(BSFixedString_QString(&PipboyInventoryData_DamageTypeKeySC), MovieValue(10u));
            }
            break;
        case 0x30: {
            BSScrapArray<BSString> keywordElementsA;
            TESForm* source=form;
            bool skill=Field<KeywordList>(source,0x80).Has(ObjectTypeSyringerAmmo_DO_pForm,0);
            EffectContext visit={&skill,&movie.value,&row,&source,&array};
            BSTArray<Effect*>& list=Field<BSTArray<Effect*> >(source,0x98);
            for (auto it=list.QBegin(),end=list.QEnd();it!=end;it++)
                if (lambda_594ce6ab_operator_call(&visit,*it)!=1) break;
            break;
        }
        }
        if (form->IsWater()) { // Q14: the listing calls slot +0x188 here (the magic-item test); the shared header names that slot IsWater
            void* magic=static_cast<TESBoundObject*>(form)->GetMagicItemStandIn();
            TESForm* effects=Field<TESForm*>(magic,0x1c0);
            BSTArray<Effect*> copy;
            BSTArray<Effect*>& list=Field<BSTArray<Effect*> >(effects,0x98);
            for (auto it=list.QBegin(),end=list.QEnd();it!=end;it++) {
                Effect* entry=*it;
                unsigned pos=copy.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&copy),copy.capacity,sizeof(entry));
                if (pos!=~0u) new(static_cast<Effect**>(copy.data)+pos) Effect*(entry);
            }
            if (const auto_any_base& rcur = contain(copy.rbegin())) {} else
            for (Effect**& iter = auto_any_cast<Effect**>(rcur); iter!=copy.rend(); --iter) {
                float power=EffectItem_GetMagnitude(*iter);
                if (power<unitScale) {
                    power=unitScale;
                } else {
                    int base=static_cast<int>(power);
                    power=static_cast<float>(base+(power-static_cast<float>(base)>=0.5f));
                }
                Number(value,power);
                char label[260]="\0";
                void* actorValue=Field<void*>((*iter)->setting,0xd8);
                if (actorValue) {
                    const char* name=ActorValueInfo_QAbbreviation(actorValue);
                    if (name && *name) strcpy_s(label,sizeof(label),ActorValueInfo_QAbbreviation(actorValue));
                }
                FixedString name;
                IUUIIUtils_AddItemCardInfoEntry(&array,&row,BSFixedStringCS_ctor_char(&name,label),&value,0,notCompared,notCompared);
                BSFixedStringCS_dtor(&name);
            }
        } else {
            const BGSInventoryItem* pcompareItem=0;
            unsigned compareStackID=0;
            if (hasComparison && (form->cFormType!=0x1d || aForceArmorCompare)) {
                pcompareItem=static_cast<ComparedItem*>(aComparisonItems.data)[0].item;
                compareStackID=static_cast<ComparedItem*>(aComparisonItems.data)[0].index;
            }
            const Stack* stack=arItem.GetStackAt(aItemStackID);
            float weight=TESWeightForm_GetFormWeight(form,instance.data);
            if (!(weight>0)) weight=0;
            if (stack)
                weight=pPlayer_2->AdjustItemWeight(form,stack,weight,0);
            float old=weight;
            if (pcompareItem && pcompareItem->form) {
                const Stack* comparisonStack=pcompareItem->GetStackAt(compareStackID);
                TESForm* compareForm=pcompareItem->form; // Q14: read between the two calls
                old=TESWeightForm_GetFormWeight(compareForm,pcompareItem->GetInstanceData(compareStackID));
                if (!(old>0)) old=0;
                if (comparisonStack)
                    old=pPlayer_2->AdjustItemWeight(pcompareItem->form,comparisonStack,old,0);
            }
            float weightDiff=old-weight; // Q14: difference computed before the value is set
            Number(value,weight);
            IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardWeightKeySC,&value,weightDiff,old,weight);
            row.Set(string_621, MovieValue(form->cFormType == 0x2c ? uAmmoWeightPrecision_uValue_str : 1u));
            int price=arItem.GetInventoryValue(aItemStackID, false);
            float difference=pcompareItem ? static_cast<float>(price-pcompareItem->GetInventoryValue(compareStackID, false)) : 0;
            value.Release(); value.type=MovieValue::Int; value.data.integer=price;
            IUUIIUtils_AddItemCardInfoEntry(&array,&row,&PipboyInventoryData_ItemCardValueKeySC,&value,difference,notCompared,notCompared);
        }
    }
    if ((arMenuObj.type & MovieValue::Mask)!=9) arMenuObj.Set(string_617,array);
}
}
}   // namespace ns_InventoryUserUIUtils_PopulateItemCardInfo_Helper
#pragma pop_macro("BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS")
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
