// Functions of bsshader/BSShaderDismembermentData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142b4bdc0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData();

void init_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData

// @f4 0x142b4bdd0
namespace ns_init_BSDismember_BSShaderDismembermentExtraData_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSDismember_BSShaderDismembermentExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSShaderDismembermentExtraData type by name.  src: STRING "BSShaderDismembermentExtraData"
void init_BSDismember_BSShaderDismembermentExtraData_ms_RTTI()
{
    NiRTTI_ctor(&BSDismember_BSShaderDismembermentExtraData_ms_RTTI, "BSShaderDismembermentExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace ns_init_BSDismember_BSShaderDismembermentExtraData_ms_RTTI

// @f4 0x142b4bdf0
namespace ns_init_BSDismember_BSShaderDismembermentExtraData_sTag {
class BSFixedString;

extern BSFixedString BSDismember_BSShaderDismembermentExtraData_sTag;
extern BSFixedString* BSFixedString_ctor_char(BSFixedString* string, const char* text);
extern int atexit_atonexit(void (*callback)());
extern void atexit_BSDismember_BSShaderDismembermentExtraData_sTag();

// src: The initializer's string literal supplies the name.
void InitializeDISFixedString()
{
    BSFixedString_ctor_char(&BSDismember_BSShaderDismembermentExtraData_sTag, "DIS");
    atexit_atonexit(atexit_BSDismember_BSShaderDismembermentExtraData_sTag);
}
}   // namespace ns_init_BSDismember_BSShaderDismembermentExtraData_sTag

// @f4 0x142c09490
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSShaderDismembermentData

// @f4 0x142c094a0
namespace ns_atexit_BSDismember_BSShaderDismembermentExtraData_sTag {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSDismember_BSShaderDismembermentExtraData_sTag;
void BSFixedString_dtor(void *object);

void atexit_BSDismember_BSShaderDismembermentExtraData_sTag() { BSFixedString_dtor(&BSDismember_BSShaderDismembermentExtraData_sTag); }
}   // namespace ns_atexit_BSDismember_BSShaderDismembermentExtraData_sTag
