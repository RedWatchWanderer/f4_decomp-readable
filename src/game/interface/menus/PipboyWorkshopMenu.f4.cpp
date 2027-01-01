// Functions of game/interface/menus/PipboyWorkshopMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "shared/MemberValue.h"
#include "enums/BSContainer.h"

// @f4 0x140ba0570  game/interface/menus/PipboyWorkshopMenu.cpp:29
// Copies one Pipboy entry (a few named values plus an array of sub-entries)
// into a new Scaleform object and appends it to a Scaleform array.

struct GFxValue;
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

struct FixedText
{
    const char* pData;
};

template <class T>
struct PrimitiveValue : MemberValue
{
    T value;                     // 18

    T GetValue() const { return value; }
};

struct MemberEntry
{
    const char*  Key;
    MemberValue* Value;
    MemberEntry* pNext;
};

struct PipboyObject
{
    uint8_t      pad00[0x24];
    uint32_t     MemberMap_uiSize;       // 24
    uint64_t     unk28;
    MemberEntry* MemberMap_pTerminator;       // 30
    uint64_t     unk38;
    MemberEntry* MemberMap_pTable;        // 40

    MemberEntry* FindEntry(const char* key, uint32_t hash)
    {
        MemberEntry* result = 0;
        MemberEntry* entry = &MemberMap_pTable[hash & (MemberMap_uiSize - 1)];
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

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.pData, 0);
        if (MemberMap_pTable) {
            MemberEntry* entry = FindEntry(name.pData, hash);
            if (entry)
                result = entry->Value;
        }
        return result;
    }
};

struct ObjectWithValue28
{
    uint8_t        pad00[0x18];
    PipboyObject** Elements_pBuffer;        // 18
};

extern FixedText PipboyWorkshopData_OwnedKeySC;
extern FixedText PipboyWorkshopData_TextKeySC;
extern FixedText PipboyWorkshopData_MapMarkerIDKeySC;
extern FixedText PipboyWorkshopData_RatingKeySC;
extern FixedText PipboyWorkshopData_RaiderKeySC;
extern FixedText PipboyWorkshopData_ValueKeySC;
extern FixedText PipboyWorkshopData_WorkshopDataListKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformTextKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformRatingKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformRaiderKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformValueKeySC;
extern FixedText PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const FixedText* text);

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
void Scaleform_GFx_Movie_CreateObject(void* movie, GFxValue* out, const char* className, const GFxValue* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, GFxValue* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const GFxValue* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, GFxValue* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const GFxValue* val);
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, FixedText* name);
uint32_t PipboyArray_GetSize(const ObjectWithValue28* object);

struct GFxValue
{
    void*    pObjectInterface;
    uint32_t Type;
    union {
        bool        bValue;
        int32_t     iValue;
        uint32_t    uValue;
        const char* pString;
        void*       pData;
    } mValue;
    uint64_t DataAux;            // 18

    GFxValue() : pObjectInterface(0), Type(0) {}
    GFxValue(bool b) : pObjectInterface(0), Type(2) { mValue.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), Type(3) { mValue.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), Type(4) { mValue.uValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), Type(6) { mValue.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    bool IsManagedValue() const { return (Type & 0x40) != 0; }
    bool IsDisplayObject() const { return (Type & 0x8f) == 0x0a; }

    bool SetMember(const char* name, const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, &val, IsDisplayObject());
    }

    bool PushBack(const GFxValue& val)
    {
        return Scaleform_GFx_Value_ObjectInterface_PushBack(pObjectInterface, mValue.pData, &val);
    }
};

struct EntryContext
{
    void**    pmovie;             // 00
    GFxValue* workshopEntryList;              // 08
};

inline MemberEntry* FindEntry(PipboyObject* object, const char* key, uint32_t hash)
{
    MemberEntry* entry = &object->MemberMap_pTable[hash & (object->MemberMap_uiSize - 1)];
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
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

int PipboyWorkshopMenu_lambda_8ab4c576_operator_call(EntryContext* ctx, PipboyObject* apWorkshopEntry)
{
    if (FindMember<bool>(apWorkshopEntry, PipboyWorkshopData_OwnedKeySC)->value) {
        GFxValue sfworkshopEntry;
        Scaleform_GFx_Movie_CreateObject(*ctx->pmovie, &sfworkshopEntry, 0, 0, 0);

        sfworkshopEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformTextKeySC), TextRef_BSFixedStringCS_ctor_3(FindMember<TextCopy_BSFixedStringCS_ctor_2>(apWorkshopEntry, PipboyWorkshopData_TextKeySC)->GetValue()).c_str());
        sfworkshopEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformMapMarkerIDKeySC), FindMember<uint32_t>(apWorkshopEntry, PipboyWorkshopData_MapMarkerIDKeySC)->value);
        sfworkshopEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRatingKeySC), FindMember<int32_t>(apWorkshopEntry, PipboyWorkshopData_RatingKeySC)->value);
        sfworkshopEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRaiderKeySC), FindMember<bool>(apWorkshopEntry, PipboyWorkshopData_RaiderKeySC)->value);

        ObjectWithValue28* items = PipboyObject_GetMember_PipboyArray_PipboyLogMenu(apWorkshopEntry, &PipboyWorkshopData_WorkshopDataListKeySC);
        GFxValue sfworkshopDataArray;
        Scaleform_GFx_Movie_CreateArray(*ctx->pmovie, &sfworkshopDataArray);
        for (uint32_t i = 0; i < PipboyArray_GetSize(items); ++i) {
            GFxValue sfworkshopDataEntry;
            Scaleform_GFx_Movie_CreateObject(*ctx->pmovie, &sfworkshopDataEntry, 0, 0, 0);
            PipboyObject* sub = items->Elements_pBuffer[i];
            sfworkshopDataEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformValueKeySC), FindMember<uint32_t>(sub, PipboyWorkshopData_ValueKeySC)->value);
            sfworkshopDataEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformTextKeySC), TextRef_BSFixedStringCS_ctor_3(FindMember<TextCopy_BSFixedStringCS_ctor_2>(sub, PipboyWorkshopData_TextKeySC)->GetValue()).c_str());
            sfworkshopDataEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRatingKeySC), FindMember<int32_t>(sub, PipboyWorkshopData_RatingKeySC)->value);
            sfworkshopEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformRaiderKeySC), FindMember<bool>(apWorkshopEntry, PipboyWorkshopData_RaiderKeySC)->value);
            sfworkshopDataArray.PushBack(sfworkshopDataEntry);
        }
        sfworkshopEntry.SetMember(BSFixedStringCS_QString(&PipboyWorkshopMenu_ScaleformSanctuaryInfoListKeySC), sfworkshopDataArray);
        ctx->workshopEntryList->PushBack(sfworkshopEntry);
    }
    return BSContainer::Continue;
}
