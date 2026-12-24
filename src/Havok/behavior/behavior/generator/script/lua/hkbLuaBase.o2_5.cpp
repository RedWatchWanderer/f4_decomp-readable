// Functions of Havok/behavior/behavior/generator/script/lua/hkbLuaBase in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include <stdarg.h>

// @f4 0x1419f7c70
namespace ns_hkbLuaBase_initLua {
void hkbLuaBase_openLuaStdLibs(void*);
void hkbLuaBase_openLuaBase(void*);
void hkbLuaBase_openLuaBehaviorBase(void*);
void hkbLuaBase_openLuaCharacterBase(void*);
void hkbLuaBase_openLuaModifierBase(void*);
void hkbLuaBase_openLuaUtilsBase(void*);
void* hkbLuaBase_openLua();
void* hkbLuaBase_convertToLuaState(void*);
void hkbLuaUser_openLuaUser(void*);

void* hkbLuaBase_initLua()
{
    void* result = hkbLuaBase_openLua();
    void* result2 = hkbLuaBase_convertToLuaState(result);
    if (result2 != 0)
    {
        hkbLuaBase_openLuaStdLibs(result2);
        hkbLuaBase_openLuaBase(result2);
        hkbLuaBase_openLuaBehaviorBase(result2);
        hkbLuaBase_openLuaCharacterBase(result2);
        hkbLuaBase_openLuaModifierBase(result2);
        hkbLuaBase_openLuaUtilsBase(result2);
        hkbLuaUser_openLuaUser(result2);
    }
    return result2;
}
}   // namespace ns_hkbLuaBase_initLua

// @f4 0x1419f7ce0
namespace ns_hkbLuaBase_closeLua {
extern void hkbLuaBase_closeLuaDebugger(uint64_t);
extern uint64_t hkbLuaBase_convertToLuaState(void);
extern void hkbInternal_lua_close(uint64_t);

void hkbLuaBase_closeLua(void)
{
  uint64_t value1;

  value1 = hkbLuaBase_convertToLuaState();
  hkbLuaBase_closeLuaDebugger((uint64_t)(value1));
  hkbInternal_lua_close((uint64_t)(value1));
  return;
}
}   // namespace ns_hkbLuaBase_closeLua

// @f4 0x1419f7d10
namespace ns_hkbLuaBase_openLuaStdLibs {
void hkbInternal_luaL_openlibs();

void hkbLuaBase_openLuaStdLibs(void)
{
    hkbInternal_luaL_openlibs();
    return;
}
}   // namespace ns_hkbLuaBase_openLuaStdLibs

// @f4 0x1419f7d20
namespace ns_hkbLuaBase_openLuaBase {
void hkbLuaBase_registerFunction(void*, const char*, void (*)());
void hkbLuaBase_hklua_dofile();
void hkbLuaBase_hkVector4_open(void*);
void hkbLuaBase_hkQuaternion_open(void*);
void hkbLuaBase_hkQsTransform_open(void*);

void hkbLuaBase_openLuaBase(void* apArg1)
{
    hkbLuaBase_hkVector4_open(apArg1);
    hkbLuaBase_hkQuaternion_open(apArg1);
    hkbLuaBase_hkQsTransform_open(apArg1);
    hkbLuaBase_registerFunction(apArg1, "dofile", hkbLuaBase_hklua_dofile);
}
}   // namespace ns_hkbLuaBase_openLuaBase

// @f4 0x1419f7d60
namespace ns_hkbLuaBase_openLuaBehaviorBase {
extern void hkbLuaBase_registerFunction(uint64_t, uint64_t, uint64_t);
extern void hkbLuaBase_hklua_hkbGetVariable(void);
extern void hkbLuaBase_hklua_hkbSetVariable(void);
extern void hkbLuaBase_hklua_hkbGetTimestep(void);

void hkbLuaBase_openLuaBehaviorBase(uint64_t argument1)
{
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetVariable"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetVariable)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetVariable"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetVariable)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetTimestep"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetTimestep)));
  return;
}
}   // namespace ns_hkbLuaBase_openLuaBehaviorBase

// @f4 0x1419f7dc0
namespace ns_hkbLuaBase_openLuaCharacterBase {
extern void hkbLuaBase_registerFunction(uint64_t, uint64_t, uint64_t);
extern void hkbLuaBase_hklua_hkbGetOldWorldFromModel(void);
extern void hkbLuaBase_hklua_hkbGetCharacterControllerVelocity(void);
extern void hkbLuaBase_hklua_hkbGetCharacterControllerIsSupported(void);
extern void hkbLuaBase_hklua_hkbGetCharacterControllerSupportingNormal(void);
extern void hkbLuaBase_hklua_hkbGetNumBones(void);
extern void hkbLuaBase_hklua_hkbGetBoneName(void);
extern void hkbLuaBase_hklua_hkbGetBoneParent(void);
extern void hkbLuaBase_hklua_hkbGetBoneIndex(void);
extern void hkbLuaBase_hklua_hkbGetOldBoneLocalSpace(void);
extern void hkbLuaBase_hklua_hkbGetOldBoneModelSpace(void);
extern void hkbLuaBase_hklua_hkbLoadAnimationAssets(void);
extern void hkbLuaBase_hklua_hkbUnloadAnimationAssets(void);
extern void hkbLuaBase_hklua_hkbAssignLineDockingTarget(void);
extern void hkbLuaBase_hklua_hkbAssignPlaneDockingTarget(void);
extern void hkbLuaBase_hklua_hkbAssignNullDockingTarget(void);
extern void hkbLuaBase_hklua_hkbGetUpAxis(void);

void hkbLuaBase_openLuaCharacterBase(uint64_t argument1)
{
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetNumBones"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetNumBones)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneName"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneName)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneIndex"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneIndex)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneParent"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneParent)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetOldBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetOldBoneLocalSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetOldBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetOldBoneModelSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetOldWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetOldWorldFromModel)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerVelocity"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetCharacterControllerVelocity)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerIsSupported"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetCharacterControllerIsSupported)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetCharacterControllerSupportingNormal"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetCharacterControllerSupportingNormal)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbAssignPlaneDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbAssignPlaneDockingTarget)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbAssignLineDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbAssignLineDockingTarget)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbAssignNullDockingTarget"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbAssignNullDockingTarget)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbLoadAnimationAssets"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbLoadAnimationAssets)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbUnloadAnimationAssets"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbUnloadAnimationAssets)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetUpAxis"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetUpAxis)));
  return;
}
}   // namespace ns_hkbLuaBase_openLuaCharacterBase

// @f4 0x1419f7f40
namespace ns_hkbLuaBase_openLuaModifierBase {
extern void hkbLuaBase_registerFunction(uint64_t, uint64_t, uint64_t);
extern void hkbLuaBase_hklua_hkbGetWorldFromModel(void);
extern void hkbLuaBase_hklua_hkbSetWorldFromModel(void);
extern void hkbLuaBase_hklua_hkbGetBoneLocalSpace(void);
extern void hkbLuaBase_hklua_hkbSetBoneLocalSpace(void);
extern void hkbLuaBase_hklua_hkbGetBoneModelSpace(void);
extern void hkbLuaBase_hklua_hkbSetBoneModelSpace(void);
extern void hkbLuaBase_hklua_hkbIsBoneValid(void);
extern void hkbLuaBase_hklua_hkbFireEvent(void);
extern void hkbLuaBase_hklua_hkbGetHandleEventName(void);
extern void hkbLuaBase_hklua_hkbIsNodeActive(void);

void hkbLuaBase_openLuaModifierBase(uint64_t argument1)
{
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetHandleEventName"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetHandleEventName)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbFireEvent"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbFireEvent)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbIsNodeActive"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbIsNodeActive)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbIsBoneValid"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbIsBoneValid)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetWorldFromModel)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetWorldFromModel"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetWorldFromModel)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneLocalSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetBoneLocalSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetBoneLocalSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbGetBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbGetBoneModelSpace)));
  hkbLuaBase_registerFunction((uint64_t)(argument1), (uint64_t)("hkbSetBoneModelSpace"), (uint64_t)(reinterpret_cast<uint64_t>(hkbLuaBase_hklua_hkbSetBoneModelSpace)));
  return;
}
}   // namespace ns_hkbLuaBase_openLuaModifierBase

// @f4 0x1419fa640
namespace ns_hkbLuaBase_hklua_hkbAssignNullDockingTarget {
// src: PC_PDB_2019 0x1419fa640 (hkbLuaBase::hklua_hkbAssignNullDockingTarget,
// Havok/Behavior/Behavior/Generator/Script/Lua/hkbLuaBase.cpp)
// Lua binding: clears the docking target of the current character's controller driver.

namespace hkbInternal
{
    struct lua_State;
}

class hkbContext;

// src: Havok (hkbCharacterControllerDriver, reduced)
class hkbCharacterControllerDriver : public hkReferencedObject
{
public:
    hkRefPtr<hkReferencedObject> m_dockingTarget;   // 10 (reasoned name, from the error text)
};

// src: Havok (hkbCharacter, reduced)
class hkbCharacter : public hkReferencedObject
{
public:
    char m_unk10[0x68 - 0x10];
    hkbCharacterControllerDriver* m_characterControllerDriver;   // 68
};

// src: PC_PDB_2019 (hkbLuaBase)
class hkbLuaBase
{
public:
    class LuaOptions;

private:
    static int hklua_hkbAssignNullDockingTarget(hkbInternal::lua_State* L);

    static int hklua_error(hkbInternal::lua_State* L, bool condition, const char* format, ...);
    static const LuaOptions* getOptions(hkbInternal::lua_State* L);
    static const hkbCharacter* accessCharacter(hkbInternal::lua_State* L, const hkbContext* context);
};

// hkbLuaBase::accessBehavior overload taking the options (src: PC_PDB_2019); the shared map binds this address under
// another overload's signature.
const hkbContext* hkbLuaBase_accessContext(hkbInternal::lua_State* L, const hkbLuaBase::LuaOptions* options);

int hkbLuaBase::hklua_hkbAssignNullDockingTarget(hkbInternal::lua_State* L)
{
    const hkbCharacter* character = accessCharacter(L, hkbLuaBase_accessContext(L, getOptions(L)));
    hklua_error(L, character->m_characterControllerDriver != 0,
        "Cannot set the docking target of a character that doesn't support a character controller.");
    character->m_characterControllerDriver->m_dockingTarget = 0;
    return 0;
}
}   // namespace ns_hkbLuaBase_hklua_hkbAssignNullDockingTarget

// @f4 0x1419fa6e0
namespace ns_hkbLuaBase_hklua_hkbGetUpAxis {
extern uint64_t hkbWorld_getUp(uint64_t);
extern void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(uint64_t, uint64_t, uint64_t);
extern uint64_t hkbLuaBase_getOptions(uint64_t);
extern uint64_t hkbLuaBase_accessCharacter_hkbInternal_lua_State_hkbLuaBase_LuaOptions(uint64_t, uint64_t);
extern void hkbLuaBase_hkVector4_push(uint64_t, uint64_t);

uint64_t hkbLuaBase_hklua_hkbGetUpAxis(uint64_t argument1)
{
  uint64_t value1;
  int64_t value2;

  hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char((uint64_t)(argument1), (uint64_t)(0), (uint64_t)("getUpAxis"));
  value1 = hkbLuaBase_getOptions((uint64_t)(argument1));
  value2 = hkbLuaBase_accessCharacter_hkbInternal_lua_State_hkbLuaBase_LuaOptions((uint64_t)(argument1), (uint64_t)(value1));
  value1 = hkbWorld_getUp((uint64_t)(*(uint64_t *)(value2 + 0xa0)));
  hkbLuaBase_hkVector4_push((uint64_t)(argument1), (uint64_t)(value1));
  return 1;
}
}   // namespace ns_hkbLuaBase_hklua_hkbGetUpAxis

// @f4 0x1419fab40
namespace ns_hkbLuaBase_precompileFileContents {
struct LuaBufferWriter
{
    void* array;
};

struct Ostream
{
    void* a;
    void* b;
    void* c;
    void* d;
};

extern char string_1695[];
extern char string_1696[];
extern char string_1699[];

void hkError_messageWarning(uint32_t a1, uint64_t a2, uint64_t a3, uint32_t a4);
void* hkErrStream_ctor(void* ostr, void* buf, int bufSize);
void hkErrStream_dtor(void* ostr);
void* hkOstream_operator_shl_hkOStream_2(void* os, const char* text);
void* hkOstream_operator_shl_hkStringBuf(void* os, void* str);
void hkbLuaBase_LuaBufferWriter_ctor(void* bufferWriter, void* array);
int hkbLuaBase_LuaBufferWriter_write(void* state, const void* data, uint64_t size, void* bufferWriter);
void* hkbLuaBase_convertToLuaState(void* vL);
int hkbInternal_lua_dump(void* state, void* writer, void* bufferWriter);
int hkbInternal_luaL_loadbuffer(void* state, const void* data, uint64_t size, const char* name);
void hkbInternal_lua_pop(void* state, int n);
char* hkbInternal_lua_tostring(void* state, int index);

bool hkbLuaBase_precompileFileContents(void* vL, void* outBytecode, void* fullPath, void* fileContents)
{
    void* luaState = hkbLuaBase_convertToLuaState(vL);
    const char* name = *(const char**)fullPath;
    int size = *(int*)((uint8_t*)fileContents + 8);
    const void* data = *(void**)fileContents;
    if (hkbInternal_luaL_loadbuffer(luaState, data, (uint64_t)(int64_t)size, name) != 0)
    {
        const char* errString = hkbInternal_lua_tostring(luaState, -1);
        Ostream ostr;
        char assertBuf[0x200];
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        void* os = hkOstream_operator_shl_hkOStream_2(&ostr, string_1695);
        os = hkOstream_operator_shl_hkStringBuf(os, fullPath);
        os = hkOstream_operator_shl_hkOStream_2(os, string_1696);
        hkOstream_operator_shl_hkOStream_2(os, errString);
        hkError_messageWarning(0x3b51aa2d, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 499);
        hkErrStream_dtor(&ostr);
        hkbInternal_lua_pop(luaState, 1);
        return false;
    }
    *(uint32_t*)((uint8_t*)outBytecode + 8) = 0;
    LuaBufferWriter bufferWriter;
    hkbLuaBase_LuaBufferWriter_ctor(&bufferWriter, outBytecode);
    bool result = true;
    if (hkbInternal_lua_dump(luaState, (void*)hkbLuaBase_LuaBufferWriter_write, &bufferWriter) != 0)
    {
        Ostream ostr;
        char assertBuf[0x200];
        hkErrStream_ctor(&ostr, assertBuf, 0x200);
        void* os = hkOstream_operator_shl_hkOStream_2(&ostr, string_1699);
        hkOstream_operator_shl_hkStringBuf(os, fullPath);
        hkError_messageWarning(0x3a67ac8e, (uint64_t)assertBuf, (uint64_t)"Generator\\Script\\Lua\\hkbLuaBase.cpp", 0x200);
        hkErrStream_dtor(&ostr);
        result = false;
    }
    hkbInternal_lua_pop(luaState, 1);
    return result;
}
}   // namespace ns_hkbLuaBase_precompileFileContents

// @f4 0x1419faf40
namespace ns_hkbLuaBase_hklua_error {
void hkbInternal_lua_concat(uint64_t a1, int a2);
uint64_t hkbInternal_lua_error(uint64_t a1);
int64_t hkbInternal_lua_pushvfstring(uint64_t a1, uint64_t a2, uint64_t a3);
void hkbInternal_luaL_where(uint64_t a1, int a2);

int hkbLuaBase_hklua_error(uint64_t a1, char a2, uint64_t a3, ...)
{
    if (a2 != '\0')
        return 0;
    va_list args;
    va_start(args, a3);
    hkbInternal_luaL_where(a1, 1);
    hkbInternal_lua_pushvfstring(a1, a3, (uint64_t)args);
    hkbInternal_lua_concat(a1, 2);
    return (int)hkbInternal_lua_error(a1);
}
}   // namespace ns_hkbLuaBase_hklua_error

// @f4 0x1419fafb0
namespace ns_hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char {
int hkbInternal_lua_gettop(void*);
int hkbInternal_luaL_error(void*, const char*, ...);

void hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char(void* apArg1, int apArg2, const char* apArg3)
{
    int result = hkbInternal_lua_gettop(apArg1);
    if (result != apArg2)
    {
        hkbInternal_luaL_error(apArg1, "Error: %s expected %d arguments, found %d.", apArg3, apArg2, result);
    }
}
}   // namespace ns_hkbLuaBase_checkNumArgs_hkbInternal_lua_State_int_char
