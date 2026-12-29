// Functions of shared/tesforms/objects/BGSMod_Property in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <new>
#include <stdlib.h>

// @f4 0x1402fbc50
namespace ns_BGSMod_Property_Mod_StepValue_float {
// addr: 0x1402fbc50
// src: reasoned

struct Mod
{
    float base;
    uint32_t pad04;
    uint32_t flags;
    int16_t step;
};

float BGSMod_Property_Mod_StepValue_float(const Mod* mod, float a, float b, uint8_t index)
{
    float value = (float)mod->step * 0.01f * (float)(index ? index - 1 : 0) + mod->base;
    switch ((uint8_t)(mod->flags >> 11) & 3)
    {
    case 0:
        a = value;
        break;
    case 1:
        a += value * b;
        break;
    case 2:
        a += value;
        break;
    }
    return a;
}
}   // namespace ns_BGSMod_Property_Mod_StepValue_float

// @f4 0x1402fbcc0
namespace ns_BGSMod_Property_Mod_StepValue_int {
// src: PC_PDB_2019 0x1402fbcc0
// Shared/TESForms/Objects/BGSMod_Property.cpp

// -0.01f and 0.01f: the step is in hundredths per rank
extern const float real_bc23d70a;
extern const float real_3c23d70a;

namespace BGSMod
{
    namespace Property
    {
        // src: PC_PDB_2019 (BGSMod::Property::OP, values from the switch)
        enum OP
        {
            OP_SET = 0,
            OP_MUL_ADD = 1,
            OP_ADD = 2
        };

        // src: PC_PDB_2019
        class Mod
        {
        public:
            union DATATYPE
            {
                int iValue;
                float fValue;
                void* pForm;
            };

            int StepValue(int aiValue, int aiBaseValue, unsigned char acRank) const;

            static int RankSteps(unsigned char acRank) { return acRank ? acRank - 1 : 0; }
            int GetSteppedInt(unsigned char acRank) const { return Data.iValue - (int)(sStep * real_bc23d70a * RankSteps(acRank)); }
            float GetSteppedFloat(unsigned char acRank) const { return Data.fValue + sStep * real_3c23d70a * RankSteps(acRank); }

            DATATYPE Data;               // 00
            unsigned int uiTarget : 11;  // 08
            unsigned int eOp : 2;
            unsigned int eType : 3;
            short sStep;                 // 0c
        };

        int Mod::StepValue(int aiValue, int aiBaseValue, unsigned char acRank) const
        {
            switch ((OP)eOp)
            {
            case OP_SET:
                aiValue = GetSteppedInt(acRank);
                break;
            case OP_MUL_ADD:
                aiValue += (int)(GetSteppedFloat(acRank) * aiBaseValue);
                break;
            case OP_ADD:
                aiValue += GetSteppedInt(acRank);
                break;
            }
            return aiValue;
        }
    }
}
}   // namespace ns_BGSMod_Property_Mod_StepValue_int

// @f4 0x1402fbdb0
namespace ns_BGSMod_Property_Mod_StepValue_bool {
// src: PC_PDB_2019 0x1402fbdb0

class BGSMod { public:
  class Property { public:
    class Mod { public:
      int m_bFlag;
      int m_pad;
      unsigned int m_nMode;
      bool StepValue(bool abValue, bool, unsigned char acRank) const;
    };
  };
};

bool BGSMod::Property::Mod::StepValue(bool abValue, bool, unsigned char acRank) const
{
    bool bFlag = (m_bFlag != 0);
    unsigned char nMode = (m_nMode >> 11) & 3;
    switch (nMode)
    {
    case 0:  return bFlag;
    case 1:  abValue &= bFlag; break;
    case 2:  abValue |= bFlag; break;
    default: break;
    }
    return abValue;
}
}   // namespace ns_BGSMod_Property_Mod_StepValue_bool

// @f4 0x1402fbdf0
namespace ns_BGSMod_Property_Mod_Set {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct Object
{
    BSFixedString name;     // 0x00
    uint32_t flags;         // 0x08

    void BGSMod_Property_Mod_Set(const char* string, uint32_t type);
};

void BGSMod_Property_Mod_ClearData(Object* self);

void Object::BGSMod_Property_Mod_Set(const char* string, uint32_t type)
{
    BGSMod_Property_Mod_ClearData(this);
    name = string;
    flags = (flags & 0xffff67ff) | (((type & 3) | 0xc) << 11);
}
}   // namespace ns_BGSMod_Property_Mod_Set

// @f4 0x1402fbe50
namespace ns_BGSMod_Property_Mod_GetPairForm {
#ifdef __clang__
// ModValues stores the resolved TESForm pointer in an equipment pair.
extern void* TESForm_GetFormByNumericID(unsigned int value)
    __asm__("?TESForm_GetFormByNumericID@ns_BGSMod_Property_Mod_GetPairForm@@YAII@Z");
void* BGSMod_Property_Mod_GetPairForm(const unsigned int* value)
    __asm__("?BGSMod_Property_Mod_GetPairForm@ns_BGSMod_Property_Mod_GetPairForm@@YAIPEBI@Z");
void* BGSMod_Property_Mod_GetPairForm(const unsigned int* value)
#else
extern unsigned int TESForm_GetFormByNumericID(unsigned int value);
unsigned int BGSMod_Property_Mod_GetPairForm(const unsigned int* value)
#endif
{
    return TESForm_GetFormByNumericID(*value);
}
}   // namespace ns_BGSMod_Property_Mod_GetPairForm

// @f4 0x1402fbf80
namespace ns_BGSMod_Property_Mod_Save {
// src: reasoned name for the form component base and form identifier
class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

class TESForm : public BaseFormComponent
{
public:
    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
};

namespace BSStreamer
{
// src: PC_PDB_2019 0x1402fbf80
class ScrapHeap;

class ScrapAllocator
{
    ScrapHeap* heap;
};

template <class Allocator>
class BaseT
{
public:
    // src: reasoned name for writing the byte representation of a value
    template <class T>
    BaseT& operator<<(T value)
    {
        const unsigned char* bytes = reinterpret_cast<const unsigned char*>(&value);
        for (size_t index = 0; index < sizeof(T); ++index) {
            *cursor = bytes[index];
            ++cursor;
        }
        return *this;
    }

private:
    unsigned char* buffer;
    unsigned char* end;
    unsigned char* cursor;
    Allocator allocator;
};

class ScrapStreamer : public BaseT<ScrapAllocator>
{
};
}

namespace BGSMod
{
namespace Property
{
// src: PC_PDB_2019 0x1402fbf80
class Mod
{
public:
    void Save(BSStreamer::ScrapStreamer& arStream) const;

private:
    // src: reasoned names for the raw payload and its form pointer interpretation
    struct ValueWords
    {
        uint32_t low;
        uint32_t high;
    };

    union DATATYPE
    {
        ValueWords words;
        TESForm* form;
    };

    enum { kForm = 4 };

    mutable DATATYPE Data;
    // src: reasoned name for the packed property fields
    struct PropertyBits
    {
        unsigned int uiTarget : 11;
        unsigned int eOp : 2;
        unsigned int eType : 3;
    } bits;
    short sStep;
};
}
}


// src: PC_PDB_2019 0x1402fbf80
void BGSMod::Property::Mod::Save(BSStreamer::ScrapStreamer& arStream) const
{
    const PropertyBits property = bits;
    TESForm* form = nullptr;
    if (property.eType == kForm) {
        form = Data.form;
        Data.words.low = form ? form->formID : 0;
    }

    const float step = static_cast<float>(sStep) * 0.01f;
    const uint32_t high = Data.words.high;
    const uint32_t low = Data.words.low;
    const unsigned int target = property.uiTarget;
    const unsigned int operation = property.eOp;
    arStream << static_cast<unsigned int>(property.eType) << operation << target << low << high;
    arStream << step;

    if (form) {
        Data.form = form;
    }
}
}   // namespace ns_BGSMod_Property_Mod_Save

// @f4 0x1402fc160
namespace ns_BGSMod_Property_Mod_Load {
// A buffer a saved game is read from.  src: reasoned
struct LoadBuffer {
    uint64_t unknown00;
    uint64_t unknown08;
    const uint8_t* cursor;
    uint16_t version;

    // Reads a value one byte at a time.  src: reasoned
    template <class T>
    void Read(T& value)
    {
        uint8_t* bytes = (uint8_t*)&value;
        for (size_t i = 0; i < sizeof(T); ++i)
            bytes[i] = *cursor++;
    }
};

// src: reasoned
struct SavedState {
    uint32_t first;
    uint32_t second;
    uint32_t low : 11;
    uint32_t middle : 2;
    uint32_t high : 3;
    int16_t percent;
};

void BGSMod_Property_Mod_Load(SavedState* state, LoadBuffer* buffer)
{
    float fraction = 0.0f;
    uint32_t high;
    uint32_t middle;
    uint32_t low;
    uint32_t first;
    uint32_t second;
    buffer->Read(high);
    buffer->Read(middle);
    buffer->Read(low);
    buffer->Read(first);
    buffer->Read(second);
    if (buffer->version >= 0x58)
        buffer->Read(fraction);
    state->low = low;
    state->middle = middle;
    state->high = high;
    state->first = first;
    state->second = second;
    state->percent = (int16_t)(fraction * 100.0f);
}
}   // namespace ns_BGSMod_Property_Mod_Load

// @f4 0x1402fc330
namespace ns_BGSMod_Property_Mod_Init {
class TESFile;

class TESForm
{
public:
    TESFile* GetFile(int aiIndex);
    static void AddCompileIndex(unsigned int& auiFormID, TESFile* apFile);
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

namespace BGSMod
{
namespace Property
{
class Mod
{
public:
    enum TYPE
    {
        TYPE_INT = 0,
        TYPE_FLOAT = 1,
        TYPE_BOOL = 2,
        TYPE_STRING = 3,
        TYPE_FORM = 4,
        TYPE_ENUM = 5,
        TYPE_FORM_FLOAT = 6
    };

    union DATATYPE
    {
        TESForm* pForm;
        unsigned int uiFormID;
    };

    void Init(TESForm* apOwner);

    DATATYPE Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    short sStep;
};
}
}

// src: PC_PDB_2019 0x1402fc330
void BGSMod::Property::Mod::Init(TESForm* apOwner)
{
    if (eType == TYPE_FORM)
    {
        // The loaded value is a file-local form ID; resolve it to the form.
        Data.pForm = (TESForm*)(uint64_t)Data.uiFormID;
        unsigned int uiID = Data.uiFormID;
        if (uiID && apOwner)
        {
            TESForm::AddCompileIndex(uiID, apOwner->GetFile(-1));
            Data.pForm = TESForm::GetFormByNumericID(uiID);
        }
    }
    else if (eType == TYPE_FORM_FLOAT)
    {
        TESForm::AddCompileIndex(Data.uiFormID, apOwner->GetFile(-1));
    }
}
}   // namespace ns_BGSMod_Property_Mod_Init

// @f4 0x1402fc3c0
namespace ns_BGSMod_Property_Mod_ClearData {
// src: PC_PDB_2019 0x1402fc3c0
// Shared/TESForms/Objects/BGSMod_Property.cpp

class BSFixedString {
public:
    BSFixedString() throw();
    BSFixedString(char const* aText) throw();
    ~BSFixedString() throw();
    BSFixedString& operator=(BSFixedString const& arOther) throw();
    char const* m_data;         // +0x00
};

extern "C" {
extern char BSFixedString_QEmptyString_empty[];   // BSFixedString empty (function-local static storage)
extern char BSFixedString_QEmptyString_local_static_guard[];   // its guard word
extern char atexit_BSFixedString_QEmptyString_empty[];   // its atexit destructor
extern char str_empty[];   // ""
}

typedef void (__cdecl* atexit_fn)(void);

namespace BGSMod {
namespace Property {

class Mod {
public:
    BSFixedString Data;                 // +0x00
    unsigned int uiTarget : 11;         // +0x08, bits 0-10
    unsigned int eOp : 2;               // +0x08, bits 11-12
    unsigned int eType : 3;             // +0x08, bits 13-15
    short sStep;                        // +0x0c

    void ClearData();
};

// src: PC_PDB_2019 0x1402fc3c0
void Mod::ClearData()
{
    if (eType == 3)
    {
        unsigned int* pGuard = (unsigned int*)BSFixedString_QEmptyString_local_static_guard;
        if ((*pGuard & 1) == 0)
        {
            *pGuard |= 1;
            ::new (BSFixedString_QEmptyString_empty) BSFixedString(str_empty);
            atexit((atexit_fn)(void*)atexit_BSFixedString_QEmptyString_empty);
        }
        Data = *(BSFixedString const*)BSFixedString_QEmptyString_empty;
    }
    else
    {
        memset(&Data, 0, sizeof(Data));
    }
}

} // namespace Property
} // namespace BGSMod
}   // namespace ns_BGSMod_Property_Mod_ClearData
