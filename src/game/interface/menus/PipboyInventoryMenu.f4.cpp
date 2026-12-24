// Functions of game/interface/menus/PipboyInventoryMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <new>
#include <intrin.h>

// @f4 0x140b8d5c0
namespace ns_PipboyInventoryMenu_UpdateData {
// PipboyInventoryMenu virtual slot 2: rebuilds the inventory Scaleform data from the Pipboy data
// store (item lists, sort mode, selection), each item as an object with its sub-entries.

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSlot
{
    explicit ContextSlot(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t  old;
};

struct GFxValue;

struct FixedText
{
    const char* data;
};

struct MemberValue
{
    void*    vtable;
    uint64_t unk08[2];
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* key, uint32_t seed);

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     capacity;       // 24
    uint64_t     unk28;
    MemberEntry* sentinel;       // 30
    uint64_t     unk38;
    MemberEntry* entries;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return result;
    }

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

uint32_t ReadValue28(const ObjectWithValue28* object);

const char* BSFixedStringCS_QString(const FixedText* text);

struct TextBase_BSFixedStringCS_dtor : FixedText
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_BSFixedString : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_BSFixedString(const TextCopy_BSFixedStringCS_ctor_BSFixedString& source);
};

struct TextRef_BSFixedStringCS_ctor_BSFixedString_2 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_BSFixedString_2(const FixedText& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};

struct ObjectInterface
{
    void* vtable;
    void* movieRoot;             // 08
};

bool Scaleform_GFx_Value_ObjectInterface_GetMember(ObjectInterface* objInterface, void* data, const char* name, GFxValue* val, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface* objInterface, GFxValue* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(ObjectInterface* objInterface, void* data, const GFxValue* val);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(ObjectInterface* objInterface, void* data, uint32_t index, int32_t count);
bool Scaleform_GFx_Value_ObjectInterface_SetArraySize(ObjectInterface* objInterface, void* data, uint32_t size);
void Scaleform_GFx_Movie_CreateObject(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, GFxValue* out);
void Scaleform_RefCountImpl_AddRef(void* movie);
void Scaleform_GFx_Movie_Release(void* movie);

struct GFxValue
{
    ObjectInterface* pObjectInterface;
    uint32_t         type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } value;
    uint64_t dataAux;            // 18

    GFxValue() : pObjectInterface(0), type(0) {}
    GFxValue(bool b) : pObjectInterface(0), type(2) { value.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), type(4) { value.uValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), type(6) { value.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, value.pData);
            pObjectInterface = 0;
        }
        type = 0;
    }

    bool IsManagedValue() const { return (type & 0x40) != 0; }
    bool IsDisplayObject() const { return (type & 0x8f) == 0x0a; }

    bool GetMember(const char* name, GFxValue* val)
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }
    bool SetMember(const char* name, const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }
    bool PushBack(const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }
    bool ClearElements()
    {
        return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, value.pData, 0, -1);
    }
    bool SetArraySize(uint32_t size)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetArraySize(pObjectInterface, value.pData, size);
    }
};

struct MoviePtr
{
    void* movie;

    MoviePtr(void* m) { if (m) Scaleform_RefCountImpl_AddRef(m); movie = m; }
    ~MoviePtr() { if (movie) Scaleform_GFx_Movie_Release(movie); }
};

struct PipboyObjectIterator
{
    PipboyObject** ptr;

    PipboyObjectIterator(PipboyObject** p) : ptr(p) {}
    bool operator!=(const PipboyObjectIterator& other) const { return ptr != other.ptr; }
    PipboyObjectIterator& operator++() { ++ptr; return *this; }
    PipboyObject* operator*() const { return *ptr; }
};

struct PipboyObjectList
{
    PipboyObject** data;
    uint32_t       capacity;
    uint32_t       pad0c;
    uint32_t       size;

    PipboyObjectIterator begin() { return PipboyObjectIterator(size == 0 ? 0 : data); }
    PipboyObjectIterator end() { return PipboyObjectIterator(size == 0 ? 0 : data + size); }
};

struct PipboyDataManager
{
    uint8_t          pad000[0x440];
    PipboyObject*    inventory;  // 440
    uint8_t          pad448[0x60];
    PipboyObjectList itemLists;  // 4a8
};

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;

struct InventoryContext
{
    MoviePtr* movie;
    GFxValue* lists;
    uint32_t* count;
    GFxValue* root;
};

int lambda_c6399665_operator_call(InventoryContext* ctx, PipboyObject* list);

struct PipboyInventoryMenu
{
    void*     vtable;
    GFxValue* menuObj;           // 08

    void UpdateData();
};

extern FixedText PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC;
extern FixedText PipboyInventoryMenu_ScaleformFavoriteItemsKeySC;
extern FixedText PipboyInventoryMenu_ScaleformUnderwearKeySC;
extern FixedText PipboyInventoryMenu_ScaleformHolotapeKeySC;
extern FixedText PipboyInventoryMenu_ScaleformInvComponentKeySC;
extern FixedText PipboyInventoryMenu_ScaleformTextKeySC;
extern FixedText PipboyInventoryMenu_ScaleformTaggedForSearchKeySC;
extern FixedText PipboyInventoryMenu_ScaleformComponentFormIDKeySC;
extern FixedText PipboyInventoryMenu_ScaleformCountKeySC;
extern FixedText PipboyInventoryMenu_ScaleformComponentOwnersKeySC;
extern FixedText PipboyInventoryMenu_ScaleformSortModeSC;
extern FixedText PipboyInventoryData_UnderwearTypeKeySC;
extern FixedText PipboyInventoryData_HolotapeKeySC;
extern FixedText PipboyInventoryData_InventoryComponentsKeySC;
extern FixedText PipboyInventoryData_TextKeySC;
extern FixedText PipboyInventoryData_TaggedForSearchKeySC;
extern FixedText PipboyInventoryData_ComponentFormIDKeySC;
extern FixedText PipboyInventoryData_CountKeySC;
extern FixedText PipboyInventoryData_ComponentOwnersKeySC;
extern FixedText PipboyInventoryData_SortModeKeySC;

template <class T>
static inline void SetMemberFrom(GFxValue* target, const FixedText& name, PipboyObject* source, const FixedText& key)
{
    target->SetMember(BSFixedStringCS_QString(&name), GFxValue(FindMember<T>(source, key)->value));
}

void PipboyInventoryMenu::UpdateData()
{
    ContextSlot context(0x42);
    {
    GFxValue root;
    menuObj->GetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformInventoryRootObjectNameSC), &root);
    GFxValue lists;
    menuObj->GetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformFavoriteItemsKeySC), &lists);
    MoviePtr movie(root.pObjectInterface->movieRoot);
    root.ClearElements();
    lists.ClearElements();
    lists.SetArraySize(12);
    uint32_t count = 0;
    {
        InventoryContext ctx = { &movie, &lists, &count, &root };
        PipboyObjectList& itemLists = BSTSingletonSDMBase_pinstanceS_40->itemLists;
        PipboyObjectIterator it = itemLists.begin();
        PipboyObjectIterator last = itemLists.end();
        for (; it != last; ++it) {
            if (lambda_c6399665_operator_call(&ctx, *it) != 1)
                break;
        }
    }
    PipboyObject* inventory = BSTSingletonSDMBase_pinstanceS_40->inventory;
    SetMemberFrom<uint32_t>(menuObj, PipboyInventoryMenu_ScaleformUnderwearKeySC, inventory, PipboyInventoryData_UnderwearTypeKeySC);
    SetMemberFrom<bool>(menuObj, PipboyInventoryMenu_ScaleformHolotapeKeySC, inventory, PipboyInventoryData_HolotapeKeySC);
    ObjectWithValue28* items = (ObjectWithValue28*)inventory->Find(PipboyInventoryData_InventoryComponentsKeySC);
    if (items) {
        GFxValue list;
        menuObj->GetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformInvComponentKeySC), &list);
        list.ClearElements();
        for (uint32_t i = 0; i < ReadValue28(items); ++i) {
            PipboyObject* item = items->items[i];
            GFxValue entry;
            Scaleform_GFx_Movie_CreateObject(movie.movie, &entry, 0, 0, 0);
            {
                TextCopy_BSFixedStringCS_ctor_BSFixedString name = FindMember<TextCopy_BSFixedStringCS_ctor_BSFixedString>(item, PipboyInventoryData_TextKeySC)->value;
                entry.SetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformTextKeySC), GFxValue(TextRef_BSFixedStringCS_ctor_BSFixedString_2(name).c_str()));
            }
            SetMemberFrom<bool>(&entry, PipboyInventoryMenu_ScaleformTaggedForSearchKeySC, item, PipboyInventoryData_TaggedForSearchKeySC);
            SetMemberFrom<uint32_t>(&entry, PipboyInventoryMenu_ScaleformComponentFormIDKeySC, item, PipboyInventoryData_ComponentFormIDKeySC);
            SetMemberFrom<uint32_t>(&entry, PipboyInventoryMenu_ScaleformCountKeySC, item, PipboyInventoryData_CountKeySC);
            GFxValue subList;
            GFxValue sub;
            Scaleform_GFx_Movie_CreateArray(movie.movie, &subList);
            ObjectWithValue28* subs = (ObjectWithValue28*)item->Find(PipboyInventoryData_ComponentOwnersKeySC);
            for (uint32_t j = 0; j < ReadValue28(subs); ++j) {
                PipboyObject* subItem = subs->items[j];
                Scaleform_GFx_Movie_CreateObject(movie.movie, &sub, 0, 0, 0);
                {
                    TextCopy_BSFixedStringCS_ctor_BSFixedString name = FindMember<TextCopy_BSFixedStringCS_ctor_BSFixedString>(subItem, PipboyInventoryData_TextKeySC)->value;
                    sub.SetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformTextKeySC), GFxValue(TextRef_BSFixedStringCS_ctor_BSFixedString_2(name).c_str()));
                }
                subList.PushBack(sub);
            }
            entry.SetMember(BSFixedStringCS_QString(&PipboyInventoryMenu_ScaleformComponentOwnersKeySC), subList);
            list.PushBack(entry);
        }
    }
    SetMemberFrom<int32_t>(menuObj, PipboyInventoryMenu_ScaleformSortModeSC, inventory, PipboyInventoryData_SortModeKeySC);
    }
    context.Restore();
}
}   // namespace ns_PipboyInventoryMenu_UpdateData

// @f4 0x140b8e200
namespace ns_PipboyInventoryMenu_UpdateSelectionData {
// src: PC_PDB_2019 0x140b8e200 (function name, parameters)
// src: PDB 1.10.155 (class, struct, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

// src: PC_PDB_2019 0x141b42900 (class BSFixedStringCS and QString); src: PDB 1.10.155 (its member)
class BSFixedStringCS
{
public:
    const char* QString() const;

    BSStringPool::Entry* pData;
};

// src: PC_PDB_2019 (BSTArrayConstIterator and BSTArray's const begin() / end(), the shared map's names for other element types); src: PDB 1.10.155 (the member)
template <class T>
class BSTArrayConstIterator
{
public:
    BSTArrayConstIterator(const T* apItem) : pCurrent(apItem) {}
    bool operator!=(const BSTArrayConstIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    const T& operator*() const { return *pCurrent; }
    BSTArrayConstIterator& operator++() { ++pCurrent; return *this; }

    const T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    bool empty() const { return size == 0; }
    BSTArrayConstIterator<T> begin() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(data)); }
    BSTArrayConstIterator<T> end() const { return BSTArrayConstIterator<T>(empty() ? 0 : static_cast<const T*>(data) + size); }
};

namespace Scaleform
{
    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value; the destructor releases an object value)
        class Value
        {
        public:
            class ObjectInterface
            {
            public:
                bool SetMember(void*, const char*, const Value&, bool);
                bool Invoke(void*, Value*, const char*, const Value*, unsigned __int64, bool);
                void ObjectRelease(Value*, void*);
            };

            enum ValueTypeControl
            {
                VTC_ConvertBit = 0x80,
                VTC_ManagedBit = 0x40,
                VTC_OrphanedBit = 0x20,
                VTC_TypeMask = 0x8f
            };

            enum ValueType
            {
                VT_Undefined = 0,
                VT_Number = 5,
                VT_DisplayObject = 10
            };

            Value() : pObjectInterface(0), Type(VT_Undefined) {}
            Value(double adValue) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = adValue; }

            ~Value()
            {
                if (IsManagedValue())
                    ReleaseManagedValue();
                Type = VT_Undefined;
            }

            ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
            bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
            bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }

            bool Invoke(const char* apName, Value* apResult, const Value* apArgs, unsigned __int64 auiArgCount)
            {
                return pObjectInterface->Invoke(mValue.pData, apResult, apName, apArgs, auiArgCount, IsDisplayObject());
            }

            bool Invoke(const char* apName, Value* apResult = 0)
            {
                return Invoke(apName, apResult, 0, 0);
            }

        protected:
            void ReleaseManagedValue()
            {
                pObjectInterface->ObjectRelease(this, mValue.pData);
                pObjectInterface = 0;
            }

        public:
            ObjectInterface* pObjectInterface;
            ValueType Type;
            union ValueUnion
            {
                double NValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class PipboyValue and PipboyPrimitiveValue<T>: the value node and its typed payload)
class PipboyValue
{
public:
    virtual ~PipboyValue();

    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    virtual ~PipboyPrimitiveValue();

    T Value;
};

// src: PC_PDB_2019 0x1409fc280 (class PipboyObject and its member template GetPrimitiveMember<float>, the only member the code calls)
class PipboyObject
{
public:
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arKey) const;
};

// src: PDB 1.10.155 (class PipboyInventoryData: the sorted item list and its inline lookup by index QItemDataEntryByIndex, which has no out-of-line copy in the game; the other members are gaps named by offset)
class PipboyInventoryData
{
public:
    const PipboyObject* QItemDataEntryByIndex(unsigned int auiIndex) const
    {
        unsigned int uiPosition = 0;
        for (BSTArrayConstIterator<PipboyObject*> it = SortedItems.begin(); it != SortedItems.end(); ++it)
        {
            if (uiPosition == auiIndex)
                return *it;
            ++uiPosition;
        }
        return 0;
    }

    unsigned char unknown000[0x150];
    BSTArray<PipboyObject*, BSTArrayHeapAllocator> SortedItems;
    unsigned char unknown168[0x30];
};

// src: PDB 1.10.155 (class PipboyDataManager: the inventory data group; the other members are gaps named by offset)
class PipboyDataManager
{
public:
    unsigned char unknown000[0x358];
    PipboyInventoryData InventoryData;
    unsigned char unknown4f0[0x858];
};

struct PipboyValueChangedEvent;

// src: PDB 1.10.155 (class BSTEventSink<T>: the event sink interface; only its virtual destructor is written)
template <class EventT>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
};

// src: PDB 1.10.155 (class PipboySubMenu: the menu's data and movie objects; its virtual functions are not written)
class PipboySubMenu : public BSTEventSink<PipboyValueChangedEvent>
{
public:
    Scaleform::GFx::Value& rDataObj;
    Scaleform::GFx::Value& rMenuObj;
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    void UpdateSelectionData(int aSelectedIndex, Scaleform::GFx::Value& arItemInfoObj, Scaleform::GFx::Value& arPaperDollInfoObj, Scaleform::GFx::Value& arInventoryPage);

private:
    void PopulateItemcard(const PipboyObject* apItem, Scaleform::GFx::Value& arItemInfoObj);
    void PopulatePaperdollInfo(const PipboyObject* apItem, Scaleform::GFx::Value& arPaperDollInfoObj);
};

// .data globals of the game with no name in the shared map.
extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;   // the Pip-Boy data manager
extern unsigned int CurrFilterIndex_2;         // the index into the selection array below
extern int StoredSelections_3[];                // the remembered selection per index
extern BSFixedString PipboyInventoryData_HPGainKeySC;        // the key of the item's float value read here
extern BSFixedStringCS PipboyInventoryMenu_ScaleformHPGainKeySC;      // the name of the member set on the data object

// src: PC_PDB_2019 0x140b8e200
void PipboyInventoryMenu::UpdateSelectionData(int aSelectedIndex, Scaleform::GFx::Value& arItemInfoObj, Scaleform::GFx::Value& arPaperDollInfoObj, Scaleform::GFx::Value& arInventoryPage)
{
    const PipboyObject* pSelected = BSTSingletonSDMBase_pinstanceS_40->InventoryData.QItemDataEntryByIndex(aSelectedIndex);

    StoredSelections_3[CurrFilterIndex_2] = aSelectedIndex;

    PopulateItemcard(pSelected, arItemInfoObj);
    PopulatePaperdollInfo(pSelected, arPaperDollInfoObj);

    if (pSelected)
    {
        const PipboyPrimitiveValue<float>* pValue = pSelected->GetPrimitiveMember<float>(PipboyInventoryData_HPGainKeySC);
        if (pValue)
            rDataObj.SetMember(PipboyInventoryMenu_ScaleformHPGainKeySC.QString(), pValue->Value);
        else
            rDataObj.SetMember(PipboyInventoryMenu_ScaleformHPGainKeySC.QString(), 0.0);
    }

    arInventoryPage.Invoke("onListSelectionChangeCallback");
}
}   // namespace ns_PipboyInventoryMenu_UpdateSelectionData

// @f4 0x140b8e4b0
namespace ns_PipboyInventoryMenu_ExamineCurrentItem {
class BSFixedString;
class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned char valueState[0x10];
};

class PipboyObject;

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T value;
};

class PipboyArray : public PipboyValue {
    const PipboyValue* const* values;

public:
    const PipboyValue* operator[](unsigned index) const { return values[index]; }
};

class PipboyObject : public PipboyValue {
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const;
    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};

template <class T>
class BSTArray : private BSTArrayHeapAllocator, private BSTArrayBase {
public:
    class const_iterator {
        const T* position;

    public:
        const_iterator() : position(nullptr) {}
        explicit const_iterator(const T* position) : position(position) {}
        bool operator!=(const const_iterator& rhs) const { return position != rhs.position; }
        const T& operator*() const { return *position; }
        void operator++() { ++position; }
    };

    const_iterator begin() const
    {
        if (!size)
            return const_iterator();
        return const_iterator(static_cast<const T*>(data));
    }
    const_iterator end() const
    {
        if (!size)
            return const_iterator();
        return const_iterator(static_cast<const T*>(data) + size);
    }
};

class PipboyInventoryData {
    unsigned char groupState[0x150];
    BSTArray<const PipboyObject*> items;

public:
    const PipboyObject* GetItemAt(int index) const
    {
        int current = 0;
        for (auto it = items.begin(); it != items.end(); ++it) {
            if (current == index)
                return *it;
            ++current;
        }
        return nullptr;
    }
};

class PipboyDataManager {
    unsigned char dataGroups[0x358];

public:
    PipboyInventoryData inventoryData;
};

extern "C" const PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;
extern "C" unsigned CurrFilterIndex_2;
extern "C" const int StoredSelections_3[];
extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC;

class TESObjectREFR;

template <unsigned IndexBits, unsigned AgeShift>
class BSUntypedPointerHandle {
protected:
    unsigned handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) : Handle(other) {}
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle();
};

class PlayerCharacter : public TESObjectREFR {};
extern "C" PlayerCharacter* pPlayer_2;

namespace InventoryInterface {
class Handle {
    unsigned handle;

public:
    explicit Handle(const unsigned& id);
    ~Handle();
};
}

extern "C" InventoryInterface::Handle* InventoryInterface_Handle_ctor_u_int(InventoryInterface::Handle* handle, const unsigned& id);
inline InventoryInterface::Handle::Handle(const unsigned& id)
{
    InventoryInterface_Handle_ctor_u_int(this, id);
}

class BGSInventoryInterface {
public:
    static bool IsValidHandle(const unsigned& handle);
};

class ExamineMenu {
public:
    static void ShowInspectMenu(ObjectRefHandle owner, const InventoryInterface::Handle& handle, unsigned stackIndex,
        bool crafting, bool transfer, bool fromPipboy);
};

class PipboyInventoryMenu {
public:
    bool ExamineCurrentItem(int itemIndex);
};

// src: PC_PDB_2019 0x140b8e4b0
bool PipboyInventoryMenu::ExamineCurrentItem(int itemIndex)
{
    if (itemIndex == -1)
        itemIndex = StoredSelections_3[CurrFilterIndex_2];
    if (itemIndex >= 0) {
        const PipboyObject* item = BSTSingletonSDMBase_pinstanceS_40->inventoryData.GetItemAt(itemIndex);
        const unsigned handle = item->GetPrimitiveMember<unsigned>(PipboyInventoryData_HandleIDKeySC)->value;
        const PipboyArray* stacks = item->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        const unsigned stackIndex = static_cast<const PipboyPrimitiveValue<unsigned>*>((*stacks)[0])->value;
        if (BGSInventoryInterface::IsValidHandle(handle)) {
            InventoryInterface::Handle inventoryHandle(handle);
            ExamineMenu::ShowInspectMenu(pPlayer_2->GetHandle(), inventoryHandle, stackIndex, false, false, true);
            return true;
        }
        return false;
    }
    return false;
}
}   // namespace ns_PipboyInventoryMenu_ExamineCurrentItem

// @f4 0x140b8e5e0
namespace ns_PipboyInventoryMenu_DropCurrentItem {
// The engine's CRC-32.  src: f4decomp_symbols.json (BSCRC32::GenerateCRC)
namespace BSCRC32 {
void GenerateCRC(uint32_t& arCRC, uint64_t aValue, uint32_t aSeed);
}

// The engine's pooled string handle.
class BSFixedString {
public:
    const char* pString;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayHeapAllocator and BSTArrayBase constructors and destructors.  src: f4decomp_symbols.json
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator) throw();

// A BSTArray<uint32_t> on the heap allocator.  src: PC_PDB_2019 (BSTArray layout)
struct Unknown_IDArray {
    Unknown_IDArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_IDArray()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    void Add(const uint32_t& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint32_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            uint32_t* slot = static_cast<uint32_t*>(allocator.data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A value of the Pipboy data model.  src: PC_PDB_2019 PipboyValue
class PipboyValue {
public:
    virtual ~PipboyValue();

    uint32_t uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

// src: PC_PDB_2019 PipboyPrimitiveValue<unsigned int>
class Unknown_UIntValue : public PipboyValue {
public:
    uint32_t Value;
};

// One slot of a member map: the name, the value and the next slot of the chain.
struct Unknown_Entry {
    const char* key;
    PipboyValue* value;
    Unknown_Entry* next;
};

// A position in the map, or nowhere.
struct Unknown_Iterator {
    explicit Unknown_Iterator(Unknown_Entry* entry) : entry(entry) {}

    Unknown_Entry* entry;
};

// A BSTHashMap<BSFixedString, PipboyValue*>.  src: PC_PDB_2019 (PipboyObject::MemberMap), modding community (BSTScatterTable layout)
struct Unknown_MemberMap {
    Unknown_Entry* GetBucket(uint32_t hash) { return &entries[hash & (capacity - 1)]; }

    bool GetAt(const BSFixedString& key, PipboyValue*& value)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uint64_t>(key.pString), 0);
        Unknown_Entry* found = nullptr;
        if (entries) {
            Unknown_Entry* entry = GetBucket(hash);
            if (entry && entry->next) {
                do {
                    if (entry->key == key.pString) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        Unknown_Iterator it(found);
        bool result = it.entry != nullptr;
        if (result) {
            value = it.entry->value;
        }
        return result;
    }

    void* unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    Unknown_Entry* sentinel;
    void* unk20;
    Unknown_Entry* entries;
};

// src: PC_PDB_2019 PipboyObject
class PipboyObject : public PipboyValue {
public:
    template <class T>
    T* GetMember(const BSFixedString& arName)
    {
        PipboyValue* value = nullptr;
        MemberMap.GetAt(arName, value);
        return static_cast<T*>(value);
    }

    Unknown_MemberMap MemberMap;
};

// src: PC_PDB_2019 PipboyArray
class PipboyArray : public PipboyValue {
public:
    uint32_t GetSize() const;

    PipboyValue** Data() const { return static_cast<PipboyValue**>(Elements.allocator.data); }

    struct ElementArray {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    } Elements;
};

// A position in the sorted items.
class Unknown_ItemIterator {
public:
    explicit Unknown_ItemIterator(PipboyObject** item) : item(item) {}
    PipboyObject*& operator*() const { return *item; }
    Unknown_ItemIterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_ItemIterator& other) const { return item != other.item; }

    PipboyObject** item;
};

// A BSTArray<PipboyObject*>.  src: PC_PDB_2019 (PipboyInventoryData::SortedItems)
class Unknown_ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    PipboyObject* GetItem(int aiIndex)
    {
        uint32_t uiIndex = 0;
        for (auto it = begin(); it != end(); ++it) {
            if (uiIndex == aiIndex) {
                return *it;
            }
            ++uiIndex;
        }
        return nullptr;
    }

    Unknown_ItemIterator begin() const    {
        PipboyObject** first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<PipboyObject**>(data);
        }
        return Unknown_ItemIterator(first);
    }
    Unknown_ItemIterator end() const
    {
        PipboyObject** last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<PipboyObject**>(data) + size;
        }
        return Unknown_ItemIterator(last);
    }
};

// The Pipboy's data model; the inventory's sorted items lie at 0x4a8.  src: PC_PDB_2019 (PipboyDataManager, PipboyInventoryData::SortedItems)
struct Unknown_DataManager {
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
    uint64_t unk2d0;
    uint64_t unk2d8;
    uint64_t unk2e0;
    uint64_t unk2e8;
    uint64_t unk2f0;
    uint64_t unk2f8;
    uint64_t unk300;
    uint64_t unk308;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t unk320;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t unk338;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t unk390;
    uint64_t unk398;
    uint64_t unk3a0;
    uint64_t unk3a8;
    uint64_t unk3b0;
    uint64_t unk3b8;
    uint64_t unk3c0;
    uint64_t unk3c8;
    uint64_t unk3d0;
    uint64_t unk3d8;
    uint64_t unk3e0;
    uint64_t unk3e8;
    uint64_t unk3f0;
    uint64_t unk3f8;
    uint64_t unk400;
    uint64_t unk408;
    uint64_t unk410;
    uint64_t unk418;
    uint64_t unk420;
    uint64_t unk428;
    uint64_t unk430;
    uint64_t unk438;
    uint64_t unk440;
    uint64_t unk448;
    uint64_t unk450;
    uint64_t unk458;
    uint64_t unk460;
    uint64_t unk468;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t unk480;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t unk4a0;
    Unknown_ItemArray SortedItems;
};

extern Unknown_DataManager* BSTSingletonSDMBase_pinstanceS_40;

// The keys of an inventory entry's handle id and stack ids.
extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString PipboyInventoryData_StackIDKeySC;

// src: PC_PDB_2019 TESForm
class TESBoundObject {
public:
    virtual ~TESBoundObject();

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

// src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* spNextStack;
        void* spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: f4decomp_symbols.json (BGSInventoryInterface::RequestInventoryItem)
class BGSInventoryInterface {
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& arHandleID) const;
};

extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;

// src: PC_PDB_2019 PipboyInventoryMenu
class PipboyInventoryMenu {
public:
    virtual ~PipboyInventoryMenu();

    // PipboyInventoryMenu::DropItem.  src: PC_PDB_2019 0x140b8f370
    static void DropItem(uint32_t auiHandleID, Unknown_IDArray& arStackIDs, uint32_t auiCount);
    void UpdateItem3D(int aiSelectedIndex);
    void DropCurrentItem(int aiSelectedIndex, uint32_t auiCount);

    uint64_t unk08;
    uint64_t unk10;
};

// Drops auiCount of the selected inventory entry, from all of its stacks, and updates the shown model when the
// entry is gone or a single weapon is left.
// src: PC_PDB_2019 0x140b8e5e0
void PipboyInventoryMenu::DropCurrentItem(int aiSelectedIndex, uint32_t auiCount)
{
    PipboyObject* pItem = BSTSingletonSDMBase_pinstanceS_40->SortedItems.GetItem(aiSelectedIndex);
    uint32_t handleID = pItem->GetMember<Unknown_UIntValue>(PipboyInventoryData_HandleIDKeySC)->Value;
    PipboyArray* pStacks = pItem->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    const BGSInventoryItem* pInvItem = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(handleID);
    uint32_t uiTotal = 0;
    Unknown_IDArray stackIDs;
    for (uint32_t i = 0; i < pStacks->GetSize(); ++i) {
        uint32_t uiStackID = static_cast<Unknown_UIntValue*>(pStacks->Data()[i])->Value;
        const BGSInventoryItem::Stack* pStack = pInvItem->GetStackAt(uiStackID);
        if (pStack) {
            uiTotal += pStack->uiCount;
            stackIDs.Add(uiStackID);
        }
    }
    DropItem(handleID, stackIDs, auiCount);
    uint32_t uiRemaining = uiTotal - auiCount;
    if (uiRemaining == 0 || (pInvItem->pObject && pInvItem->pObject->formType == 0x2c && uiRemaining == 1)) {
        UpdateItem3D(aiSelectedIndex);
    }
}
}   // namespace ns_PipboyInventoryMenu_DropCurrentItem

// @f4 0x140b8e890
namespace ns_PipboyInventoryMenu_UpdatePageFilter {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_StringW = 7,
        VT_Object = 8,
        VT_Array = 9,
        VT_DisplayObject = 10,
        VT_Closure = 11,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::Invoke  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_Invoke(void* data, Value* result, const char* name, const Value* args, uint64_t count,
                           bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetElement  // src: modding community (Buffout 4 PDB)
        bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* data, uint32_t index, Value* value);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }
    Value(const char* v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsNull() const { return (Type & VTC_TypeMask) == VT_Null; }
    bool IsObject() const
    {
        uint32_t type = Type & VTC_TypeMask;
        return type == VT_Object || type == VT_Array || type == VT_DisplayObject || type == VT_Closure;
    }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool GetBool() const { return mValue.BValue; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void SetNumber(double v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Number;
        mValue.NValue = v;
    }

    void SetBoolean(bool v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Boolean;
        mValue.BValue = v;
    }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool Invoke(const char* name, Value* result, const Value* args, uint64_t count)
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_Invoke(mValue.pData, result, name, args, count, IsDisplayObject());
    }
    bool GetElement(uint32_t index, Value* value) const { return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetElement(mValue.pData, index, value); }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Scaleform_GFx_Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;

    void* data;
};

// The name of the filter member.  src: reasoned
extern BSFixedStringCS PipboyInventoryMenu_ScaleformInvFilterNameSC;
// The inventory page shown.  src: reasoned
extern uint32_t CurrFilterIndex_2;
// The item filter of each inventory page.  src: reasoned
extern const int32_t TabFiltersC[];

// The Pipboy inventory page.  src: RTTI
class PipboyInventoryMenu {
public:
    // PipboyInventoryMenu::UpdatePageFilter  // src: modding community (Buffout 4 PDB)
    void UpdatePageFilter();

    uint8_t pad000[0x8];  // src: reasoned (the data object pointer is at +0x8)
    Scaleform::GFx::Value* dataObj;
};

// Gives the movie the item filter of the page shown.
void PipboyInventoryMenu::UpdatePageFilter()
{
    Scaleform::GFx::Value filter(TabFiltersC[CurrFilterIndex_2]);
    dataObj->SetMember(PipboyInventoryMenu_ScaleformInvFilterNameSC.QString(), filter);
}
}   // namespace ns_PipboyInventoryMenu_UpdatePageFilter

// @f4 0x140b8e9e0
namespace ns_PipboyInventoryMenu_UpdateStoredSelections {
// Refills the Pip-Boy inventory's stored-selection array with the saved index of every tab.

namespace Scaleform {
    namespace GFx {
        // src: PC_PDB_2019
        class Value {
        public:
            // src: PC_PDB_2019
            class ObjectInterface {
            public:
                // src: PC_PDB_2019 0x1420a8060
                bool GetMember(void* data, const char* name, Value* value, bool isDisplayObject) const;
                // src: PC_PDB_2019 0x1420c74f0
                bool RemoveElements(void* data, uint32_t index, int32_t count);
                // src: PC_PDB_2019 0x1420ce690
                bool SetArraySize(void* data, uint32_t size);
                // src: PC_PDB_2019 0x1420cfb60
                bool SetElement(void* data, uint32_t index, const Value& value);
                // src: PC_PDB_2019 0x1420b9c80
                void ObjectRelease(Value* value, void* data);
            };

            enum {
                kInt = 3,
                kManagedBit = 0x40,
                kTypeMask = 0x8F,
                kDisplayObject = 10
            };

            Value() : objectInterface(0), type(0) {}
            Value(int32_t number) : objectInterface(0), type(kInt) { value.int32 = number; }
            ~Value()
            {
                if (IsManaged()) {
                    objectInterface->ObjectRelease(this, value.data);
                    objectInterface = 0;
                }
                type = 0;
            }

            bool IsManaged() const { return (type & kManagedBit) != 0; }
            bool IsDisplayObject() const { return (type & kTypeMask) == kDisplayObject; }
            bool GetMember(const char* name, Value* member) const
            {
                return objectInterface->GetMember(value.data, name, member, IsDisplayObject());
            }
            bool RemoveElements(uint32_t index, int32_t count = -1)
            {
                return objectInterface->RemoveElements(value.data, index, count);
            }
            bool SetArraySize(uint32_t size) { return objectInterface->SetArraySize(value.data, size); }
            bool SetElement(uint32_t index, const Value& element)
            {
                return objectInterface->SetElement(value.data, index, element);
            }

            ObjectInterface* objectInterface;
            uint32_t type;
            union {
                double number;
                int32_t int32;
                uint32_t uint32;
                bool boolean;
                void* data;
            } value;
            uint64_t dataAux;
        };
    }
}

// A case-sensitive pooled string.  src: PC_PDB_2019
class BSFixedStringCS {
public:
    // src: PC_PDB_2019 0x141b42900
    const char* QString() const;

    const char* data;
};

// The name of the stored-selection array member.
extern BSFixedStringCS PipboyInventoryMenu_ScaleformInvSelectedItemSC;
// The saved list position of each inventory tab.
extern int32_t StoredSelections_3[7];

// src: PC_PDB_2019
class PipboyInventoryMenu {
public:
    void UpdateStoredSelections();

    uint64_t unk00;
    Scaleform::GFx::Value* dataObj;
};

// src: PC_PDB_2019 0x140b8e9e0
void PipboyInventoryMenu::UpdateStoredSelections()
{
    Scaleform::GFx::Value selections;
    dataObj->GetMember(PipboyInventoryMenu_ScaleformInvSelectedItemSC.QString(), &selections);
    selections.RemoveElements(0);
    selections.SetArraySize(7);
    for (uint32_t i = 0; i < 7; ++i) {
        selections.SetElement(i, Scaleform::GFx::Value(StoredSelections_3[i]));
    }
}
}   // namespace ns_PipboyInventoryMenu_UpdateStoredSelections

// @f4 0x140b8eb40
namespace ns_PipboyInventoryMenu_ToggleNextValidSort {
// src: PC_PDB_2019 0x140b8eb40

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedStringCS
{
public:
    const char* QString() const;
    void* pData;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType { VT_Undefined = 0, VT_Int = 3 };

            class ObjectInterface
            {
            public:
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDObj);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs,
                    unsigned __int64 auiNumArgs, bool abIsDObj);
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(int aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.iValue = aiValue; }
            Value(const Value& arOther);
            ~Value()
            {
                if (static_cast<bool>((Type >> 6) & 1)) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }
            bool Invoke(const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs)
            {
                return pObjectInterface->Invoke(mValue.pData, 0, apName, apArgs, auiNumArgs, IsDisplayObject());
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                int iValue;
                unsigned int uiValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

class PipboyValue
{
public:
    unsigned int GetId() const;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad00[0x18];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

template <class T>
class PipboyArrayElements
{
public:
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0c;
    unsigned int uiSize;
};

class PipboyInventoryData
{
public:
    unsigned int GetIndexFromObjectID(unsigned int auiID) const;
};

class PipboyDataManager
{
public:
    static PipboyDataManager* pinstanceS;

    char pad000[0x358];
    PipboyInventoryData InventoryData;          // +0x358
    char pad359[0x440 - 0x359];
    PipboyObject* pInventoryObject;             // +0x440
    char pad448[0x4a8 - 0x448];
    PipboyArrayElements<PipboyValue*> InventoryItems;   // +0x4a8
};

extern "C" PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;
extern "C" unsigned int StoredSelections_3[];   // StoredSelections
extern "C" unsigned int CurrFilterIndex_2;     // CurrFilterIndex
extern "C" BSFixedString PipboyInventoryData_SortModeKeySC;    // sort-field member name
extern "C" BSFixedStringCS PipboyInventoryMenu_ScaleformSortModeSC;  // sort-field property name

class PipboySubMenu
{
public:
    void* pVtbl;
    Scaleform::GFx::Value* pMenuObj;   // +0x08
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    static void SortItems(unsigned int auiFilter);
    void ToggleNextValidSort(Scaleform::GFx::Value aInvPage);
};

void PipboyInventoryMenu::ToggleNextValidSort(Scaleform::GFx::Value aInvPage)
{
    unsigned int uiSelection = StoredSelections_3[CurrFilterIndex_2];
    PipboyValue* pSelected = 0;
    unsigned int uiIndex = 0;
    const PipboyArrayElements<PipboyValue*>& kItems = BSTSingletonSDMBase_pinstanceS_40->InventoryItems;
    for (PipboyArrayElements<PipboyValue*>::iterator kIter = kItems.begin(); kIter != kItems.end(); ++uiIndex, ++kIter) {
        if (uiIndex == uiSelection) {
            pSelected = *kIter;
            break;
        }
    }
    unsigned int uiSelectedID;
    if (pSelected)
        uiSelectedID = pSelected->GetId();
    else
        uiSelectedID = 0xFFFFFFFF;

    SortItems(CurrFilterIndex_2);

    const PipboyObject* pInventory = BSTSingletonSDMBase_pinstanceS_40->pInventoryObject;
    Scaleform::GFx::Value* pMenuObj = this->pMenuObj;
    {
        Scaleform::GFx::Value kSort(pInventory->GetPrimitiveMember<int>(PipboyInventoryData_SortModeKeySC)->Value);
        pMenuObj->SetMember(PipboyInventoryMenu_ScaleformSortModeSC.QString(), kSort);
    }

    unsigned int uiNewIndex = BSTSingletonSDMBase_pinstanceS_40->InventoryData.GetIndexFromObjectID(uiSelectedID);
    Scaleform::GFx::Value kArg(uiNewIndex != 0xFFFFFFFF ? static_cast<int>(uiNewIndex) : -1);
    aInvPage.Invoke("onSortComplete", &kArg, 1);
}
}   // namespace ns_PipboyInventoryMenu_ToggleNextValidSort

// @f4 0x140b8eda0
namespace ns_PipboyInventoryMenu_SetItemSortingForTab {
// src: PC_PDB_2019 0x140b8eda0

namespace BSCRC32
{
    void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

class BSFixedStringCS
{
public:
    const char* QString() const;
    void* pData;
};

namespace Scaleform
{
    namespace GFx
    {
        class Value
        {
        public:
            enum ValueType { VT_Undefined = 0, VT_Int = 3 };

            class ObjectInterface
            {
            public:
                bool SetMember(void* apData, const char* apName, const Value& arValue, bool abIsDObj);
                bool Invoke(void* apData, Value* apResult, const char* apName, const Value* apArgs,
                    unsigned __int64 auiNumArgs, bool abIsDObj);
                void ObjectRelease(Value* apValue, void* apData);
            };

            Value(int aiValue) : pObjectInterface(0), Type(VT_Int) { mValue.iValue = aiValue; }
            Value(const Value& arOther);
            ~Value()
            {
                if (static_cast<bool>((Type >> 6) & 1)) {
                    pObjectInterface->ObjectRelease(this, mValue.pData);
                    pObjectInterface = 0;
                }
                Type = VT_Undefined;
            }

            bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }
            bool SetMember(const char* apName, const Value& arValue)
            {
                return pObjectInterface->SetMember(mValue.pData, apName, arValue, IsDisplayObject());
            }
            bool Invoke(const char* apName, const Value* apArgs, unsigned __int64 auiNumArgs)
            {
                return pObjectInterface->Invoke(mValue.pData, 0, apName, apArgs, auiNumArgs, IsDisplayObject());
            }

            ObjectInterface* pObjectInterface;
            unsigned int Type;
            union {
                int iValue;
                unsigned int uiValue;
                void* pData;
            } mValue;
            unsigned __int64 DataAux;
        };
    }
}

class PipboyValue
{
public:
    unsigned int GetId() const;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    char pad00[0x18];
    T Value;   // +0x18
};

struct PipboyMemberMap
{
    struct Entry
    {
        BSFixedString Key;
        PipboyValue* pValue;
        Entry* pNext;
    };

    Entry* Find(const BSFixedString& arName, unsigned int auiHash) const
    {
        Entry* pResult = 0;
        if (pEntries) {
            Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->Key.pData == arName.pData) {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pResult;
    }

    void GetAt(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arName.pData, 0);
        Entry* pEntry = Find(arName, uiHash);
        if (pEntry) {
            arpValue = pEntry->pValue;
        }
    }

    char pad00[0x0c];
    unsigned int uiCapacity;   // +0x0c
    char pad10[0x8];
    Entry* pSentinel;          // +0x18
    char pad20[0x8];
    Entry* pEntries;           // +0x28
};

class PipboyObject : public PipboyValue
{
public:
    void GetMember(const BSFixedString& arName, PipboyValue*& arpValue) const
    {
        Members.GetAt(arName, arpValue);
    }

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& arName) const
    {
        PipboyValue* pValue = 0;
        GetMember(arName, pValue);
        return static_cast<const PipboyPrimitiveValue<T>*>(pValue);
    }

    char pad00[0x18];
    PipboyMemberMap Members;   // +0x18
};

template <class T>
class PipboyArrayElements
{
public:
    struct iterator
    {
        iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arOther) const { return pItem != arOther.pItem; }
        iterator& operator++() { ++pItem; return *this; }
        T& operator*() const { return *pItem; }
        T* pItem;
    };
    iterator begin() const { T* p = 0; if (uiSize) p = pData; return iterator(p); }
    iterator end() const { return iterator(!uiSize ? 0 : pData + uiSize); }

    T* pData;
    unsigned int uiCapacity;
    unsigned int uiPad0c;
    unsigned int uiSize;
};

class PipboyInventoryData
{
public:
    enum SORT_ON_FIELD {};
    void SortItems(SORT_ON_FIELD aeField);
};

class PipboyDataManager
{
public:
    static PipboyDataManager* pinstanceS;

    char pad000[0x358];
    PipboyInventoryData InventoryData;          // +0x358
    char pad359[0x440 - 0x359];
    PipboyObject* pInventoryObject;             // +0x440
    char pad448[0x4a8 - 0x448];
    PipboyArrayElements<PipboyValue*> InventoryItems;   // +0x4a8
};

extern "C" PipboyDataManager* BSTSingletonSDMBase_pinstanceS_40;
extern "C" PipboyInventoryData::SORT_ON_FIELD StoredSortMethods_2[];   // StoredSortMethods
extern "C" unsigned int CurrFilterIndex_2;     // CurrFilterIndex
extern "C" BSFixedString PipboyInventoryData_SortModeKeySC;    // sort-field member name
extern "C" BSFixedStringCS PipboyInventoryMenu_ScaleformSortModeSC;  // sort-field property name

class PipboySubMenu
{
public:
    void* pVtbl;
    Scaleform::GFx::Value* pMenuObj;   // +0x08
};

class PipboyInventoryMenu : public PipboySubMenu
{
public:
    void SetItemSortingForTab();
};

void PipboyInventoryMenu::SetItemSortingForTab()
{
    BSTSingletonSDMBase_pinstanceS_40->InventoryData.SortItems(StoredSortMethods_2[CurrFilterIndex_2]);

    const PipboyObject* pInventory = BSTSingletonSDMBase_pinstanceS_40->pInventoryObject;
    Scaleform::GFx::Value* pMenuObj = this->pMenuObj;
    Scaleform::GFx::Value kSort(pInventory->GetPrimitiveMember<int>(PipboyInventoryData_SortModeKeySC)->Value);
    pMenuObj->SetMember(PipboyInventoryMenu_ScaleformSortModeSC.QString(), kSort);
}
}   // namespace ns_PipboyInventoryMenu_SetItemSortingForTab

// @f4 0x140b8f220
namespace ns_PipboyInventoryMenu_UseItem {
class TESForm {
public:
    enum FormType : uint8_t { kBook = 0x1e, kNote = 0x32 };
    virtual ~TESForm();

    void* formData;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};
class TESBoundObject : public TESForm {};
class BGSListForm : public TESForm {
public:
    int GetItemIndex(const TESForm*) const;
};
class BSFixedString {
public:
    const char* QString() const;

private:
    const char* entry;
};
class Actor;
class BGSEquipSlot;

class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        ScopedInventoryChangeMessageContext(bool suppressChangeMessages, bool suppressEquipMessages);
        ~ScopedInventoryChangeMessageContext();

    private:
        bool suppressChangeMessages;
        bool suppressEquipMessages;
    };
};

namespace InventoryInterface {
class Handle {
public:
    explicit Handle(const unsigned int& id);
    ~Handle();

private:
    unsigned int id;
};
}

extern "C" InventoryInterface::Handle* InventoryInterface_Handle_ctor_u_int(InventoryInterface::Handle*, const unsigned int&);
inline InventoryInterface::Handle::Handle(const unsigned int& id) { InventoryInterface_Handle_ctor_u_int(this, id); }

class ActorEquipManager {
public:
    bool ToggleEquipItem(Actor*, const InventoryInterface::Handle&, unsigned int, const BGSEquipSlot*, bool, bool);
};
class BGSInventoryInterface {
public:
    static bool IsValidHandle(const unsigned int&);
    TESBoundObject* GetObjectA(const unsigned int&) const;
};

namespace MiscStatManager {
void SendStatUpdateEvent(const BSFixedString& stat);
}

extern "C" bool MiscStatManager_SetStat(unsigned int category, const BSFixedString& stat, const char* label, int delta, bool track);
extern Actor* pPlayer_2;
extern ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;
extern BGSListForm* FutureRetroHolotapes_DO_pForm;
extern const BSFixedString TESTrackedEvents_strPlayedFutureRetroHolotape;

class PipboyInventoryMenu {
public:
    static void UseItem(unsigned int handleID, unsigned int stackIndex, bool& used, bool& openedBook);

private:
    static void PlayHolotape(TESBoundObject* object);
    static bool ReadItem(TESBoundObject* object, unsigned int handleID, unsigned int stackIndex, bool& openedBook);
};

// src: PC_PDB_2019 0x140b8f220
void PipboyInventoryMenu::UseItem(unsigned int handleID, unsigned int stackIndex, bool& used, bool& openedBook) {
    if (!BGSInventoryInterface::IsValidHandle(handleID))
        return;

    PlayerCharacter::ScopedInventoryChangeMessageContext suppressMessages(true, false);
    {
        const InventoryInterface::Handle handle(handleID);
        used = BSTSingletonSDMBase_pinstanceS_71->ToggleEquipItem(pPlayer_2, handle, stackIndex, nullptr, true, false);
    }
    if (used) {
        TESBoundObject* object = BSTSingletonSDMBase_pinstanceS_49->GetObjectA(handleID);
        if (object) {
            const TESForm::FormType formType = object->formType;
            if (formType == TESForm::kNote) {
                PlayHolotape(object);
                if (FutureRetroHolotapes_DO_pForm && FutureRetroHolotapes_DO_pForm->GetItemIndex(object) >= 0) {
                    MiscStatManager_SetStat(7, TESTrackedEvents_strPlayedFutureRetroHolotape, TESTrackedEvents_strPlayedFutureRetroHolotape.QString(), 1, true);
                    MiscStatManager::SendStatUpdateEvent(TESTrackedEvents_strPlayedFutureRetroHolotape);
                }
            } else if (formType == TESForm::kBook) {
                used = ReadItem(object, handleID, stackIndex, openedBook);
            }
        }
    }
}
}   // namespace ns_PipboyInventoryMenu_UseItem

// @f4 0x140b8f370
namespace ns_PipboyInventoryMenu_DropItem {
// src: PC_PDB_2019 0x140b8f370
class TESForm { public: char formData[0x1a]; unsigned char formType; };
class TESBoundObject : public TESForm {};
class BGSInventoryItem { public: TESBoundObject* object; };
class TBO_InstanceData { public: virtual ~TBO_InstanceData(); long refCount; };
class BGSObjectInstance {
public:
    BGSObjectInstance(TESForm*,TBO_InstanceData*);
    TESForm* form;
    TBO_InstanceData* instance;
    ~BGSObjectInstance() { TBO_InstanceData* data = instance; if (data && !_InterlockedDecrement(&data->refCount)) delete data; }
};
template<class T,class Alloc> class BSTArray : public Alloc, public BSTArrayBase {};
void BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase*);
class BSTSmallArrayHeapAllocatorCore {
public:
    unsigned capacity:31, local:1;
    union { void* heap; unsigned inlineValues[4]; };
    void Deallocate();
};
class StackData : public BSTSmallArrayHeapAllocatorCore, public BSTArrayBase {
public:
    StackData() { capacity = 0; local = 1; BSTArrayBase_ctor(this); }
    ~StackData() { if (local || heap) { Deallocate(); size = 0; } BSTArrayBase_dtor(this); }
};
typedef BSTArray<unsigned,BSTArrayHeapAllocator> StackIDs;
struct StackVisitor { StackData& output; };
void BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68(StackIDs&,const StackVisitor&);
struct DropHandle { unsigned value; };
class PlayerCharacter {
public:
    class ScopedInventoryChangeMessageContext {
    public:
        bool previous[2];
        ScopedInventoryChangeMessageContext(bool,bool);
        ~ScopedInventoryChangeMessageContext();
    };
    struct Methods {
        void* preceding[235];
        DropHandle* (*Drop)(PlayerCharacter*,DropHandle*,const BGSObjectInstance&,StackData&,unsigned,void*,void*);
    }* methods;
};
class BGSInventoryInterface {
public:
    TESBoundObject* GetObjectA(const unsigned&) const;
    bool IsItemQuestObject(const unsigned&,unsigned) const;
    const BGSInventoryItem* RequestInventoryItem(const unsigned&) const;
};
extern BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;
extern PlayerCharacter* pPlayer_2;
extern const char* sDropQuestItemWarning_uValue_str;
extern const char* sNoKeyDropWarning_uValue_str;
namespace SendHUDMessage { void ShowHUDMessage(const char*,const char*,bool,bool); }
class PipboyInventoryMenu {
public: static void DropItem(unsigned handleID,StackIDs& stackIDs,unsigned auiCount);
};
void PipboyInventoryMenu::DropItem(unsigned handleID,StackIDs& stackIDs,unsigned auiCount) {
    PlayerCharacter::ScopedInventoryChangeMessageContext scopedMessageContext(true,false);
    TESBoundObject* object = BSTSingletonSDMBase_pinstanceS_49->GetObjectA(handleID);
    if (object) {
        if (stackIDs.size && BSTSingletonSDMBase_pinstanceS_49->IsItemQuestObject(handleID,static_cast<unsigned*>(stackIDs.data)[0])) {
            SendHUDMessage::ShowHUDMessage(sDropQuestItemWarning_uValue_str,0,true,true);
        } else if (object->formType == 0x2f) {
            SendHUDMessage::ShowHUDMessage(sNoKeyDropWarning_uValue_str,0,true,true);
        } else {
            const BGSInventoryItem* item = BSTSingletonSDMBase_pinstanceS_49->RequestInventoryItem(handleID);
            if (item) {
                StackData stackDataA;
                StackVisitor visitor = {stackDataA};
                BSTArray_unsigned_int_BSTArrayHeapAllocator_ForEach_lambda_c9117b68(stackIDs,visitor);
                BGSObjectInstance instance(item->object,0);
                DropHandle result;
                pPlayer_2->methods->Drop(pPlayer_2,&result,instance,stackDataA,auiCount,0,0);
            }
        }
    }
}
}   // namespace ns_PipboyInventoryMenu_DropItem

// @f4 0x140b90690
namespace ns_PipboyInventoryMenu_PopulatePaperdollInfo {

class Unknown_Interface;

// A script value with a type tag; managed values hold a reference through the interface.
class Unknown_Value {
public:
    Unknown_Value(bool value) : objectInterface(nullptr), type(2) { data.boolValue = value; }
    ~Unknown_Value();
    bool IsManaged() const { return ((type >> 6) & 1) != 0; }

    Unknown_Interface* objectInterface;
    uint32_t type;
    union {
        void* pointer;
        bool boolValue;
    } data;
};

class Unknown_Interface {
public:
    void Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* data, uint32_t index, int count);
    void Scaleform_GFx_Value_ObjectInterface_PushBack(void* data, const Unknown_Value& value);
    void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Unknown_Value* value, void* data);
};

inline Unknown_Value::~Unknown_Value()
{
    if (IsManaged()) {
        objectInterface->Scaleform_GFx_Value_ObjectInterface_ObjectRelease(this, data.pointer);
    }
}

struct Unknown_Entry {
    void* unk00;
    void* unk08;
    void* unk10;
    bool unk18;
};

struct ObjectWithValue28 {
    void* unk00;
    void* unk08;
    void* unk10;
    Unknown_Entry** unk18;
    uint32_t unk20;
    uint32_t unk28;
};
unsigned int ReadValue28(const ObjectWithValue28* object);

struct Unknown_State {
    void* unk00;
    void* unk08;
    void* unk10;
    bool unk18;
};

class Unknown_Owner;
class Unknown_Key;
class Unknown1409cc980;
extern Unknown_Key PipboyInventoryData_PaperdollKeySC;
extern Unknown_Key PipboyInventoryData_IsPowerArmorItemKeySC;
extern Unknown1409cc980* pPlayer_2;
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(Unknown_Owner* owner, Unknown_Key* key);
Unknown_State* PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryMenu(Unknown_Owner* owner, Unknown_Key* key);
bool PowerArmor_QActorInPowerArmor(Unknown1409cc980* object);

class Unknown140b90690 {
public:
    void PipboyInventoryMenu_PopulatePaperdollInfo(Unknown_Owner* owner, Unknown_Value* list);
};

// Refills the list with one flag per entry of the owner's collection.
void Unknown140b90690::PipboyInventoryMenu_PopulatePaperdollInfo(Unknown_Owner* owner, Unknown_Value* list)
{
    list->objectInterface->Scaleform_GFx_Value_ObjectInterface_RemoveElements(list->data.pointer, 0, -1);
    if (owner) {
        ObjectWithValue28* entries = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(owner, &PipboyInventoryData_PaperdollKeySC);
        Unknown_State* state = PipboyObject_GetMember_PipboyPrimitiveValue_bool_PipboyInventoryMenu(owner, &PipboyInventoryData_IsPowerArmorItemKeySC);
        bool inverted = state->unk18;
        bool blocked = (!inverted && PowerArmor_QActorInPowerArmor(pPlayer_2)) || (inverted && !PowerArmor_QActorInPowerArmor(pPlayer_2));
        if (entries) {
            for (uint32_t i = 0; i < ReadValue28(entries); ++i) {
                Unknown_Value value(entries->unk18[i]->unk18 && !blocked);
                list->objectInterface->Scaleform_GFx_Value_ObjectInterface_PushBack(list->data.pointer, value);
            }
        }
    }
}
}   // namespace ns_PipboyInventoryMenu_PopulatePaperdollInfo

// @f4 0x140b92800
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_long_int {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<int>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<int32_t>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(long v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<long, int32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<int32_t>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<long>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_long_int

// @f4 0x140b92890
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_unsigned_int {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<uint>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<uint32_t>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<unsigned long, uint32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<uint32_t>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_unsigned_long_unsigned_int

// @f4 0x140b92920
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_float_float {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<double, float>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<double>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_float_float

// @f4 0x140b929b0
namespace ns_PipboySubMenu_UpdateSimpleDataEntry_bool_bool {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<bool>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<bool>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntry(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntry<bool, bool>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<bool>* member = object->GetPrimitiveMember(memberName);
    out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<bool>(member->value)));
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntry_bool_bool

// @f4 0x140b92a40
namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_unsigned_long_unsigned_int {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<uint>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<uint32_t>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<unsigned long, uint32_t>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<uint32_t>* member = object->GetPrimitiveMember(memberName);
    if (member) {
        out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<unsigned long>(member->value)));
    }
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_unsigned_long_unsigned_int

// @f4 0x140b92ad0
namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_float_float {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<float>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<float>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<double, float>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<float>* member = object->GetPrimitiveMember(memberName);
    if (member) {
        out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<double>(member->value)));
    }
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_float_float

// @f4 0x140b92b70
namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_bool_bool {
// src: modding community (Buffout 4 PDB)
class BSFixedString;

// A case-sensitive fixed string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    // BSFixedStringCS::QString  // src: modding community (Buffout 4 PDB)
    const char* QString() const;
};

// A primitive value in the Pipboy data model.  src: modding community (Buffout 4 PDB)
template <class T>
class PipboyPrimitiveValue {
public:
    uint8_t pad000[0x18];
    T value;  // src: reasoned (read at +0x18)
};

// An object in the Pipboy data model.  src: modding community (Buffout 4 PDB)
class PipboyObject {
public:
    // PipboyObject::GetPrimitiveMember<bool>  // src: modding community (Buffout 4 PDB)
    PipboyPrimitiveValue<bool>* GetPrimitiveMember(const BSFixedString& name);
};

namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        void* pData;
    };

    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    void ReleaseManagedValue() { pObjectInterface->ObjectRelease(this, mValue.pData); }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->SetMember(mValue.pData, name, value, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
};

}  // namespace GFx
}  // namespace Scaleform

// The Pipboy menu's pages.  src: RTTI
class PipboySubMenu {
public:
    template <class G, class P>
    static void UpdateSimpleDataEntryIfPresent(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                       Scaleform::GFx::Value& out);
};

// Copies a primitive member of the Pipboy data into a field of the menu's object.  src: modding community (Buffout 4 PDB)
template <>
void PipboySubMenu::UpdateSimpleDataEntryIfPresent<bool, bool>(PipboyObject* object, const BSFixedString& memberName, const BSFixedStringCS& fieldName,
                                                 Scaleform::GFx::Value& out)
{
    PipboyPrimitiveValue<bool>* member = object->GetPrimitiveMember(memberName);
    if (member) {
        out.SetMember(fieldName.QString(), Scaleform::GFx::Value(static_cast<bool>(member->value)));
    }
}
}   // namespace ns_PipboySubMenu_UpdateSimpleDataEntryIfPresent_bool_bool
