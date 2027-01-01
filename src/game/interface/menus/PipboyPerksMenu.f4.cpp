// Functions of game/interface/menus/PipboyPerksMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "shared/MemberValue.h"
#include "enums/BSContainer.h"

// @f4 0x140b98930  game/interface/menus/PipboyPerksMenu.cpp:51
// Builds a Scaleform object for one Pipboy perk entry that is shown and has
// a rank (clip, file, ranks, text, per-rank descriptions) and appends it to
// a Scaleform array.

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

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);
const char* BSFixedStringCS_QString(const FixedText* text);
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

struct TextBuffer;
void MemoryManager_UpdateInitState(void* heap, int* state);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(TextBuffer* buffer, const char* text, uint32_t length);
extern FixedText PipboyPerksData_PerkChainListVisibilityKeySC;
extern FixedText PipboyPerksData_PerkChainRankKeySC;
extern FixedText PipboyPerksData_PerkChainPerksKeySC;
extern FixedText PipboyPerksData_PerkChainMaxRankKeySC;
extern FixedText PipboyPerksData_PerkChainClipKeySC;
extern FixedText PipboyPerksData_PerkChainSWFFileKeySC;
extern FixedText PipboyPerksData_PerkChainNameKeySC;
extern FixedText PipboyPerksData_PerkDescriptionKeySC;

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct TextBuffer
{
    char*    pString;               // 00
    uint16_t sLen;             // 08
    uint16_t sMaxLen;           // 0A

    const char* c_str() const { return pString ? pString : ""; }

    void Copy(const TextBuffer& source)
    {
        const char* text = source.c_str();
        pString = 0;
        sLen = 0;
        sMaxLen = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(this, text, 0);
    }
};

struct OwnedText
{
    char*       data;
    const char* text;

    OwnedText(TextBuffer& buffer)
    {
        text = buffer.pString ? buffer.pString : "";
        data = buffer.pString;
        buffer.pString = 0;
        buffer.sLen = 0;
        buffer.sMaxLen = 0;
    }

    ~OwnedText()
    {
        if (data)
            HeapFree(data);
    }

    const char* c_str() const { return text; }
};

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
void Scaleform_GFx_Movie_CreateArray(void* movie, GFxValue* out);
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
        double      nValue;
        const char* pString;
        void*       pData;
    } mValue;
    uint64_t DataAux;            // 18

    GFxValue() : pObjectInterface(0), Type(0) {}
    GFxValue(bool b) : pObjectInterface(0), Type(2) { mValue.bValue = b; }
    GFxValue(int32_t v) : pObjectInterface(0), Type(3) { mValue.iValue = v; }
    GFxValue(uint32_t v) : pObjectInterface(0), Type(4) { mValue.uValue = v; }
    GFxValue(double v) : pObjectInterface(0), Type(5) { mValue.nValue = v; }
    GFxValue(const char* s) : pObjectInterface(0), Type(6) { mValue.pString = s; }

    ~GFxValue()
    {
        if (IsManagedValue()) {
            Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
            pObjectInterface = 0;
        }
        Type = 0;
    }

    void SetUndefined()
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

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct Movie
{
    void UIUtils_CreateManagedString(GFxValue* out, const char* text);

    void MakeText(GFxValue* out, TextBuffer& buffer)
    {
        OwnedText text(buffer);
        UIUtils_CreateManagedString(out, text.c_str());
    }
};

struct MoviePtr
{
    Movie* pObject;

    Movie* operator->() const { return pObject; }
};

struct EntryContext
{
    MoviePtr* spMovie;             // 00
    GFxValue* PerkChainArrayObj;              // 08
};

ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(PipboyObject* object, FixedText* name);
PrimitiveValue<uint32_t>* PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(PipboyObject* object, FixedText* name);
PrimitiveValue<TextCopy_BSFixedStringCS_ctor_2>* PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(PipboyObject* object, FixedText* name);

int PipboyPerksMenu_lambda_9e60007a_operator_call(EntryContext* ctx, PipboyObject* arPerkChain)
{
    bool shown = FindMember<bool>(arPerkChain, PipboyPerksData_PerkChainListVisibilityKeySC)->value;
    uint32_t rank = FindMember<uint32_t>(arPerkChain, PipboyPerksData_PerkChainRankKeySC)->value;
    if (shown && rank) {
        GFxValue PerkChainObj;
        Scaleform_GFx_Movie_CreateObject(ctx->spMovie->pObject, &PerkChainObj, 0, 0, 0);
        ObjectWithValue28* descriptions = PipboyObject_GetMember_PipboyArray_PipboyPerksMenu(arPerkChain, &PipboyPerksData_PerkChainPerksKeySC);
        uint32_t maxRank = PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(arPerkChain, &PipboyPerksData_PerkChainMaxRankKeySC)->value;
        PerkChainObj.SetMember("clipName", PipboyObject_GetPrimitiveMember_unsigned_int_PipboyMapMenu(arPerkChain, &PipboyPerksData_PerkChainClipKeySC)->value);
        PerkChainObj.SetMember("SWFFile", TextRef_BSFixedStringCS_ctor_3(PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(arPerkChain, &PipboyPerksData_PerkChainSWFFileKeySC)->GetValue()).c_str());
        PerkChainObj.SetMember("rank", rank);
        PerkChainObj.SetMember("maxRank", maxRank);
        PerkChainObj.SetMember("text", TextRef_BSFixedStringCS_ctor_3(PipboyObject_GetPrimitiveMember_BSFixedStringCS_PipboyPerksMenu(arPerkChain, &PipboyPerksData_PerkChainNameKeySC)->GetValue()).c_str());
        PerkChainObj.SetMember("available", rank < maxRank);
        GFxValue descArray;
        GFxValue tempStr;
        Scaleform_GFx_Movie_CreateArray(ctx->spMovie->pObject, &descArray);
        for (uint32_t i = 0; i < maxRank; ++i) {
            PipboyObject* sub = descriptions->Elements_pBuffer[i];
            {
                TextBuffer buffer;
                buffer.Copy(FindMember<TextBuffer>(sub, PipboyPerksData_PerkDescriptionKeySC)->value);
                MoviePtr movie = *ctx->spMovie;
                OwnedText text(buffer);
                movie->UIUtils_CreateManagedString(&tempStr, text.c_str());
            }
            descArray.PushBack(tempStr);
            tempStr.SetUndefined();
        }
        PerkChainObj.SetMember("descriptions", descArray);
        ctx->PerkChainArrayObj->PushBack(PerkChainObj);
    }
    return BSContainer::Continue;
}
