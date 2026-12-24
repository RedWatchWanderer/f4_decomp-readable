// Functions of Scaleform/gfx/as3/obj/as3_obj_xml in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <windows.h>

// @f4 0x142192360
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetCurrentTimeValue {
extern double real_408f400000000000;

extern void ftime64(void* timeptr);

struct TimeZoneInfo
{
    uint32_t bias;
    uint16_t standardName[32];
    void* standardDate;
    uint32_t standardBias;
    uint16_t daylightName[32];
    void* daylightDate;
    uint32_t daylightBias;
};

extern void* imp_GetTimeZoneInformation;

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl
{

class Date
{
public:
    // src: PC_PDB_2019 0x142192360
    static void GetCurrentTimeValue(double* timeValue, int* localTZA);
};

}
}
}
}
}

// src: PC_PDB_2019 0x142192360
void Scaleform::GFx::AS3::Instances::fl::Date::GetCurrentTimeValue(double* timeValue, int* localTZA)
{
    void* t;
    TimeZoneInfo tz;
    ftime64(&t);
    ((uint32_t(__stdcall*)(TimeZoneInfo*))imp_GetTimeZoneInformation)(&tz);
    int bias = tz.bias;
    double value = (double)*(int64_t*)&t;
    bias = bias * 0xffff15a0;
    *localTZA = bias;
    value = value * real_408f400000000000 + (double)(uint32_t)*(uint16_t*)((uint8_t*)&t + 8);
    *timeValue = value;
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetCurrentTimeValue

// @f4 0x142192780
namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetFunctionName {
// src: PC_PDB_2019 0x142192780 (declaration types; members are read and written at byte offsets)

extern uint8_t Scaleform_String_InitStruct_vftable[];
extern uint8_t string_2487[];
uint8_t* Scaleform_GFx_ASStringManager_CreateConstStringNode(uint8_t*, uint8_t*, uint64_t, uint32_t);
void Scaleform_GFx_ASString_Append_char_u_int64(uint8_t*, uint8_t*, uint64_t);
void Scaleform_LongFormatter_ctor_u_long(uint8_t*, uint32_t);
void Scaleform_Formatter_dtor(uint8_t*);

uint8_t* Scaleform_GFx_AS3_InstanceTraits_Function_GetFunctionName(uint8_t* self, uint8_t* a1, uint8_t* a2)
{
    uint8_t l78[96];
    uint64_t v0;
    uint64_t t0;
    uint64_t t1;
    uint64_t t2;
    uint8_t* r3;
    Scaleform_LongFormatter_ctor_u_long(((uint8_t*)l78), *(uint32_t*)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)(uint8_t*)*(uint64_t*)(a2 + 0x10) + 0x28) + 0xf0));
    t0 = *(uint64_t*)(self + 0x80);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x10);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x208);
    r3 = Scaleform_GFx_ASStringManager_CreateConstStringNode((uint8_t*)t2, string_2487, (uint64_t)9, 0);
    *(uint64_t*)(a1) = (uint64_t)r3;
    *(uint32_t*)(r3 + 0x18) = (*(uint32_t*)(r3 + 0x18) + 1);
    *(uint32_t*)((uint8_t*)l78 + 0x30) = ((*(uint32_t*)((uint8_t*)l78 + 0x30) & 0xfffffff0u) | 0x10);
    ((uint64_t (*)(uint8_t*))*(uint8_t**)((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78) + 0x18))(((uint8_t*)l78));
    v0 = 0xffffffffffffffffull;
    do {
        v0 = (v0 + (uint64_t)1);
    } while ((*(uint8_t*)(((uint8_t*)(uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28) + v0)) != (uint8_t)0x0));
    Scaleform_GFx_ASString_Append_char_u_int64(a1, (uint8_t*)*(uint64_t*)((uint8_t*)l78 + 0x28), v0);
    *(uint64_t*)((uint8_t*)l78 + 0x18) = (uint64_t)Scaleform_String_InitStruct_vftable;
    Scaleform_Formatter_dtor(((uint8_t*)l78));
    return a1;
}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_Function_GetFunctionName

// @f4 0x142192b60
namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Instances {
namespace fl {

class Date
{
public:
    uint8_t unknown000[0x40];
    uint32_t unknown040;
    uint8_t unknown044;
    int GetLocalTZA(void) const;
};

int Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA(Date const * object)
{
    uint32_t offset = object->unknown040;
    if (object->unknown044 != 0)
    {
        TIME_ZONE_INFORMATION info;
        uint32_t result = GetTimeZoneInformation(&info);
        uint32_t bias = info.Bias;
        if (result == 1)
            bias += info.StandardBias;
        else if (result == 2)
            bias += info.DaylightBias;
        offset = bias * 0xffff15a0;
    }
    return (int)offset;
}

}
}
}
}
}
}   // namespace ns_Scaleform_GFx_AS3_Instances_fl_Date_GetLocalTZA

// @f4 0x142192d40
namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_GetMethodIndName {
// src: PC_PDB_2019 0x142192d40 (Scaleform GFx 4.3.28, AS3_Obj_All.cpp). The stand-ins below carry only what this function
// reads; every offset comes from the image (constructor 0x1421b5960 LongFormatter::LongFormatter, the Formatter family's
// vtables 0x142ec4110 / 0x142ec4190 / 0x142eaf310) and the layouts the development build's symbols give.

extern uint8_t Scaleform_String_InitStruct_vftable[];        // Scaleform::String::InitStruct vftable: the text's buffer base in ~LongFormatter
extern uint8_t string_2487[];        // "Function-" (9 characters)

uint8_t* Scaleform_GFx_ASStringManager_CreateConstStringNode(void* manager, const char* text, uint64_t length, uint32_t flags);   // ASStringManager::CreateConstStringNode
void Scaleform_GFx_ASString_Append_char_u_int64(void* result, const char* text, uint64_t length);                        // ASString::Append
void Scaleform_LongFormatter_ctor_u_long(void* formatter, unsigned long value);                                   // LongFormatter::LongFormatter
void Scaleform_Formatter_dtor(void* formatter);                                                       // Formatter::~Formatter

namespace Scaleform {

// Scaleform::LongFormatter (96 bytes): Formatter's vtable pointer, the text as a Scaleform::String subobject (+0x18, a
// polymorphic buffer base), the format flags (the radix in the low five bits), the value, the inline text buffer.
struct LongFormatterVTable                     // 0x142ec4110: Formatter's virtual table as LongFormatter sees it
{
    void (*slots[8])(class LongFormatter* self);
};

class LongFormatter
{
public:
    const LongFormatterVTable* vftable;        // +0x00: slot 3 is LongFormatter::Convert
    uint8_t unk08[0x10];                       // +0x08
    void** pBufferVftable;                     // +0x18: the String subobject's vftable (0x142ec4190 while it lives)
    uint8_t unk20[8];                          // +0x20
    const char* pText;                         // +0x28: the formatted text (the inline buffer at +0x5c while short)
    unsigned long Radix : 5;                   // +0x30: bits 0-4 (10 after construction)
    unsigned long unk30 : 27;                  // +0x30: the rest of the format flags
    uint8_t unk34[4];                          // +0x34
    uint64_t Value;                            // +0x38: the number being formatted
    uint8_t unk40[0x1c];                       // +0x40
    char InlineBuffer[4];                      // +0x5c
};

namespace GFx {

// Scaleform::GFx::ASStringNode: the refcount sits at +0x18.
class ASStringNode
{
public:
    uint8_t unk00[0x18];
    unsigned long RefCount;                    // +0x18
};

// Scaleform::GFx::ASString: one pointer to a refcounted string node.
class ASString
{
public:
    ASString() {}
    ASStringNode* pNode;
};

namespace AS3 {

// Scaleform::GFx::AS3::Value (32 bytes): Flags, the Bonus union (not read here) and the value union, which this function
// reads as a 32-bit unsigned; Flags, Bonus and value are the development build's names.
class Value
{
public:
    unsigned long Flags;                       // +0x00
    uint8_t Bonus[8];                          // +0x08: union Extra
    union VU                                   // +0x10
    {
        unsigned long VUInt32;
        uint64_t VUInt64;
        void* pObj;
    } value;
    uint8_t unk18[8];                          // +0x18
};

namespace InstanceTraits {

// The two hops from the traits to the AS3 string manager (nothing else of them is read here).
struct MethodIndHeap { uint8_t unk00[0x10]; struct MethodIndVM* pVM; };   // the traits' memory heap, +0x10 = its VM
struct MethodIndVM { uint8_t unk00[0x208]; void* pStringManager; };       // the VM, +0x208 = GetStringManager()

// Scaleform::GFx::AS3::InstanceTraits::MethodInd (240 bytes): the CTraits base holds the memory heap at +0x80.
class MethodInd
{
public:
    ASString GetMethodIndName(const Value& _this) const;

    uint8_t unk00[0x80];
    MethodIndHeap* pHeap;                      // +0x80
};

// src: PC_PDB_2019 0x142192d40
ASString MethodInd::GetMethodIndName(const Value& _this) const
{
    ASString result;
    LongFormatter f;
    // Q14: the method index is parked in a one-element array before it is handed to the constructor: the original's frame
    // keeps the third parameter's home slot free for the saved rbx (+0x18), which only happens when the load is not the
    // constructor call's own argument.
    unsigned long methodInd[1];
    methodInd[0] = _this.value.VUInt32;
    Scaleform_LongFormatter_ctor_u_long(&f, methodInd[0]);

    ASStringNode* pNode = (ASStringNode*)Scaleform_GFx_ASStringManager_CreateConstStringNode(pHeap->pVM->pStringManager, (const char*)string_2487, 9, 0);
    result.pNode = pNode;
    pNode->RefCount++;

    f.Radix = 16;
    f.vftable->slots[3](&f);                   // LongFormatter::Convert
    // The length of the text, as the original's byte loop counts it: the index starts one below the first character.
    int64_t length = -1;
    do
    {
        length++;
    } while (f.pText[length] != 0);
    Scaleform_GFx_ASString_Append_char_u_int64(&result, f.pText, (uint64_t)length);

    f.pBufferVftable = (void**)Scaleform_String_InitStruct_vftable;  // ~LongFormatter: the String subobject's base takes over the buffer
    Scaleform_Formatter_dtor(&f);                         // ~Formatter
    return result;
}

}}}}
}   // namespace ns_Scaleform_GFx_AS3_InstanceTraits_MethodInd_GetMethodIndName
