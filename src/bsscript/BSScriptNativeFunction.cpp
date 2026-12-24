// Functions of bsscript/BSScriptNativeFunction in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <stdlib.h>
#include <new>
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x14270d330
namespace ns_BSScript_NF_util_NativeFunctionBase_GetName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BSScript_NF_util_NativeFunctionBase_GetName(UnkObject* self) {
    return &self->unk10;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetName

// @f4 0x14270d340
namespace ns_BSScript_NF_util_NativeFunctionBase_GetObjectTypeName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BSScript_NF_util_NativeFunctionBase_GetObjectTypeName(UnkObject* self) {
    return &self->unk18;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetObjectTypeName

// @f4 0x14270d350
namespace ns_BSScript_NF_util_NativeFunctionBase_GetStateName {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* BSScript_NF_util_NativeFunctionBase_GetStateName(UnkObject* self) {
    return &self->unk20;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetStateName

// @f4 0x14270d360
namespace ns_BSScript_NF_util_NativeFunctionBase_GetReturnType {
struct Object {
    char pad00[0x28];
    void* value;  // 28
};

// Copies the pointer at +0x28 out to result.
void** BSScript_NF_util_NativeFunctionBase_GetReturnType(Object* object, void** result)
{
    *result = object->value;
    return result;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetReturnType

// @f4 0x14270d380
namespace ns_BSScript_NF_util_NativeFunctionBase_GetParamCount {
// A record whose word-sized counter sits at offset 0x3a.
struct WordCountedRecordA {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t count;
};

// Returns the record's word-sized counter.
uint16_t BSScript_NF_util_NativeFunctionBase_GetParamCount(WordCountedRecordA* self)
{
    return self->count;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetParamCount

// @f4 0x14270d390
namespace ns_BSScript_NF_util_NativeFunctionBase_GetParam {
struct Object;

struct Object
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
};

void BSScript_Internal_VDescTable_GetParam(void*);

void BSScript_NF_util_NativeFunctionBase_GetParam(Object* apArg1)
{
    BSScript_Internal_VDescTable_GetParam(&apArg1->m30);
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetParam

// @f4 0x14270d3a0
namespace ns_BSScript_NF_util_NativeFunctionBase_GetStackFrameSize {
// A record whose word-sized counter sits at offset 0x3a.
struct WordCountedRecordB {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
    uint16_t count;
};

// Returns the record's word-sized counter.
uint16_t BSScript_NF_util_NativeFunctionBase_GetStackFrameSize(WordCountedRecordB* self)
{
    return self->count;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetStackFrameSize

// @f4 0x14270d3b0
namespace ns_BSScript_NF_util_NativeFunctionBase_GetIsNative {
namespace BSScript {
namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsNative(const NativeFunctionBase*)
{
    return true;
}
}
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetIsNative

// @f4 0x14270d3c0
namespace ns_BSScript_NF_util_NativeFunctionBase_GetIsStatic {
// A record whose byte-sized flag sits at offset 0x40.
struct FlaggedRecord {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t flag;
};

// Returns the record's byte-sized flag.
uint8_t BSScript_NF_util_NativeFunctionBase_GetIsStatic(FlaggedRecord* self)
{
    return self->flag;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetIsStatic

// @f4 0x14270d3d0
namespace ns_BSScript_NF_util_NativeFunctionBase_GetIsEmpty {
namespace BSScript {
namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the Fallout 4 modding community scripting interface
bool GetIsEmpty(const NativeFunctionBase*)
{
    return false;
}
}
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetIsEmpty

// @f4 0x14270d3e0
namespace ns_BSScript_NF_util_NativeFunctionBase_GetFunctionType {
namespace BSScript {
class IFunction {
public:
    enum class FunctionType { kNormal, kPropertyGetter, kPropertySetter };
};

namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the modding community Papyrus function interface
IFunction::FunctionType GetFunctionType(const NativeFunctionBase*)
{
    return IFunction::FunctionType::kNormal;
}
}
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetFunctionType

// @f4 0x14270d3f0
namespace ns_BSScript_NF_util_NativeFunctionBase_GetUserFlags {
// Reads the 32-bit field at offset 0x44.
// src: reasoned name (field getter)

uint32_t BSScript_NF_util_NativeFunctionBase_GetUserFlags(void* self)
{
    return *reinterpret_cast<uint32_t*>(static_cast<char*>(self) + 0x44);
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetUserFlags

// @f4 0x14270d400
namespace ns_BSScript_NF_util_NativeFunctionBase_GetDocString {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint8_t unk48;
};

void* BSScript_NF_util_NativeFunctionBase_GetDocString(UnkObject* self) {
    return &self->unk48;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetDocString

// @f4 0x14270d410
namespace ns_BSScript_NF_util_NativeFunctionBase_InsertLocals {
namespace BSScript {
class StackFrame;

namespace NF_util {
class NativeFunctionBase;

// src: RTTI and the modding community Papyrus function interface
void InsertLocals(const NativeFunctionBase*, StackFrame&)
{
}
}
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_InsertLocals

// @f4 0x14270d420
namespace ns_BSScript_NF_util_NativeFunctionBase_GetSourceFilename {
class BSFixedString;

extern BSFixedString sNativeFilenameC_BSScriptNativeFunction;

// A native Papyrus function.  src: modding community (F4SE NativeFunctionBase)
class NativeFunctionBase {
public:
    BSFixedString* GetSourceFile();
};

// The script file a native function belongs to: one shared name for all of them.  src: modding community (F4SE 0.6.23)
BSFixedString* NativeFunctionBase::GetSourceFile()
{
    return &sNativeFilenameC_BSScriptNativeFunction;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_GetSourceFilename

// @f4 0x14270d430
namespace ns_BSScript_NF_util_NativeFunctionBase_TranslateIPToLineNumber {
// Clears the output count and answers false.
bool BSScript_NF_util_NativeFunctionBase_TranslateIPToLineNumber(void* object, void* argument, uint32_t* count)
{
    *count = 0;
    return false;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_TranslateIPToLineNumber

// @f4 0x14270d530
namespace ns_BSScript_NF_util_NativeFunctionBase_CanBeCalledFromTasklets {
// Owner of a one-byte flag at 0x41; the class is not identified yet.
class Unknown {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    unsigned char unk40;
    bool unk41;

    bool BSScript_NF_util_NativeFunctionBase_CanBeCalledFromTasklets();
};

// Returns the flag stored at 0x41.
bool Unknown::BSScript_NF_util_NativeFunctionBase_CanBeCalledFromTasklets()
{
    return unk41;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_CanBeCalledFromTasklets

// @f4 0x14270d540
namespace ns_BSScript_NF_util_NativeFunctionBase_SetCallableFromTasklets {
// Writes the byte field at offset 0x41.
// src: reasoned name (field setter)

void BSScript_NF_util_NativeFunctionBase_SetCallableFromTasklets(void* self, char value)
{
    *reinterpret_cast<char*>(static_cast<char*>(self) + 0x41) = value;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_SetCallableFromTasklets

// @f4 0x14270d970
namespace ns_BSScript_NF_util_NativeFunctionBase_ctor_char_char_char_bool_u_int {
class Object {
public:
    void* data;
};

void BSFixedString_ctor_char(Object* self, const char* text);
void BSFixedString_ctor_BSFixedString(Object* self, const Object* source);

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char atexit_BSFixedString_QEmptyString_empty_address;
extern Object BSFixedString_QEmptyString_empty;
extern const void* BSScript_NF_util_NativeFunctionBase_vftable[];

struct Unknown30 {
    uint64_t unk00;
    uint64_t unk08;
};

struct NativeFunctionState {
    const void* vtable;
    uint32_t flags;
    uint32_t unk0c;
    Object name;
    Object displayName;
    Object description;
    union {
        void* pointer28;
        uint32_t dword28;
    };
    Unknown30 unk30;
    uint8_t flag40;
    uint8_t unk41;
    uint8_t unk42;
    uint8_t unk43;
    uint32_t dword44;
    Object globalName;
};

void BSScript_Internal_VDescTable_ctor_u_int_u_int(Unknown30* object, uint32_t value, int zero);
void atexit_atonexit(void*);
void BSScript_NF_util_NativeFunctionBase_InitParamNames(NativeFunctionState* object, uint32_t value);

NativeFunctionState* BSScript_NF_util_NativeFunctionBase_ctor_char_char_char_bool_u_int(NativeFunctionState* function,
                                              const char* nameText,
                                              const char* displayText,
                                              const char* descriptionText,
                                              uint8_t flagValue,
                                              uint32_t value)
{
    function->flags = 0;
    (&function->vtable)[0] = BSScript_NF_util_NativeFunctionBase_vftable;
    BSFixedString_ctor_char(&function->name, nameText);
    BSFixedString_ctor_char(&function->displayName, displayText);
    BSFixedString_ctor_char(&function->description, descriptionText);
    uint32_t storedValue = value;
    function->pointer28 = 0;
    function->dword28 = 0;
    BSScript_Internal_VDescTable_ctor_u_int_u_int(&function->unk30, storedValue, 0);
    function->flag40 = flagValue;
    *(uint16_t*)&function->unk41 = 0;
    function->dword44 = 0;
    if ((BSFixedString_QEmptyString_local_static_guard & 1u) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1u;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit((void*)&atexit_BSFixedString_QEmptyString_empty_address);
    }
    BSFixedString_ctor_BSFixedString(&function->globalName, &BSFixedString_QEmptyString_empty);
    BSScript_NF_util_NativeFunctionBase_InitParamNames(function, storedValue);
    return function;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_ctor_char_char_char_bool_u_int

// @f4 0x14270da50
namespace ns_BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int {
struct String {
    void* unk00;
};

struct AuxObject {
    uint64_t unk00;
    uint64_t unk08;
};

struct NativeFunction {
    const void* vtable;
    uint32_t index;
    uint32_t unk0c;
    String name;
    String typeName;
    String defaultName;
    union {
        uint64_t unk28;
        uint32_t unk28Low;
    };
    AuxObject aux;
    uint8_t flag;
    uint8_t unk41[2];
    uint8_t unk43;
    uint32_t unk44;
    String displayName;
};

extern "C" {
extern const void* const BSScript_NF_util_NativeFunctionBase_vftable[];
extern String sEmptyStateNameC_BSScriptNativeFunction;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern String BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern char atexit_BSFixedString_QEmptyString_empty_address[];

void BSFixedString_ctor_char(String* s, const char* text);
void BSFixedString_ctor_BSFixedString(String* s, const String& other);
void BSScript_Internal_VDescTable_ctor_u_int_u_int(void* obj, uint32_t arg, void* unused);
void BSScript_NF_util_NativeFunctionBase_InitParamNames(NativeFunction* state, uint32_t arg);
}

// src: PC_PDB_2019 0x14270da50 - BSScript::NF_util::NativeFunctionBase::NativeFunctionBase
NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int(
    NativeFunction* state,
    const char* name,
    const char* typeName,
    uint8_t flag,
    uint32_t arg9)
{
    state->index = 0;
    (&state->vtable)[0] = BSScript_NF_util_NativeFunctionBase_vftable;
    BSFixedString_ctor_char(&state->name, name);
    BSFixedString_ctor_char(&state->typeName, typeName);
    BSFixedString_ctor_BSFixedString(&state->defaultName, sEmptyStateNameC_BSScriptNativeFunction);
    state->unk28 = 0;
    state->unk28Low = 0;
    BSScript_Internal_VDescTable_ctor_u_int_u_int(&state->aux, arg9, 0);
    state->flag = flag;
    state->unk41[0] = 0;
    state->unk41[1] = 0;
    state->unk44 = 0;
    uint32_t bits = BSFixedString_QEmptyString_local_static_guard;
    if ((bits & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard = bits | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        void (*cleanup)() = (void (*)())&atexit_BSFixedString_QEmptyString_empty_address; atexit(cleanup);
    }
    BSFixedString_ctor_BSFixedString(&state->displayName, BSFixedString_QEmptyString_empty);
    BSScript_NF_util_NativeFunctionBase_InitParamNames(state, arg9);
    return state;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_ctor_char_char_bool_u_int

// @f4 0x14270db30
namespace ns_BSScript_NF_util_NativeFunctionBase_InitParamNames {
// src: PC_PDB_2019 0x14270db30 (declaration types; members are read and written at byte offsets)

extern uint8_t sNativeParam1NameC[];
extern uint8_t sNativeParam2NameC[];
extern uint8_t sNativeParam3NameC[];
extern uint8_t sNativeParam4NameC[];
extern uint8_t sNativeParam5NameC[];
extern uint8_t sNativeParam6NameC[];
extern uint8_t sNativeParam7NameC[];
extern uint8_t sNativeParam8NameC[];
extern uint8_t sNativeParam9NameC[];
extern uint8_t sNativeParam10NameC[];
extern uint8_t sNativeParam11NameC[];
uint8_t* BSFixedString_operator_assign_BSFixedString(uint8_t*, uint8_t*);

void BSScript_NF_util_NativeFunctionBase_InitParamNames(uint8_t* self, uint32_t a1)
{
    if ((a1 >= 1)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)*(uint64_t*)(self + 0x30), sNativeParam1NameC);
    }
    if ((a1 >= 2)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x10), sNativeParam2NameC);
    }
    if ((a1 >= 3)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x20), sNativeParam3NameC);
    }
    if ((a1 >= 4)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x30), sNativeParam4NameC);
    }
    if ((a1 >= 5)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x40), sNativeParam5NameC);
    }
    if ((a1 >= 6)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x50), sNativeParam6NameC);
    }
    if ((a1 >= 7)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x60), sNativeParam7NameC);
    }
    if ((a1 >= 8)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x70), sNativeParam8NameC);
    }
    if ((a1 >= 9)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) - 0xffffffffffffff80ull), sNativeParam9NameC);
    }
    if ((a1 >= 0xa)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0x90), sNativeParam10NameC);
    }
    if ((a1 >= 0xb)) {
        BSFixedString_operator_assign_BSFixedString((uint8_t*)(*(uint64_t*)(self + 0x30) + (uint64_t)0xa0), sNativeParam11NameC);
        return;
    } else {
        return;
    }
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_InitParamNames

// @f4 0x14270dc70
namespace ns_BSScript_NF_util_NativeFunctionBase_dtor {
void BSFixedString_dtor(void* string) throw();
void BSScript_Internal_VDescTable_dtor(void* params) throw();

// A pooled string (one pointer), released when it goes away.  src: Fallout 3 twin (BSFixedString)
class BSFixedString {
public:
    ~BSFixedString() { BSFixedString_dtor(this); }

    void* data;
};

namespace BSScript {

// The parameter list of a script function.  src: modding community (F4SE ParameterInfo)
class ParameterInfo {
public:
    ~ParameterInfo() { BSScript_Internal_VDescTable_dtor(this); }

    void* data;
    uint64_t unk08;
};

// A callable script function (reference counted).  src: RTTI (BSScript::IFunction)
class IFunction {
public:
    virtual ~IFunction() {}
    virtual void Unk01() = 0;

    volatile long refCount;
};

namespace NF_util {

// The base of the engine's native script functions: names, return type, parameters, flags and a doc string.  src: RTTI (BSScript::NF_util::NativeFunctionBase), modding community (F4SE NativeFunctionBase)
class NativeFunctionBase : public IFunction {
public:
    virtual ~NativeFunctionBase();
    virtual void Unk01();

    BSFixedString name;
    BSFixedString objectName;
    BSFixedString stateName;
    uint64_t returnType;
    ParameterInfo params;
    bool isStatic;
    uint8_t unk41;
    bool isLatent;
    uint8_t pad43;
    uint32_t unk44;
    BSFixedString docString;
};

// Releases the function's strings and parameter list.  src: modding community (F4SE 0.6.23, NativeFunction::Impl_dtor)
NativeFunctionBase::~NativeFunctionBase()
{
}

}
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_dtor

// @f4 0x14270dd00
namespace ns_BSScript_IFunction_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSScript_IFunction_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSScript_IFunction_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSScript_IFunction_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSScript_IFunction_scalar_deleting_dtor

// @f4 0x14270dd50
namespace ns_BSScript_NF_util_NativeFunctionBase_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    unsigned char m20; // +0x20
    uint8_t pad21[0xf];
    unsigned char m30; // +0x30
    uint8_t pad31[0x17];
    unsigned char m48; // +0x48
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSScript_IFunction_vftable[];
extern unsigned char BSScript_NF_util_NativeFunctionBase_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);
void* BSScript_Internal_VDescTable_dtor(void*);

void* BSScript_NF_util_NativeFunctionBase_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = BSScript_NF_util_NativeFunctionBase_vftable;
    BSFixedString_dtor(&apArg1->m48);
    BSScript_Internal_VDescTable_dtor(&apArg1->m30);
    BSFixedString_dtor(&apArg1->m20);
    BSFixedString_dtor(&apArg1->m18);
    BSFixedString_dtor(&apArg1->m10);
    apArg1->m0 = BSScript_IFunction_vftable;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_NF_util_NativeFunctionBase_scalar_deleting_dtor

// @f4 0x14270de00
namespace ns_BSScript_Internal_VDescTable_GetParam {
struct Element
{
    uint64_t unk00;
    uint64_t value;
};

struct Container
{
    Element* elements;
    uint16_t count;
};

union InitData
{
    uint64_t qword;
    uint32_t dword;
};

extern Element BSScript_Internal_VDescTable_QEmpty_instance;
extern uint32_t BSScript_Internal_VDescTable_QEmpty_local_static_guard;
extern InitData instance_Second_uData_eRawType;
extern uint8_t atexit_BSScript_Internal_VDescTable_QEmpty_instance;

void BSFixedString_ctor_void(Element* element);
void BSFixedString_operator_assign_BSFixedString(void* context, Element* element);
void atexit_atonexit(void* data);

uint64_t BSScript_Internal_VDescTable_GetParam(Container* container, uint32_t index, void* context, uint64_t* out)
{
    Element* element;
    if (index < container->count)
    {
        element = &container->elements[index];
    }
    else
    {
        element = &BSScript_Internal_VDescTable_QEmpty_instance;
        if ((BSScript_Internal_VDescTable_QEmpty_local_static_guard & 1) == 0)
        {
            BSScript_Internal_VDescTable_QEmpty_local_static_guard |= 1;
            BSFixedString_ctor_void(element);
            instance_Second_uData_eRawType.qword = 0;
            instance_Second_uData_eRawType.dword = 0;
            atexit_atonexit(&atexit_BSScript_Internal_VDescTable_QEmpty_instance);
        }
    }
    BSFixedString_operator_assign_BSFixedString(context, element);
    uint64_t result = element->value;
    *out = result;
    return result;
}
}   // namespace ns_BSScript_Internal_VDescTable_GetParam

// @f4 0x142b47f30
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptNativeFunction;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptNativeFunction, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction

// @f4 0x142b47f60
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptNativeFunction[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptNativeFunction, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction

// @f4 0x142b47f90
namespace ns_init_sNativeFilenameC {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern FixedString sNativeFilenameC_BSScriptNativeFunction;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_sNativeFilenameC();

// Dynamic initializer: interns "<native>" and registers its release at exit.
void init_sNativeFilenameC()
{
    BSFixedString_ctor_char(&sNativeFilenameC_BSScriptNativeFunction, "<native>");
    atexit_atonexit(atexit_sNativeFilenameC);
}
}   // namespace ns_init_sNativeFilenameC

// @f4 0x142b47fc0
namespace ns_init_sNativeParam10NameC {
class BSFixedString;

extern BSFixedString sNativeParam10NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam10NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam10FixedString()
{
    BSFixedString_ctor_char(&sNativeParam10NameC, "param10");
    atexit_atonexit(atexit_sNativeParam10NameC);
}
}   // namespace ns_init_sNativeParam10NameC

// @f4 0x142b47ff0
namespace ns_init_sNativeParam11NameC {
class BSFixedString;

extern BSFixedString sNativeParam11NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam11NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam11FixedString()
{
    BSFixedString_ctor_char(&sNativeParam11NameC, "param11");
    atexit_atonexit(atexit_sNativeParam11NameC);
}
}   // namespace ns_init_sNativeParam11NameC

// @f4 0x142b48020
namespace ns_init_sNativeParam1NameC {
class BSFixedString;

extern BSFixedString sNativeParam1NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam1NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam1FixedString()
{
    BSFixedString_ctor_char(&sNativeParam1NameC, "param1");
    atexit_atonexit(atexit_sNativeParam1NameC);
}
}   // namespace ns_init_sNativeParam1NameC

// @f4 0x142b48050
namespace ns_init_sNativeParam2NameC {
class BSFixedString;

extern BSFixedString sNativeParam2NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam2NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam2FixedString()
{
    BSFixedString_ctor_char(&sNativeParam2NameC, "param2");
    atexit_atonexit(atexit_sNativeParam2NameC);
}
}   // namespace ns_init_sNativeParam2NameC

// @f4 0x142b48080
namespace ns_init_sNativeParam3NameC {
class BSFixedString;

extern BSFixedString sNativeParam3NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam3NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam3FixedString()
{
    BSFixedString_ctor_char(&sNativeParam3NameC, "param3");
    atexit_atonexit(atexit_sNativeParam3NameC);
}
}   // namespace ns_init_sNativeParam3NameC

// @f4 0x142b480b0
namespace ns_init_sNativeParam4NameC {
class BSFixedString;

extern BSFixedString sNativeParam4NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam4NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam4FixedString()
{
    BSFixedString_ctor_char(&sNativeParam4NameC, "param4");
    atexit_atonexit(atexit_sNativeParam4NameC);
}
}   // namespace ns_init_sNativeParam4NameC

// @f4 0x142b480e0
namespace ns_init_sNativeParam5NameC {
class BSFixedString;

extern BSFixedString sNativeParam5NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam5NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam5FixedString()
{
    BSFixedString_ctor_char(&sNativeParam5NameC, "param5");
    atexit_atonexit(atexit_sNativeParam5NameC);
}
}   // namespace ns_init_sNativeParam5NameC

// @f4 0x142b48110
namespace ns_init_sNativeParam6NameC {
class BSFixedString;

extern BSFixedString sNativeParam6NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam6NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam6FixedString()
{
    BSFixedString_ctor_char(&sNativeParam6NameC, "param6");
    atexit_atonexit(atexit_sNativeParam6NameC);
}
}   // namespace ns_init_sNativeParam6NameC

// @f4 0x142b48140
namespace ns_init_sNativeParam7NameC {
class BSFixedString;

extern BSFixedString sNativeParam7NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam7NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam7FixedString()
{
    BSFixedString_ctor_char(&sNativeParam7NameC, "param7");
    atexit_atonexit(atexit_sNativeParam7NameC);
}
}   // namespace ns_init_sNativeParam7NameC

// @f4 0x142b48170
namespace ns_init_sNativeParam8NameC {
class BSFixedString;

extern BSFixedString sNativeParam8NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam8NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam8FixedString()
{
    BSFixedString_ctor_char(&sNativeParam8NameC, "param8");
    atexit_atonexit(atexit_sNativeParam8NameC);
}
}   // namespace ns_init_sNativeParam8NameC

// @f4 0x142b481a0
namespace ns_init_sNativeParam9NameC {
class BSFixedString;

extern BSFixedString sNativeParam9NameC;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_sNativeParam9NameC();

// src: The initializer's string literal supplies the name.
void InitializeParam9FixedString()
{
    BSFixedString_ctor_char(&sNativeParam9NameC, "param9");
    atexit_atonexit(atexit_sNativeParam9NameC);
}
}   // namespace ns_init_sNativeParam9NameC

// @f4 0x142b481d0
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptNativeFunction;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptNativeFunction, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction

// @f4 0x142b48200
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptNativeFunction;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptNativeFunction, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction

// @f4 0x142b48230
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptNativeFunction[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptNativeFunction, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction

// @f4 0x142c07610
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptNativeFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptNativeFunction); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptNativeFunction

// @f4 0x142c07620
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptNativeFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptNativeFunction); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptNativeFunction

// @f4 0x142c07630
namespace ns_atexit_sNativeFilenameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeFilenameC_BSScriptNativeFunction;
void BSFixedString_dtor(void *object);

void atexit_sNativeFilenameC() { BSFixedString_dtor(&sNativeFilenameC_BSScriptNativeFunction); }
}   // namespace ns_atexit_sNativeFilenameC

// @f4 0x142c07640
namespace ns_atexit_sNativeParam10NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam10NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam10NameC() { BSFixedString_dtor(&sNativeParam10NameC); }
}   // namespace ns_atexit_sNativeParam10NameC

// @f4 0x142c07650
namespace ns_atexit_sNativeParam11NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam11NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam11NameC() { BSFixedString_dtor(&sNativeParam11NameC); }
}   // namespace ns_atexit_sNativeParam11NameC

// @f4 0x142c07660
namespace ns_atexit_sNativeParam1NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam1NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam1NameC() { BSFixedString_dtor(&sNativeParam1NameC); }
}   // namespace ns_atexit_sNativeParam1NameC

// @f4 0x142c07670
namespace ns_atexit_sNativeParam2NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam2NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam2NameC() { BSFixedString_dtor(&sNativeParam2NameC); }
}   // namespace ns_atexit_sNativeParam2NameC

// @f4 0x142c07680
namespace ns_atexit_sNativeParam3NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam3NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam3NameC() { BSFixedString_dtor(&sNativeParam3NameC); }
}   // namespace ns_atexit_sNativeParam3NameC

// @f4 0x142c07690
namespace ns_atexit_sNativeParam4NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam4NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam4NameC() { BSFixedString_dtor(&sNativeParam4NameC); }
}   // namespace ns_atexit_sNativeParam4NameC

// @f4 0x142c076a0
namespace ns_atexit_sNativeParam5NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam5NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam5NameC() { BSFixedString_dtor(&sNativeParam5NameC); }
}   // namespace ns_atexit_sNativeParam5NameC

// @f4 0x142c076b0
namespace ns_atexit_sNativeParam6NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam6NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam6NameC() { BSFixedString_dtor(&sNativeParam6NameC); }
}   // namespace ns_atexit_sNativeParam6NameC

// @f4 0x142c076c0
namespace ns_atexit_sNativeParam7NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam7NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam7NameC() { BSFixedString_dtor(&sNativeParam7NameC); }
}   // namespace ns_atexit_sNativeParam7NameC

// @f4 0x142c076d0
namespace ns_atexit_sNativeParam8NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam8NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam8NameC() { BSFixedString_dtor(&sNativeParam8NameC); }
}   // namespace ns_atexit_sNativeParam8NameC

// @f4 0x142c076e0
namespace ns_atexit_sNativeParam9NameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sNativeParam9NameC;
void BSFixedString_dtor(void *object);

void atexit_sNativeParam9NameC() { BSFixedString_dtor(&sNativeParam9NameC); }
}   // namespace ns_atexit_sNativeParam9NameC

// @f4 0x142c076f0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptNativeFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction() { BSFixedString_dtor(&sSelfVarNameC_BSScriptNativeFunction); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptNativeFunction

// @f4 0x142c07700
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptNativeFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction() { BSFixedString_dtor(&sStateVarNameC_BSScriptNativeFunction); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptNativeFunction

// @f4 0x142c07710
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptNativeFunction;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptNativeFunction); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptNativeFunction
