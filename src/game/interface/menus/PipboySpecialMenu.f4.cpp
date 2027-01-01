// Functions of game/interface/menus/PipboySpecialMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Setting.h"
#include <cstring>
#include "MemoryManager.h"
#include "shared/MemberValue.h"
#include "enums/BSContainer.h"

// @f4 0x140b9dbc0  game/interface/menus/PipboySpecialMenu.cpp:35
namespace ns_PipboySpecialMenu_UpdateData {
namespace Scaleform {
namespace GFx {
class Value {
public:
    enum ValueType { kUndefined = 0, kArray = 9, kDisplayObject = 10 };

    Value() : pObjectInterface(nullptr), Type(kUndefined) {}
    ~Value() {
        if (IsManaged()) {
            pObjectInterface->ObjectRelease(this, mValue);
            pObjectInterface = nullptr;
        }
        Type = kUndefined;
    }

    ValueType GetType() const { return static_cast<ValueType>(Type & 0x8f); }

    bool GetMember(const char* name, Value* result) const {
        return pObjectInterface->GetMember(mValue, name, result, GetType() == kDisplayObject);
    }

private:
    bool IsManaged() const {
        struct TypeBits {
            unsigned tagAndFlags : 6;
            unsigned managed : 1;
            unsigned remainingFlags : 25;
        };
        TypeBits bits;
        std::memcpy(&bits, &Type, sizeof(bits));
        return bits.managed != 0;
    }

    class ObjectInterface {
    public:
        bool GetMember(void*, const char*, Value*, bool) const;
        void ObjectRelease(Value*, void*);
    };

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    void* mValue;
    uintptr_t DataAux;
};
}
}

using Scaleform::GFx::Value;

class PipboyObject;
class PipboyArray {
public:
    unsigned GetSize() const;
    const PipboyObject* operator[](unsigned index) const { return entries[index]; }

private:
    void* valueStorage[3];
    PipboyObject** entries;
};

class PipboySpecialData {
public:
    void* groupStorage[0xa0 / sizeof(void*)];
    PipboyArray* entries;
};

class PipboyDataManager {
public:
    void* precedingGroups[0x1d8 / sizeof(void*)];
    PipboySpecialData special;
};

class PipboySubMenu {
public:
    virtual ~PipboySubMenu();
    virtual void UpdateData();

protected:
    Value* menuObject;
    Value* movieRoot;
};

class PipboySpecialMenu : public PipboySubMenu {
public:
    void UpdateData() override;
};

struct UpdateSpecialEntry {
    Value& SpecialArrayObj;
    unsigned& uiindex;
    Value& SpecialObj;
    void PipboySpecialMenu_lambda_6d65ffce_operator_call(const PipboyObject* entry) const;  // Copy one SPECIAL entry to the movie.
};

extern PipboyDataManager* BSTSingletonSDMBase_pinstanceS_PipboyDataManager;

class ScopedSpecialHeap {
public:
    ScopedSpecialHeap() : previousHeap(etMemContextS) { etMemContextS = kPipboyHeap; }
    ~ScopedSpecialHeap() { etMemContextS = previousHeap; }

private:
    enum { kPipboyHeap = 0x42 };
    unsigned previousHeap;
};

// src: PC_PDB_2019 0x140b9dbc0
void PipboySpecialMenu::UpdateData()
{
    PipboyDataManager* const manager = BSTSingletonSDMBase_pinstanceS_PipboyDataManager;
    ScopedSpecialHeap heap;
    Value SpecialArrayObj;
    Value SpecialObj;
    menuObject->GetMember("SPECIALList", &SpecialArrayObj);
    if (SpecialArrayObj.GetType() == Value::kArray) {
        unsigned uiindex = 0;
        UpdateSpecialEntry update = {SpecialArrayObj, uiindex, SpecialObj};
        for (unsigned index = 0; index < manager->special.entries->GetSize(); ++index) {
            update.PipboySpecialMenu_lambda_6d65ffce_operator_call((*manager->special.entries)[index]);
        }
    }
}
}   // namespace ns_PipboySpecialMenu_UpdateData

// @f4 0x140b9dd50  game/interface/menus/PipboySpecialMenu.cpp:49
namespace ns_PipboySpecialMenu_lambda_6d65ffce_operator_call {
// Fills the next element of a Scaleform array from one Pipboy entry
// (text, value, modifier, description) and advances the element index.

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

    MemberValue* Find(const FixedText& name)
    {
        MemberValue* result = 0;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, name.data, 0);
        if (MemberMap_pTable) {
            BSTScatterTableEntry_BSFixedString_PipboyValue_ptr* entry = FindEntry(name.data, hash);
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
const char* BSFixedStringCS_QString(const FixedText* text);
extern FixedText PipboySpecialData_SpecialNameKeySC;
extern FixedText PipboySpecialData_SpecialValueKeySC;
extern FixedText PipboySpecialData_SpecialModifierKeySC;
extern FixedText PipboySpecialData_SpecialDescriptionKeySC;
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;

struct BSStringT_char_1;
void MemoryManager_UpdateInitState(void* heap, int* state);
bool BSStringT_char_1_DynamicMemoryManagementPol_Set(BSStringT_char_1* buffer, const char* text, uint32_t length);
bool Scaleform_GFx_Value_ObjectInterface_GetElement(void* objInterface, void* data, uint32_t index, Value* out);

static inline void HeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
}

struct BSStringT_char_1
{
    char*    pString;               // 00
    uint16_t sLen;             // 08
    uint16_t sMaxLen;           // 0A

    const char* c_str() const { return pString ? pString : ""; }
};

struct OwnedText
{
    char* data;

    OwnedText(const BSStringT_char_1& source)
    {
        const char* text = source.c_str();
        BSStringT_char_1 buffer;
        buffer.pString = 0;
        buffer.sLen = 0;
        buffer.sMaxLen = 0;
        BSStringT_char_1_DynamicMemoryManagementPol_Set(&buffer, text, 0);
        data = buffer.pString;
    }

    ~OwnedText()
    {
        if (data)
            HeapFree(data);
    }

    const char* c_str() const { return data ? data : ""; }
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
void Scaleform_GFx_Movie_CreateObject(void* movie, Value* out, const char* className, const Value* args, uint32_t argCount);
void Scaleform_GFx_Movie_CreateArray(void* movie, Value* out);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(void* objInterface, void* data, const char* name, const Value* val, bool isDisplayObject);
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(void* objInterface, Value* val, void* data);
bool Scaleform_GFx_Value_ObjectInterface_PushBack(void* objInterface, void* data, const Value* val);
ObjectWithValue28* PipboyObject_GetMember_PipboyArray_PipboyLogMenu(PipboyObject* object, FixedText* name);
uint32_t PipboyArray_GetSize(const ObjectWithValue28* object);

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

template <class T>
inline PrimitiveValue<T>* FindMember(PipboyObject* object, const FixedText& name)
{
    return (PrimitiveValue<T>*)object->Find(name);
}

struct ElementContext
{
    Value* SpecialArrayObj;              // 00
    uint32_t* uiindex;             // 08
    Value* SpecialObj;           // 10
};

int PipboySpecialMenu_lambda_6d65ffce_operator_call(ElementContext* ctx, PipboyObject* arSpecial)
{
    Scaleform_GFx_Value_ObjectInterface_GetElement(ctx->SpecialArrayObj->pObjectInterface, ctx->SpecialArrayObj->mValue.pData, *ctx->uiindex, ctx->SpecialObj);
    ctx->SpecialObj->SetMember("text", TextRef_BSFixedStringCS_ctor_3(FindMember<TextCopy_BSFixedStringCS_ctor_2>(arSpecial, PipboySpecialData_SpecialNameKeySC)->GetValue()).c_str());
    ctx->SpecialObj->SetMember("value", FindMember<int32_t>(arSpecial, PipboySpecialData_SpecialValueKeySC)->value);
    ctx->SpecialObj->SetMember("modifier", FindMember<int32_t>(arSpecial, PipboySpecialData_SpecialModifierKeySC)->value);
    ctx->SpecialObj->SetMember("description", OwnedText(FindMember<BSStringT_char_1>(arSpecial, PipboySpecialData_SpecialDescriptionKeySC)->value).c_str());
    ++*ctx->uiindex;
    return BSContainer::Continue;
}
}   // namespace ns_PipboySpecialMenu_lambda_6d65ffce_operator_call
