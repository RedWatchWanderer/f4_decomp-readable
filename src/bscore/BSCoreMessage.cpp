// Functions of bscore/BSCoreMessage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x141b15ca0
namespace ns_BSCoreMessage_RegisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(Object* object);
void BSTEventSource_BSCoreMessage_Event_RegisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_RegisterSink(Object* object)
{
    BSTEventSource_BSCoreMessage_Event_RegisterSink(BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(object), object);
}
}   // namespace ns_BSCoreMessage_RegisterSink

// @f4 0x141b15cd0
namespace ns_BSCoreMessage_UnregisterSink {
struct Object;
struct Owner;
Owner* BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(Object* object);
void BSTEventSource_BSCoreMessage_Event_UnregisterSink(Owner* owner, Object* object);

// Passes the object to the owner the first helper finds for it.
void BSCoreMessage_UnregisterSink(Object* object)
{
    BSTEventSource_BSCoreMessage_Event_UnregisterSink(BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance(object), object);
}
}   // namespace ns_BSCoreMessage_UnregisterSink

// @f4 0x141b15d70
namespace ns_BSCoreMessage_DoWarning {
// Does nothing (an empty override or callback).
void BSCoreMessage_DoWarning()
{
}
}   // namespace ns_BSCoreMessage_DoWarning

// @f4 0x141b15d80
namespace ns_BSCoreMessage_Warning_char {
void BSCoreMessage_Warning_char(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_Warning_char

// @f4 0x141b15da0
namespace ns_BSCoreMessage_Warning_WARNING_TYPES_char {
// BSCoreMessage_Warning_WARNING_TYPES_char: a variadic function that does nothing with its arguments.  src: reasoned name (placeholder kept)
void BSCoreMessage_Warning_WARNING_TYPES_char(void* first, void* second, ...)
{
}
}   // namespace ns_BSCoreMessage_Warning_WARNING_TYPES_char

// @f4 0x141b15dc0
namespace ns_BSCoreMessage_Assert_char {
void BSCoreMessage_Assert_char(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_Assert_char

// @f4 0x141b15de0
namespace ns_BSCoreMessage_Assert_char_u_int_char {
void BSCoreMessage_Assert_char_u_int_char(int a, int b, int c, ...)
{
}
}   // namespace ns_BSCoreMessage_Assert_char_u_int_char

// @f4 0x141b15df0
namespace ns_BSCoreMessage_DoAssert {
// Does nothing (an empty override or callback).
void BSCoreMessage_DoAssert()
{
}
}   // namespace ns_BSCoreMessage_DoAssert

// @f4 0x141b15e00
namespace ns_BSCoreMessage_Error {
void BSCoreMessage_Error(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_Error

// @f4 0x141b15e20
namespace ns_BSCoreMessage_MemWarning {
void BSCoreMessage_MemWarning(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_MemWarning

// @f4 0x141b15e40
namespace ns_BSCoreMessage_ProgramFlow {
void BSCoreMessage_ProgramFlow(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_ProgramFlow

// @f4 0x141b15e60
namespace ns_BSCoreMessage_InitializationFlow {
void BSCoreMessage_InitializationFlow(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_InitializationFlow

// @f4 0x141b15e80
namespace ns_BSCoreMessage_CrashTrace {
void BSCoreMessage_CrashTrace(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_CrashTrace

// @f4 0x141b15ea0
namespace ns_BSCoreMessage_DebugString {
void BSCoreMessage_DebugString(const char* apFormat, ...)
{
}
}   // namespace ns_BSCoreMessage_DebugString

// @f4 0x141b15ec0
namespace ns_BSCoreMessage_Message {
// Reasoned: a logging function compiled out (its arguments are ignored).
void BSCoreMessage_Message(void* context, const char* format, ...)
{
}
}   // namespace ns_BSCoreMessage_Message

// @f4 0x141b15ee0
namespace ns_BSCoreMessage_Command {
// Does nothing (an empty override or callback).
void BSCoreMessage_Command()
{
}
}   // namespace ns_BSCoreMessage_Command

// @f4 0x141b15ef0
namespace ns_BSCoreMessage_SetWarningDisabled {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Stores a_value in slot a_slot of the table.
void BSCoreMessage_SetWarningDisabled(int a_slot, unsigned char a_value)
{
	BSCoreMessage_bWarningDisabledA[a_slot] = a_value;
}
}   // namespace ns_BSCoreMessage_SetWarningDisabled

// @f4 0x141b15f10
namespace ns_BSCoreMessage_QWarningDisabled {
// A writable table of bytes, one per slot.
extern unsigned char BSCoreMessage_bWarningDisabledA[];

// Returns the byte in slot a_slot of the table.
unsigned char BSCoreMessage_QWarningDisabled(int a_slot)
{
	return BSCoreMessage_bWarningDisabledA[a_slot];
}
}   // namespace ns_BSCoreMessage_QWarningDisabled

// @f4 0x141b15f30
namespace ns_BSCoreMessage_SetConvertNewlineMessages {
extern uint8_t BSCoreMessage_bConvertMessageNewlines;

// Sets the global value.
void BSCoreMessage_SetConvertNewlineMessages(uint8_t value)
{
    BSCoreMessage_bConvertMessageNewlines = value;
}
}   // namespace ns_BSCoreMessage_SetConvertNewlineMessages

// @f4 0x141b15f40
namespace ns_BSCoreMessage_SetWarningContext {
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; stores the thread-local value. Name unknown.
void BSCoreMessage_SetWarningContext(unsigned int value)
{
    BSCoreMessage_sCurrentWarningContext = value;
}
}   // namespace ns_BSCoreMessage_SetWarningContext

// @f4 0x141b15f70
namespace ns_BSCoreMessage_QWarningContext {
extern __declspec(thread) unsigned int BSCoreMessage_sCurrentWarningContext;

// src: reasoned; the thread-local value. Name unknown.
unsigned int BSCoreMessage_QWarningContext()
{
    return BSCoreMessage_sCurrentWarningContext;
}
}   // namespace ns_BSCoreMessage_QWarningContext

// @f4 0x141b15fa0
namespace ns_BSCoreMessage_GetWarningContextName {
extern void* BSCoreMessage_WarningContextStrings[];

void* BSCoreMessage_GetWarningContextName(int32_t index)
{
    return BSCoreMessage_WarningContextStrings[index];
}
}   // namespace ns_BSCoreMessage_GetWarningContextName

// @f4 0x141b15fc0
namespace ns_BSCoreMessage_GetWarningContextFromName {
extern "C" __declspec(dllimport) int __cdecl _stricmp(const char* s1, const char* s2);
extern "C" char* BSCoreMessage_WarningContextStrings;

extern "C" uint32_t BSCoreMessage_GetWarningContextFromName(const char* name)
{
    uint32_t index = 0;
    char** table = &BSCoreMessage_WarningContextStrings;
    do {
        if (_stricmp(*table, name) == 0) {
            break;
        }
        ++index;
        ++table;
    } while (index < 0x22);
    return index;
}
}   // namespace ns_BSCoreMessage_GetWarningContextFromName

// @f4 0x142bfd3a0
namespace ns_atexit_BSTSingletonImplicit_instance_BSCoreMessage {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_instance;
void BSTEventSource_BSCoreMessage_Event_dtor(void *object);

void atexit_BSTSingletonImplicit_instance_BSCoreMessage() { BSTEventSource_BSCoreMessage_Event_dtor(&BSTSingletonImplicit_BSCoreMessage_MessageSource_QInstance_instance); }
}   // namespace ns_atexit_BSTSingletonImplicit_instance_BSCoreMessage
