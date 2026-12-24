// Functions of bsscript/BSScriptInternalCodeTasklet in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "BSFixedString.h"
#include <utility>
#include <intrin.h>
#include "MemoryManager.h"

// @f4 0x142784e90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_GetErrorMsg {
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
void lambda_231cc2d7_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_231cc2d7_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_231cc2d7_GetErrorMsg

// @f4 0x142784f10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3332;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3332, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2694ca28_GetErrorMsg

// @f4 0x142784fc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, const FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void BSFixedString_operator_shl(FixedString* destination, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    FixedString message;

    FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg(FixedString* output);
};

FixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg(FixedString* output)
{
    if (message.text == EmptyMessage().text)
    {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*context)->formatter, "Cannot add values to an array with a negative or zero count", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }

    return BSFixedString_operator_assign_BSFixedString(output, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_2a657124_GetErrorMsg

// @f4 0x142785070
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3335;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3335, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_31d42345_GetErrorMsg

// @f4 0x142785120
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be greater than another")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Boolean values cannot be greater than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_37c06a68_GetErrorMsg

// @f4 0x1427851d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_GetErrorMsg {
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
void lambda_38168a79_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_38168a79_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_38168a79_GetErrorMsg

// @f4 0x142785250
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_GetErrorMsg {
extern const unsigned char string_2[];   // string data the shared empty name is built from
extern const char string_3331[];            // "Array remove count must be an integer"
extern unsigned BSFixedString_QEmptyString_local_static_guard;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString BSFixedString_QEmptyString_empty;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct ScriptTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	ScriptTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void BSFixedString_ctor_char(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void BSFixedString_operator_shl(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void BSFixedString_operator_assign_BSFixedString(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void atexit_atonexit(void (*apCallback)(void));                               // atexit
void atexit_BSFixedString_QEmptyString_empty();                                                       // dynamic atexit destructor for 'empty'

// CachedErrorMessageImpl<lambda>::GetErrorMsg // src: PDB 1.10.155
// Formats the array-remove error the first time it is asked and caches the text.
void BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_GetErrorMsg(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
		atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == BSFixedString_QEmptyString_empty._data)
		{
			BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(apError->Functor->__this->pStack, string_3331, 2, apOut, 0x400);
			BSFixedString_operator_shl(&apError->sCachedValue, apOut);
		}
	}

	return BSFixedString_operator_assign_BSFixedString(arMessage, &apError->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3961a85e_GetErrorMsg

// @f4 0x142785300
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_GetErrorMsg {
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
void lambda_3b3fc679_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_3b3fc679_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3b3fc679_GetErrorMsg

// @f4 0x142785380
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Struct values cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Struct values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3d8bdbfe_GetErrorMsg

// @f4 0x142785430
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3336;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3336, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3ec8a23c_GetErrorMsg

// @f4 0x1427854e0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_GetErrorMsg {
extern int BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char atexit_BSFixedString_QEmptyString_empty_address[];

void BSFixedString_ctor_char(BSFixedString* object, const char* text);
void BSFixedString_operator_shl(BSFixedString* object, const char* text);
BSFixedString& BSFixedString_operator_assign_BSFixedString(BSFixedString* destination, const BSFixedString* source);
void atexit_atonexit(void* destructor);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* formatter, const char* reason, int kind, char* buffer, int size);

struct MessageInner {
    char pad[0x10];
    void* formatter;
};

struct MessageOuter {
    MessageInner* inner;
};

struct CachedErrorMessage {
    void* vtable;
    MessageOuter* outer;
    BSFixedString cachedMessage;
};

BSFixedString& BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_GetErrorMsg(CachedErrorMessage* self, BSFixedString& out)
{
    int initialized = BSFixedString_QEmptyString_local_static_guard;
    if (!(initialized & 1)) {
        BSFixedString_QEmptyString_local_static_guard = initialized | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->cachedMessage.pData == BSFixedString_QEmptyString_empty.pData) {
        char buffer[0x400];
        MessageOuter* outer = self->outer;
        MessageInner* inner = outer->inner;
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(inner->formatter, "Struct variable name must be a string", 2, buffer, 0x400);
        BSFixedString_operator_shl(&self->cachedMessage, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(&out, &self->cachedMessage);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5442fb5b_GetErrorMsg

// @f4 0x142785590
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3342;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3342, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_55b0c554_GetErrorMsg

// @f4 0x142785640
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5752f5e0_GetErrorMsg

// @f4 0x1427856f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_GetErrorMsg {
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
void lambda_59e0bd90_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_59e0bd90_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_59e0bd90_GetErrorMsg

// @f4 0x142785770
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg {
struct InternedText;

struct FixedString
{
    const InternedText* text;
};

struct ErrorFormatter;
struct ScriptExecutionState;

struct ScriptErrorContext
{
    virtual ~ScriptErrorContext();
    ScriptExecutionState* state;
    ErrorFormatter* formatter;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, const FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(ErrorFormatter* formatter, const char* message, int32_t severity, char* buffer, uint32_t capacity);
void BSFixedString_operator_shl(FixedString* destination, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*cleanup)());

inline const FixedString& EmptyMessage()
{
    const uint32_t initialized = 1;
    if (!(BSFixedString_QEmptyString_local_static_guard & initialized))
    {
        BSFixedString_QEmptyString_local_static_guard |= initialized;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

struct CachedErrorMessage
{
    virtual ~CachedErrorMessage();
    ScriptErrorContext* const* context;
    FixedString message;

    FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg(FixedString* output);
};

FixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg(FixedString* output)
{
    if (message.text == EmptyMessage().text)
    {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*context)->formatter, "Arrays cannot be greater than another", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }

    return BSFixedString_operator_assign_BSFixedString(output, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_65e3ac93_GetErrorMsg

// @f4 0x142785820
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3321;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3321, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_6cc2429a_GetErrorMsg

// @f4 0x1427858d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array remove position must be an integer")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Array remove position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_713d9943_GetErrorMsg

// @f4 0x142785980
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Variable isn't an array and cannot be searched")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Variable isn't an array and cannot be searched", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_71627b81_GetErrorMsg

// @f4 0x142785a30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Boolean values cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Boolean values cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_732bf4c6_GetErrorMsg

// @f4 0x142785ae0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_GetErrorMsg {
extern const unsigned char string_2[];   // string data the shared empty name is built from
extern const char string_3318[];            // "Arrays cannot be greater than another"
extern unsigned BSFixedString_QEmptyString_local_static_guard;                // one-time-initialization guard of the shared empty name

// A script string: one handle to a reference-counted character buffer. // src: CommonLibF4
class BSFixedString
{
public:
	const char* _data;
};

extern BSFixedString BSFixedString_QEmptyString_empty;           // the shared empty script string

// The script call stack that holds the operands of the failed comparison. // src: PDB 1.10.155
class BSScriptStack;

// The tasklet the failing comparison ran in. // src: PDB 1.10.155
struct ScriptTasklet
{
	void* vfptr;                 // +0x00
	void* pad08;                 // +0x08
	BSScriptStack* pStack;       // +0x10 the tasklet's call stack
};

// The lambda the message template captured: it keeps the tasklet. // src: PDB 1.10.155
struct StackErrorReporter
{
	ScriptTasklet* __this;       // +0x00 the captured tasklet
};

// A script error message formatted on first use and cached afterwards. // src: PDB 1.10.155
struct CachedArrayErrorMessage
{
	void* vfptr;                 // +0x00 ICachedErrorMessage's vtable
	StackErrorReporter* Functor; // +0x08
	BSFixedString sCachedValue;  // +0x10
};

void BSFixedString_ctor_char(BSFixedString* apString, const unsigned char* apSource);  // BSFixedString::BSFixedString
void BSFixedString_operator_shl(BSFixedString* apString, const char* apText);            // BSFixedString::operator<<
void BSFixedString_operator_assign_BSFixedString(BSFixedString* apTarget, const BSFixedString* arSource); // BSFixedString::operator=
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(BSScriptStack* apStack, const char* apFormat, int aeSeverity,
	char* apBuffer, unsigned int auiBufferSize);                            // BSScript::FormatError
void atexit_atonexit(void (*apCallback)(void));                               // atexit
void atexit_BSFixedString_QEmptyString_empty();                                                       // dynamic atexit destructor for 'empty'

// CachedArrayErrorMessage::GetErrorMsg // src: PDB 1.10.155
// Formats "Arrays cannot be greater than another" the first time it is asked and caches the text.
void BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_GetErrorMsg(CachedArrayErrorMessage* apError, BSFixedString* arMessage)
{
	if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
	{
		BSFixedString_QEmptyString_local_static_guard |= 1;
		BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
		atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
	}

	{
		char apOut[1024];

		if (apError->sCachedValue._data == BSFixedString_QEmptyString_empty._data)
		{
			BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(apError->Functor->__this->pStack, string_3318, 2, apOut, 0x400);
			BSFixedString_operator_shl(&apError->sCachedValue, apOut);
		}
	}

	return BSFixedString_operator_assign_BSFixedString(arMessage, &apError->sCachedValue);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7aeb830e_GetErrorMsg

// @f4 0x142785b90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7b19da4d_GetErrorMsg

// @f4 0x142785c40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_GetErrorMsg {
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
void lambda_7ee7fcb4_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_7ee7fcb4_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7ee7fcb4_GetErrorMsg

// @f4 0x142785cc0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot set an object to a non-string state")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Cannot set an object to a non-string state", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_82350808_GetErrorMsg

// @f4 0x142785d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_GetErrorMsg {
extern int32_t BSFixedString_QEmptyString_local_static_guard;
extern void* BSFixedString_QEmptyString_empty;
extern char string_2;
extern char atexit_BSFixedString_QEmptyString_empty_address;
extern char string_3339;

extern void BSFixedString_ctor_char(void*, const char*);
extern void atexit_atonexit(void*);
extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void*, const char*, int, char*, int);
extern void BSFixedString_operator_shl(void*, const char*);
extern void BSFixedString_operator_assign_BSFixedString(void*, void*);

struct Str {
    void* ptr;
};

struct Node {
    char pad00[0x10];
    void* data;
};

struct Holder {
    Node* node;
};

struct Self {
    char pad00[8];
    Holder* holder;
    Str str;
};

struct Lambda {
    Str str;
};

void BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_GetErrorMsg(Self* self, Lambda* lambda)
{
    int32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if (!(guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (self->str.ptr == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        Node* node = self->holder->node;
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(node->data, &string_3339, 2, buffer, 0x400);
        BSFixedString_operator_shl(&self->str, buffer);
    }

    BSFixedString_operator_assign_BSFixedString(lambda, &self->str);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_87f131a2_GetErrorMsg

// @f4 0x142785e20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Arrays cannot be less than another")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Arrays cannot be less than another", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8862c08c_GetErrorMsg

// @f4 0x142785ed0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg {
struct FixedString { const char* value; };
struct ErrorDetails { void* context; void* source; void* arguments; };
struct ErrorSource { ErrorDetails* details; };
struct CachedErrorMessage
{
    void* dispatch;
    ErrorSource* source;
    FixedString message;

    FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg(FixedString* result);
};

extern FixedString BSFixedString_QEmptyString_empty;
extern int32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];
extern const char string_3327[];
void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void (*cleanup)());
void BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_shl(FixedString*, const char*);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString*, const FixedString*);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void*, const char*, uint32_t, char*, uint32_t);

FixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg(FixedString* result)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.value == BSFixedString_QEmptyString_empty.value)
    {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(source->details->arguments, string_3327, 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8f75d074_GetErrorMsg

// @f4 0x142785f80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array size must be an integer")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Array size must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_8faa52d4_GetErrorMsg

// @f4 0x142786030
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg {
struct StringEntry;
struct ErrorContext;

struct FixedString
{
    StringEntry* entry;
};

struct CachedErrorMessage
{
    const void* dispatch;
    ErrorContext* context;
    FixedString message;

    FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg(FixedString* output);
};

extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];

void BSFixedString_ctor_char(FixedString* string, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* output, const FixedString* source);
void lambda_9685fa74_operator_call(ErrorContext* context, FixedString* message);
int atexit_atonexit(void (*cleanup)());
void atexit_BSFixedString_QEmptyString_empty();

FixedString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg(FixedString* output)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.entry == BSFixedString_QEmptyString_empty.entry)
        lambda_9685fa74_operator_call(context, &message);
    return BSFixedString_operator_assign_BSFixedString(output, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_9685fa74_GetErrorMsg

// @f4 0x1427860b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Cannot compare non-identical types")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Cannot compare non-identical types", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_99f4dfdd_GetErrorMsg

// @f4 0x142786210
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_GetErrorMsg {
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
void lambda_aa90b4a2_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_aa90b4a2_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_aa90b4a2_GetErrorMsg

// @f4 0x142786340
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_GetErrorMsg {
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

struct ErrorMessageSource {
    void* unk00;
    void* unk08;
    void* translator;
};

extern void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* translator, const char* key, int flags, char* buffer, int bufferSize);
extern void BSFixedString_operator_assign_BSFixedString(BSFixedString* out, const BSFixedString* source);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty_address();
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern const char string_2[];

// Lazily translated error message, cached in a BSFixedString.  src: reasoned name (string literal below)
class CachedErrorMessage {
public:
    void GetMessage(BSFixedString* out);
    void* vtable;
    ErrorMessageSource** source;
    BSFixedString message;
};

// src: reasoned name ("Array insert position must be an integer")
void CachedErrorMessage::GetMessage(BSFixedString* out)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_QEmptyString_empty.BSFixedString::BSFixedString(string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (message == BSFixedString_QEmptyString_empty) {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*source)->translator, "Array insert position must be an integer", 2, buffer, 0x400);
        message = buffer;
    }
    BSFixedString_operator_assign_BSFixedString(out, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b223b0b0_GetErrorMsg

// @f4 0x1427863f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_GetErrorMsg {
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
void lambda_b27aa35e_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_b27aa35e_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b27aa35e_GetErrorMsg

// @f4 0x142786470
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg {
struct StringEntry;
struct ErrorFormatter;

struct ScriptString
{
    StringEntry* entry;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    ScriptString message;

    ScriptString* BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg(ScriptString* output);
};

extern ScriptString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];

void BSFixedString_ctor_char(ScriptString* string, const char* text);
void BSFixedString_operator_shl(ScriptString* string, const char* text);
ScriptString* BSFixedString_operator_assign_BSFixedString(ScriptString* output, const ScriptString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int atexit_atonexit(void (*callback)());
void atexit_BSFixedString_QEmptyString_empty();

ScriptString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg(ScriptString* output)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.entry == BSFixedString_QEmptyString_empty.entry)
    {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*context)->formatter, "Array start index must be an integer", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(output, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b32fc1ec_GetErrorMsg

// @f4 0x142786680
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_GetErrorMsg {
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
void lambda_be5583c8_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_be5583c8_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_be5583c8_GetErrorMsg

// @f4 0x142786700
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg {
struct StringEntry;
struct ErrorFormatter;

struct ScriptString
{
    StringEntry* entry;
};

struct ScriptErrorContext
{
    void* vtable;
    void* scriptState;
    ErrorFormatter* formatter;
};

struct CachedErrorMessage
{
    void* vtable;
    ScriptErrorContext** context;
    ScriptString message;

    ScriptString* BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg(ScriptString* output);
};

extern ScriptString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern const char string_2[];

void BSFixedString_ctor_char(ScriptString* string, const char* text);
void BSFixedString_operator_shl(ScriptString* string, const char* text);
ScriptString* BSFixedString_operator_assign_BSFixedString(ScriptString* output, const ScriptString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(ErrorFormatter* formatter, const char* format, int32_t severity,
                   char* buffer, uint32_t capacity);
int atexit_atonexit(void (*callback)());
void atexit_BSFixedString_QEmptyString_empty();

ScriptString* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg(ScriptString* output)
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1))
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (message.entry == BSFixedString_QEmptyString_empty.entry)
    {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int((*context)->formatter, "Type of element to find doesn't match array element type", 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(output, &message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c27e0645_GetErrorMsg

// @f4 0x1427867b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_GetErrorMsg {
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
void lambda_c78f3e46_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_c78f3e46_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c78f3e46_GetErrorMsg

// @f4 0x142786830
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3324;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3324, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_c940b58b_GetErrorMsg

// @f4 0x142786af0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_GetErrorMsg {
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
void lambda_dc3cd416_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_dc3cd416_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_dc3cd416_GetErrorMsg

// @f4 0x142786b70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3328;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3328, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_de09c78a_GetErrorMsg

// @f4 0x142786c20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_GetErrorMsg {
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
void lambda_df72233b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_df72233b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_df72233b_GetErrorMsg

// @f4 0x142786e00
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_GetErrorMsg {
// The interned string this unit builds and returns.  src: reasoned name (BSFixedString)
struct BSFixedString {
    const char* data;  // +0x00
};

// The reporter: the object that owns the diagnostic message.  src: reasoned name
struct ErrorContext {
    char pad00[0x08];
    void** provider;        // +0x08
    BSFixedString message;  // +0x10
};

// The "array element index must be an integer" text.  src: string in the executable
extern "C" char string_2[];

// The format text handed to the formatter.  src: string in the executable
extern "C" char string_3323[];

// The interned message the whole program shares, and the flag that guards its
// one-time construction.  src: reasoned name (function-local static)
extern "C" char* BSFixedString_QEmptyString_empty;
extern "C" int BSFixedString_QEmptyString_local_static_guard;

// The runtime's exit-handler table.  src: CRT
extern "C" char atexit_BSFixedString_QEmptyString_empty_address[];

// Constructs an interned string from text.  src: reasoned name
extern "C" void BSFixedString_ctor_char(void* self, const char* text);

// Registers the message's destructor with the runtime.  src: CRT
extern "C" int atexit_atonexit(void* table);

// Formats the detailed message for the offending element.  src: reasoned name
extern "C" void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* owner, const char* format, int argument, char* buffer, uint32_t size);

// Assigns text to an interned string.  src: reasoned name
extern "C" void BSFixedString_operator_shl(void* self, const char* text);

// Assigns one interned string to another.  src: reasoned name
extern "C" void BSFixedString_operator_assign_BSFixedString(void* dest, const void* source);

// Builds the "array element index must be an integer" diagnostic and hands the
// caller the message.  src: reasoned name
void BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_GetErrorMsg(ErrorContext* self, BSFixedString* out)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }

    if (self->message.data == BSFixedString_QEmptyString_empty)
    {
        char buffer[0x400];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(*reinterpret_cast<void**>(static_cast<char*>(*self->provider) + 0x10),
                      string_3323, 2, buffer, sizeof(buffer));
        BSFixedString_operator_shl(&self->message, buffer);
    }

    BSFixedString_operator_assign_BSFixedString(out, &self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e6f311dd_GetErrorMsg

// @f4 0x142786eb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct CachedErrorMessage {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3330;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds the cached error text on first use and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_GetErrorMsg(CachedErrorMessage* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3330, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_e70861b1_GetErrorMsg

// @f4 0x1427870c0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_GetErrorMsg {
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
void lambda_f096702f_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_f096702f_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_f096702f_GetErrorMsg

// @f4 0x1427872a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_GetErrorMsg {
struct FixedString {
    const char* data;
};

struct MessageContext {
    void* field_00;
    void* field_08;
    void* sink;
};

struct NameHolder {
    MessageContext* context;
};

struct MessageObject {
    void* vtable;
    NameHolder* holder;
    FixedString message;
};

extern FixedString BSFixedString_QEmptyString_empty;
extern unsigned int BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern char string_3330;
void BSFixedString_ctor_char(FixedString* string, const char* text);
void atexit_BSFixedString_QEmptyString_empty();
int atexit_atonexit(void (*function)());
void BSFixedString_operator_shl(FixedString* destination, const char* text);
FixedString* BSFixedString_operator_assign_BSFixedString(FixedString* destination, FixedString* source);
void BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(void* sink, const char* format, int count, char* buffer, int size);

// Builds a cached text on first use, formats the object's message if it is still the default, and copies it to the result.
FixedString* BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_GetErrorMsg(MessageObject* cached, FixedString* result)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (cached->message.data == BSFixedString_QEmptyString_empty.data) {
        char buffer[1024];
        BSScript_FormatError_BSScript_Stack_char_BSScript_ErrorLogger_Severity_char_u_int(cached->holder->context->sink, &string_3330, 2, buffer, 1024);
        BSFixedString_operator_shl(&cached->message, buffer);
    }
    return BSFixedString_operator_assign_BSFixedString(result, &cached->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_fffb0ebd_GetErrorMsg

// @f4 0x1427873f0
namespace ns_BSScript_Array_InsertElement {
bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* items, uint32_t capacity, uint32_t index, uint32_t itemSize);

namespace BSScript
{
    class ObjectTypeInfo;

    struct TypeInfo
    {
        union
        {
            int eRawType;
            ObjectTypeInfo* pComplexTypeInfo;
        } uData;

        TypeInfo() throw() { uData.pComplexTypeInfo = 0; uData.eRawType = 0; }
    };

    class Variable
    {
    public:
        Variable() throw() : uiValue(0) {}
        Variable(Variable&& aRhs) throw() : uiValue(0)
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uiValue, uiValue);
        }

        TypeInfo VarType;
        unsigned __int64 uiValue;
    };

    class BSIntrusiveRefCounted
    {
    public:
        volatile long uiRefCount;
    };

    class Array : public BSIntrusiveRefCounted
    {
    public:
        void InsertElement(unsigned int auiPos, Variable&& arNewValue);

        struct VariableArray
        {
            BSTArrayHeapAllocator allocator;
            BSTArrayBase base;

            bool InsertUninitialized(uint32_t index) throw()
            {
                uint32_t cap = allocator.capacity;
                BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
                return BSTArrayBase_InsertUninitialized(&base, functor, allocator.data, cap, index, sizeof(Variable));
            }
        };

        TypeInfo ElementType;               // 0x08
        BSSpinLock ElementsLock;            // 0x10
        VariableArray ElementsA;            // 0x18
    };
}

// src: PC_PDB_2019 0x1427873f0
void BSScript::Array::InsertElement(unsigned int auiPos, Variable&& arNewValue)
{
    if (ElementsA.InsertUninitialized(auiPos))
    {
        Variable* slot = static_cast<Variable*>(ElementsA.allocator.data) + auiPos;
        if (slot)
        {
            new (slot) Variable(std::move(arNewValue));
        }
    }
}
}   // namespace ns_BSScript_Array_InsertElement

// @f4 0x142787480
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 16);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x1427874e0
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_MoveItems {
struct BSScript_Variable;  // BSScript::Variable

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BSScript_VariableArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_MoveItems

// @f4 0x142787580
namespace ns_BSScript_Stack_QReturnValue {
struct Value {
    uint32_t type;   // 00
    char pad04[4];
    void* data;      // 08
};
struct Object {
    char pad00[0x70];
    char member[1];  // 70
};
void BSScript_Variable_Assign(Value* value, void* member);

// Builds the value from the member at +0x70.
Value* BSScript_Stack_QReturnValue(Object* object, Value* value)
{
    *reinterpret_cast<uint64_t*>(value) = 0;
    value->type = 0;
    value->data = 0;
    BSScript_Variable_Assign(value, object->member);
    return value;
}
}   // namespace ns_BSScript_Stack_QReturnValue

// @f4 0x1427875b0
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Remove {
// One script value: its type (a raw type id or a pointer to a complex type) and the raw value.  src: PDB 1.10.155
namespace BSScript
{
	struct Variable
	{
		struct TypeInfo
		{
			void* uData; // union of a raw type enum and a complex type pointer
		};

		TypeInfo VarType;
		uint64_t uiValue;
	};
}

// The engine's dynamic array of script values: the heap block first, then the element count.  src: PDB 1.10.155
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
	T* pBuffer() { return static_cast<T*>(data); }
};

// Releases one script value's contents.  src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* value);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>::Remove  // src: PDB 1.10.155
void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Remove(BSTArray<BSScript::Variable, BSTArrayHeapAllocator>* array, unsigned int aiIndex, unsigned int aiHowMany)
{
	unsigned int iSize = array->size;
	if (aiHowMany == iSize) {
		BSScript::Variable* pBuffer = array->pBuffer();
		if (pBuffer != nullptr) {
			if (iSize != 0) {
				for (__int64 i = iSize; i != 0; --i)
					BSScript_Variable_Cleanup(pBuffer++);
			}
			array->size = 0;
		}
	} else {
		BSScript::Variable* pBuffer = array->pBuffer() + aiIndex;
		if (aiHowMany != 0) {
			for (__int64 j = aiHowMany; j != 0; --j)
				BSScript_Variable_Cleanup(pBuffer++);
		}
		array->MoveItems(array->pBuffer(), aiIndex, aiIndex + aiHowMany, array->size - aiIndex - aiHowMany, sizeof(BSScript::Variable));
		array->size -= aiHowMany;
	}
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_Remove

// @f4 0x142787680
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_RemoveLast {
struct Entry {
    char data[0x10];
};
struct Array {
    Entry* data;  // 00
    char pad08[8];
    uint32_t count;         // 10
};
void BSScript_Variable_Cleanup(Entry* entry);

// Destroys the last entry and drops it.
void BSTArray_BSScript_Variable_BSTArrayHeapAllocator_RemoveLast(Array* array)
{
    BSScript_Variable_Cleanup(&array->data[array->count - 1]);
    --array->count;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_RemoveLast

// @f4 0x1427876b0
namespace ns_BSScript_Array_RemoveLastElement {
struct ScriptValue {
    uint64_t type;
    uint64_t payload;
};

void BSScript_Variable_Cleanup(ScriptValue*);

struct ScriptValueStack {
    uint64_t stackState[3];
    ScriptValue* values;
    uint32_t capacity;
    uint32_t storageFlags;
    uint32_t size;

    void BSScript_Array_RemoveLastElement();
};

void ScriptValueStack::BSScript_Array_RemoveLastElement()
{
    BSScript_Variable_Cleanup(&values[size - 1]);
    --size;
}
}   // namespace ns_BSScript_Array_RemoveLastElement

// @f4 0x1427876e0
namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_SetAllocSize {
struct BSScript_Variable;  // BSScript::Variable
// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<BSScript::Variable, BSTArrayHeapAllocator>
struct BSScript_VariableArray : BSTArrayHeapAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void BSScript_VariableArray::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 16  /* sizeof(BSScript::Variable) */);
}
}   // namespace ns_BSTArray_BSScript_Variable_BSTArrayHeapAllocator_SetAllocSize

// @f4 0x142787810
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_203;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Copy(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_203;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet

// @f4 0x1427878a0
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_202;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_202;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_2

// @f4 0x142787930
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_199;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_199;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_3

// @f4 0x1427879b0
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_205;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_205), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Copy(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_4

// @f4 0x142787a20
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_201;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_201), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_5

// @f4 0x142787a90
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_6 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_204;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_204;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_6

// @f4 0x142787b10
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_200;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_200), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_7

// @f4 0x142787b80
namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 0: _Copy (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_206;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_206), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Copy(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Copy(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalCodeTasklet_8

// @f4 0x142787bf0
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_14bc8f35...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda14bc8f35FuncImpl
{
    virtual Lambda14bc8f35FuncImpl* _Copy(void* where) = 0;
    virtual Lambda14bc8f35FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda14bc8f35FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda14bc8f35FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet

// @f4 0x142787c50
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_16114c1d...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda16114c1dFuncImpl
{
    virtual Lambda16114c1dFuncImpl* _Copy(void* where) = 0;
    virtual Lambda16114c1dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda16114c1dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda16114c1dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_2

// @f4 0x142787cb0
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_4651b87c...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda4651b87cFuncImpl
{
    virtual Lambda4651b87cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda4651b87cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda4651b87cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda4651b87cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_3

// @f4 0x142787d10
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435FuncImpl
{
    virtual Lambda76127435FuncImpl* _Copy(void* where) = 0;
    virtual Lambda76127435FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda76127435FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda76127435FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_4

// @f4 0x142787d70
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbeaFuncImpl
{
    virtual Lambdaa448cbeaFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaa448cbeaFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaa448cbeaFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaa448cbeaFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_5

// @f4 0x142787dd0
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_b39e6330...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdab39e6330FuncImpl
{
    virtual Lambdab39e6330FuncImpl* _Copy(void* where) = 0;
    virtual Lambdab39e6330FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdab39e6330FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdab39e6330FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_6

// @f4 0x142787e30
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031eFuncImpl
{
    virtual Lambdac295031eFuncImpl* _Copy(void* where) = 0;
    virtual Lambdac295031eFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac295031eFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac295031eFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_7

// @f4 0x142787e90
namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfdFuncImpl
{
    virtual Lambdad2f89bfdFuncImpl* _Copy(void* where) = 0;
    virtual Lambdad2f89bfdFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdad2f89bfdFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdad2f89bfdFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalCodeTasklet_8

// @f4 0x142787ef0
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_14bc8f35_operator_call(void*);

void std_Func_impl_Do_call_BSScriptInternalCodeTasklet(Object* apArg1)
{
    lambda_14bc8f35_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet

// @f4 0x142787f00
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_16114c1d_operator_call(void*);

void std_Func_impl_Do_call_BSScriptInternalCodeTasklet_2(Object* apArg1)
{
    lambda_16114c1d_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_2

// @f4 0x142787f10
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_3 {
// src: reasoned (the captured form)
struct Form
{
    uint64_t unk00;
    uint32_t formID; // 0x08
};

int32_t BSScript_TypeInfo_GetRawType(Form* form);                                            // the form's kind
void    BSScript_Internal_CodeTasklet_GetArrayElement(void* vm, void* variable, uint32_t formID, void** result);       // binds the variable

// src: reasoned (the lambda object of a std::function: captures at 0x08 and 0x10)
struct BindLambda
{
    void* std_Func_impl_Do_call_BSScriptInternalCodeTasklet_3(void* variable);

    void*           vtable;
    Form* form; // 0x08
    void*           vm;   // 0x10
};

// The std::function call: binds the variable to the captured form (id 0 unless the form is of kind 3).
void* BindLambda::std_Func_impl_Do_call_BSScriptInternalCodeTasklet_3(void* variable)
{
    Form* f = form;
    uint32_t formID = BSScript_TypeInfo_GetRawType(f) == 3 ? f->formID : 0;
    void* result = NULL;
    BSScript_Internal_CodeTasklet_GetArrayElement(vm, variable, formID, &result);
    return result;
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_3

// @f4 0x142787f70
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_76127435_operator_call(void*);

void std_Func_impl_Do_call_BSScriptInternalCodeTasklet_4(Object* apArg1)
{
    lambda_76127435_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_4

// @f4 0x142787f80
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_a448cbea_operator_call(void*);

void std_Func_impl_Do_call_BSScriptInternalCodeTasklet_5(Object* apArg1)
{
    lambda_a448cbea_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_5

// @f4 0x142787f90
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_6 {
// An interned engine string: just the pointer to its shared block.  src: RTTI
class BSFixedString {
public:
    ~BSFixedString() throw();

private:
    void* m_data;
};

// Builds the default (empty) string.  src: traced callee
extern "C" void* BSFixedString_ctor_void(BSFixedString* string);

// Assigns the string stored in a tagged source record.  src: traced callee
extern "C" void BSScript_ByteCode_Argument_GetStringLiteral(void* source, BSFixedString* string);

// Looks the name up in the owner's table and returns the record.  src: traced callee
extern "C" void BSScript_Internal_CodeTasklet_GetStructVariable(void* table, void* key, BSFixedString* name, void** result);

// The object that owns the name source and the lookup table.  src: reasoned name
struct NameOwner {
    char pad00[8];
    void* source;   // +0x08
    void* table;    // +0x10
};

// Resolves a key to the record stored under its name.  src: reasoned name
void* std_Func_impl_Do_call_BSScriptInternalCodeTasklet_6(NameOwner* self, void* key)
{
    void* result;
    {
        BSFixedString name;
        BSFixedString_ctor_void(&name);

        BSScript_ByteCode_Argument_GetStringLiteral(self->source, &name);

        result = NULL;
        BSScript_Internal_CodeTasklet_GetStructVariable(self->table, key, &name, &result);
    }

    return result;
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_6

// @f4 0x142788000
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_7 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c295031e_operator_call(void*);

void std_Func_impl_Do_call_BSScriptInternalCodeTasklet_7(Object* apArg1)
{
    lambda_c295031e_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_7

// @f4 0x142788010
namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_d2f89bfd_operator_call(void*);

void std_Func_impl_Do_call_BSScriptInternalCodeTasklet_8(Object* apArg1)
{
    lambda_d2f89bfd_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalCodeTasklet_8

// @f4 0x142788020
namespace ns_std_Func_class_Empty_BSScriptInternalCodeTasklet {
class NiRefObject {
public:
    bool IsNull();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::IsNull()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSScriptInternalCodeTasklet

// @f4 0x142788030
namespace ns_std_Func_class_Empty_BSScriptInternalCodeTasklet_2 {
class NiRefObject {
public:
    bool std_Func_class_Empty_BSScriptInternalCodeTasklet();

    void* vtable;
    uint8_t pad8[0x10];
    void* reference;
};

bool NiRefObject::std_Func_class_Empty_BSScriptInternalCodeTasklet()
{
    return reference == 0;
}
}   // namespace ns_std_Func_class_Empty_BSScriptInternalCodeTasklet_2

// @f4 0x142788040
namespace ns_std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet {
// Returns its argument unchanged.
void* std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet

// @f4 0x142788050
namespace ns_std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_14bc8f35_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x142788060
namespace ns_std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet {
// Returns its argument unchanged.
void* std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet

// @f4 0x142788070
namespace ns_std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_16114c1d_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x142788080
namespace ns_std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet {
// Returns its argument unchanged.
void* std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet

// @f4 0x142788090
namespace ns_std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_4651b87c_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x1427880a0
namespace ns_std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet {
// Returns its argument unchanged.
void* std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet

// @f4 0x1427880b0
namespace ns_std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet_2 {
// Returns its argument unchanged.
void* std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_76127435_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x1427880c0
namespace ns_std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet {
// Returns its argument unchanged.
void* std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet

// @f4 0x1427880d0
namespace ns_std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet_2 {
// std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet_2: hands its argument back unchanged.
void* std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet_2(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_a448cbea_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x1427880e0
namespace ns_std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet {
void* std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet

// @f4 0x1427880f0
namespace ns_std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet_2 {
void* std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet_2(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_b39e6330_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x142788100
namespace ns_std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet {
void* std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet

// @f4 0x142788110
namespace ns_std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet_2 {
void* std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet_2(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_c295031e_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x142788120
namespace ns_std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet {
void* std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet

// @f4 0x142788130
namespace ns_std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet_2 {
void* std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet_2(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_d2f89bfd_0_Get_BSScriptInternalCodeTasklet_2

// @f4 0x142788140
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet

// @f4 0x142788150
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_2

// @f4 0x142788160
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_3

// @f4 0x142788170
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_4

// @f4 0x142788180
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_5

// @f4 0x142788190
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_6

// @f4 0x1427881a0
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_7

// @f4 0x1427881b0
namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalCodeTasklet_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalCodeTasklet_8

// @f4 0x1427881c0
namespace ns_std_Func_class_Local_BSScriptInternalCodeTasklet {
class NiPointer {
public:
    bool std_Func_class_Local_BSScriptInternalCodeTasklet();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSScriptInternalCodeTasklet()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSScriptInternalCodeTasklet

// @f4 0x1427881d0
namespace ns_std_Func_class_Local_BSScriptInternalCodeTasklet_2 {
class NiPointer {
public:
    bool std_Func_class_Local_BSScriptInternalCodeTasklet_2();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSScriptInternalCodeTasklet_2()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSScriptInternalCodeTasklet_2

// @f4 0x1427881e0
namespace ns_std_Func_class_Local_BSScriptInternalCodeTasklet_3 {
class NiPointer {
public:
    bool std_Func_class_Local_BSScriptInternalCodeTasklet_3();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BSScriptInternalCodeTasklet_3()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BSScriptInternalCodeTasklet_3

// @f4 0x1427881f0
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_203;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's four captures.
struct ScriptArrayCallbackImpl4 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_14bc8f35ebd88d5bb2deba19bd34df54>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl4* ThreadScrapFunction_14bc8f35_Move(const ScriptArrayCallbackImpl4* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl4* copy = static_cast<ScriptArrayCallbackImpl4*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl4*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl4)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_203;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet

// @f4 0x142788280
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_202;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's three captures.
struct ScriptArrayCallbackImpl3 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_16114c1d7b79d596669e1fd2b8827eef>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_16114c1d_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_202;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_2

// @f4 0x142788310
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_199;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_4651b87cc57a2dfcf69d0bfe8de014d9>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_4651b87c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_199;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_3

// @f4 0x142788390
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_76127435...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_205;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda76127435
{
};

struct Lambda76127435FuncImpl
{
    template <class Other>
    Lambda76127435FuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_205), callee(func), allocator(al)
    {
    }
    Lambda76127435FuncImpl* _Move(void* where);

    const void* vftable;
    Lambda76127435 callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambda76127435FuncImpl* Lambda76127435FuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambda76127435FuncImpl(callee);
    return static_cast<Lambda76127435FuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_4

// @f4 0x142788400
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_a448cbea...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_201;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaa448cbea
{
};

struct Lambdaa448cbeaFuncImpl
{
    template <class Other>
    Lambdaa448cbeaFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_201), callee(func), allocator(al)
    {
    }
    Lambdaa448cbeaFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdaa448cbea callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdaa448cbeaFuncImpl* Lambdaa448cbeaFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdaa448cbeaFuncImpl(callee);
    return static_cast<Lambdaa448cbeaFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_5

// @f4 0x142788470
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_6 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_204;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_b39e63306dfe21c8d851a1aba608fa50>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_b39e6330_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_204;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_6

// @f4 0x1427884f0
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c295031e...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_200;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdac295031e
{
};

struct Lambdac295031eFuncImpl
{
    template <class Other>
    Lambdac295031eFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_200), callee(func), allocator(al)
    {
    }
    Lambdac295031eFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdac295031e callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdac295031eFuncImpl* Lambdac295031eFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdac295031eFuncImpl(callee);
    return static_cast<Lambdac295031eFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_7

// @f4 0x142788560
namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_d2f89bfd...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 1: _Move (VS2012 <functional>: clone the empty lambda into the given storage or a fresh thread
// scrap heap block).

extern const void* std_Func_impl_vftable_206;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x10, 8);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdad2f89bfd
{
};

struct Lambdad2f89bfdFuncImpl
{
    template <class Other>
    Lambdad2f89bfdFuncImpl(const Other& func, const BSTThreadScrapSTLAllocator& al = BSTThreadScrapSTLAllocator())
        : vftable(&std_Func_impl_vftable_206), callee(func), allocator(al)
    {
    }
    Lambdad2f89bfdFuncImpl* _Move(void* where);

    const void* vftable;
    Lambdad2f89bfd callee;
    BSTThreadScrapSTLAllocator allocator;
};

Lambdad2f89bfdFuncImpl* Lambdad2f89bfdFuncImpl::_Move(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    new (where) Lambdad2f89bfdFuncImpl(callee);
    return static_cast<Lambdad2f89bfdFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalCodeTasklet_8

// @f4 0x142788620
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet {
// src: reasoned name

extern unsigned char lambda_14bc8f35_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet()
{
    return lambda_14bc8f35_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet

// @f4 0x142788630
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_2 {
// src: reasoned name

extern unsigned char lambda_16114c1d_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet_2()
{
    return lambda_16114c1d_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_2

// @f4 0x142788640
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_3 {
// src: reasoned name

extern unsigned char lambda_4651b87c_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet_3()
{
    return lambda_4651b87c_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_3

// @f4 0x142788650
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_4 {
// src: RTTI - virtual slot 3 of std::_Func_impl, the _Target_type() accessor:
// it returns the type_info of the stored closure type, which is data.
extern "C" char lambda_76127435_RTTI_Type_Descriptor;

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet_4()
{
    return &lambda_76127435_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_4

// @f4 0x142788660
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_5 {
// src: reasoned name

extern unsigned char lambda_a448cbea_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet_5()
{
    return lambda_a448cbea_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_5

// @f4 0x142788670
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_6 {
// src: reasoned name

extern unsigned char lambda_b39e6330_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet_6()
{
    return lambda_b39e6330_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_6

// @f4 0x142788680
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_7 {
// src: reasoned name

extern unsigned char lambda_c295031e_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet_7()
{
    return lambda_c295031e_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_7

// @f4 0x142788690
namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_8 {
// src: reasoned name

extern unsigned char lambda_d2f89bfd_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalCodeTasklet_8()
{
    return lambda_d2f89bfd_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalCodeTasklet_8

// @f4 0x1427886a0
namespace ns_std_Func_class_Tidy_BSScriptInternalCodeTasklet {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSScriptInternalCodeTasklet(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSScriptInternalCodeTasklet

// @f4 0x1427886d0
namespace ns_std_Func_class_Tidy_BSScriptInternalCodeTasklet_2 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSScriptInternalCodeTasklet_2(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSScriptInternalCodeTasklet_2

// @f4 0x142788700
namespace ns_std_Func_class_Tidy_BSScriptInternalCodeTasklet_3 {
// Private stand-in (Q5 debt): block released through its vft slot 4.
struct OwnedBlock239D {
    virtual void open();     // 0x00
    virtual void close();    // 0x08
    virtual void sync();     // 0x10
    virtual void query();    // 0x18
    virtual void releaseOwner(bool keep);   // 0x20
    unsigned long long f08;
    unsigned long long f10;
    unsigned long long back;  // 0x18 — owner link, cleared after release
    unsigned long long f20;
};

struct OwnerBlock239D {
    char pad0000[0x18];
    OwnedBlock239D* owned;    // 0x18
};

// Gives up the owned block: ask it to release itself (it keeps its own
// memory when it is not the owner record), then detach it from this owner.
void std_Func_class_Tidy_BSScriptInternalCodeTasklet_3(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BSScriptInternalCodeTasklet_3

// @f4 0x142788730
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 48;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet

// @f4 0x142788780
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_2

// @f4 0x1427887d0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_3

// @f4 0x142788820
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_4

// @f4 0x142788870
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_5

// @f4 0x1427888c0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_6

// @f4 0x142788910
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_7 {
struct MemoryManager;
struct ScrapHeap;
struct ScratchAllocator;
struct Entry
{
    void* key;
    void* value;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, size_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_7(ScratchAllocator*, size_t count)
{
    size_t bytes = count * sizeof(Entry);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), bytes, __alignof(Entry));
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_7

// @f4 0x142788960
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_8(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 16;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalCodeTasklet_8

// @f4 0x1427889b0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet

// @f4 0x142788a00
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_2

// @f4 0x142788a50
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_3(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_3

// @f4 0x142788aa0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_4(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_4

// @f4 0x142788af0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_5(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_5

// @f4 0x142788b40
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_6(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_6

// @f4 0x142788b90
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_7(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_7

// @f4 0x142788be0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_8(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalCodeTasklet_8

// @f4 0x142b48ff0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptInternalCodeTasklet;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptInternalCodeTasklet, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet

// @f4 0x142b49020
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptInternalCodeTasklet[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptInternalCodeTasklet, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet

// @f4 0x142b49050
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptInternalCodeTasklet;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptInternalCodeTasklet, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142b49080
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptInternalCodeTasklet;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptInternalCodeTasklet, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142b490b0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b10
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b20
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b30
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sSelfVarNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b40
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sStateVarNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalCodeTasklet

// @f4 0x142c07b50
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalCodeTasklet
