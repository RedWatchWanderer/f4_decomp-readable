// Functions of bsscript/BSScriptCompiledScriptLoader in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <stdio.h>
#include <atomic>
#include <new>
#include <stddef.h>
#include "BSScrapArray.h"

// @f4 0x14271d990
namespace ns_BSScript_CompiledScriptLoader_ctor {
// src: PC_PDB_2019 0x14271d990

namespace BSScript {
    class ErrorLogger;
    class IStore;

    struct ILoader {
        virtual ~ILoader();
    };

    template <class T, class RefCount = void>
    class BSTSmartPointer {
    public:
        T* m_ptr;
        BSTSmartPointer() : m_ptr(0) {}
    };

    namespace Internal {
        class ReadableStringTable {
        public:
            char pad[24];
            ReadableStringTable() throw();
        };
    }

    class CompiledScriptLoader : public ILoader {
    public:
        ErrorLogger& rErrorHandler;
        BSTSmartPointer<IStore> pScriptStore;
        Internal::ReadableStringTable StringTable;
        unsigned char ucFileMajorVersion;
        unsigned char ucFileMinorVersion;
        unsigned char ucLoadFlags;

        CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings);
    };

    CompiledScriptLoader::CompiledScriptLoader(ErrorLogger& arErrorHandler, bool abLoadDebugInfo, bool abLoadDocStrings)
        : rErrorHandler(arErrorHandler),
          pScriptStore(),
          StringTable(),
          ucFileMajorVersion(0),
          ucFileMinorVersion(0),
          ucLoadFlags(0)
    {
        if (abLoadDebugInfo) {
            ucLoadFlags |= 1;
        }
        if (abLoadDocStrings) {
            ucLoadFlags |= 2;
        }
    }
}
}   // namespace ns_BSScript_CompiledScriptLoader_ctor

// @f4 0x14271db30
namespace ns_BSScript_CompiledScriptLoader_SetScriptStore {
struct RefCounted
{
    virtual void Release(int flags) = 0;

    long refCount;
};

struct Holder
{
    uint64_t unk00;
    uint64_t unk08;
    RefCounted* object;
};

void BSScript_CompiledScriptLoader_SetScriptStore(Holder* holder, RefCounted** source)
{
    RefCounted* incoming = *source;
    RefCounted* previous = holder->object;

    if (incoming != previous)
    {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->refCount);

        holder->object = incoming;

        if (previous != 0 && _InterlockedDecrement(&previous->refCount) == 0)
            previous->Release(1);
    }
}
}   // namespace ns_BSScript_CompiledScriptLoader_SetScriptStore

// @f4 0x14271dd40
namespace ns_BSScript_CompiledScriptLoader_ReadDocString {
// ReadableStringTable subobject of the loader (src: PDB 1.10.155)
struct ReadableStringTable {
    char pad[0x1a];
};

// BSScript::CompiledScriptLoader layout (src: PDB 1.10.155)
struct BSScript_CompiledScriptLoader {
    char pad0[0x10];                        // +0x00
    void* pScriptStore;                     // +0x10
    ReadableStringTable StringTable;        // +0x18
    unsigned char ucLoadFlags;              // +0x32
};

// Data declarations from DECLS.txt
extern const unsigned char string_2[]; // empty string literal (src: STRING "")
extern unsigned char BSFixedString_QEmptyString_empty[];       // static BSFixedString empty (src: PDB 1.10.155)
extern unsigned int BSFixedString_QEmptyString_local_static_guard;          // static guard (src: PDB 1.10.155)

// BSScript::Internal::ReadableStringTable::ReadString  // src: PDB 1.10.155
extern char __fastcall BSScript_Internal_ReadableStringTable_ReadString(void* a_this, void* a_pScriptStore, BSFixedString* a_arsString);
// BSScript::Internal::ReadableStringTable::SkipString  // src: PDB 1.10.155
extern char __fastcall BSScript_Internal_ReadableStringTable_SkipString(void* a_this, void* a_pScriptStore);

// Function declarations (using a_this instead of 'this' to avoid reserved keyword)
extern BSFixedString& __fastcall BSFixedString_ctor_char(BSFixedString* a_this, const char* src);       // BSFixedString::BSFixedString
extern BSFixedString& __fastcall BSFixedString_operator_assign_BSFixedString(BSFixedString* a_this, BSFixedString* a_rhs); // BSFixedString::operator=
extern void __fastcall atexit_atonexit(void (__cdecl *)(void));                              // atexit
extern void __cdecl atexit_BSFixedString_QEmptyString_empty(void);                                                     // atexit destructor thunk

// BSScript::CompiledScriptLoader::ReadDocString  // src: PDB 1.10.155
char __fastcall BSScript_CompiledScriptLoader_ReadDocString(char* a_this, BSFixedString* a_arString)
{
    unsigned char ucLoadFlags = ((BSScript_CompiledScriptLoader*)a_this)->ucLoadFlags;
    if ((ucLoadFlags & 1) != 0 && (ucLoadFlags & 2) != 0)
    {
        // ReadString(&this->StringTable, this->pScriptStore, arsString)
        return BSScript_Internal_ReadableStringTable_ReadString(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore, a_arString);
    }

    unsigned char v5 = BSScript_Internal_ReadableStringTable_SkipString(&((BSScript_CompiledScriptLoader*)a_this)->StringTable, ((BSScript_CompiledScriptLoader*)a_this)->pScriptStore);

    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char((BSFixedString*)BSFixedString_QEmptyString_empty, (const char*)string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_operator_assign_BSFixedString(a_arString, (BSFixedString*)BSFixedString_QEmptyString_empty);
    return v5;
}
}   // namespace ns_BSScript_CompiledScriptLoader_ReadDocString

// @f4 0x14271e3f0
namespace ns_BSScript_CompiledScriptLoader_ReadStringTable {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    Object2* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8();
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
extern unsigned char string_3220[];
void* BSFixedString_ctor_void(void*);
void* BSFixedString_dtor(void*);
void* BSFixedString_QString(void*);
void* BSScript_ICachedErrorMessage_ctor(void*);
void* BSScript_ICachedErrorMessage_dtor(void*);
void* BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, void*, void*, int);
unsigned char BSScript_Internal_ReadableStringTable_Init(void*, void*, int);

int BSScript_CompiledScriptLoader_ReadStringTable(Object* apArg1)
{
    StackObj20 tmp;
    unsigned char tmp2[16];
    unsigned char result = BSScript_Internal_ReadableStringTable_Init(&apArg1->m18, apArg1->m10, 0);
    void* value10 = apArg1;
    if (result == 0)
    {
        void* result2 = apArg1->m10->vf8();
        void* result3 = BSFixedString_QString(result2);
        void* value4 = apArg1->m8;
        BSScript_ICachedErrorMessage_ctor(&tmp);
        tmp.m0 = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        tmp.m8 = string_3220;
        BSFixedString_ctor_void(tmp2);
        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(value4, &tmp, result3, 2);
        BSFixedString_dtor(tmp2);
        BSScript_ICachedErrorMessage_dtor(&tmp);
        value10 = value4;
    }
    return result;
}
}   // namespace ns_BSScript_CompiledScriptLoader_ReadStringTable

// @f4 0x142724640
namespace ns_lambda_de202769_operator_call {
extern char string_3215[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void lambda_de202769_operator_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), string_3215, v2);
    BSFixedString_operator_shl(apArg2, buffer);
}
}   // namespace ns_lambda_de202769_operator_call

// @f4 0x1427246a0
namespace ns_lambda_2f1b5f21_operator_call {
extern char string_3216[];
int __stdcall FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(void*, const char*);

void lambda_2f1b5f21_operator_call(void* apArg1, void* apArg2)
{
    void* v1 = *(void**)apArg1;
    void* v2 = *(void**)v1;
    char buffer[1024];
    FormatTextBuffer(buffer, sizeof(buffer), string_3216, v2);
    BSFixedString_operator_shl(apArg2, buffer);
}
}   // namespace ns_lambda_2f1b5f21_operator_call

// @f4 0x142724700
namespace ns_lambda_0ea3f818_operator_call {
extern char string_3217[];
struct Reader {
    const uint8_t* position;
};
void BSsprintf_char_u_int64_char(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x14307c2a0) for the two bytes at +0x30 of the reader's position.
void lambda_0ea3f818_operator_call(Reader* reader, void* message)
{
    char text[0x400];
    BSsprintf_char_u_int64_char(text, 0x400, string_3217, 3, 9, reader->position[0x30], reader->position[0x31]);
    BSFixedString_operator_shl(message, text);
}
}   // namespace ns_lambda_0ea3f818_operator_call

// @f4 0x142724780
namespace ns_lambda_8e0f4ac9_operator_call {
// A one-pointer string value.  src: reasoned name
class BSFixedString {
public:
    BSFixedString& operator=(const char* text) throw();

    void* data;
};

// A version record: a 0x30-byte header followed by the major and minor bytes.
// src: reasoned name
struct VersionRecord {
    char pad00[0x30];  // +0x00
    uint8_t major;     // +0x30
    uint8_t minor;     // +0x31
};

// The "version too old" format string.  src: a string in the executable
extern "C" char string_3218[];

// Formats text into a caller buffer.  src: reasoned name
int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);

// Builds the "version number is too old" message for the record behind the
// handle.  src: a string in the executable
void BuildVersionMessage(void** handle, BSFixedString* message)
{
    VersionRecord* record = (VersionRecord*)*handle;
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, string_3218, record->major, record->minor);
    *message = buffer;
}
}   // namespace ns_lambda_8e0f4ac9_operator_call

// @f4 0x1427247e0
namespace ns_lambda_c5582e3d_operator_call {
extern char string_3219[];
struct Reader {
    const uint16_t* position;
};
void BSsprintf_char_u_int64_char(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x14307c320) for the 16-bit value at the reader's position.
void lambda_c5582e3d_operator_call(Reader* reader, void* message)
{
    char text[0x400];
    BSsprintf_char_u_int64_char(text, 0x400, string_3219, 2, *reader->position);
    BSFixedString_operator_shl(message, text);
}
}   // namespace ns_lambda_c5582e3d_operator_call

// @f4 0x142724850
namespace ns_lambda_ad73c806_operator_call {
extern uint8_t string_3221[];
uint64_t BSFixedString_QString(uint64_t);
void BSsprintf_char_u_int64_char(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
void BSFixedString_operator_shl(uint64_t, uint64_t);

void lambda_ad73c806_operator_call(uint64_t *argument1,uint64_t argument2)

{
  uint64_t value1;
  uint64_t value2;
  uint64_t value3;
  uint8_t value4 [1024];

  value1 = BSFixedString_QString((uint64_t)(argument1[1]));
  value2 = BSFixedString_QString((uint64_t)(argument1[1] + 8));
  value3 = BSFixedString_QString((uint64_t)(*argument1));
  BSsprintf_char_u_int64_char((uint64_t)(value4),(uint64_t)(0x400),(uint64_t)(string_3221),(uint64_t)(value3),(uint64_t)(value2),(uint64_t)(value1));
  BSFixedString_operator_shl((uint64_t)(argument2),(uint64_t)(value4));
  return;
}
}   // namespace ns_lambda_ad73c806_operator_call

// @f4 0x1427248f0
namespace ns_lambda_f393b1d3_operator_call {
extern "C" const char* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char string_3222[];

struct lambda_f393b1d3_operator_call_Struct {
    void* unk00;
};

extern "C" void* lambda_f393b1d3_operator_call(lambda_f393b1d3_operator_call_Struct* self, void* out)
{
    const char* a = BSFixedString_QString(self->unk00);
    const char* b = BSFixedString_QString(reinterpret_cast<uint8_t*>(self->unk00) + 8);
    char buffer[0x400];
    BSsprintf_char_u_int64_char(buffer, 0x400, string_3222, b, a);
    return BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_f393b1d3_operator_call

// @f4 0x142724990
namespace ns_lambda_73eb13ee_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* name);

struct Owner
{
    char pad[8];
    char name[8];       // 0x08
};

struct Info
{
    void* varName;              // 0x00
    Owner* owner;     // 0x08

    void lambda_73eb13ee_operator_call(BSFixedString* result);
};

void Info::lambda_73eb13ee_operator_call(BSFixedString* result)
{
    char buffer[0x400];
    const char* objectName = BSFixedString_QString(owner);
    const char* structName = BSFixedString_QString(owner->name);
    const char* name = BSFixedString_QString(varName);
    FormatTextBuffer(buffer, sizeof(buffer), "Warning: Var \"%s\" in struct order info \"%s\" for object \"%s\" appears more then once. Ignoring second appearance", name, structName, objectName);
    *result = buffer;
}
}   // namespace ns_lambda_73eb13ee_operator_call

// @f4 0x142724a30
namespace ns_lambda_23f83189_operator_call {
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

extern const char string_3223[]; // the "%s %s"-style format

const char* BSFixedString_QString(const void* str); // the text of a fixed string
void        BSFixedString_operator_shl(void* str, const char* text); // sets a fixed string

// src: reasoned (two names)
struct NamePair
{
    uint8_t first[8];  // 0x00
    uint8_t second[8]; // 0x08
};

// src: reasoned
struct Holder
{
    void lambda_23f83189_operator_call(void* out) const;

    NamePair* names; // 0x00
};

// Formats the two names into the output string.
void Holder::lambda_23f83189_operator_call(void* out) const
{
    const char* first = BSFixedString_QString(names->first);
    const char* second = BSFixedString_QString(names->second);
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), string_3223, second, first);
    BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_23f83189_operator_call

// @f4 0x142724ac0
namespace ns_lambda_7ebb8ff6_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char string_3224[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_u_int64_char(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_7ebb8ff6_operator_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf_char_u_int64_char(buffer, sizeof(buffer), string_3224, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_7ebb8ff6_operator_call

// @f4 0x142724b30
namespace ns_lambda_6d057e03_operator_call {
struct FixedString
{
    const char* entry;
};

struct ScriptObject
{
    uint8_t objectState[0xc0];
    FixedString name;
};

const char* BSFixedString_QString(const FixedString* string);
void BSsprintf_char_u_int64_char(char* buffer, size_t capacity, const char* format, ...);
void BSFixedString_operator_shl(FixedString* string, const char* text);

struct DuplicateProperty
{
    const FixedString* property;
    const ScriptObject* owner;

    void lambda_6d057e03_operator_call(FixedString* result) const;
};

void DuplicateProperty::lambda_6d057e03_operator_call(FixedString* result) const
{
    const char* ownerName = BSFixedString_QString(&owner->name);
    const char* propertyName = BSFixedString_QString(property);
    char message[1024];
    BSsprintf_char_u_int64_char(message, sizeof(message), "Duplicate property \"%s\" in object \"%s\"", propertyName, ownerName);
    BSFixedString_operator_shl(result, message);
}
}   // namespace ns_lambda_6d057e03_operator_call

// @f4 0x142724bd0
namespace ns_lambda_4d2c9b90_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);
extern "C" const char string_3226[];

extern "C" void lambda_4d2c9b90_operator_call(void* self, void* out)
{
    char buffer[0x400];
    void* a = BSFixedString_QString(reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8)) + 0xC0);
    void* b = BSFixedString_QString(*reinterpret_cast<void**>(self));
    BSsprintf_char_u_int64_char(buffer, 0x400, string_3226, b, a);
    BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_4d2c9b90_operator_call

// @f4 0x142724c70
namespace ns_lambda_67b458e3_operator_call {
// src: the imports' mangled names
class BSFixedString
{
public:
    BSFixedString& operator=(const char* text);
    void* data;
};
int FormatTextBuffer(char* buffer, uint64_t size, const char* format, ...);

const char* BSFixedString_QString(const void* name); // the text of a name

extern const char string_3227[]; // "Variable \"%s\" in object \"%s\" cannot have a non-constant initial value"

struct lambda_67b458e3_operator_call_Object
{
    uint8_t unk00[0xc0];
    uint8_t name[8]; // 0xc0
};

// Reasoned: the error for a script variable whose initial value is not constant.
struct lambda_67b458e3_operator_call_Variable
{
    void*                 name;   // 0x00
    lambda_67b458e3_operator_call_Object* object; // 0x08

    void lambda_67b458e3_operator_call(BSFixedString& message) const;
};

void lambda_67b458e3_operator_call_Variable::lambda_67b458e3_operator_call(BSFixedString& message) const
{
    char buffer[0x400];
    FormatTextBuffer(buffer, sizeof(buffer), string_3227, BSFixedString_QString(name), BSFixedString_QString(object->name));
    message = buffer;
}
}   // namespace ns_lambda_67b458e3_operator_call

// @f4 0x142724d10
namespace ns_lambda_71bc88c4_operator_call {
extern "C" void* BSFixedString_QString(void* self);
extern "C" void BSFixedString_operator_shl(void* self, const char* text);
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern "C" const char string_3225[];

struct Cls {
    void* unk00;
    void* unk08;
};

extern "C" void lambda_71bc88c4_operator_call(Cls* self, void* out)
{
    char buffer[0x400];
    void* a = BSFixedString_QString(static_cast<uint8_t*>(self->unk08) + 0xC0);
    void* b = BSFixedString_QString(self->unk00);
    BSsprintf_char_u_int64_char(buffer, 0x400, string_3225, b, a);
    BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_71bc88c4_operator_call

// @f4 0x142724da0
namespace ns_lambda_b541d196_operator_call {
struct Object {
    char pad00[0xc0];
    char name[8];  // C0
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_u_int64_char(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the "Duplicate empty state" message for the object's name.
void lambda_b541d196_operator_call(Object** object, void* message)
{
    char text[0x400];
    BSsprintf_char_u_int64_char(text, 0x400, "Duplicate empty state in object \"%s\"", BSFixedString_QString((*object)->name));
    BSFixedString_operator_shl(message, text);
}
}   // namespace ns_lambda_b541d196_operator_call

// @f4 0x142724e10
namespace ns_lambda_53122849_operator_call {
extern char string_3228[];
struct Owner {
    char pad00[0xc0];
    char name[8];  // C0
};
struct Context {
    void* name;            // 00
    Owner* owner;       // 08
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_u_int64_char(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082a00) for the context's name and its owner's name.
void lambda_53122849_operator_call(Context* context, void* message)
{
    char text[0x400];
    BSsprintf_char_u_int64_char(text, 0x400, string_3228, BSFixedString_QString(context->name), BSFixedString_QString(context->owner->name));
    BSFixedString_operator_shl(message, text);
}
}   // namespace ns_lambda_53122849_operator_call

// @f4 0x142724ea0
namespace ns_lambda_17f62e19_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);
const char* BSFixedString_QString(void* object);

struct ScriptObject
{
    char pad00[0xC0];
    char name[8];       // 0xC0
};

void lambda_17f62e19_operator_call(ScriptObject** object, BSFixedString* result)
{
    char buffer[0x400];
    FormatTextBuffer(buffer, 0x400, "Object \"%s\" must have at least the empty state", BSFixedString_QString((*object)->name));
    *result = buffer;
}
}   // namespace ns_lambda_17f62e19_operator_call

// @f4 0x142724f10
namespace ns_lambda_c7ee88db_operator_call {
extern "C" const char* BSFixedString_QString(const void* self);
extern "C" int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern "C" void* BSFixedString_operator_shl(void* self, const char* str);

struct Struct {
    const void* unk00;
    const void* unk08;
    const void* unk10;
};

extern "C" void* lambda_c7ee88db_operator_call(Struct* self, void* out)
{
    const char* a = BSFixedString_QString(self->unk10);
    const char* b = BSFixedString_QString(self->unk08);
    const char* c = BSFixedString_QString(self->unk00);
    char buffer[0x400];
    BSsprintf_char_u_int64_char(buffer, 0x400, "Duplicate variable \"%s\" in struct \"%s\" in object \"%s\"", c, b, a);
    return BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_c7ee88db_operator_call

// @f4 0x142724fc0
namespace ns_lambda_eb086da3_operator_call {
extern char string_3229[];
struct Context {
    void* a;  // 00
    void* b;  // 08
    void* c;  // 10
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_u_int64_char(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x14307ce50) for the context's three names.
void lambda_eb086da3_operator_call(Context* context, void* message)
{
    char text[0x400];
    BSsprintf_char_u_int64_char(text, 0x400, string_3229, BSFixedString_QString(context->a), BSFixedString_QString(context->b), BSFixedString_QString(context->c));
    BSFixedString_operator_shl(message, text);
}
}   // namespace ns_lambda_eb086da3_operator_call

// @f4 0x142725070
namespace ns_lambda_6d40ed7e_operator_call {
extern char string_3241[];
struct Context {
    void* name;   // 00
    void* other;  // 08
};
const char* BSFixedString_QString(void* name);
void BSsprintf_char_u_int64_char(char* buffer, uint32_t size, const char* format, ...);
void BSFixedString_operator_shl(void* message, const char* text);

// Builds the message (format at 0x143082940) for the context's two names.
void lambda_6d40ed7e_operator_call(Context* context, void* message)
{
    char text[0x400];
    BSsprintf_char_u_int64_char(text, 0x400, string_3241, BSFixedString_QString(context->name), BSFixedString_QString(context->other));
    BSFixedString_operator_shl(message, text);
}
}   // namespace ns_lambda_6d40ed7e_operator_call

// @f4 0x142725100
namespace ns_lambda_495adafd_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char string_3242[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_u_int64_char(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_495adafd_operator_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf_char_u_int64_char(buffer, sizeof(buffer), string_3242, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_495adafd_operator_call

// @f4 0x142725160
namespace ns_lambda_2581fa4f_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char string_3244[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_u_int64_char(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_2581fa4f_operator_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf_char_u_int64_char(buffer, sizeof(buffer), string_3244, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_2581fa4f_operator_call

// @f4 0x1427251c0
namespace ns_lambda_48fabceb_operator_call {
struct NamedHandle {
    void* name;
};

struct FixedNameString;

extern const char string_3245[];
const char* BSFixedString_QString(void* name);
int BSsprintf_char_u_int64_char(char* buffer, size_t bufferSize, const char* format, ...);
void BSFixedString_operator_shl(FixedNameString* out, const char* text);

// Formats the handle's name into a fixed string
// src: reasoned name
void lambda_48fabceb_operator_call(NamedHandle* handle, FixedNameString* out)
{
    char buffer[0x400];
    BSsprintf_char_u_int64_char(buffer, sizeof(buffer), string_3245, BSFixedString_QString(handle->name));
    BSFixedString_operator_shl(out, buffer);
}
}   // namespace ns_lambda_48fabceb_operator_call

// @f4 0x142725230
namespace ns_lambda_eca80361_operator_call {
const char* BSFixedString_QString(const BSFixedString* str);
void BSFixedString_operator_shl(BSFixedString* str, const char* text);
int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
extern BSFixedString sEmptyStateNameC_BSScriptCompiledScriptLoader;
extern const char string_3246[];

// Reports a state-name conflict while loading a compiled script: names both states, or "<empty state>" for the
// empty one, and writes the formatted message into the error string.
struct StateConflictReporter {
    const BSFixedString* thisState;
    const BSFixedString* otherState;
    const BSFixedString* name;

    void operator()(BSFixedString& arsError) const;
};

// src: PC_PDB_2019 0x142725230
void StateConflictReporter::operator()(BSFixedString& arsError) const
{
    char sthisStateName[0x400];
    char sotherStateName[0x400];
    char serrorString[0x400];
    if (thisState->pData == sEmptyStateNameC_BSScriptCompiledScriptLoader.pData) {
        strcpy_s(sthisStateName, 0x400, "<empty state>");
    } else {
        BSsprintf_char_u_int64_char(sthisStateName, 0x400, "state \"%s\"", BSFixedString_QString(thisState));
    }
    if (otherState->pData == sEmptyStateNameC_BSScriptCompiledScriptLoader.pData) {
        strcpy_s(sotherStateName, 0x400, "<empty state>");
    } else {
        BSsprintf_char_u_int64_char(sotherStateName, 0x400, "state \"%s\"", BSFixedString_QString(otherState));
    }
    BSsprintf_char_u_int64_char(serrorString, 0x400, string_3246, BSFixedString_QString(name), sthisStateName, sotherStateName);
    BSFixedString_operator_shl(&arsError, serrorString);
}
}   // namespace ns_lambda_eca80361_operator_call

// @f4 0x142725480
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader

// @f4 0x1427254f0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_2 {
struct BucketNode {
    unsigned long long key;                   // +0x00
    unsigned long long value;                 // +0x08
    BucketNode* next;                         // +0x10
};

struct HashMapCtl {
    unsigned int f0;                          // +0x00
    unsigned int bucketCount;                 // +0x04
    unsigned int pad0;                        // +0x08
    unsigned int pad1;                        // +0x0c
    BucketNode* end;                          // +0x10
};

bool BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_2(HashMapCtl* map, BucketNode** table, unsigned int want,
                   const unsigned long long* keyp, unsigned long long* outValue)
{
    BucketNode* hit = NULL;
    if (table != NULL) {
        unsigned int m = map->bucketCount - 1;
        unsigned long long idx = (unsigned long long)(m & want);
        BucketNode* nd = (BucketNode*)((unsigned char*)table + idx * 3ULL * 8ULL);
        if (nd != NULL && nd->next != NULL) {
            unsigned long long key = *keyp;
            do {
                if (nd->key == key) {
                    hit = nd;
                    break;
                }
                nd = nd->next;
            } while (nd != NULL && nd != map->end);
        }
    }
    bool found = (hit != NULL);
    if (found) {
        *outValue = hit->value;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_2

// @f4 0x142725560
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_3 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_3(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_3

// @f4 0x1427255d0
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_4 {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_4(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_4

// @f4 0x142725640
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_bool {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_bool(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_bool

// @f4 0x1427256e0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_Property_bool {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_Property_bool(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_Property_bool

// @f4 0x142725780
namespace ns_BSTScatterTableBase_KillTable_BSScriptCompiledScriptLoader {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSScriptCompiledScriptLoader(Table* table, Callback callback, bool freeStorage)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    callback(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScriptCompiledScriptLoader

// @f4 0x142725820
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_Function_bool {
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage,
//     BSTScatterTableDefaultHashPolicy<BSFixedString>,
//     BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString,
//     BSScript::UnlinkedTypes::Function *,BSTScatterTableDefaultKVStorage> >,8> >::KillTable
// src: PDB 1.10.155

namespace BSScript { namespace UnlinkedTypes { struct Function; } }

// BSFixedString holds a reference-counted string pointer. // src: PDB 1.10.155
struct KillTableFixedString
{
    const char *data;
};

// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function *,
//     BSTScatterTableDefaultKVStorage> // src: PDB 1.10.155
struct KillTableEntry
{
    KillTableFixedString Key;                 // +0
    BSScript::UnlinkedTypes::Function *Value; // +8
    KillTableEntry *pNext;                    // +0x10
};

// The scatter table base for this instantiation. // src: PDB 1.10.155
struct KillTableScatterTable
{
    char pad_0;                   // +0
    unsigned int uiSize;          // +4
    unsigned int uiFree;          // +8
    unsigned int uiLastFree;      // +0xC
    KillTableEntry *pTerminator;  // +0x10
    void *pThreadScrapHeap;       // +0x18
    KillTableEntry *pTable;       // +0x20
};

typedef void (__fastcall *KillTableFunctor)(const KillTableFixedString *key,
                                            BSScript::UnlinkedTypes::Function *const *value);

void __fastcall BSFixedString_dtor(KillTableFixedString *str);  // BSFixedString::~BSFixedString // src: PDB 1.10.155
void __fastcall ScrapHeap_Deallocate(void *pHeap, void *pMemory);  // ScrapHeap::Deallocate // src: PDB 1.10.155

void __fastcall BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_Function_bool(KillTableScatterTable *table, KillTableFunctor functor, bool abFreeMemory)
{
    KillTableEntry *pTable = table->pTable;
    if (pTable != nullptr)
    {
        unsigned int i = table->uiSize;
        for (; i != 0; ++pTable)
        {
            --i;
            if (pTable->pNext != nullptr)
            {
                functor(&pTable->Key, &pTable->Value);
                pTable->pNext = nullptr;
                BSFixedString_dtor(&pTable->Key);
            }
        }
        if (abFreeMemory)
        {
            ScrapHeap_Deallocate(table->pThreadScrapHeap, table->pTable);
            table->uiSize = 0;
            table->pTable = nullptr;
        }
    }
    else
    {
        table->uiSize = 0;
    }
    unsigned int uiSize = table->uiSize;
    table->uiFree = uiSize;
    table->uiLastFree = uiSize;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_Function_bool

// @f4 0x1427258c0
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_bool {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_bool(HashMap* map, EntryCallback callback, bool freeBuckets)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_bool

// @f4 0x142725980
namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_ByteCode_Argument_bool {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem {
    uint8_t unk00[8];
    uint32_t unk08;
    uint8_t unk0c[0xc];
    void* unk18;
};

extern "C" void BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_ByteCode_Argument_bool(Cls* self, void (*fn)(void*, void*), uint8_t flag)
{
    Elem* elem = static_cast<Elem*>(self->unk20);
    if (elem != nullptr) {
        uint32_t count = self->unk04;
        if (count != 0) {
            do {
                --count;
                if (elem->unk18 != nullptr) {
                    fn(elem, &elem->unk08);
                    elem->unk18 = nullptr;
                    std::atomic_signal_fence(std::memory_order_seq_cst);
                    uint32_t v = elem->unk08;
                    uint32_t d = v - 1;
                    if (d <= 1 || v == 8) {
                        BSFixedString_dtor(&elem->unk0c);
                    }
                    BSFixedString_dtor(elem);
                }
                elem = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(elem) + 0x20);
            } while (count != 0);
        }
        if (flag != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = 0;
    }
    uint32_t n = self->unk04;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_BSFixedString_BSScript_ByteCode_Argument_bool

// @f4 0x142725a50
namespace ns_BSTScatterTableBase_KillTable_BSScriptCompiledScriptLoader_2 {
extern "C" void BSScript_UnlinkedTypes_Function_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);
extern "C" void BSFixedString_dtor(void* self);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* unk18;
    void* unk20;
};

struct Elem {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSTScatterTableBase_KillTable_BSScriptCompiledScriptLoader_2(Cls* self, void* a2, uint8_t a3)
{
    Elem* rbx = static_cast<Elem*>(self->unk20);
    uint32_t r14d = 0;
    uint8_t r15b = a3;
    if (rbx != nullptr) {
        uint32_t edi = self->unk04;
        if (edi != 0) {
            do {
                --edi;
                if (rbx->unk10 != nullptr) {
                    void* rbp = rbx->unk08;
                    if (rbp != nullptr) {
                        BSScript_UnlinkedTypes_Function_dtor(rbp);
                        ScrapHeap_Deallocate(*reinterpret_cast<void**>(static_cast<uint8_t*>(rbp) - 8), static_cast<uint8_t*>(rbp) - 8);
                    }
                    rbx->unk10 = nullptr;
                    BSFixedString_dtor(rbx);
                }
                rbx = reinterpret_cast<Elem*>(reinterpret_cast<uint8_t*>(rbx) + 0x18);
            } while (edi != 0);
        }
        if (r15b != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->unk04 = r14d;
            self->unk20 = nullptr;
        }
    } else {
        self->unk04 = r14d;
    }
    uint32_t eax = self->unk04;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSScriptCompiledScriptLoader_2

// @f4 0x142725b00
namespace ns_BSScript_ErrorLogger_PostError_char_28 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_28(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_28

// @f4 0x142725b90
namespace ns_BSScript_ErrorLogger_PostError_char_34 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_34(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_34

// @f4 0x142725c20
namespace ns_BSScript_ErrorLogger_PostError_char_35 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_35(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_35

// @f4 0x142725cb0
namespace ns_BSScript_ErrorLogger_PostError_char_37_char_37_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_37_char_37_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_37_char_37_char_BSScript_ErrorLogger_Severity

// @f4 0x142725d40
namespace ns_BSScript_ErrorLogger_PostError_char_38 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_38(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_38

// @f4 0x142725dd0
namespace ns_BSScript_ErrorLogger_PostError_char_39 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_39(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_39

// @f4 0x142725e60
namespace ns_BSScript_ErrorLogger_PostError_char_40 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_40(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_40

// @f4 0x142725ef0
namespace ns_BSScript_ErrorLogger_PostError_char_41_char_41_char_BSScript_ErrorLogger_Severity {
// BSFixedString-style cached message text.
struct CachedString {
    const char* data;
};

// Stack-built BSScript::Internal::CachedErrorMessageImpl<const char*>: vtable, captured text, cached message.
// src: RTTI
struct CachedErrorMessage {
    const void* const* vtable;
    const char* capture;
    CachedString message;
};

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor_void(CachedString* text);
void BSFixedString_dtor(CachedString* text);

extern const void* BSScript_Internal_CachedErrorMessageImpl_char_vftable[];

struct ErrorLogger {
    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(CachedErrorMessage* message, const void* context, int severity);
    void PostError(const char* text, const void* context, int severity);
};

// Wraps a plain C string in a cached error message, logs it and destroys the message again.
void ErrorLogger::PostError(const char* text, const void* context, int severity)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.capture = text;
    BSFixedString_ctor_void(&message.message);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(&message, context, severity);
    BSFixedString_dtor(&message.message);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_41_char_41_char_BSScript_ErrorLogger_Severity

// @f4 0x142725f80
namespace ns_BSScript_ErrorLogger_PostError_char_42 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_42(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_42

// @f4 0x142726010
namespace ns_BSScript_ErrorLogger_PostError_char_43 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_43(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_43

// @f4 0x1427260a0
namespace ns_BSScript_ErrorLogger_PostError_char_44_char_44_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_44_char_44_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_44_char_44_char_BSScript_ErrorLogger_Severity

// @f4 0x142726130
namespace ns_BSScript_ErrorLogger_PostError_char_45_char_45_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_45_char_45_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_45_char_45_char_BSScript_ErrorLogger_Severity

// @f4 0x1427261c0
namespace ns_BSScript_ErrorLogger_PostError_char_46 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_46(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_46

// @f4 0x142726250
namespace ns_BSScript_ErrorLogger_PostError_char_47 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_47(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_47

// @f4 0x1427262e0
namespace ns_BSScript_ErrorLogger_PostError_char_48 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_48(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_48

// @f4 0x142726370
namespace ns_BSScript_ErrorLogger_PostError_char_49 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_49(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_49

// @f4 0x142726400
namespace ns_BSScript_ErrorLogger_PostError_char_51 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_51(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_51

// @f4 0x142726490
namespace ns_BSScript_ErrorLogger_PostError_char_52_char_52_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_52_char_52_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_52_char_52_char_BSScript_ErrorLogger_Severity

// @f4 0x142726520
namespace ns_BSScript_ErrorLogger_PostError_char_53_char_53_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_53_char_53_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_53_char_53_char_BSScript_ErrorLogger_Severity

// @f4 0x1427265b0
namespace ns_BSScript_ErrorLogger_PostError_char_55_char_55_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_55_char_55_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_55_char_55_char_BSScript_ErrorLogger_Severity

// @f4 0x142726640
namespace ns_BSScript_ErrorLogger_PostError_char_56_char_56_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_56_char_56_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_56_char_56_char_BSScript_ErrorLogger_Severity

// @f4 0x1427266d0
namespace ns_BSScript_ErrorLogger_PostError_char_57_char_57_char_BSScript_ErrorLogger_Severity {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_57_char_57_char_BSScript_ErrorLogger_Severity(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_57_char_57_char_BSScript_ErrorLogger_Severity

// @f4 0x142726760
namespace ns_BSScript_ErrorLogger_PostError_char_59 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_59(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_59

// @f4 0x1427267f0
namespace ns_BSScript_ErrorLogger_PostError_char_71 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_char_71(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_char_71

// @f4 0x142726880
namespace ns_BSScript_ErrorLogger_PostError_lambda_0ea3f818 {
// A cached script error message: an interface pointer and the text the error
// was built from.  src: RTTI (the vtable installed here is a
// CachedErrorMessageImpl instantiation).
struct CachedErrorMessage
{
    const void* vtable;
    const char* text;
};

// A counted reference to the script runtime's error logger.  src: reasoned name
// (the constructor takes a global singleton and bumps a tagged refcount).
struct LoggerReference
{
    void* logger;
    void* reserved;
};

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, CachedErrorMessage* message, const char* text, int severity);
void BSFixedString_ctor_void(LoggerReference* reference);
void BSFixedString_dtor(LoggerReference* reference);

// src: reasoned name - reports a script error built from a text and a severity
// through the logger, holding the logger reference while the message is posted.
void ReportScriptError(void* logger, const char* text, const char* name, int severity)
{
    CachedErrorMessage message;
    LoggerReference reference;

    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable;
    message.text = text;

    BSFixedString_ctor_void(&reference);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, name, severity);
    BSFixedString_dtor(&reference);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_0ea3f818

// @f4 0x142726910
namespace ns_BSScript_ErrorLogger_PostError_lambda_17f62e19 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_17f62e19(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_17f62e19

// @f4 0x1427269a0
namespace ns_BSScript_ErrorLogger_PostError_lambda_23f83189 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_23f83189(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_23f83189

// @f4 0x142726a30
namespace ns_BSScript_ErrorLogger_PostError_lambda_2581fa4f {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_2581fa4f(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2581fa4f

// @f4 0x142726ac0
namespace ns_BSScript_ErrorLogger_PostError_lambda_2f1b5f21 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_2f1b5f21(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_2f1b5f21

// @f4 0x142726b40
namespace ns_BSScript_ErrorLogger_PostError_lambda_48fabceb {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_48fabceb(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_48fabceb

// @f4 0x142726bd0
namespace ns_BSScript_ErrorLogger_PostError_lambda_495adafd {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_495adafd(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_495adafd

// @f4 0x142726c60
namespace ns_BSScript_ErrorLogger_PostError_lambda_4d2c9b90 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_4d2c9b90(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4d2c9b90

// @f4 0x142726cf0
namespace ns_BSScript_ErrorLogger_PostError_lambda_53122849 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_53122849(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_53122849

// @f4 0x142726d80
namespace ns_BSScript_ErrorLogger_PostError_lambda_67b458e3 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_67b458e3(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_67b458e3

// @f4 0x142726e10
namespace ns_BSScript_ErrorLogger_PostError_lambda_6d057e03 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_6d057e03(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_6d057e03

// @f4 0x142726ea0
namespace ns_BSScript_ErrorLogger_PostError_lambda_6d40ed7e {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_6d40ed7e(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_6d40ed7e

// @f4 0x142726f30
namespace ns_BSScript_ErrorLogger_PostError_lambda_71bc88c4 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_71bc88c4(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_71bc88c4

// @f4 0x142726fc0
namespace ns_BSScript_ErrorLogger_PostError_lambda_73eb13ee {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_73eb13ee(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_73eb13ee

// @f4 0x142727050
namespace ns_BSScript_ErrorLogger_PostError_lambda_7ebb8ff6 {
// Giant lambda functor vtable via the DAT address form (claim 155/180 rule).
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable;

extern void BSScript_ICachedErrorMessage_ctor(void*, void*);
extern void BSFixedString_ctor_void(void*);
extern void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void*, void*, void*, uint32_t);
extern void BSFixedString_dtor(void*);
extern void BSScript_ICachedErrorMessage_dtor(void*);

// 0x10-byte stack object A: functor vtable + capture.
struct FunA {
    void* vtbl;             // +0x00
    void* cap;              // +0x08
};

// 0x10-byte stack object B (helper-initialized, helper-cleaned).
struct FunB {
    char bytes[0x10];
};

void BSScript_ErrorLogger_PostError_lambda_7ebb8ff6(void* p1, void* p2, void* p3, uint32_t p4)
{
    FunA a;
    BSScript_ICachedErrorMessage_ctor(&a, p2);
    a.cap = p2;
    a.vtbl = &BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable;
    FunB b;
    BSFixedString_ctor_void(&b);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(p1, &a, p3, p4);
    BSFixedString_dtor(&b);
    BSScript_ICachedErrorMessage_dtor(&a);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_7ebb8ff6

// @f4 0x1427270e0
namespace ns_BSScript_ErrorLogger_PostError_lambda_8e0f4ac9 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_8e0f4ac9(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_8e0f4ac9

// @f4 0x142727170
namespace ns_BSScript_ErrorLogger_PostError_lambda_ad73c806 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_ad73c806(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_ad73c806

// @f4 0x142727200
namespace ns_BSScript_ErrorLogger_PostError_lambda_b541d196 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_b541d196(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_b541d196

// @f4 0x142727290
namespace ns_BSScript_ErrorLogger_PostError_lambda_c5582e3d {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_c5582e3d(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c5582e3d

// @f4 0x142727320
namespace ns_BSScript_ErrorLogger_PostError_lambda_c7ee88db {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_c7ee88db(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_c7ee88db

// @f4 0x1427273b0
namespace ns_BSScript_ErrorLogger_PostError_lambda_de202769 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_de202769(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_de202769

// @f4 0x142727430
namespace ns_BSScript_ErrorLogger_PostError_lambda_eb086da3 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_eb086da3(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_eb086da3

// @f4 0x1427274c0
namespace ns_BSScript_ErrorLogger_PostError_lambda_eca80361 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_eca80361(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_eca80361

// @f4 0x142727550
namespace ns_BSScript_ErrorLogger_PostError_lambda_f393b1d3 {
extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* ptr);
void BSFixedString_ctor_void(void* ptr);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* self, void* tmp, void* arg2, uint32_t arg3);
void BSFixedString_dtor(void* ptr);
void BSScript_ICachedErrorMessage_dtor(void* ptr);
}

void BSScript_ErrorLogger_PostError_lambda_f393b1d3(void* self, void* arg1, void* arg2, uint32_t arg3) {
    void* tmp[4];
    BSScript_ICachedErrorMessage_ctor(tmp);
    tmp[1] = arg1;
    tmp[0] = BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable;
    BSFixedString_ctor_void(tmp + 2);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(self, tmp, arg2, arg3);
    BSFixedString_dtor(tmp + 2);
    BSScript_ICachedErrorMessage_dtor(tmp);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_f393b1d3

// @f4 0x1427275e0
namespace ns_BSStorage_Read_int64 {
class Reader {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual int Read(uint32_t size, void* out);  // slot 4
};

// Reads 8 bytes through slot 4, storing them only on success.
int BSStorage_Read_int64(Reader* reader, uint64_t* out)
{
    uint64_t value;
    int result = reader->Read(8, &value);
    if (!result) {
        *out = value;
    }
    return result;
}
}   // namespace ns_BSStorage_Read_int64

// @f4 0x142727610
namespace ns_BSTBTreePolicy_Search_BSScriptCompiledScriptLoader {
// B-tree lookup: binary search on the key hashes of a node's 6 keys, then
// descend into the matching child until a leaf or a hit.
// src: reasoned name (B-tree node with keys[6], children[7], keyCount).
struct Node
{
    uint64_t keys[6];
    Node* children[7];
    uint32_t keyCount;
};

extern uint64_t BSFixedString_QString(const uint64_t& key);

bool BSTBTreePolicy_Search_BSScriptCompiledScriptLoader(Node* node, const uint64_t& key)
{
    do
    {
        uint32_t count = node->keyCount;
        uint32_t lo = 0;
        uint32_t hi = count;
        while (lo < hi)
        {
            uint32_t mid = (lo + hi) >> 1;
            uint64_t keyHash = BSFixedString_QString(key);
            if (keyHash <= BSFixedString_QString(node->keys[mid]))
                hi = mid;
            else
                lo = mid + 1;
        }
        if (hi < count && node->keys[hi] == key)
            return true;
        node = node->children[hi];
    } while (node);
    return false;
}
}   // namespace ns_BSTBTreePolicy_Search_BSScriptCompiledScriptLoader

// @f4 0x1427276d0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader {
struct KeyObj { void* pData; };
extern "C" void BSFixedString_ctor_BSFixedString(KeyObj* dst, const KeyObj* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader(ScatterEntry* dst, ScatterEntry* next, const KeyObj* key, const uint8_t* value);

struct ScatterEntry {
    KeyObj key;
    uint8_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const KeyObj& newKey, const uint8_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x1427276d0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const KeyObj* key, const uint8_t* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    cur->value = *value;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader

// @f4 0x142727840
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_4(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_4(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_4(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_4(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_4(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2

// @f4 0x1427279b0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry* m_next;     // 10

	ScatterEntry(const BSFixedString& a_key, void* const& a_value, ScatterEntry* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_5(ScatterEntry* a_entry, ScatterEntry* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry* m_eolPtr;   // 10

	ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_5(ScatterEntry* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry* Find(ScatterEntry* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable::BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3(ScatterEntry* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry* entry = &a_entries[a_hash & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry(a_key, a_value, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry* found = Find(entry, a_key);
			if (found) {
				found->m_value = a_value;
				inserted = true;
			} else {
				ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_5(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_5(freeEntry, entry->m_next, a_key, a_value);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_5(entry, m_eolPtr, a_key, a_value);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3

// @f4 0x142727b20
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_4 {
struct FixedStr { const void* pData; };
struct ArgVal { uint64_t unk00[2]; };
extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BSScript_ByteCode_Argument_ctor(ArgVal* dst, const ArgVal* src);
void BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(ArgVal* dst, const ArgVal* src);
}
struct ScatterEntry;
struct ScatterTable;

extern "C" {
void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_7(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const ArgVal* value);
}
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_7(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterEntry {
    FixedStr key;
    ArgVal value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const ArgVal& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey); BSScript_ByteCode_Argument_ctor(&value, &newValue); next = nextEntry;
    }
};

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ArgVal* value);
};

// src: PC_PDB_2019 0x142727b20
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const ArgVal* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSScript_ByteCode_Argument_operator_assign_BSScriptByteCode(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_7(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_7(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_7(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_4

// @f4 0x142727c90
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader {
struct FixedStr { void* pData; };
extern "C" void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);


struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_2(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint64_t* value);

struct ScatterEntry {
    FixedStr key;
    uint64_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint64_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727c90
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint64_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_2(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_2(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_2(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader

// @f4 0x142727e00
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_2 {
struct FixedStr { void* pData; };
extern "C" void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);


struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_3(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint64_t* value);

struct ScatterEntry {
    FixedStr key;
    uint64_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint64_t& newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint64_t* value);
};

// src: PC_PDB_2019 0x142727e00
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint64_t* value) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *key, *value);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_3(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_3(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_3(entry, sentinel, key, value);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_2

// @f4 0x142727f70
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_3 {
extern "C" {
void* __fastcall BSFixedString_ctor_BSFixedString(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_6(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_6(void* dst, void* next, const void* key, const void* val);
}

struct FixedStr {
    const char* data;
    __forceinline FixedStr(const FixedStr& o) { BSFixedString_ctor_BSFixedString(this, &o); }
};
struct ObjVar {
    FixedStr name;
    uint32_t f08;
    uint8_t f0c;
    uint8_t pad0d[3];
    __forceinline ObjVar(const ObjVar& o) : name(o.name), f08(o.f08), f0c(o.f0c) {}
};
struct ScatterEntry {
    FixedStr key;
    ObjVar val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const FixedStr& k, const ObjVar& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x142727f70
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ObjVar& val, void* functor);
};

int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const FixedStr& key, const ObjVar& val, void* functor) {
    (void)functor;
    int result = 0;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        if (!slot->next) {
            new (slot) ScatterEntry(key, val, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = slot;
            const char* k = key.data;
            bool found = false;
            do {
                if (cur->key.data == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                result = -1;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_6(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&homeHash, reinterpret_cast<uint64_t>(slot->key.data), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_6(spare, slot->next, &key, &val);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_6(slot, sentinel, &key, &val);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_3

// @f4 0x1427280e0
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader {
// Scatter-table header; only the table pointer is read here. src: PDB 1.10.155
struct ScatterTable
{
    char gap0;
    int uiSize;
    int uiFree;
    int uiLastFree;
    void* pTerminator;
    void* pThreadScrapHeap;
    void* pTable;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* out, unsigned __int64 data, unsigned int seed);
int BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader(ScatterTable* table, void* pTable, unsigned int hash, const BSFixedString* key,
                  void* const* value, void* previousValue);
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_2(ScatterTable* table);

// BSTScatterTableBase<...>::SetAtIfNotPresentImpl. src: PDB 1.10.155
bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader(ScatterTable* table, const BSFixedString* aKey, void* const* aValue,
                   void* arPreviousValue)
{
    unsigned int computedHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&computedHash, (unsigned __int64)aKey->pData, 0);
    unsigned int hash = computedHash;
    int status;
    for (status = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader(table, table->pTable, hash, aKey, aValue, arPreviousValue);
         status == 0;
         status = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader(table, table->pTable, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_2(table);
    }
    return status == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader

// @f4 0x142728180
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_2 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_142728180
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_2(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_3();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_2(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_142728180::BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_2(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_2(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_3();
        result = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_2(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_2

// @f4 0x142728220
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_3 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap_142728220
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_3(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_3(void** a_key, void* a_value, void* a_extra);
};

bool HashMap_142728220::BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_3(void** a_key, void* a_value, void* a_extra)
{
    uint32_t hash = CalculateHash(*a_key);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_3(entries, hash, a_key, a_value, a_extra);
    while (result == 0) {
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6();
        result = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_3(entries, hash, a_key, a_value, a_extra);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSScriptCompiledScriptLoader_3

// @f4 0x1427282c0
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader

// @f4 0x142728350
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_4(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_4(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_2

// @f4 0x1427283e0
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_5(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_5(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_3

// @f4 0x142728470
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_4 {
struct TableKey;
struct TableValue;

struct TableEntry
{
    TableKey* key;
    TableValue* value;
    TableEntry* next;
};

struct PointerTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFreeIndex;
    TableEntry* sentinel;
    void* allocator;
    TableEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_4(PointerTable* table, TableEntry* entries, uint32_t hash,
    TableKey* const* key, const TableValue* value, bool* inserted);
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7(PointerTable* table);

void BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_4(PointerTable* table, TableKey* const* key, const TableValue* value, bool* inserted)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&computedHash, *key, 0);
    const uint32_t hash = computedHash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_4(table, table->entries, hash, key, value, inserted))
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_4

// @f4 0x142728570
namespace ns_BSTBTree_ctor_BSScriptCompiledScriptLoader {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSScriptCompiledScriptLoader(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSScriptCompiledScriptLoader

// @f4 0x1427285c0
namespace ns_BSTBTreePolicy_ctor_BSScriptCompiledScriptLoader {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSScriptCompiledScriptLoader(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSScriptCompiledScriptLoader

// @f4 0x142728610
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader

// @f4 0x142728630
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_2 {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_2(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_2

// @f4 0x142728650
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_3 {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_3(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_3

// @f4 0x142728670
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_4 {
extern const char BSTScatterTableKernel_deadbeef_409[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_4(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_409;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_4

// @f4 0x1427286d0
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_5 {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_5(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_5

// @f4 0x1427286f0
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_6 {
extern char MemoryManager_Instance_cbuffer[];      // cbuffer
extern uint32_t MemoryManager_Instance_uiinitFence;    // uiinitFence
extern uint32_t BSTScatterTableKernel_deadbeef_406;    // deadbeef sentinel

class ScrapHeap {
public:
    void* Allocate(size_t size, size_t alignment) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }
protected:
    static void UpdateInitState(char*, uint32_t*) throw();
};

class BSFixedString { const char* data; };
namespace BSScript { namespace UnlinkedTypes { struct ObjVariable { uint32_t type; uint64_t value; }; } }

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* next;
};
template <class E> class BSTScatterTableScrapAllocator
{
public:
    BSTScatterTableScrapAllocator() : pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()) {}
    ScrapHeap* pHeap;
    E* pEntries;
};
template <class K, class V, class S, class H, class A, int N> struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef A allocator_type;
};

template <class Traits> class BSTScatterTableKernel
{
public:
    typedef typename Traits::entry_type entry_type;
    uint32_t pad00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pSentinel;

    BSTScatterTableKernel(uint32_t auiSize)
    {
        uint32_t capacity;
        if (auiSize) {
            capacity = 1;
            uint32_t n = 31;
            while (capacity < auiSize) {
                if (n-- == 0)
                    break;
                capacity += capacity;
            }
        } else {
            capacity = 0;
        }
        uiSize = capacity;
        uiFree = capacity;
        pSentinel = (entry_type*)&BSTScatterTableKernel_deadbeef_406;
        uiLastFree = capacity;
    }
};

template <class Traits> class BSTScatterTableBase
    : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
protected:
    BSTScatterTableBase(uint32_t auiSize) : BSTScatterTableKernel<Traits>(auiSize)
    {
        typename Traits::entry_type* table = auiSize
            ? (typename Traits::entry_type*)this->pHeap->Allocate((size_t)this->uiSize * sizeof(typename Traits::entry_type), 16)
            : 0;
        this->pEntries = table;
        if (auiSize && table) {
            uint32_t count = this->uiSize;
            if (count) {
                do {
                    table->next = 0;
                    ++table;
                } while (--count);
            }
        }
    }
};

template <class K, class V> class BSTDefaultScrapScatterTable
    : public BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
{
protected:
    BSTDefaultScrapScatterTable();
};

// src: PC_PDB_2019 0x1427286f0
template <>
BSTDefaultScrapScatterTable<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTDefaultScrapScatterTable()
    : BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage> >, 8> >(0)
{
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_6

// @f4 0x142728750
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_void {
extern const char BSTScatterTableKernel_deadbeef_342[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_void(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_342;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_BSFixedString_ctor_void

// @f4 0x1427287b0
namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_7 {
extern const char BSTScatterTableKernel_deadbeef_407[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_6(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_407;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_BSScriptCompiledScriptLoader_7

// @f4 0x142728810
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader(void*);

void* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader

// @f4 0x142728830
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_2 {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2(void*);

void* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_2(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_2

// @f4 0x142728850
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_3 {
// BSTScatterTableBase<...> constructor  // src: PDB 1.10.155
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3(void* table, unsigned int baseSize);

// BSTHashMapBase<...>  // src: PDB 1.10.155
struct BSTHashMapBase
{
    char traitsBase[8];
    char table[1]; // BSTDefaultScrapScatterTable<...> at offset 8

    BSTHashMapBase* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_3(unsigned int auiBaseSize);
};

BSTHashMapBase* BSTHashMapBase::BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_3(unsigned int auiBaseSize)
{
    BSTHashMapBase* self = this;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3(&this->table, auiBaseSize);
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_3

// @f4 0x142728870
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_4 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_409;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_4(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_409;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_4

// @f4 0x1427288d0
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_5 {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5(void*);

void* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_5(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_5

// @f4 0x1427288f0
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_6 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_406;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_6(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_406;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_6

// @f4 0x142728950
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_7 {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_7(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_7

// @f4 0x1427289a0
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_8 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_342;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_8(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_342;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_8

// @f4 0x142728a00
namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_9 {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_407;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_9(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_407;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptCompiledScriptLoader_9

// @f4 0x142728a60
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_410;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_410),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader

// @f4 0x142728b50
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_408;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_408),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2

// @f4 0x142728c40
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_411;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_411),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3

// @f4 0x142728d30
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_4 {
extern unsigned char BSTScatterTableKernel_deadbeef_409[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* cbuffer);

struct ScatterEntry;
struct ScrapHeap;

struct ScatterKernel
{
    char reserved;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
};

struct ScrapAllocator
{
    ScrapHeap* pThreadScrapHeap;
};

struct BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_4 : ScatterKernel, ScrapAllocator
{
    ScatterEntry* volatile pTable;

    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_4();
};

// Initializes an empty scatter table with the shared scrap heap.
BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_4::BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_4()
{
    pTerminator = (ScatterEntry*)BSTScatterTableKernel_deadbeef_409;
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    pThreadScrapHeap = (ScrapHeap*)MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    pTable = nullptr;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_4

// @f4 0x142728d90
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5 {
class ScrapHeap;
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_406;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t initialSize)
    : capacity(CalcPow2Cap(initialSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_406),
      lastFreeIndex(capacity)
{
    storage.entries = initialSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate_u_int64_u_int64(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (initialSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5

// @f4 0x142728e80
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_6 {
extern const char BSTScatterTableKernel_deadbeef_406[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_6(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_406;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_6

// @f4 0x142728ee0
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_7 {
extern const char BSTScatterTableKernel_deadbeef_342[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_7(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_342;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_7

// @f4 0x142728f40
namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_8 {
extern const char BSTScatterTableKernel_deadbeef_407[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_8(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_407;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_8

// @f4 0x142728fa0
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_char_ctor {
extern "C" {
    void BSFixedString_ctor_BSFixedString(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_char_ctor(BSFixedString* self, void* arg_rdx, const BSFixedString* source) {
    BSFixedString_ctor_BSFixedString(self);
    uint8_t val = static_cast<uint8_t>(source->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_unsigned_char_ctor

// @f4 0x142728fd0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct

// @f4 0x142729000
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_Property {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_Property(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_Property

// @f4 0x142729030
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScriptCompiledScriptLoader {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSScriptCompiledScriptLoader(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScriptCompiledScriptLoader

// @f4 0x142729060
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_Function {
void BSFixedString_ctor_BSFixedString(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_Function(void* apArg1, void* apArg2, void* apArg3)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2, apArg3);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(apArg3);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_Function

// @f4 0x142729090
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable {
// A BSFixedString holds a pool entry pointer; copying one goes through the engine's copy constructor.
class BSFixedString {
public:
    void* pData;
    BSFixedString(BSFixedString const& aOther);
};

namespace BSScript {
namespace UnlinkedTypes {

struct ObjVariable {
    BSFixedString sType;
    unsigned int uiUserFlags;
    bool bIsConst;
};

} // namespace UnlinkedTypes
} // namespace BSScript

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage {
    TKey Key;
    TValue Value;
    BSTScatterTableDefaultKVStorage(TKey const& aKey, TValue const& aValue);
};

// src: PC_PDB_2019 0x142729090
BSTScatterTableDefaultKVStorage<BSFixedString, BSScript::UnlinkedTypes::ObjVariable>::BSTScatterTableDefaultKVStorage(
    BSFixedString const& aKey,
    BSScript::UnlinkedTypes::ObjVariable const& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable

// @f4 0x1427290e0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_ByteCode_Argument {
struct Object {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_BSFixedString(Object* object);
void BSScript_ByteCode_Argument_ctor(void* value, void* source);

// Constructs the object (BSFixedString_ctor_BSFixedString) with its value at +8 built from the source.
Object* BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_ByteCode_Argument(Object* object, void* unused, void* source)
{
    BSFixedString_ctor_BSFixedString(object);
    BSScript_ByteCode_Argument_ctor(object->value, source);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSFixedString_BSScript_ByteCode_Argument

// @f4 0x142729110
namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader {
struct BSFixedString
{
    uint8_t unknown000[0x8];
};

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void BSFixedString_ctor_BSFixedString(BSFixedString* self, BSFixedString* source);

Object* BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader(Object* object, uint64_t value, BSFixedString* source, const bool& flag)
{
    BSFixedString_ctor_BSFixedString(&object->first, source);
    object->flag = flag;
    object->value = value;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader

// @f4 0x142729150
namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_2 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_2(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_2(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_2

// @f4 0x142729190
namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_3 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_3(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_3(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_3

// @f4 0x1427291d0
namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_4 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_4(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_4(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_4

// @f4 0x142729210
namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_5 {
extern "C" {
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_5(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_5(uint64_t a, const void* s, const uint64_t& v) {
    BSFixedString_ctor_BSFixedString(&name, s);
    val = v;
    unk10 = a;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_5

// @f4 0x142729250
namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_6 {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arRhs);
    const char* pData;
};

namespace BSScript { namespace UnlinkedTypes {
struct ObjVariable
{
    BSFixedString kName;
    uint32_t uiType;
    bool bFlag;
};
}}

struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class S> class BSTScatterTableEntry
{
public:
    BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue);

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};

// src: PC_PDB_2019 0x142729250
template <class K, class V, class S> BSTScatterTableEntry<K, V, S>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const K& aKey, const V& aValue)
    : kKey(aKey), kValue(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjVariable, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry(
    BSTScatterTableEntry*, const BSFixedString&, const BSScript::UnlinkedTypes::ObjVariable&);
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_6

// @f4 0x1427292b0
namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_7 {
extern "C" void BSFixedString_ctor_BSFixedString(void *guard, void *lock);
extern "C" void BSScript_ByteCode_Argument_ctor(void *payload, void *value);

struct GuardedStub
{
    void *lock;
    void *payload;
    void *unk10;
    void *value;

    // src: reasoned name - arms the guard, initialises the payload beside it and stores the value that belongs to it.
    GuardedStub *Initialise(void *value_, void *lock_, void *payload_);
};

GuardedStub *GuardedStub::Initialise(void *value_, void *lock_, void *payload_)
{
    BSFixedString_ctor_BSFixedString(this, lock_);
    BSScript_ByteCode_Argument_ctor(&this->payload, payload_);
    this->value = value_;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptCompiledScriptLoader_7

// @f4 0x1427294c0
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader

// @f4 0x142729500
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_2(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_2

// @f4 0x142729540
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_3(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_3

// @f4 0x142729580
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_4(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_4

// @f4 0x1427295c0
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_5 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_5(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_5

// @f4 0x142729600
namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_6 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_6(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSScriptCompiledScriptLoader_6

// @f4 0x142729640
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_u_int {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_u_int(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjStruct_ctor_u_int

// @f4 0x142729660
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_u_int {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_u_int(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_2(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Property_ctor_u_int

// @f4 0x142729680
namespace ns_BSTScrapHashMap_ctor_BSScriptCompiledScriptLoader {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3(void*);

void* BSTScrapHashMap_ctor_BSScriptCompiledScriptLoader(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_3(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_BSScriptCompiledScriptLoader

// @f4 0x1427296a0
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Function_ctor {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_409;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Function_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_409;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_Function_ctor

// @f4 0x142729700
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_u_int {
void BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5(void*);

void* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_u_int(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptCompiledScriptLoader_5(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_u_int

// @f4 0x142729720
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_void {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_406;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_void(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_406;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_UnlinkedTypes_ObjVariable_ctor_void

// @f4 0x142729780
namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_void {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_342;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSFixedString_ctor_void(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_342;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSFixedString_ctor_void

// @f4 0x1427297e0
namespace ns_BSTScrapHashMap_BSFixedString_BSScript_ByteCode_Argument_ctor {
// The two handles the object takes from the database.
struct DatabaseHandles
{
    uint64_t handle;  // 0x00
    uint64_t unk08;   // 0x08
};

// The object under construction: a vtable word, counters and two handles.
struct InitObject
{
    uint32_t unk00;          // 0x00
    uint32_t unk04;          // 0x04
    uint32_t unk08;          // 0x08
    uint32_t unk0c;          // 0x0c
    uint32_t unk10;          // 0x10
    uint32_t unk14;          // 0x14
    void* vtable;            // 0x18
    DatabaseHandles handles; // 0x20
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_407;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BSScript_ByteCode_Argument_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_407;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BSScript_ByteCode_Argument_ctor

// @f4 0x142729840
namespace ns_BSTScrapSet_BSFixedString_ctor_u_int {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BSFixedString_ctor_u_int(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_BSFixedString_ctor_u_int

// @f4 0x1427298b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_ctor

// @f4 0x1427298f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_ctor

// @f4 0x142729930
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_ctor

// @f4 0x142729970
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_ctor

// @f4 0x1427299b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_ctor

// @f4 0x1427299f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_ctor

// @f4 0x142729a30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_ctor

// @f4 0x142729a70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_ctor

// @f4 0x142729ab0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_ctor

// @f4 0x142729af0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_ctor

// @f4 0x142729b30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_ctor

// @f4 0x142729b70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_ctor

// @f4 0x142729bb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_ctor {
// Data and helpers bound by address in the executable.
extern "C" {
void BSScript_ICachedErrorMessage_ctor(void* self);
void BSFixedString_ctor_void(void* self);
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable;
}

// CachedErrorMessageImpl<lambda>:: layout.  src: RTTI
struct CachedErrorImpl {
    void* vfptr;
    void* context;
    void* message;
};

// Constructs the cached-error implementation chosen for this lambda.  // src: RTTI
void* CachedErrorMessageImpl_CachedErrorMessageImpl(CachedErrorImpl* self, void* context)
{
    CachedErrorImpl* p = self;
    void* ctx = context;
    BSScript_ICachedErrorMessage_ctor(p);
    p->vfptr = &BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_vftable;
    p->context = ctx;
    BSFixedString_ctor_void(&p->message);
    return p;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_ctor

// @f4 0x142729bf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_ctor

// @f4 0x142729c30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_ctor

// @f4 0x142729c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_ctor

// @f4 0x142729cb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_ctor

// @f4 0x142729cf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_ctor

// @f4 0x142729d30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_ctor

// @f4 0x142729d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_ctor

// @f4 0x142729db0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_ctor

// @f4 0x142729df0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_ctor

// @f4 0x142729e30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_ctor

// @f4 0x142729e70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_ctor {
// The object constructed at 0x10 into the implementation object.  src: reasoned name
struct MessageMember {
    void* unknown00;  // 0x00
};

// The implementation object: its vtable, the context and the member.  src: reasoned name
struct MessageImpl {
    void* vtbl;             // 0x00
    void* field08;          // 0x08
    MessageMember member;   // 0x10
};

extern "C" void BSScript_ICachedErrorMessage_ctor(MessageImpl* self);
extern "C" void* BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable;  // ??_7CachedErrorMessageImpl<lambda_f393b1d3...>
extern "C" void BSFixedString_ctor_void(MessageMember* member);

// Builds the implementation object: base constructor, context, vtable and member.
// src: RTTI (CachedErrorMessageImpl)
MessageImpl* MakeCachedErrorMessageImpl(MessageImpl* self, void* context)
{
    BSScript_ICachedErrorMessage_ctor(self);
    self->field08 = context;
    self->vtbl = &BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_vftable;
    BSFixedString_ctor_void(&self->member);
    return self;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_ctor

// @f4 0x142729eb0
namespace ns_BSScript_ByteCode_Argument_ctor_BSScriptCompiledScriptLoader {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arOther) throw();
    const char* pData;
};

namespace BSScript { namespace ByteCode {

class Argument
{
public:
    enum Type { kNone = 0, kString = 1, kIdentifier = 2, kInt = 3, kFloat = 4, kBool = 5, kLocal = 6, kNull = 7, kVarName = 8 };

    Argument(const Argument& arOther);

    Type kType;                         // 0x00
    int& iVal() { return *(int*)cValBuffer; }
    int iVal() const { return *(const int*)cValBuffer; }
    char cValBuffer[8];
};

// src: PC_PDB_2019 0x142729eb0
Argument::Argument(const Argument& arOther)
{
    kType = arOther.kType;
    memset(cValBuffer, 0, sizeof(cValBuffer));
    switch (kType)
    {
    case kString:
    case kIdentifier:
    case kVarName:
        new (cValBuffer) BSFixedString(*(const BSFixedString*)arOther.cValBuffer);
        break;
    case kNone:
    case kInt:
    case kFloat:
    case kBool:
    case kLocal:
    case kNull:
        iVal() = arOther.iVal();
        break;
    }
}

}}
}   // namespace ns_BSScript_ByteCode_Argument_ctor_BSScriptCompiledScriptLoader

// @f4 0x142729f70
namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor {
struct Object;

struct Member8_Object
{
	char data[0x8];
};

struct Member10_Object
{
	char data[0x8];
};

struct Member18_Object
{
	char data[0x8];
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	Member8_Object k8;
	Member10_Object k10;
	Member18_Object k18;
	unsigned __int64 u20;
	unsigned __int64 u28;
	unsigned int u30;
	char pad34[0x4];
	Member38_Object k38;
};

void BSFixedString_ctor_void(void*);
void BSTArrayBase_ctor(void*);

Object* BSScript_UnlinkedTypes_FunctionDebugInfo_ctor(Object* apThis)
{
	apThis->u0 = 0;
	BSFixedString_ctor_void(&apThis->k8);
	BSFixedString_ctor_void(&apThis->k10);
	BSFixedString_ctor_void(&apThis->k18);
	apThis->u20 = 0;
	apThis->u28 = 0;
	apThis->u30 = 0;
	BSTArrayBase_ctor(&apThis->k38);
	return apThis;
}
}   // namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_ctor

// @f4 0x142729ff0
namespace ns_BSScript_UnlinkedTypes_ObjStruct_ctor {
class ScrapHeap;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
class MemoryManager {
public:
    static MemoryManager& GetSingleton() { if(MemoryManager_Instance_uiinitFence!=2) UpdateInitState(MemoryManager_Instance_cbuffer,&MemoryManager_Instance_uiinitFence);return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer); }
    ScrapHeap* GetThreadScrapHeap();
protected: static void UpdateInitState(char*,unsigned int*);
};
class BSFixedString;
namespace BSScript {namespace UnlinkedTypes {class ObjVariable;} namespace ByteCode {class Argument;}}
extern char BSTScatterTableKernel_deadbeef_406[],BSTScatterTableKernel_deadbeef_407[],BSTScatterTableKernel_deadbeef_342[];
template<class K,class V> struct ScrapMapTerminator;
template<> struct ScrapMapTerminator<BSFixedString,BSScript::UnlinkedTypes::ObjVariable> {static const void* Get(){return BSTScatterTableKernel_deadbeef_406;}};
template<> struct ScrapMapTerminator<BSFixedString,BSScript::ByteCode::Argument> {static const void* Get(){return BSTScatterTableKernel_deadbeef_407;}};
template<> struct ScrapMapTerminator<BSFixedString,BSFixedString> {static const void* Get(){return BSTScatterTableKernel_deadbeef_342;}};
class ScrapMapAllocator { public: ScrapMapAllocator():pHeap(MemoryManager::GetSingleton().GetThreadScrapHeap()){} ScrapHeap* pHeap; };
template<class K,class V> class BSTScrapHashMap {
public:
    BSTScrapHashMap():uiSize(0),uiFree(0),uiLastFree(0),pTerminator(ScrapMapTerminator<K,V>::Get()),pTable(0) {}
    unsigned char traits[12];
    unsigned int uiSize,uiFree,uiLastFree;
    const void* pTerminator;
    ScrapMapAllocator allocator;
    void* pTable;
};
namespace BSScript { namespace UnlinkedTypes {
struct ObjStruct {
    ObjStruct();
    BSTScrapHashMap<BSFixedString,ObjVariable> Variables;
    BSTScrapHashMap<BSFixedString,ByteCode::Argument> InitialValues;
    BSTScrapHashMap<BSFixedString,BSFixedString> DocStrings;
};
// src: PC_PDB_2019 0x142729ff0
ObjStruct::ObjStruct() {}
}}


}   // namespace ns_BSScript_UnlinkedTypes_ObjStruct_ctor

// @f4 0x14272a0e0
namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScript_UnlinkedTypes_ObjVariable {
void BSFixedString_ctor_BSFixedString(void*, void*);

void* BSScript_UnlinkedTypes_ObjVariable_ctor_BSScript_UnlinkedTypes_ObjVariable(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_BSFixedString(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_BSScript_UnlinkedTypes_ObjVariable

// @f4 0x14272a110
namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_void {
extern "C" {
    void BSFixedString_ctor_void(void* param);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint32_t unk_field_1;
    uint8_t unk_field_2;
};

TargetObject* BSScript_UnlinkedTypes_ObjVariable_ctor_void(TargetObject* self) {
    BSFixedString_ctor_void(self);
    self->unk_field_1 = 0;
    self->unk_field_2 = 0;
    return self;
}
}   // namespace ns_BSScript_UnlinkedTypes_ObjVariable_ctor_void

// @f4 0x14272a140
namespace ns_BSScript_UnlinkedTypes_Property_ctor {
struct InternedName
{
    const void* entry;
};

struct NamedRequest
{
    uint32_t type;
    InternedName name;
    void* source;
    void* target;
    InternedName sourceName;
    InternedName targetName;
    uint32_t flags;

    NamedRequest* BSScript_UnlinkedTypes_Property_ctor();
};

extern InternedName BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_void(InternedName* name);
void BSFixedString_ctor_char(InternedName* name, const char* text);
void BSFixedString_ctor_BSFixedString(InternedName* name, const InternedName& source);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

NamedRequest* NamedRequest::BSScript_UnlinkedTypes_Property_ctor()
{
    type = 3;
    BSFixedString_ctor_void(&name);
    source = 0;
    target = 0;
    BSFixedString_ctor_void(&sourceName);

    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    BSFixedString_ctor_BSFixedString(&targetName, BSFixedString_QEmptyString_empty);
    flags = 0;
    return this;
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_ctor

// @f4 0x14272a1d0
namespace ns_BSScript_UnlinkedTypes_PropertyGroupInfo_ctor {
// Scrap-heap block of the array below: the heap, its block and the block's size.  src: PDB 1.10.155
struct ScrapHeap;
// Array that allocates from the scrap heap.  src: PDB 1.10.155
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSFixedString_ctor_void(BSFixedString* self);
void BSTArrayBase_ctor(uint32_t* count);  // BSTArrayBase::BSTArrayBase

namespace BSScript {
namespace UnlinkedTypes {

// One named group of property descriptions of a compiled script; the loader fills the names and flags
// while reading the group's byte code.  src: PDB 1.10.155
struct PropertyGroupInfo {
    PropertyGroupInfo();

    BSFixedString sObjName;
    BSFixedString sGroupName;
    BSFixedString sDocString;
    uint32_t uiUserFlags;
    BSScrapArray<BSFixedString> PropertyNamesA;
};

// Starts empty: three empty names, no user flags, an unallocated, empty property-name array.
PropertyGroupInfo::PropertyGroupInfo()
{
    BSFixedString_ctor_void(&sObjName);
    BSFixedString_ctor_void(&sGroupName);
    BSFixedString_ctor_void(&sDocString);
    uiUserFlags = 0;
    PropertyNamesA.heap = 0;
    PropertyNamesA.data = 0;
    PropertyNamesA.capacity = 0;
    BSTArrayBase_ctor(&PropertyNamesA.size);
}

}  // namespace UnlinkedTypes
}  // namespace BSScript
}   // namespace ns_BSScript_UnlinkedTypes_PropertyGroupInfo_ctor

// @f4 0x14272a220
namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_ctor {
struct Object {
    char a[8];       // 00
    char b[8];       // 08
    void* first;     // 10
    void* second;    // 18
    uint32_t count;  // 20
    char pad24[4];
    char array[8];   // 28
};
void BSFixedString_ctor_void(void* member);
void BSTArrayBase_ctor(void* member);

// Constructs the object: both names, the cleared fields at +0x10, then the array at +0x28.
Object* BSScript_UnlinkedTypes_StructOrderInfo_ctor(Object* object)
{
    BSFixedString_ctor_void(object->a);
    BSFixedString_ctor_void(object->b);
    object->first = 0;
    object->second = 0;
    object->count = 0;
    BSTArrayBase_ctor(object->array);
    return object;
}
}   // namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_ctor

// @f4 0x14272a320
namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader

// @f4 0x14272a3c0
namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_2 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Property(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_2(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Property(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_2

// @f4 0x14272a460
namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_3 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSScriptCompiledScriptLoader(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_3(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSScriptCompiledScriptLoader(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_3

// @f4 0x14272a500
namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_4 {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Function(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_4(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Function(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_4

// @f4 0x14272a5a0
namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_5 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(void* string);
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable(MapEntry* entry, uint64_t* value);

void BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_5(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_5

// @f4 0x14272a660
namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_6 {
struct ScrapHeap;
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* ptr);
extern void BSFixedString_dtor(BSFixedString* str);

namespace BSScript {
namespace ByteCode {

struct Argument {
    enum Type : uint32_t {
        kNone = 0,
        kString = 1,
        kIdentifier = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5,
        kLocal = 6,
        kNull = 7,
        kVarName = 8
    };

    Type type;
    char valueBuffer[8];

    void Destroy() {
        switch (type) {
        case kString:
        case kIdentifier:
        case kVarName:
            BSFixedString_dtor(reinterpret_cast<BSFixedString*>(valueBuffer));
            break;
        default:
            break;
        }
    }
};

}
}

struct ScatterEntry {
    BSFixedString key;
    BSScript::ByteCode::Argument value;
    ScatterEntry* next;
};

extern void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_ByteCode_Argument(const BSFixedString& key, const BSScript::ByteCode::Argument& value);

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    ScrapHeap* heap;
    ScatterEntry* table;

    void BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_6();
};

void ScatterTable::BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_6()
{
    ScatterEntry* entries = table;
    if (entries) {
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entries->next) {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_ByteCode_Argument(entries->key, entries->value);
                entries->next = 0;
                entries->value.Destroy();
                BSFixedString_dtor(&entries->key);
            }
            ++entries;
        }
        ScrapHeap_Deallocate(heap, table);
        capacity = 0;
        freeCount = 0;
        table = 0;
        lastFree = 0;
    } else {
        capacity = 0;
        freeCount = 0;
        lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BSScriptCompiledScriptLoader_6

// @f4 0x14272a780
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptCompiledScriptLoader {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableDefaultKVStorage_dtor_BSScriptCompiledScriptLoader(Object* obj)
{
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptCompiledScriptLoader

// @f4 0x14272a7a0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptCompiledScriptLoader_2 {
struct Object {
    char name[8];     // 00
    uint32_t kind;    // 08
    char text[8];     // 0C
};
void BSFixedString_dtor(void* member);

// Releases the text at +0xc for kinds 1, 2 and 8, then the name.
void BSTScatterTableDefaultKVStorage_dtor_BSScriptCompiledScriptLoader_2(Object* object)
{
    uint32_t kind = object->kind;
    if (kind - 1 <= 1 || kind == 8) {
        BSFixedString_dtor(object->text);
    }
    BSFixedString_dtor(object);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BSScriptCompiledScriptLoader_2

// @f4 0x14272a810
namespace ns_BSTScatterTableEntry_dtor_BSScriptCompiledScriptLoader {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableEntry_dtor_BSScriptCompiledScriptLoader(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptCompiledScriptLoader

// @f4 0x14272a840
namespace ns_BSTScatterTableEntry_dtor_BSScriptCompiledScriptLoader_2 {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSTScatterTableEntry_dtor_BSScriptCompiledScriptLoader_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 8);
    uint32_t t = v - 1;
    if (t <= 1 || v == 8) {
        BSFixedString_dtor(p + 0xC);
    }
    BSFixedString_dtor(p);
}
}   // namespace ns_BSTScatterTableEntry_dtor_BSScriptCompiledScriptLoader_2

// @f4 0x14272a9a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_dtor

// @f4 0x14272a9c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_dtor

// @f4 0x14272a9e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_dtor

// @f4 0x14272aa00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_dtor

// @f4 0x14272aa20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_dtor

// @f4 0x14272aa40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_48fabceb_dtor

// @f4 0x14272aa60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_495adafd_dtor

// @f4 0x14272aa80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_dtor

// @f4 0x14272aaa0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_dtor

// @f4 0x14272aac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_dtor

// @f4 0x14272aae0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_dtor

// @f4 0x14272ab00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_dtor

// @f4 0x14272ab20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_dtor

// @f4 0x14272ab40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_dtor

// @f4 0x14272ab60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ebb8ff6_dtor

// @f4 0x14272ab80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_dtor

// @f4 0x14272aba0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_dtor

// @f4 0x14272abc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_dtor

// @f4 0x14272abe0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_dtor

// @f4 0x14272ac00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_dtor

// @f4 0x14272ac20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_dtor

// @f4 0x14272ac40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_dtor

// @f4 0x14272ac60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_dtor {
extern void BSFixedString_dtor(void* member);
extern void BSScript_ICachedErrorMessage_dtor(void* object);

// src: reasoned name (no symbol known)
void BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_dtor(char* object)
{
    BSFixedString_dtor(object + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_dtor

// @f4 0x14272ac80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_dtor

// @f4 0x14272ace0
namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct ScrapArray : BSScrapArrayAllocator {
    BSTArrayBase entries;

    ~ScrapArray() throw()
    {
        if (data) {
            Deallocate();
            entries.size = 0;
        }
        BSTArrayBase_dtor(&entries);
    }
};

struct Record {
    char pad00[8];
    BSFixedString first;                // 0x08
    BSFixedString second;               // 0x10
    BSFixedString third;                // 0x18
    ScrapArray values;        // 0x20

    ~Record() throw();
};

// src: destructor of a record of three names and a scrap array
Record::~Record() throw() {}

void BSScript_UnlinkedTypes_FunctionDebugInfo_dtor(Record* self) throw()
{
    self->~Record();
}
}   // namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_dtor

// @f4 0x14272ad70
namespace ns_BSScript_UnlinkedTypes_Property_dtor {
struct Object {
    char pad00[8];
    char a[0x18];  // 08
    char b[8];     // 20
    char c[8];     // 28
};
void BSScript_UnlinkedTypes_Property_Clear(Object* object);
void BSFixedString_dtor(void* member);

// Tears down the object: BSScript_UnlinkedTypes_Property_Clear, then its strings at +0x28, +0x20 and +8.
void BSScript_UnlinkedTypes_Property_dtor(Object* object)
{
    BSScript_UnlinkedTypes_Property_Clear(object);
    BSFixedString_dtor(object->c);
    BSFixedString_dtor(object->b);
    BSFixedString_dtor(object->a);
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_dtor

// @f4 0x14272ae30
namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_dtor {
// Destructor of a record with two names and a scrap-allocated array of names (class name unknown): destroys the
// array's strings, frees its block, then the two names.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

// src: RTTI (BSScrapArrayAllocator)
class BSScrapArrayAllocator14272ae30
{
public:
    void BSScrapArrayAllocator_Deallocate() throw();   // Deallocate

    void* heap;          // 00
    void* data;          // 08
    uint32_t capacity;   // 10
};

void BSTArrayBase_dtor(BSTArrayBase* base) throw();   // ~BSTArrayBase

struct NameScrapArray
{
    ~NameScrapArray() throw()
    {
        BSFixedString* items = (BSFixedString*)allocator.data;
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items->~BSFixedString();
                ++items;
            }
            allocator.BSScrapArrayAllocator_Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator14272ae30 allocator;   // 00
    BSTArrayBase base;                          // 18
};

struct NamedRecord
{
    ~NamedRecord();

    BSFixedString first;               // 00
    BSFixedString second;              // 08
    NameScrapArray names;     // 10
};

NamedRecord::~NamedRecord()
{
}
}   // namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_dtor

// @f4 0x14272aeb0
namespace ns_BSTScrapHashMap_operator_new_BSScriptCompiledScriptLoader {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSTScrapHashMap_operator_new_BSScriptCompiledScriptLoader(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate_u_int64_u_int64(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSTScrapHashMap_operator_new_BSScriptCompiledScriptLoader

// @f4 0x14272af20
namespace ns_BSScript_UnlinkedTypes_Function_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScript_UnlinkedTypes_Function_operator_new(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate_u_int64_u_int64(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_operator_new

// @f4 0x14272af90
namespace ns_BSScript_UnlinkedTypes_Property_operator_new {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* self);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, void* data, uint32_t size);

extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

extern "C" void* BSScript_UnlinkedTypes_Property_operator_new(void* self)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    void* result = ScrapHeap_Allocate_u_int64_u_int64(heap, (uint8_t*)self + 8, 8);
    if (result != nullptr) {
        *(void**)result = heap;
        result = (uint8_t*)result + 8;
    }
    return result;
}
}   // namespace ns_BSScript_UnlinkedTypes_Property_operator_new

// @f4 0x14272b020
namespace ns_BSTSmartPointer_operator_assign_BSScriptCompiledScriptLoader {
// BSTSmartPointer<BSScript::IStore,BSTSmartPointerIntrusiveRefCount>::operator= // src: PDB 1.10.155

struct IStore
{
    void* vtable;           // 0
    volatile long refCount; // 8
};

struct SmartPtr
{
    IStore* pPtr; // 0
};

typedef void(__fastcall* DestroyFn)(IStore*, __int64);

SmartPtr* BSTSmartPointer_operator_assign_BSScriptCompiledScriptLoader(SmartPtr* thisPtr, const SmartPtr* rhs)
{
    IStore* pPtr = rhs->pPtr;
    IStore* previous = thisPtr->pPtr;
    if (pPtr != previous)
    {
        if (pPtr != nullptr)
            _InterlockedIncrement(&pPtr->refCount);
        thisPtr->pPtr = pPtr;
        if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
            ((DestroyFn*)previous->vtable)[0](previous, 1);
    }
    return thisPtr;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptCompiledScriptLoader

// @f4 0x14272b180
namespace ns_BSContainer_HashMapDeleter_operator_call_BSFixedString_BSScript_UnlinkedTypes_Function {
void BSScript_UnlinkedTypes_Function_dtor(void* object);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object and frees its block (the heap pointer sits 8 bytes before it); answers 1.
uint32_t BSContainer_HashMapDeleter_operator_call_BSFixedString_BSScript_UnlinkedTypes_Function(void* a, void* b, char* object)
{
    if (object) {
        BSScript_UnlinkedTypes_Function_dtor(object);
        void** block = reinterpret_cast<void**>(object - 8);
        ScrapHeap_Deallocate(*block, block);
    }
    return 1;
}
}   // namespace ns_BSContainer_HashMapDeleter_operator_call_BSFixedString_BSScript_UnlinkedTypes_Function

// @f4 0x14272b1c0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader {
struct MemoryManager;
struct RecordPayload
{
    uint32_t kind;
    uint32_t primaryValue;
    uint32_t secondaryValue;
};

struct OwnedRecord
{
    RecordPayload payload;
    void* owner;

    OwnedRecord* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader(uint32_t flags);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSFixedString_dtor(RecordPayload* record);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseRecordStorage(OwnedRecord* record)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, record, false);
}

OwnedRecord* OwnedRecord::BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader(uint32_t flags)
{
    owner = 0;
    BSFixedString_dtor(&payload);
    if (flags & 1)
        ReleaseRecordStorage(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader

// @f4 0x14272b220
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_2 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_2(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_2

// @f4 0x14272b280
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_3 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_3(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_3

// @f4 0x14272b2e0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_4(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSFixedString_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_4

// @f4 0x14272b340
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_5 {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-in for the member type; its destructor is BSFixedString_dtor.
class Part_BSFixedString_dtor
{
public:
    ~Part_BSFixedString_dtor() throw();

    void* data;
};

class Holder
{
public:
    static void operator delete(void* memory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    ~Holder() throw() { tail = 0; }

    void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_5(uint32_t flags);

    Part_BSFixedString_dtor first;    // 0x00
    Part_BSFixedString_dtor second;   // 0x08
    void* pad10;
    void* tail;                  // 0x18
};

void* Holder::BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_5(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_5

// @f4 0x14272b3b0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
    unsigned char mc; // +0xc
    uint8_t padd[0xb];
    void* m18; // +0x18
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSFixedString_dtor(void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_6(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    if (((unsigned int)(apArg1->m8 - 1)) <= 1 || apArg1->m8 == 8)
    {
        BSFixedString_dtor(&apArg1->mc);
    }
    BSFixedString_dtor(apArg1);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScriptCompiledScriptLoader_6

// @f4 0x14272b430
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_0ea3f818 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_0ea3f818* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_0ea3f818* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_0ea3f818* CachedErrorMessageImpl_0ea3f818::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader

// @f4 0x14272b4a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_17f62e19 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_17f62e19* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_17f62e19* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_17f62e19* CachedErrorMessageImpl_17f62e19::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_2

// @f4 0x14272b510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_3 {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_23f831893d8eb6d1de2c3f97c98ebf21>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_23f83189 : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_23f83189* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_23f83189...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_23f83189* CachedErrorMessageImpl_23f83189::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_23f83189::~CachedErrorMessageImpl_23f83189();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_3

// @f4 0x14272b580
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2581fa4f {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2581fa4f* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2581fa4f* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2581fa4f* CachedErrorMessageImpl_2581fa4f::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_4

// @f4 0x14272b5f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_5 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2f1b5f21 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2f1b5f21* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2f1b5f21* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2f1b5f21* CachedErrorMessageImpl_2f1b5f21::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_5

// @f4 0x14272b660
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_6 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_48fabceb {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_48fabceb* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_48fabceb* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_48fabceb* CachedErrorMessageImpl_48fabceb::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_6

// @f4 0x14272b6d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_7 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_495adafd {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_495adafd* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_495adafd* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_495adafd* CachedErrorMessageImpl_495adafd::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_7

// @f4 0x14272b740
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_8 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4d2c9b90 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4d2c9b90* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4d2c9b90* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4d2c9b90* CachedErrorMessageImpl_4d2c9b90::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_8

// @f4 0x14272b7b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_9 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_53122849 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_53122849* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_53122849* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_53122849* CachedErrorMessageImpl_53122849::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_9

// @f4 0x14272b820
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_10 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_67b458e3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_67b458e3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_67b458e3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_67b458e3* CachedErrorMessageImpl_67b458e3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_10

// @f4 0x14272b890
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_11 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_6d057e03 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_6d057e03* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_6d057e03* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_6d057e03* CachedErrorMessageImpl_6d057e03::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_11

// @f4 0x14272b900
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_12 {
struct MemoryManager;
struct ResourceRecord;
struct FixedString
{
    const char* entry;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);
void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(ResourceRecord* record);

struct ResourceRecord
{
    void* dispatch;
    void* owner;
    FixedString name;

    ResourceRecord* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader(uint32_t flags);
};

ResourceRecord* ResourceRecord::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader(uint32_t flags)
{
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_12

// @f4 0x14272b970
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_13 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_71bc88c4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_71bc88c4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_71bc88c4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_71bc88c4* CachedErrorMessageImpl_71bc88c4::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_13

// @f4 0x14272b9e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_14 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_73eb13ee {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_73eb13ee* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_73eb13ee* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_73eb13ee* CachedErrorMessageImpl_73eb13ee::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_14

// @f4 0x14272ba50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_15 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7ebb8ff6 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7ebb8ff6* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7ebb8ff6* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7ebb8ff6* CachedErrorMessageImpl_7ebb8ff6::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_15

// @f4 0x14272bac0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_16 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_8e0f4ac9 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_8e0f4ac9* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_8e0f4ac9* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_8e0f4ac9* CachedErrorMessageImpl_8e0f4ac9::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_16

// @f4 0x14272bb30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_17 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_ad73c806 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_ad73c806* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_ad73c806* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_ad73c806* CachedErrorMessageImpl_ad73c806::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_17

// @f4 0x14272bba0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_18 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b541d196 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b541d196* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b541d196* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b541d196* CachedErrorMessageImpl_b541d196::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_18

// @f4 0x14272bc10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_19 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c5582e3d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c5582e3d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c5582e3d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c5582e3d* CachedErrorMessageImpl_c5582e3d::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_19

// @f4 0x14272bc80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_20 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_c7ee88db {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_c7ee88db* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_c7ee88db* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_c7ee88db* CachedErrorMessageImpl_c7ee88db::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_20

// @f4 0x14272bcf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_21 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_de202769 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_de202769* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_de202769* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_de202769* CachedErrorMessageImpl_de202769::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_21

// @f4 0x14272bd60
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_22 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_eb086da3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_eb086da3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_eb086da3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_eb086da3* CachedErrorMessageImpl_eb086da3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_22

// @f4 0x14272bdd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_23 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_eca80361 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_eca80361* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_eca80361* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_eca80361* CachedErrorMessageImpl_eca80361::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_23

// @f4 0x14272be40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_24 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_f393b1d3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_f393b1d3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_f393b1d3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_f393b1d3* CachedErrorMessageImpl_f393b1d3::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptCompiledScriptLoader_24

// @f4 0x14272beb0
namespace ns_BSScript_CompiledScriptLoader_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSScript_CompiledScriptLoader_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSScript_CompiledScriptLoader_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_CompiledScriptLoader_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_CompiledScriptLoader_scalar_deleting_dtor

// @f4 0x14272bf10
namespace ns_BSScript_UnlinkedTypes_Function_scalar_deleting_dtor {
void BSScript_UnlinkedTypes_Function_dtor(void* object);
void ScrapHeap_Deallocate(void* heap, void* block);

// Destroys the object (BSScript_UnlinkedTypes_Function_dtor), freeing its block (header 8 bytes before it) when flags bit 0 is set.
void* BSScript_UnlinkedTypes_Function_scalar_deleting_dtor(char* object, uint32_t flags)
{
    BSScript_UnlinkedTypes_Function_dtor(object);
    if ((flags & 1) && object) {
        ScrapHeap_Deallocate(*reinterpret_cast<void**>(object - 8), object - 8);
    }
    return object;
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_scalar_deleting_dtor

// @f4 0x14272bf60
namespace ns_BSTArray_Add_BSScript_UnlinkedTypes_FunctionDebugInfo {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_BSScript_UnlinkedTypes_FunctionDebugInfo(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScript_UnlinkedTypes_FunctionDebugInfo

// @f4 0x14272bfc0
namespace ns_BSTArray_Add_BSScript_UnlinkedTypes_PropertyGroupInfo {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_BSScript_UnlinkedTypes_PropertyGroupInfo(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScript_UnlinkedTypes_PropertyGroupInfo

// @f4 0x14272c020
namespace ns_BSTArray_Add_BSScript_UnlinkedTypes_StructOrderInfo {
struct ScrapArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Appends a pointer-sized element to a scrap-allocated array and returns its index.
uint32_t BSTArray_Add_BSScript_UnlinkedTypes_StructOrderInfo(ScrapArray* array, void** element)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xFFFFFFFF) {
        void** slot = &static_cast<void**>(array->allocator.data)[index];
        if (slot) {
            *slot = *element;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_BSScript_UnlinkedTypes_StructOrderInfo

// @f4 0x14272c080
namespace ns_BSTArray_AddUninitialized_BSScriptCompiledScriptLoader {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_BSScriptCompiledScriptLoader();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_BSScriptCompiledScriptLoader()
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptCompiledScriptLoader

// @f4 0x14272c0c0
namespace ns_BSTArray_AddUninitialized_BSScriptCompiledScriptLoader_2 {
struct BSScript_UnlinkedTypes_PropertyGroupInfo;  // BSScript::UnlinkedTypes::PropertyGroupInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::PropertyGroupInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_PropertyGroupInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_PropertyGroupInfo*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptCompiledScriptLoader_2

// @f4 0x14272c100
namespace ns_BSTArray_AddUninitialized_BSScriptCompiledScriptLoader_3 {
struct BSScript_UnlinkedTypes_StructOrderInfo;  // BSScript::UnlinkedTypes::StructOrderInfo
class ScrapHeap;

// BSTArray<BSScript::UnlinkedTypes::StructOrderInfo*, BSScrapArrayAllocator>
struct BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_UnlinkedTypes_StructOrderInfoPtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSScript_UnlinkedTypes_StructOrderInfo*));
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptCompiledScriptLoader_3

// @f4 0x14272c320
namespace ns_BSTArray_Clear_BSScriptCompiledScriptLoader {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_BSScriptCompiledScriptLoader(bool enable);
};

void NiCamera::BSTArray_Clear_BSScriptCompiledScriptLoader(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSScriptCompiledScriptLoader

// @f4 0x14272c350
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader {
struct TargetObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
    uint8_t unknown009[7];
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* data);

void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader(TargetObject* object, void* value, void* data, uint8_t* source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, data);
    uint8_t byte = *source;
    object->unknown010 = value;
    object->unknown008 = byte;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader

// @f4 0x14272c390
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_2 {
// Stand-in for the object being set up: a link and a payload pointer after the two leading
// dwords.
struct ChainTarget
{
    uint32_t unk00;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

void BSFixedString_ctor_BSFixedString(ChainTarget* target, void* key);

// Stores the key, links the target and copies the value the caller points at.
void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_2(ChainTarget* target, void* payload, void* key, void** link)
{
    if (target == 0)
        return;
    BSFixedString_ctor_BSFixedString(target, key);
    target->unk08 = *link;
    target->unk10 = payload;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_2

// @f4 0x14272c530
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_7 {
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* a);
extern "C" void BSScript_ByteCode_Argument_ctor(void* self, void* a);

struct Cls {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* ptr18;
};

extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_7(Cls* self, void* a, void* b, void* c)
{
    if (self == nullptr) {
        return;
    }
    BSFixedString_ctor_BSFixedString(self, b);
    BSScript_ByteCode_Argument_ctor(&self->unk08, c);
    self->ptr18 = a;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptCompiledScriptLoader_7

// @f4 0x14272c640
namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptCompiledScriptLoader {
struct Object {
    uint8_t pad0[0x8];
    uintptr_t vtable;
    uint8_t pad10[0x8];
    uintptr_t field18;
};

void BSFixedString_dtor(Object* obj);

void BSTScatterTableKernel_DestructEntry_BSScriptCompiledScriptLoader(Object* obj)
{
    obj->field18 = 0;
    BSFixedString_dtor(reinterpret_cast<Object*>(reinterpret_cast<uintptr_t>(obj) + 8));
    BSFixedString_dtor(obj);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptCompiledScriptLoader

// @f4 0x14272c670
namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptCompiledScriptLoader_2 {
extern "C" void BSFixedString_dtor(void* self);

extern "C" void BSTScatterTableKernel_DestructEntry_BSScriptCompiledScriptLoader_2(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    *reinterpret_cast<uint64_t*>(p + 0x18) = 0;
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 8);
    uint32_t t = v - 1;
    if (t <= 1 || v == 8) {
        BSFixedString_dtor(p + 0xC);
    }
    BSFixedString_dtor(p);
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_BSScriptCompiledScriptLoader_2

// @f4 0x14272c790
namespace ns_BSTHashMapBase_GetAt_BSScriptCompiledScriptLoader {
void BSFixedString_operator_assign_BSFixedString(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_BSScriptCompiledScriptLoader(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_operator_assign_BSFixedString(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptCompiledScriptLoader

// @f4 0x14272c7e0
namespace ns_BSTHashMapBase_GetAt_BSScriptCompiledScriptLoader_2 {
void BSFixedString_operator_assign_BSFixedString(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTHashMapBase_GetAt_BSScriptCompiledScriptLoader_2(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_operator_assign_BSFixedString(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptCompiledScriptLoader_2

// @f4 0x14272c830
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_5 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_5

// @f4 0x14272c890
namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_6 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptCompiledScriptLoader_6

// @f4 0x14272c8f0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader {
void BSFixedString_operator_assign_BSFixedString(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_operator_assign_BSFixedString(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader

// @f4 0x14272c930
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader_2 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader_2(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader_2

// @f4 0x14272c9d0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader_3 {
void BSFixedString_operator_assign_BSFixedString(void* source, void* target);

struct TargetData
{
    uint8_t unknown000[8];
    void* unknown008;
};

struct HandleData
{
    TargetData* target;
};

void BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader_3(void* object, HandleData* handle, void* source, void** result)
{
    if (handle->target != NULL)
    {
        BSFixedString_operator_assign_BSFixedString(source, handle->target);
        *result = handle->target->unknown008;
    }
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptCompiledScriptLoader_3

// @f4 0x14272ca10
namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSScript_UnlinkedTypes_Function {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashMap
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry* sentinel;
    uint64_t unk18;
    HashEntry* entries;
};

bool BSTScatterTableBase_GetAtImpl_BSFixedString_BSScript_UnlinkedTypes_Function(HashMap* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    HashEntry* found = nullptr;
    if (map->entries) {
        HashEntry* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSFixedString_BSScript_UnlinkedTypes_Function

// @f4 0x14272cab0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_u_int64_char(void*, int, const char*, int, int, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_u_int64_char(tmp, 0x400, "Version number is too new. Expected %u.%u or lower, found %u.%u", 3, 9, apArg1->m8->m0->m30, apArg1->m8->m0->m31);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_0ea3f818_GetErrorMsg

// @f4 0x14272cb80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_GetErrorMsg {
extern "C" void BSFixedString_ctor_char(void* a, void* b);
extern "C" void atexit_atonexit(void* a);
extern "C" void* BSFixedString_QString(void* a);
extern "C" int BSsprintf_char_u_int64_char(char* buf, uint64_t size, const char* fmt, ...);
extern "C" void BSFixedString_operator_shl(void* a, void* b);
extern "C" void BSFixedString_operator_assign_BSFixedString(void* a, void* b);
extern "C" uint32_t BSFixedString_QEmptyString_local_static_guard;
extern "C" void* BSFixedString_QEmptyString_empty;
extern "C" char string_2;
extern "C" char atexit_BSFixedString_QEmptyString_empty_address;

struct Cls {
    uint8_t unk00[8];
    void* unk08;
    void* unk10;
};

extern "C" void BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_GetErrorMsg(Cls* self, void* arg)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1U) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1U;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->unk10 == BSFixedString_QEmptyString_empty) {
        void* p = *static_cast<void**>(self->unk08);
        void* name = BSFixedString_QString(static_cast<uint8_t*>(p) + 0xC0);
        char buf[0x400];
        BSsprintf_char_u_int64_char(buf, 0x400, "Object \"%s\" must have at least the empty state", name);
        BSFixedString_operator_shl(&self->unk10, buf);
    }
    BSFixedString_operator_assign_BSFixedString(arg, &self->unk10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_17f62e19_GetErrorMsg

// @f4 0x14272cc40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_23f83189_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_23f83189_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_23f83189_GetErrorMsg

// @f4 0x14272ccc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct NameHolder {
    FixedString* name;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
    FixedString* GetMessage(FixedString* result);
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
const char* BSFixedString_QString(FixedString* string);
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
int FormatTextBuffer(char* buffer, unsigned __int64 size, const char* format, ...);

FixedString* CachedErrorMessage::GetMessage(FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        FixedString* nameString = holder->name;
        const char* functionName = BSFixedString_QString(nameString);
        FormatTextBuffer(buffer, 1024, "Native function\"%s\" cannot have locals", functionName);
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2581fa4f_GetErrorMsg

// @f4 0x14272cd70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3216[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_2f1b5f214f0a62905ff748180067474c>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_2f1b5f21...>; format "Cannot open store for class '%s', missing file?")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3216, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2f1b5f21_GetErrorMsg

// @f4 0x14272cf80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_4d2c9b90_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_4d2c9b90_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4d2c9b90_GetErrorMsg

// @f4 0x14272d000
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_53122849_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_53122849_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_53122849_GetErrorMsg

// @f4 0x14272d080
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg {
struct InternedName
{
    const char* entry;
};

struct NameSource;

extern InternedName BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(InternedName* name, const char* text);
InternedName& BSFixedString_operator_assign_BSFixedString(InternedName* name, const InternedName& source);
void lambda_67b458e3_operator_call(NameSource* source, InternedName& name);
int atexit_atonexit(void (*cleanup)());
void atexit_BSFixedString_QEmptyString_empty();

struct NamedObject
{
    const void* vtable;
    NameSource* source;
    InternedName name;

    InternedName& BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg(InternedName& output);
};

InternedName& NamedObject::BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg(InternedName& output)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }

    if (name.entry == BSFixedString_QEmptyString_empty.entry)
        lambda_67b458e3_operator_call(source, name);

    return BSFixedString_operator_assign_BSFixedString(&output, name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_67b458e3_GetErrorMsg

// @f4 0x14272d100
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_GetErrorMsg {
// BSScript::Internal::CachedErrorMessageImpl<...>::GetErrorMsg  // src: PDB 1.10.155

extern const unsigned char string_2[];
extern unsigned __int64 BSFixedString_QEmptyString_empty;
extern unsigned BSFixedString_QEmptyString_local_static_guard;

extern "C" void BSFixedString_ctor_char(unsigned __int64* aDest, const char* apSrc);
extern "C" void BSFixedString_operator_assign_BSFixedString(unsigned __int64* aDest, const unsigned __int64* apSrc);
extern "C" void lambda_6d057e03_operator_call(void* apFunctor, unsigned __int64* apCached);
extern "C" void atexit_atonexit(void (*apFunc)());
extern "C" void atexit_BSFixedString_QEmptyString_empty();

struct CachedErrorMessageImpl {
  void* vtable;                  // 0x00
  void* functor;                 // 0x08
  unsigned __int64 cachedData;   // 0x10
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_GetErrorMsg(CachedErrorMessageImpl* apThis, unsigned __int64* arMessage)
{
  unsigned guard = BSFixedString_QEmptyString_local_static_guard;
  if ((guard & 1) == 0) {
    BSFixedString_QEmptyString_local_static_guard = guard | 1;
    BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, (const char*)string_2);
    atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
  }
  if (apThis->cachedData == BSFixedString_QEmptyString_empty) {
    lambda_6d057e03_operator_call(apThis->functor, &apThis->cachedData);
  }
  BSFixedString_operator_assign_BSFixedString(arMessage, &apThis->cachedData);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d057e03_GetErrorMsg

// @f4 0x14272d180
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_6d40ed7e_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_6d40ed7e_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6d40ed7e_GetErrorMsg

// @f4 0x14272d200
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_71bc88c4_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_71bc88c4_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71bc88c4_GetErrorMsg

// @f4 0x14272d280
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_73eb13ee_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_73eb13ee_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_73eb13ee_GetErrorMsg

// @f4 0x14272d3b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0x30];
    unsigned char m30; // +0x30
    unsigned char m31; // +0x31
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_u_int64_char(void*, int, const char*, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_u_int64_char(tmp, 0x400, "Version number is too old. Expected 3.0 or higher, found %u.%u", apArg1->m8->m0->m30, apArg1->m8->m0->m31);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8e0f4ac9_GetErrorMsg

// @f4 0x14272d460
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_ad73c806_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_ad73c806_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ad73c806_GetErrorMsg

// @f4 0x14272d4e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_u_int64_char(void*, int, const char*, void*);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* BSFixedString_QString(void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)BSFixedString_QEmptyString_empty)
        {
            void* result3 = BSFixedString_QString(&apArg1->m8->m0->mc0);
            BSsprintf_char_u_int64_char(tmp, 0x400, "Duplicate empty state in object \"%s\"", result3);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b541d196_GetErrorMsg

// @f4 0x14272d5a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_GetErrorMsg {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    Object2* m8; // +0x8
    void* m10; // +0x10
};

struct Object2
{
    Object3* m0; // +0x0
};

struct Object3
{
    unsigned short m0; // +0x0
};

extern int BSFixedString_QEmptyString_local_static_guard;
extern unsigned char string_2[];
extern void* BSFixedString_QEmptyString_empty;
void* BSsprintf_char_u_int64_char(void*, int, const char*, int, int);
void* BSFixedString_ctor_char(void*, void*);
void* BSFixedString_operator_shl(void*, void*);
void BSFixedString_operator_assign_BSFixedString(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedString_QEmptyString_empty();

void BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_GetErrorMsg(Object* apArg1, void* apArg2)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard = BSFixedString_QEmptyString_local_static_guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    {
        unsigned char tmp[1024];
        if ((void*)apArg1->m10 == (void*)BSFixedString_QEmptyString_empty)
        {
            BSsprintf_char_u_int64_char(tmp, 0x400, "Game ID number doesn't match. Expected 0x%Xh found 0x%Xh", 2, apArg1->m8->m0->m0);
            BSFixedString_operator_shl(&apArg1->m10, tmp);
        }
    }
    BSFixedString_operator_assign_BSFixedString(apArg2, &apArg1->m10);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c5582e3d_GetErrorMsg

// @f4 0x14272d650
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_c7ee88db_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_c7ee88db_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c7ee88db_GetErrorMsg

// @f4 0x14272d6d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_GetErrorMsg {
// BSFixedString: one pooled string pointer; equality compares the pointers.  src: symbol map (ctor/operator= names)
class BSFixedString {
public:
    BSFixedString(const char* string);
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();
    BSFixedString& operator=(const char* string);
    bool operator==(const BSFixedString& other) const { return data == other.data; }
    const char* data;
};

int FormatTextBuffer(char* buffer, size_t bufferSize, const char* format, ...);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];
extern const char string_3215[];

// Lazily formatted script error message, cached in a BSFixedString.  src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda_de202769c8cb78fbd5d5b701638899ab>
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    const uint64_t** capture;
    BSFixedString message;
};

// src: RTTI (virtual slot 1 of CachedErrorMessageImpl<lambda_de202769...>; format "Cannot load class '%s' without a store")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        FormatTextBuffer(buffer, 0x400, string_3215, **capture);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de202769_GetErrorMsg

// @f4 0x14272d780
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_eb086da3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_eb086da3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eb086da3_GetErrorMsg

// @f4 0x14272d800
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_eca80361_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_eca80361_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_eca80361_GetErrorMsg

// @f4 0x14272d880
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_f393b1d3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_f393b1d3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f393b1d3_GetErrorMsg

// @f4 0x14272d960
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader {
// BSTScatterTableEntry<BSFixedString, uchar>: one slot of the hash table.
struct BSFixedStringUcharEntry {
    void* key;
    uint8_t value;
    BSFixedStringUcharEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values uchar: the counts of a hash table.
struct BSFixedStringUcharEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringUcharEntry* GetNewEntry(BSFixedStringUcharEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringUcharEntry* BSFixedStringUcharEntryKernel::GetNewEntry(BSFixedStringUcharEntry* entries)
{
    BSFixedStringUcharEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader

// @f4 0x14272d9c0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_2 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::ObjStruct*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::ObjStruct*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* BSFixedStringBSScript_UnlinkedTypes_ObjStructEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_ObjStructEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_2

// @f4 0x14272da20
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_3 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Property*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Property*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* BSFixedStringBSScript_UnlinkedTypes_PropertyEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_PropertyEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_3

// @f4 0x14272da80
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_4 {
// BSTScatterTableEntry<BSFixedString, BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*>: one slot of the hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTScrapHashMap<BSFixedString,BSScript::UnlinkedTypes::Function*>*: the counts of a hash table.
struct BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries)
{
    BSFixedStringBSTScrapHashMapBSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_4

// @f4 0x14272dae0
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_5 {
// BSTScatterTableEntry<BSFixedString, BSScript::UnlinkedTypes::Function*>: one slot of the hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntry {
    void* key;
    void* value;
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSScript::UnlinkedTypes::Function*: the counts of a hash table.
struct BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* BSFixedStringBSScript_UnlinkedTypes_FunctionEntryKernel::GetNewEntry(BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entries)
{
    BSFixedStringBSScript_UnlinkedTypes_FunctionEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_5

// @f4 0x14272db40
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_6 {
struct HashSlot
{
    unsigned __int64 key;
    unsigned __int64 value;
    unsigned __int64 hash;
    void* occupied;
};

struct HashSlotPool
{
    unsigned int state;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeSearchIndex;
};

// src: reasoned name; scans backward through a power-of-two table for an unused slot.
HashSlot* AcquireUnusedHashSlot(HashSlotPool* pool, HashSlot* slots)
{
    HashSlot* result = 0;
    if (pool->freeCount) {
        unsigned int mask = pool->capacity - 1;
        do {
            pool->freeSearchIndex = (pool->freeSearchIndex - 1) & mask;
            HashSlot* candidate = &slots[pool->freeSearchIndex];
            if (!candidate->occupied)
                result = candidate;
        } while (!result);
        --pool->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_6

// @f4 0x14272db90
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_7 {
struct HashEntry
{
    char field_0[0x18];
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
};

// Finds an unused entry by scanning the table backwards from its free cursor; returns it, or null when none are free.
HashEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_7(HashTable* table, HashEntry* entries)
{
    HashEntry* found = 0;
    uint32_t count = table->freeCount;
    if (count != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeCursor = (table->freeCursor - 1) & mask;
            HashEntry* entry = &entries[table->freeCursor];
            if (!entry->next)
                found = entry;
        } while (!found);
        table->freeCount = count - 1;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_7

// @f4 0x14272dbe0
namespace ns_BSTScatterTableKernel_GetOccupied_BSScriptCompiledScriptLoader {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSScriptCompiledScriptLoader(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSScriptCompiledScriptLoader

// @f4 0x14272dc00
namespace ns_BSTScatterTableKernel_GetOccupied_BSScriptCompiledScriptLoader_2 {
// addr: 0x140cd2190
// src: reasoned name

struct Node {
    char pad[0x10];
    void* field10;
};

Node* BSTScatterTableKernel_GetOccupied_BSScriptCompiledScriptLoader_2(Node* cur, Node* end)
{
    auto keepGoing = [](Node* c, Node* e) {
        return c < e && c->field10 == nullptr;
    };
    while (keepGoing(cur, end))
        cur = (Node*)((char*)cur + 0x18);
    return cur;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BSScriptCompiledScriptLoader_2

// @f4 0x14272dc20
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader

// @f4 0x14272dc40
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_2 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_2(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_2

// @f4 0x14272dc60
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_3 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_3(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_3

// @f4 0x14272dc80
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_4 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_4(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_4

// @f4 0x14272dca0
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_5 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_5(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_5

// @f4 0x14272dcc0
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_6 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_6(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_6

// @f4 0x14272dce0
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_7 {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_7(void* rcx, uint64_t rdx, uint32_t r8) {
    uint32_t val = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(rcx) + 4);

    uint64_t mask = static_cast<uint64_t>(r8);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return rdx + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_7

// @f4 0x14272dd00
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_8 {
namespace BSScript
{
    struct ScatterBucketState
    {
        uint32_t reserved;
        uint32_t capacity;
    };

    struct ScatterBucket
    {
        unsigned char valueStorage[24];
        ScatterBucket* next;
    };

    // src: Reasoned from the capacity mask, entry size, and adjacent scatter-table lookup routines.
    ScatterBucket* GetBucketForHash(const ScatterBucketState& state, ScatterBucket* buckets, uint32_t hash)
    {
        const size_t mask = state.capacity - 1;
        return buckets + (mask & hash);
    }
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_8

// @f4 0x14272dd20
namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_9 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_8(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSScriptCompiledScriptLoader_9

// @f4 0x14272dd40
namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader {
// BSTScatterTableKernel<...> layout: uiSize at offset +4.  // src: PDB 1.10.155
struct ScatterTableKernel
{
    unsigned char reserved;
    unsigned int uiSize;
};

// BSTScatterTableKernel<...>::HashToIndex  // src: PDB 1.10.155
unsigned int BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader(ScatterTableKernel* kernel, unsigned int auiHashValue)
{
    return (kernel->uiSize - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader

// @f4 0x14272dd50
namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_2 {
uint32_t BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_2(const void *object, uint32_t mask) {
  const char *bytes = static_cast<const char *>(object);
  return (*reinterpret_cast<const uint32_t *>(bytes + 4) - 1) & mask;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_2

// @f4 0x14272dd60
namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_3 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_3(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_3

// @f4 0x14272dd70
namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_4 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_4(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_4

// @f4 0x14272dd80
namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_5 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_5(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_5

// @f4 0x14272dd90
namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_6 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_6(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_6

// @f4 0x14272dda0
namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_7 {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_7(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BSScriptCompiledScriptLoader_7

// @f4 0x14272ddb0
namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader {
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader(ArrayObject* obj, void** data)
{
    if (!data)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)data + 0x10);
    int count = obj->count;
    while (count--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader

// @f4 0x14272ddd0
namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_2 {
// BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_2: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_2(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_2(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_2

// @f4 0x14272ddf0
namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_3 {
// BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_3: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_3(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_3(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_3

// @f4 0x14272de10
namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_4 {
// BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_4: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_4(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_4(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_4

// @f4 0x14272de30
namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_5 {
// BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_5: clears the pointer at +0x10 of each of the table's entries in the given block.
// src: reasoned (name unknown)

struct Entry {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10
};
struct Table {
    uint32_t unk00;  // 00
    uint32_t count;  // 04

    void BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_5(Entry* a_entries);
};

void Table::BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_5(Entry* a_entries)
{
    if (a_entries) {
        for (uint32_t n = count; n; --n, ++a_entries) {
            a_entries->value = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_5

// @f4 0x14272de50
namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_6 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_6(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_6

// @f4 0x14272de70
namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_7 {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_7(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BSScriptCompiledScriptLoader_7

// @f4 0x14272de90
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjStruct

// @f4 0x14272dea0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Property {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Property()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Property

// @f4 0x14272deb0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScriptCompiledScriptLoader {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSScriptCompiledScriptLoader()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSScriptCompiledScriptLoader

// @f4 0x14272dec0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Function {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Function()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_Function

// @f4 0x14272ded0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_UnlinkedTypes_ObjVariable

// @f4 0x14272dee0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_ByteCode_Argument {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_ByteCode_Argument()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_ByteCode_Argument

// @f4 0x14272def0
namespace ns_BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader(void*);

void BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader

// @f4 0x14272df00
namespace ns_BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader_2(void*);

void BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader_2(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader_2(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader_2

// @f4 0x14272df10
namespace ns_BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader_3 {
class BSFixedString {
public:
    const char* QString() const;
    bool operator==(const BSFixedString& other) const { return entry == other.entry; }

private:
    const void* entry;
};
struct BSTObjectArenaScrapAlloc;

template <class Key>
class BSTScrapSet {
public:
    struct Entry;
};

template <class Object, class Allocator, unsigned int BlockSize>
class BSTObjectArena {
    struct Block;
    Block* blocks;
    Object* freeList;
};

template <class Key, class Value, class Entry, class Allocator, unsigned int BlockSize, unsigned int Flags>
class BSTBTreePolicy {
public:
    bool QContainsKeyImpl(const Key& key) const {
        if (root) {
            NoOpFunctor visit;
            return Search(root, key, visit);
        }
        return false;
    }

private:
    struct Node {
        Key keys[6];
        Node* children[7];
        unsigned int size;
    };

    struct NoOpFunctor {
        void operator()(const Node&, unsigned int) const {}
    };

    template <class Visitor>
    static bool Search(const Node* node, const Key& key, Visitor& visit) {
        do {
            const unsigned int size = node->size;
            unsigned int first = 0;
            unsigned int last = size;
            if (size) {
                do {
                    const unsigned int middle = (first + last) / 2;
                    if (key.QString() <= node->keys[middle].QString()) {
                        last = middle;
                    } else {
                        first = middle + 1;
                    }
                } while (first < last);
                if (last < size && node->keys[last] == key) {
                    visit(*node, last);
                    return true;
                }
            }
            node = node->children[last];
        } while (node);
        return false;
    }

    BSTObjectArena<Node, Allocator, BlockSize> arena;
    Node* root;
};

template <class Key, class Value, class Policy>
struct BSTHashMapTraits {
    typedef Key KeyType;
    typedef Policy PolicyType;
};

template <class Traits>
class BSTHashMapBase : public Traits::PolicyType {
public:
    bool QContainsKey(const typename Traits::KeyType& key) const;
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> ScrapSetPolicy;
typedef BSTHashMapTraits<BSFixedString, BSFixedString, ScrapSetPolicy> ScrapSetTraits;

// src: PC_PDB_2019 0x14272df10
template <>
bool BSTHashMapBase<ScrapSetTraits>::QContainsKey(const BSFixedString& key) const {
    return QContainsKeyImpl(key);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_BSScriptCompiledScriptLoader_3

// @f4 0x14272df30
namespace ns_BSTScatterTableKernel_QContainsKey_BSScriptCompiledScriptLoader {
struct HashEntry
{
    unsigned long long key;     // 00
    unsigned long long value;   // 08
    HashEntry* next;            // 10
};

struct HashTableHeader
{
    unsigned int pad00;         // 00
    unsigned int capacity;      // 04
    unsigned long long pad08;   // 08
    HashEntry* sentinel;        // 10
};

bool BSTScatterTableKernel_QContainsKey_BSScriptCompiledScriptLoader(HashTableHeader* table, HashEntry* entries, unsigned int hash, const unsigned long long* key)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry) {
                    break;
                }
            } while (entry != table->sentinel);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSScriptCompiledScriptLoader

// @f4 0x14272dfa0
namespace ns_BSTScatterTableKernel_QContainsKey_BSScriptCompiledScriptLoader_2 {
struct ResourceEntry {
    uint64_t key;
    void* value;
    ResourceEntry* next;
};

struct ResourceTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ResourceEntry* chainEnd;

    bool BSTScatterTableKernel_QContainsKey_BSScriptCompiledScriptLoader_2(ResourceEntry* buckets, uint32_t hash, const uint64_t& key) const;
};

bool ResourceTable::BSTScatterTableKernel_QContainsKey_BSScriptCompiledScriptLoader_2(ResourceEntry* buckets, uint32_t hash, const uint64_t& key) const
{
    ResourceEntry* found = 0;
    if (buckets) {
        ResourceEntry* entry = buckets + (static_cast<size_t>(capacity - 1) & hash);
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != chainEnd);
        }
    }
    return found ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_BSScriptCompiledScriptLoader_2

// @f4 0x14272e030
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader

// @f4 0x14272e0c0
namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader_2 {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ScatterEntry { uint64_t key; void* value; ScatterEntry* next; };

struct ScatterTable {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry* sentinel;
    uint8_t pad18[8];
    ScatterEntry* entries;

    __forceinline ScatterEntry* find(const uint64_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterTableContains(ScatterTable* table, const uint64_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_BSScriptCompiledScriptLoader_2

// @f4 0x14272e430
namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_5(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate_u_int64_u_int64(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_5(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader

// @f4 0x14272e500
namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_2 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_6(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_2(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate_u_int64_u_int64(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_6(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_2

// @f4 0x14272e5d0
namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_3 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_7(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_3(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate_u_int64_u_int64(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_7(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_3

// @f4 0x14272e6a0
namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_4 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_8(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_4(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate_u_int64_u_int64(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_8(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_4

// @f4 0x14272e770
namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_5 {
struct Entry {
    void* key;
    void* field_08;
    void* value;
};

struct Table {
    uint32_t field_00;
    uint32_t capacity;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, int flags);
extern Entry* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, size_t bytes, int alignment);
extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_9(Table* table, Entry* entries, uint32_t hash, Entry* entry);

// Grows a hash table's entry array and reinserts the old entries.
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_5(Table* table) {
    uint32_t oldCount = table->capacity;
    Entry* oldEntries = table->entries;
    uint32_t newCount = oldCount != 0 ? oldCount * 2 : 8;
    Entry* fresh = ScrapHeap_Allocate_u_int64_u_int64(table->allocator, newCount * sizeof(Entry), 16);
    table->capacity = newCount;
    table->field_08 = newCount;
    table->entries = fresh;
    table->field_0c = newCount;
    if (fresh != 0 && newCount != 0) {
        Entry* entry = fresh;
        uint32_t remaining = newCount;
        do {
            entry->value = 0;
            ++entry;
            --remaining;
        } while (remaining != 0);
    }
    if (oldEntries != 0) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCount;
        while (remaining != 0) {
            --remaining;
            if (entry->value != 0) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_9(table, table->entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(table->allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_5

// @f4 0x14272e840
namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6 {
struct ResourceAllocator;
struct ResourceEntry {
    uint64_t key;
    uint64_t resourceData[2];
    ResourceEntry* next;
};

ResourceEntry* ScrapHeap_Allocate_u_int64_u_int64(ResourceAllocator*, size_t bytes, uint32_t alignment);
void ScrapHeap_Deallocate(ResourceAllocator*, ResourceEntry*);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);

struct ResourceTable {
    uint32_t settings;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeSlotHint;
    ResourceEntry* endOfChain;
    ResourceAllocator* allocator;
    ResourceEntry* entries;

    bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_10(ResourceEntry* destination, uint32_t hash, const ResourceEntry* entry);
    void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6();
};

void ResourceTable::BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6()
{
    uint32_t oldCapacity = capacity;
    ResourceEntry* oldEntries = entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
    ResourceEntry* newEntries = ScrapHeap_Allocate_u_int64_u_int64(allocator, sizeof(ResourceEntry) * newCapacity, 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeSlotHint = newCapacity;

    if (newEntries && newCapacity) {
        ResourceEntry* entry = newEntries;
        uint32_t remaining = newCapacity;
        do {
            entry->next = 0;
            ++entry;
        } while (--remaining);
    }

    if (oldEntries) {
        ResourceEntry* entry = oldEntries;
        if (oldCapacity) {
            do {
                --oldCapacity;
                if (entry->next) {
                    uint32_t hash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                    BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_10(entries, hash, entry);
                }
                ++entry;
            } while (oldCapacity);
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6

// @f4 0x14272e910
namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7 {
struct HashEntry
{
    unsigned long long key;
    unsigned long long value[2];
    HashEntry* next;
};

void* ScrapHeap_Allocate_u_int64_u_int64(void* allocator, unsigned long long size, unsigned int alignment);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, unsigned long long key, unsigned int seed);

struct HashTable
{
    unsigned int pad0;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    unsigned long long pad10;
    void* allocator;
    HashEntry* entries;

    void BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_11(HashEntry* table, unsigned int hash, HashEntry* entry);
    void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7();
};

void HashTable::BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7()
{
    unsigned int oldCapacity = capacity;
    HashEntry* oldEntries = entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    HashEntry* newEntries = (HashEntry*)ScrapHeap_Allocate_u_int64_u_int64(allocator, (unsigned long long)newCapacity * sizeof(HashEntry), 16);
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries) {
        for (unsigned int i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }

    if (oldEntries) {
        HashEntry* entry = oldEntries;
        while (oldCapacity) {
            --oldCapacity;
            if (entry->next) {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_11(entries, hash, entry);
            }
            ++entry;
        }
        ScrapHeap_Deallocate(allocator, oldEntries);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7

// @f4 0x14272eaa0
namespace ns_BSTArray_SetAllocSize_BSScriptCompiledScriptLoader {
// Allocator that keeps its items in the scrap heap's block.
class BSScrapArrayAllocator {
public:
    void* heap;
    void** entries;
    uint32_t capacity;
};

// A BSTArray of pointer-sized items on the scrap allocator: the allocator followed by the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

// Grows the block so it can hold the requested number of items and returns whether it could.
extern "C" bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* allocator,
                              uint32_t capacity, uint32_t requested, uint32_t itemSize);

// Reserves room for the requested number of items, growing the block when it is too small.
bool BSTArray_SetAllocSize_BSScriptCompiledScriptLoader(ScrapPointerArray* array, uint32_t requested)
{
    uint32_t capacity = array->allocator.capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(&array->allocator);
    return BSTArrayBase_SetAllocSize(&array->base, &allocator, capacity, requested, sizeof(void*));
}
}   // namespace ns_BSTArray_SetAllocSize_BSScriptCompiledScriptLoader

// @f4 0x14272eae0
namespace ns_BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_2 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_2

// @f4 0x14272eb20
namespace ns_BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_3 {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_3(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_3(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_SetAllocSize_BSScriptCompiledScriptLoader_3

// @f4 0x14272eba0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_5 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_5(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_5

// @f4 0x14272ecf0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_6 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_6(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_6

// @f4 0x14272ee40
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_7 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_3(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_7(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_3(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_7

// @f4 0x14272ef90
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_8 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_4(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_8(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_4(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_8

// @f4 0x14272f0e0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_9 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_5(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_9(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptCompiledScriptLoader_5(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_9

// @f4 0x14272f230
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_10 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_10(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_10

// @f4 0x14272f3d0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_11 {
struct SetEntry
{
    uint64_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_11(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_11

// @f4 0x14272f5a0
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjStruct {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	ScatterEntry* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_2();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjStruct(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjStruct(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_2();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjStruct

// @f4 0x14272f640
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_Property {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	ScatterEntry* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_2(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_3();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_Property(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_Property(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_2(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_3();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_Property

// @f4 0x14272f6e0
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjVariable {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);

// One entry of the scatter table as far as this function needs it: the key and the next entry of the chain.
struct ScatterEntry
{
	unsigned __int64 m_key;           // 00
	ScatterEntry* m_next;   // 08
};

// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_3(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjVariable(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjVariable(const unsigned __int64& a_key, void* a_value)
{
	unsigned int hash = HashKey(a_key);
	bool inserted;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_BSScriptCompiledScriptLoader_3(m_entries, hash, a_key, a_value, &inserted)) == 0)
		BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_6();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_BSFixedString_BSScript_UnlinkedTypes_ObjVariable

// @f4 0x14272f780
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_u_char {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_u_char(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_u_char

// @f4 0x14272f810
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_5 {
struct Entry;
struct Resource;

struct ResourceTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(ResourceTable* table, Entry* entries, uint32_t hash,
    const char* const& key, Resource* resource, bool* inserted);
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_4(ResourceTable* table);

void BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_5(ResourceTable* table, const char* const& key, Resource* resource)
{
    uint32_t hashOutput;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashOutput, key, 0);
    const uint32_t hash = hashOutput;
    bool inserted;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_2(table, table->entries, hash, key, resource, &inserted))
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_4(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptCompiledScriptLoader_5

// @f4 0x14272f8a0
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_UnlinkedTypes_Function {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_5(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_UnlinkedTypes_Function(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_3(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_5(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_UnlinkedTypes_Function

// @f4 0x14272f930
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ByteCode_Argument {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_4(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ByteCode_Argument(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptCompiledScriptLoader_4(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BSScriptCompiledScriptLoader_7(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_BSScript_ByteCode_Argument

// @f4 0x14272ff20
namespace ns_BSScript_UnlinkedTypes_Function_Swap {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    unsigned char m11;
    uint8_t pad12[0x2];
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    void* m68;
    int m70;
    uint8_t pad74[0x4];
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    uint8_t pad94[0x4];
    int m98;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    unsigned char m10;
    unsigned char m11;
    uint8_t pad12[0x2];
    int m14;
    int m18;
    uint8_t pad1c[0x4];
    void* m20;
    void* m28;
    int m30;
    uint8_t pad34[0x4];
    int m38;
    uint8_t pad3c[0x4];
    void* m40;
    void* m48;
    int m50;
    uint8_t pad54[0x4];
    int m58;
    uint8_t pad5c[0x4];
    void* m60;
    void* m68;
    int m70;
    uint8_t pad74[0x4];
    int m78;
    uint8_t pad7c[0x4];
    void* m80;
    void* m88;
    int m90;
    uint8_t pad94[0x4];
    int m98;
    uint8_t pad9c[0x4];
    unsigned char ma0;
};

void BSFixedString_ctor_BSFixedString_2(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_BSFixedString_2(void*, void*);
void BSScript_UnlinkedTypes_InstructionStream_Swap(void*, void*);

void BSScript_UnlinkedTypes_Function_Swap(Object2* apArg1, Object* apArg2)
{
    {
        __int64 tmp;
        BSFixedString_ctor_BSFixedString_2(&tmp, apArg2);
        BSFixedString_operator_assign_BSFixedString_2(apArg2, apArg1);
        BSFixedString_operator_assign_BSFixedString_2(apArg1, &tmp);
        BSFixedString_dtor(&tmp);
        BSFixedString_ctor_BSFixedString_2(&tmp, &apArg2->m8);
        BSFixedString_operator_assign_BSFixedString_2(&apArg2->m8, &apArg1->m8);
        BSFixedString_operator_assign_BSFixedString_2(&apArg1->m8, &tmp);
        BSFixedString_dtor(&tmp);
    }
    int value = apArg2->m10;
    (&apArg2->m10)[0] = apArg1->m10;
    (&apArg1->m10)[0] = value;
    int value3 = apArg2->m11;
    (&apArg2->m11)[0] = apArg1->m11;
    (&apArg1->m11)[0] = value3;
    int value5 = apArg2->m14;
    (&apArg2->m14)[0] = apArg1->m14;
    (&apArg1->m14)[0] = value5;
    int value7 = apArg2->m18;
    (&apArg2->m18)[0] = apArg1->m18;
    (&apArg1->m18)[0] = value7;
    int value9 = apArg2->m38;
    (&apArg2->m38)[0] = apArg1->m38;
    (&apArg1->m38)[0] = value9;
    void* value11 = apArg2->m20;
    (&apArg2->m20)[0] = apArg1->m20;
    (&apArg1->m20)[0] = value11;
    void* value13 = apArg2->m28;
    (&apArg2->m28)[0] = apArg1->m28;
    (&apArg1->m28)[0] = value13;
    int value15 = apArg2->m30;
    (&apArg2->m30)[0] = apArg1->m30;
    (&apArg1->m30)[0] = value15;
    int value17 = apArg2->m58;
    (&apArg2->m58)[0] = apArg1->m58;
    (&apArg1->m58)[0] = value17;
    void* value19 = apArg2->m40;
    (&apArg2->m40)[0] = apArg1->m40;
    (&apArg1->m40)[0] = value19;
    void* value21 = apArg2->m48;
    (&apArg2->m48)[0] = apArg1->m48;
    (&apArg1->m48)[0] = value21;
    int value23 = apArg2->m50;
    (&apArg2->m50)[0] = apArg1->m50;
    (&apArg1->m50)[0] = value23;
    int value25 = apArg2->m78;
    (&apArg2->m78)[0] = apArg1->m78;
    (&apArg1->m78)[0] = value25;
    void* value27 = apArg2->m60;
    (&apArg2->m60)[0] = apArg1->m60;
    (&apArg1->m60)[0] = value27;
    void* value29 = apArg2->m68;
    (&apArg2->m68)[0] = apArg1->m68;
    (&apArg1->m68)[0] = value29;
    int value31 = apArg2->m70;
    (&apArg2->m70)[0] = apArg1->m70;
    (&apArg1->m70)[0] = value31;
    int value33 = apArg2->m98;
    (&apArg2->m98)[0] = apArg1->m98;
    (&apArg1->m98)[0] = value33;
    void* value35 = apArg2->m80;
    (&apArg2->m80)[0] = apArg1->m80;
    (&apArg1->m80)[0] = value35;
    void* value37 = (&apArg2->m88)[0];
    (&apArg2->m88)[0] = apArg1->m88;
    (&apArg1->m88)[0] = value37;
    int value39 = apArg2->m90;
    (&apArg2->m90)[0] = apArg1->m90;
    (&apArg1->m90)[0] = value39;
    BSScript_UnlinkedTypes_InstructionStream_Swap(&apArg1->ma0, &apArg2->ma0);
}
}   // namespace ns_BSScript_UnlinkedTypes_Function_Swap

// @f4 0x142730110
namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_Swap {
struct Object;
struct Object2;

struct Object
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
};

struct Object2
{
    int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    unsigned char m10; // +0x10
    uint8_t pad11[0x7];
    unsigned char m18; // +0x18
    uint8_t pad19[0x7];
    void* m20; // +0x20
    void* m28; // +0x28
    int m30; // +0x30
    uint8_t pad34[0x4];
    int m38; // +0x38
};

void BSFixedString_ctor_BSFixedString_2(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_BSFixedString_2(void*, void*);

void BSScript_UnlinkedTypes_FunctionDebugInfo_Swap(Object* apArg1, Object2* apArg2)
{
    __int64 tmp;
    int value = apArg2->m0;
    apArg2->m0 = apArg1->m0;
    apArg1->m0 = value;
    BSFixedString_ctor_BSFixedString_2(&tmp, &apArg2->m8);
    BSFixedString_operator_assign_BSFixedString_2(&apArg2->m8, &apArg1->m8);
    BSFixedString_operator_assign_BSFixedString_2(&apArg1->m8, &tmp);
    BSFixedString_dtor(&tmp);
    BSFixedString_ctor_BSFixedString_2(&tmp, &apArg2->m10);
    BSFixedString_operator_assign_BSFixedString_2(&apArg2->m10, &apArg1->m10);
    BSFixedString_operator_assign_BSFixedString_2(&apArg1->m10, &tmp);
    BSFixedString_dtor(&tmp);
    BSFixedString_ctor_BSFixedString_2(&tmp, &apArg2->m18);
    BSFixedString_operator_assign_BSFixedString_2(&apArg2->m18, &apArg1->m18);
    BSFixedString_operator_assign_BSFixedString_2(&apArg1->m18, &tmp);
    BSFixedString_dtor(&tmp);
    int value3 = apArg2->m38;
    apArg2->m38 = apArg1->m38;
    apArg1->m38 = value3;
    void* value5 = (&apArg2->m20)[0];
    (&apArg2->m20)[0] = (&apArg1->m20)[0];
    (&apArg1->m20)[0] = value5;
    void* value7 = apArg2->m28;
    apArg2->m28 = apArg1->m28;
    apArg1->m28 = value7;
    int value9 = apArg2->m30;
    apArg2->m30 = (&apArg1->m30)[0];
    int value10 = apArg1->m30;
    apArg1->m30 = value9;
}
}   // namespace ns_BSScript_UnlinkedTypes_FunctionDebugInfo_Swap

// @f4 0x142730330
namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_Swap {
// BSScript_UnlinkedTypes_StructOrderInfo_Swap: 198 bytes.
// Swap two engine records that own two pointer-sized handles plus several scalar fields.

extern "C" {
void* BSFixedString_ctor_BSFixedString_2(void* dst, void* src);
void* BSFixedString_operator_assign_BSFixedString_2(void* lhs, void* rhs);
void BSFixedString_dtor(void* holder);
}

struct SwapRecord {
    uint64_t handle0;
    uint64_t handle1;
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    uint32_t padding24;
    uint32_t field28;
};

template <class T>
static void swapValue(T& lhs, T& rhs)
{
    T saved = lhs;
    lhs = rhs;
    rhs = saved;
}

void BSScript_UnlinkedTypes_StructOrderInfo_Swap(SwapRecord* first, SwapRecord* second)
{
    uint64_t temporary;

    BSFixedString_ctor_BSFixedString_2(&temporary, &second->handle0);
    BSFixedString_operator_assign_BSFixedString_2(&second->handle0, &first->handle0);
    BSFixedString_operator_assign_BSFixedString_2(&first->handle0, &temporary);
    BSFixedString_dtor(&temporary);

    BSFixedString_ctor_BSFixedString_2(&temporary, &second->handle1);
    BSFixedString_operator_assign_BSFixedString_2(&second->handle1, &first->handle1);
    BSFixedString_operator_assign_BSFixedString_2(&first->handle1, &temporary);
    BSFixedString_dtor(&temporary);

    swapValue(second->field28, first->field28);
    swapValue(second->field10, first->field10);
    swapValue(second->field18, first->field18);
    swapValue(second->field20, first->field20);
}
}   // namespace ns_BSScript_UnlinkedTypes_StructOrderInfo_Swap

// @f4 0x142730630
namespace ns_BSScript_CompiledScriptLoader_VersionOlderThan {
struct Version
{
    char pad[0x30];
    uint8_t major;
    uint8_t minor;
};

bool BSScript_CompiledScriptLoader_VersionOlderThan(Version* self, uint8_t major, uint8_t minor)
{
    if (self->major < major || (self->major == major && self->minor < minor)) return true;
    return false;
}
}   // namespace ns_BSScript_CompiledScriptLoader_VersionOlderThan

// @f4 0x142b489a0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptCompiledScriptLoader, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader

// @f4 0x142b489d0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptCompiledScriptLoader[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptCompiledScriptLoader, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48a00
namespace ns_init_BSScript_sEmptyStatePrintableNameC {
class BSFixedString;

extern BSFixedString sEmptyStatePrintableNameC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sEmptyStatePrintableNameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sEmptyStatePrintableNameC()
{
    BSFixedString_ctor_char(&sEmptyStatePrintableNameC, "<empty state>");
    atexit_atonexit(atexit_BSScript_sEmptyStatePrintableNameC);
}
}   // namespace ns_init_BSScript_sEmptyStatePrintableNameC

// @f4 0x142b48a30
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptCompiledScriptLoader, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48a60
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptCompiledScriptLoader, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48a90
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader

// @f4 0x142b48ac0
namespace ns_init_BSScript_sUnknownComputerNameC {
class BSFixedString;

extern BSFixedString sUnknownComputerNameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sUnknownComputerNameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sUnknownComputerNameC()
{
    BSFixedString_ctor_char(&sUnknownComputerNameC_BSScriptCompiledScriptLoader, "<unknown computer>");
    atexit_atonexit(atexit_BSScript_sUnknownComputerNameC);
}
}   // namespace ns_init_BSScript_sUnknownComputerNameC

// @f4 0x142b48af0
namespace ns_init_BSScript_sUnknownFilenameC {
class BSFixedString;

extern BSFixedString sUnknownFilenameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sUnknownFilenameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sUnknownFilenameC()
{
    BSFixedString_ctor_char(&sUnknownFilenameC_BSScriptCompiledScriptLoader, "<unknown file>");
    atexit_atonexit(atexit_BSScript_sUnknownFilenameC);
}
}   // namespace ns_init_BSScript_sUnknownFilenameC

// @f4 0x142b48b20
namespace ns_init_BSScript_sUnknownUsernameC {
class BSFixedString;

extern BSFixedString sUnknownUsernameC_BSScriptCompiledScriptLoader;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_sUnknownUsernameC();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_sUnknownUsernameC()
{
    BSFixedString_ctor_char(&sUnknownUsernameC_BSScriptCompiledScriptLoader, "<unknown user>");
    atexit_atonexit(atexit_BSScript_sUnknownUsernameC);
}
}   // namespace ns_init_BSScript_sUnknownUsernameC

// @f4 0x142c07980
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptCompiledScriptLoader

// @f4 0x142c07990
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079a0
namespace ns_atexit_BSScript_sEmptyStatePrintableNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStatePrintableNameC;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sEmptyStatePrintableNameC() { BSFixedString_dtor(&sEmptyStatePrintableNameC); }
}   // namespace ns_atexit_BSScript_sEmptyStatePrintableNameC

// @f4 0x142c079b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sSelfVarNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sStateVarNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079d0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptCompiledScriptLoader

// @f4 0x142c079e0
namespace ns_atexit_BSScript_sUnknownComputerNameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownComputerNameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sUnknownComputerNameC() { BSFixedString_dtor(&sUnknownComputerNameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_sUnknownComputerNameC

// @f4 0x142c079f0
namespace ns_atexit_BSScript_sUnknownFilenameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownFilenameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sUnknownFilenameC() { BSFixedString_dtor(&sUnknownFilenameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_sUnknownFilenameC

// @f4 0x142c07a00
namespace ns_atexit_BSScript_sUnknownUsernameC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownUsernameC_BSScriptCompiledScriptLoader;
void BSFixedString_dtor(void *object);

void atexit_BSScript_sUnknownUsernameC() { BSFixedString_dtor(&sUnknownUsernameC_BSScriptCompiledScriptLoader); }
}   // namespace ns_atexit_BSScript_sUnknownUsernameC
