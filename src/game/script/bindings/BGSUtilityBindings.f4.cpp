// Functions of game/script/bindings/BGSUtilityBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"

// @f4 0x141452a00
namespace ns_GameScript_st_Utility_GetCurrentBudget {
// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message) throw();
void BSFixedString_ctor(BSFixedString* text) throw();

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_GetCurrentBudget_not_supported_when_memo[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
};

BSFixedString GameScript_st_Utility_GetCurrentBudget(VirtualMachine* apVM, uint32_t auiStackID)
{
    BSFixedString result;
    BSFixedString_ctor(&result);
    CachedErrorMessageString message(str_GetCurrentBudget_not_supported_when_memo);
    apVM->ReportError(&message, auiStackID, 2);
    return result;
}
}   // namespace ns_GameScript_st_Utility_GetCurrentBudget

// @f4 0x141452ba0
namespace ns_GameScript_st_Utility_GetBudgetName {

// Reports a fixed script error through the virtual machine and returns an empty string.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct CachedErrorMessageBase;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* message) throw();
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* message) throw();
void BSFixedString_ctor(BSFixedString* text) throw();

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern const char str_GetBudgetName_not_supported_when_memory[];

struct CachedErrorMessageBase
{
    CachedErrorMessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString : CachedErrorMessageBase
{
    CachedErrorMessageString(const char* text)
    {
        vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase* message, uint32_t stackID, uint32_t severity) = 0;
};

BSFixedString GameScript_st_Utility_GetBudgetName(VirtualMachine* apVM, uint32_t auiStackID)
{
    BSFixedString result;
    BSFixedString_ctor(&result);
    CachedErrorMessageString message(str_GetBudgetName_not_supported_when_memory);
    apVM->ReportError(&message, auiStackID, 2);
    return result;
}
}   // namespace ns_GameScript_st_Utility_GetBudgetName

// @f4 0x141454700
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2c634954 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2c634954_vftable;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class IVirtualMachine {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
public:
    void PostErrorToLogger(const char* text, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void IVirtualMachine::PostErrorToLogger(const char* aFunctorOrString, uint32_t aStackID, uint32_t aSeverity)
{
    ErrorMessage message(aFunctorOrString);
    Report(&message, aStackID, aSeverity);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_2c634954
