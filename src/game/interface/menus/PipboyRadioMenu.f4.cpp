// Functions of game/interface/menus/PipboyRadioMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/MemberValue.h"
#include "enums/BSContainer.h"

// @f4 0x140b9b180  game/interface/menus/PipboyRadioMenu.cpp:35
namespace ns_PipboyRadioMenu_UpdateData {
namespace Scaleform {
namespace GFx {

// A value exchanged with ActionScript.  src: Scaleform GFx 4 SDK (public headers)
class Value {
public:
    enum ValueType {
        VT_Array = 9,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_TypeMask = 0x8F
    };

    class ObjectInterface;

    Value() : pObjectInterface(0), Type(0) {}
    ~Value();

    bool IsArray() const { return (Type & VTC_TypeMask) == VT_Array; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }

    bool GetMember(const char* name, Value* member) const;
    bool ClearElements();

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
};

class Value::ObjectInterface {
public:
    virtual ~ObjectInterface();

    void* pMovieRoot;
};

} // namespace GFx
} // namespace Scaleform

using Scaleform::GFx::Value;

bool Scaleform_GFx_Value_ObjectInterface_GetMember(Value::ObjectInterface* objectInterface, void* data, const char* name, Value* member, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(Value::ObjectInterface* objectInterface, void* data, uint32_t index, int32_t count);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(Value::ObjectInterface* objectInterface, Value* value, void* data);

inline Value::~Value()
{
    if (IsManagedValue()) {
        Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue);
    }
}

inline bool Value::GetMember(const char* name, Value* member) const
{
    return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, mValue, name, member, IsDisplayObject());
}

inline bool Value::ClearElements()
{
    return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, mValue, 0, -1);
}

// Adds one radio station's entry to the menu's list.
struct RadioListBuilder {
    void** pmovie;
    Value* radioEntryList;
};

extern char* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
void PipboyRadioData_ForEachRadioStation_lambda_4e03de11(void* stations, RadioListBuilder& builder);

// One page of the Pip-Boy.  src: RTTI
class PipboySubMenu {
public:
    virtual ~PipboySubMenu();
    virtual void ProcessEvent();
    virtual void UpdateData() = 0;

    Value* dataObject;
};

// The Pip-Boy's radio page.  src: RTTI
class PipboyRadioMenu : public PipboySubMenu {
public:
    void UpdateData();
};

// src: PDB 1.10.155 (name) (the pure virtual slot 2 of PipboySubMenu that every page overrides to refill its data object)
// Rebuilds the RadioList array of the page's data object from the known radio stations.
void PipboyRadioMenu::UpdateData()
{
    Value radioEntryList;
    dataObject->GetMember("RadioList", &radioEntryList);
    if (radioEntryList.IsArray()) {
        radioEntryList.ClearElements();
        void* pmovie = dataObject->pObjectInterface->pMovieRoot;
        RadioListBuilder builder = {&pmovie, &radioEntryList};
        PipboyRadioData_ForEachRadioStation_lambda_4e03de11(BSTSingletonSDMBase_pinstanceS_PipboyDataManager + 0xA28, builder);
    }
}
}   // namespace ns_PipboyRadioMenu_UpdateData

// @f4 0x140b9b390  game/interface/menus/PipboyRadioMenu.cpp:46
namespace ns_PipboyRadioMenu_lambda_4e03de11_operator_call {
// Builds a Scaleform object (text, frequency, active, enabled) for one Pipboy
// entry that has a non-empty text and appends it to a Scaleform array.

struct Scaleform_GFx_Value;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct BSFixedString
{
    const char* pData;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct BSTScatterTableEntry_BSFixedString_PipboyValue_ptr
{
    const char*  Key;
    MemberValue* Value;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* pNext;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     MemberMap_uiSize;       // 24
    uint64_t     unk28;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* MemberMap_pTerminator;       // 30
    uint64_t     unk38;
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* MemberMap_pTable;        // 40

    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* FindEntry(const char* key, uint32_t hash)
    {
        BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* result = 0;
        BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* entry = &MemberMap_pTable[hash & (MemberMap_uiSize - 1)];
        if (entry && entry->pNext) {
            do {
                if (entry->Key == key) {
                    result = entry;
                    break;
                }
                entry = entry->pNext;
            } while (entry && entry != MemberMap_pTerminator);
        }
        return result;
    }

    MemberValue* Find(const BSFixedString& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.pData, 0);
        if (MemberMap_pTable) {
            BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* entry = FindEntry(name.pData, hash);
            if (entry)
                result = entry->Value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const BSFixedString* text);
uint32_t BSFixedStringCS_QLength(const BSFixedString* text);

extern BSFixedString PipboyRadioData_StationNameKeySC;
extern BSFixedString PipboyRadioData_StationFrequencyKeySC;
extern BSFixedString PipboyRadioData_StationActiveKeySC;
extern BSFixedString PipboyRadioData_StationInRangeKeySC;

struct TextBase_BSFixedStringCS_dtor : BSFixedString
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_2 : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_2(const TextCopy_BSFixedStringCS_ctor_2& source);
};

struct TextRef_BSFixedStringCS_ctor_3 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_3(const BSFixedString& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};
void Scaleform_GFx_Movie_CreateObject(void* movie, Scaleform_GFx_Value* out, const char* className, const Scaleform_GFx_Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Scaleform_GFx_Value* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Scaleform_GFx_Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Scaleform_GFx_Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Scaleform_GFx_Value* val);
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, BSFixedString* name);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct Scaleform_GFx_Value
{
    void*    pObjectInterface;
    uint32_t Type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } mValue;
    uint64_t DataAux;            // 18

    Scaleform_GFx_Value() : pObjectInterface(0), Type(0) {}
    Scaleform_GFx_Value(bool b) : pObjectInterface(0), Type(2) { mValue.bValue = b; }
    Scaleform_GFx_Value(int32_t v) : pObjectInterface(0), Type(3) { mValue.iValue = v; }
    Scaleform_GFx_Value(uint32_t v) : pObjectInterface(0), Type(4) { mValue.uValue = v; }
    Scaleform_GFx_Value(double v) : pObjectInterface(0), Type(5) { mValue.nValue = v; }
    Scaleform_GFx_Value(const char* s) : pObjectInterface(0), Type(6) { mValue.pString = s; }

    ~Scaleform_GFx_Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return (Type & 0x40) != 0; }
    bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const Scaleform_GFx_Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const Scaleform_GFx_Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, &val);
    }
};

struct EntryContext
{
    void**    pmovie;             // 00
    Scaleform_GFx_Value* radioEntryList;              // 08
};

inline BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* entry = &object->MemberMap_pTable[hash & (object->MemberMap_uiSize - 1)];
    if (entry && entry->pNext) {
        while (entry->Key != key) {
            entry = entry->pNext;
            if (!entry || entry == object->MemberMap_pTerminator) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const BSFixedString& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

PrimitiveValue<float>* PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(PipboyObject* object, BSFixedString* name);
PrimitiveValue<bool>* PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(PipboyObject* object, BSFixedString* name);

int PipboyRadioMenu_lambda_4e03de11_operator_call(EntryContext* ctx, PipboyObject* arRadioStation)
{
    TextRef_BSFixedStringCS_ctor_3 stationName(FindMember<TextCopy_BSFixedStringCS_ctor_2>(arRadioStation, PipboyRadioData_StationNameKeySC)->GetValue());
    if (BSFixedStringCS_QLength(&stationName) != 0) {
        Scaleform_GFx_Value sfRadioStation;
        Scaleform_GFx_Movie_CreateObject(*ctx->pmovie, &sfRadioStation, 0, 0, 0);
        sfRadioStation.SetMember("text", stationName.c_str());
        sfRadioStation.SetMember("frequency", (double)PipboyObject_GetPrimitiveMember_float_PipboyRadioMenu(arRadioStation, &PipboyRadioData_StationFrequencyKeySC)->value);
        sfRadioStation.SetMember("active", PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(arRadioStation, &PipboyRadioData_StationActiveKeySC)->value);
        sfRadioStation.SetMember("enabled", PipboyObject_GetPrimitiveMember_bool_PipboyPerksMenu(arRadioStation, &PipboyRadioData_StationInRangeKeySC)->value);
        ctx->radioEntryList->PushBack(sfRadioStation);
    }
    return BSContainer::Continue;
}
}   // namespace ns_PipboyRadioMenu_lambda_4e03de11_operator_call

// @f4 0x140b9bb60  game/interface/PipboyRadioData.h:81
namespace ns_PipboyRadioData_ForEachRadioStation_lambda_4e03de11 {
// For each Pipboy sub-entry that has a non-empty text, builds a Scaleform
// object (text, frequency, active, enabled) and appends it to a Scaleform array.

struct Value;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* data;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  key;
    MemberValue* value;
    MemberEntry* next;
};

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
        BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct PipboyArray
{
    uint8_t        pad00[0x18];
    PipboyObject** Elements_pBuffer;        // 18
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const FixedText* text);
uint32_t BSFixedStringCS_QLength(const FixedText* text);

extern FixedText PipboyRadioData_StationNameKeySC;
extern FixedText PipboyRadioData_StationFrequencyKeySC;
extern FixedText PipboyRadioData_StationActiveKeySC;
extern FixedText PipboyRadioData_StationInRangeKeySC;

struct TextBase_BSFixedStringCS_dtor : FixedText
{
    ~TextBase_BSFixedStringCS_dtor();
};

struct TextCopy_BSFixedStringCS_ctor_2 : TextBase_BSFixedStringCS_dtor
{
    TextCopy_BSFixedStringCS_ctor_2(const TextCopy_BSFixedStringCS_ctor_2& source);
};

struct TextRef_BSFixedStringCS_ctor_3 : TextBase_BSFixedStringCS_dtor
{
    TextRef_BSFixedStringCS_ctor_3(const FixedText& source);
    const char* c_str() const { return BSFixedStringCS_QString(this); }
};
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
PipboyArray* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, FixedText* name);
uint32_t ReadValue28(const PipboyArray* object);

struct Value
{
    void*    pObjectInterface;
    uint32_t Type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        double      nValue;
        const char* pString;
        void*       pData;
    } mValue;
    uint64_t DataAux;            // 18

    Value() : pObjectInterface(0), Type(0) {}
    Value(bool b) : pObjectInterface(0), Type(2) { mValue.bValue = b; }
    Value(int32_t v) : pObjectInterface(0), Type(3) { mValue.iValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(4) { mValue.uValue = v; }
    Value(double v) : pObjectInterface(0), Type(5) { mValue.nValue = v; }
    Value(const char* s) : pObjectInterface(0), Type(6) { mValue.pString = s; }

    ~Value()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return (Type & 0x40) != 0; }
    bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const Value& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, &val);
    }
};

struct EntryContext
{
    void**    pmovie;             // 00
    Value* radioEntryList;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->entries[hash & (object->capacity - 1)];
    if (entry && entry->next) {
        while (entry->key != key) {
            entry = entry->next;
            if (!entry || entry == object->sentinel) {
                entry = 0;
                break;
            }
        }
    } else {
        entry = 0;
    }
    return entry;
}

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct PipboyRadioData
{
    uint8_t            pad00[0xa8];
    PipboyArray* rRadioStations;  // A8
};

void PipboyRadioData_ForEachRadioStation_lambda_4e03de11(PipboyRadioData* self, EntryContext* arFunc)
{
    for (uint32_t i = 0; i < ReadValue28(self->rRadioStations); ++i) {
        PipboyObject* sub = self->rRadioStations->Elements_pBuffer[i];
        TextRef_BSFixedStringCS_ctor_3 text(FindMember<TextCopy_BSFixedStringCS_ctor_2>(sub, PipboyRadioData_StationNameKeySC)->GetValue());
        if (BSFixedStringCS_QLength(&text) != 0) {
            Value entry;
            Scaleform_GFx_Movie_CreateObject(*arFunc->pmovie, &entry, 0, 0, 0);
            entry.SetMember("text", text.c_str());
            entry.SetMember("frequency", (double)FindMember<float>(sub, PipboyRadioData_StationFrequencyKeySC)->value);
            entry.SetMember("active", FindMember<bool>(sub, PipboyRadioData_StationActiveKeySC)->value);
            entry.SetMember("enabled", FindMember<bool>(sub, PipboyRadioData_StationInRangeKeySC)->value);
            arFunc->radioEntryList->PushBack(entry);
        }
    }
}
}   // namespace ns_PipboyRadioData_ForEachRadioStation_lambda_4e03de11
