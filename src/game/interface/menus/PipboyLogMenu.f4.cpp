// Functions of game/interface/menus/PipboyLogMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>

// @f4 0x140b84d60
namespace ns_PipboyLogMenu_UpdateData {
// Rebuilds the Pipboy "GeneralStatsList" Scaleform array: one object per
// stat category (text, statArray) holding one object per shown stat
// (text, value).

struct GFxValue;
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* key, uint32_t seed);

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
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, name.data, 0);
        if (entries) {
            MemberEntry* entry = FindEntry(name.data, hash);
            if (entry)
                result = entry->value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** items;        // 18
};

const char* BSFixedStringCS_QString(const FixedText* text);
extern FixedText PipboyLogData_StatTypeNameKeySC;
extern FixedText PipboyLogData_StatArrayKeySC;
extern FixedText PipboyLogData_StatNameKeySC;
extern FixedText PipboyLogData_StatShowIfZeroKeySC;
extern FixedText PipboyLogData_StatValueKeySC;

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

void Scaleform_GFx_Movie_CreateArray(void* movie, GFxValue* out);
void Scaleform_GFx_Movie_CreateObject(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_GetMember(void* objInterface, void* data, const char* name, GFxValue* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const GFxValue* val);
bool Scaleform_GFx_Value_ObjectInterface_RemoveElements(void* objInterface, void* data, uint32_t index, int32_t count);
void Scaleform_RefCountImpl_AddRef(void* movie);
void Scaleform_GFx_Movie_Release(void* movie);
uint32_t ReadValue28(const ObjectWithValue28* object);

struct ObjectInterface
{
    void* vtable;
    void* movie;                 // 08
};

struct GFxValue
{
    ObjectInterface* pObjectInterface;
    uint32_t type;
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
    GFxValue(int32_t v) : pObjectInterface(0), type(3) { value.iValue = v; }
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
    bool IsArray() const { return (type & 0x8f) == 9; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, value.pData, name, &val, IsDisplayObject());
    }

    bool GetMember(const char* name, GFxValue* val) const
    {
        return Scaleform_GFx_Value_ObjectInterface_GetMember(pObjectInterface, value.pData, name, val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, value.pData, &val);
    }

    bool ClearElements()
    {
        return Scaleform_GFx_Value_ObjectInterface_RemoveElements(pObjectInterface, value.pData, 0, -1);
    }
};

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct StatsData
{
    uint8_t            pad000[0x7b8];
    ObjectWithValue28* categories;   // 7B8
};

extern StatsData* BSTSingletonSDMBase_pinstanceS_40;

struct StatsPage
{
    void*     unk00;
    GFxValue* root;              // 08

    void PipboyLogMenu_UpdateData();
};

void StatsPage::PipboyLogMenu_UpdateData()
{
    GFxValue list;
    root->GetMember("GeneralStatsList", &list);
    if (list.IsArray()) {
        list.ClearElements();
        void* movie = list.pObjectInterface->movie;
        if (movie)
            Scaleform_RefCountImpl_AddRef(movie);
        ObjectWithValue28* categories = BSTSingletonSDMBase_pinstanceS_40->categories;
        for (uint32_t i = 0; i < ReadValue28(categories); ++i) {
            GFxValue entry;
            Scaleform_GFx_Movie_CreateObject(movie, &entry, 0, 0, 0);
            GFxValue stats;
            Scaleform_GFx_Movie_CreateArray(movie, &stats);
            PipboyObject* category = categories->items[i];
            ObjectWithValue28* statList = (ObjectWithValue28*)category->Find(PipboyLogData_StatArrayKeySC);
            entry.SetMember("text", TextRef_BSFixedStringCS_ctor_BSFixedString_2(FindMember<TextCopy_BSFixedStringCS_ctor_BSFixedString>(category, PipboyLogData_StatTypeNameKeySC)->GetValue()).c_str());
            entry.SetMember("statArray", stats);
            for (uint32_t j = 0; j < ReadValue28(statList); ++j) {
                PipboyObject* stat = statList->items[j];
                uint32_t value = FindMember<uint32_t>(stat, PipboyLogData_StatValueKeySC)->value;
                bool show = FindMember<bool>(stat, PipboyLogData_StatShowIfZeroKeySC)->value;
                if (show || value) {
                    GFxValue statEntry;
                    Scaleform_GFx_Movie_CreateObject(movie, &statEntry, 0, 0, 0);
                    statEntry.SetMember("text", TextRef_BSFixedStringCS_ctor_BSFixedString_2(FindMember<TextCopy_BSFixedStringCS_ctor_BSFixedString>(stat, PipboyLogData_StatNameKeySC)->GetValue()).c_str());
                    statEntry.SetMember("value", (int32_t)value);
                    stats.PushBack(statEntry);
                }
            }
            list.PushBack(entry);
        }
        if (movie)
            Scaleform_GFx_Movie_Release(movie);
    }
}
}   // namespace ns_PipboyLogMenu_UpdateData
