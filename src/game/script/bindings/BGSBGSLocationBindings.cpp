// Functions of game/script/bindings/BGSBGSLocationBindings in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "TESForm.h"
#include <intrin.h>
#include <utility>
#include <new>
#include <cstdint>
#include "shared/BSScriptStackFrame.h"
#include "shared/HashMap.h"
#include "shared/PapyrusVariable.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/ScatterEntry.h"
#include "shared/ScatterTable.h"
#include "shared/TableEntry.h"
#include "MemoryManager.h"
#include "fields/BGSLocation.h"
#include "types/BGSLocation.h"
#include "types/BGSKeyword.h"
#include "types/BGSLocationRefType.h"
#include "BSScript_IVirtualMachine.h"
#include "enums/BSScript_TypeInfo_RawType.h"
#include "layout/BSTScatterTableKernel_BGSLocation_bool.h"

// @f4 0x1413aa5f0  game/script/bindings/BGSBGSLocationBindings.cpp:28
namespace ns_GameScript_mem_Location_AddLinkedLocation {
struct ScriptVirtualMachine {
    void** vtable;
};

struct ErrorMessage {
    char* vtable;
    const char* text;
};

struct FixedString {
    const char* data;
    uint64_t field_8;
};


extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BGSLocation_AddLocationLink(BGSLocation* location, BGSLocation* linkedLocation, BGSKeyword* keyword);
void BSScript_IVirtualMachine_PostErrorToLogger_char_40_uint(ScriptVirtualMachine* machine, const char* message, uint32_t stackId, uint32_t severity);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(FixedString* name);
void BSFixedString_dtor(FixedString* name);

void GameScript_mem_Location_AddLinkedLocation(ScriptVirtualMachine* apVM, uint32_t auiStackID, BGSLocation* apSelf, BGSLocation* arg1, BGSKeyword* arg2)
{
    if (!arg1 || !apSelf) {
    FixedString name;
    ErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
    message.text = "Cannot link to None Location";
    BSFixedString_ctor(&name);
    reinterpret_cast<BSScript::IVirtualMachine*>(apVM)->PostCachedErrorToLogger(*reinterpret_cast<const BSScript::ICachedErrorMessage*>(&message), auiStackID, (BSScript::ErrorLogger::Severity)2);
    BSFixedString_dtor(&name);
    BSScript_ICachedErrorMessage_dtor(&message);    } else if (!arg2) {
        BSScript_IVirtualMachine_PostErrorToLogger_char_40_uint(apVM, "Cannot link locations with None Keyword", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    } else {
        BGSLocation_AddLocationLink(apSelf, arg1, arg2);
    }
}
}   // namespace ns_GameScript_mem_Location_AddLinkedLocation

// @f4 0x1413aa840  game/script/bindings/BGSBGSLocationBindings.cpp:68
namespace ns_GameScript_mem_Location_GetRefTypeAliveCount {

namespace SpecialRefMetaData {
enum FLAG {
    kDead = 0  // src: alive-count binding tests for an unset flag.
};
}



namespace BSScript {
struct ErrorMessageVTable;

// src: RTTI
struct ICachedErrorMessage {
    const ErrorMessageVTable* vtable;
};
}

extern const BSScript::ErrorMessageVTable BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);
void BSFixedString_ctor(const char** cache);
void BSFixedString_dtor(const char** cache);

namespace BSScript {
namespace Internal {
// src: RTTI
template <class T>
struct CachedErrorMessageImpl : ICachedErrorMessage {
    T text;
    const char* cachedMessage;

    void Initialize(const ErrorMessageVTable& dispatch, T message)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = &dispatch;
        text = message;
        BSFixedString_ctor(&cachedMessage);
    }

    void Destroy()
    {
        BSFixedString_dtor(&cachedMessage);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};
}

class ErrorLogger {
public:
    enum Severity {
        kError = 2  // src: severity used for an invalid script argument.
    };
};

// src: PC_PDB_2019 0x1413aa840
class IVirtualMachine {
public:
    // src: PC_PDB_2019 0x14273fc70
    void PostCachedErrorToLogger(const ICachedErrorMessage& message, unsigned int stackID,
                                 ErrorLogger::Severity severity) const
    {
        typedef void (*PostError)(const IVirtualMachine*, const ICachedErrorMessage&, unsigned int,
                                  ErrorLogger::Severity);
        const size_t postErrorForStack = 60;
        reinterpret_cast<PostError>(vtable[postErrorForStack])(this, message, stackID, severity);
    }

private:
    typedef void (*VirtualFunction)();
    const VirtualFunction* vtable;
};

}

namespace GameScript {
namespace {
// src: PC_PDB_2019 0x1413aa840
unsigned int mem_Location_GetRefTypeAliveCount(BSScript::IVirtualMachine* apVM, unsigned int auiStackID,
                                               BGSLocation* apSelf, BGSLocationRefType* arg1)
{
    unsigned int uiretVal = 0;
    if (arg1) {
        uiretVal = apSelf->GetRefTypeFlagValueCount(arg1, SpecialRefMetaData::kDead, false, nullptr, true);
    } else {
        BSScript::Internal::CachedErrorMessageImpl<const char*> message;
        message.Initialize(BSScript_Internal_CachedErrorMessageImpl_char_vftable, "Cannot get a count from a None location ref type");
        apVM->PostCachedErrorToLogger(message, auiStackID, BSScript::ErrorLogger::kError);
        message.Destroy();
    }
    return uiretVal;
}
}
}
}   // namespace ns_GameScript_mem_Location_GetRefTypeAliveCount

// @f4 0x1413aacc0  game/script/bindings/BGSBGSLocationBindings.cpp:172
namespace ns_GameScript_mem_Location_IsLinkedLocation {
// GameScript::`anonymous namespace'::mem_Location_IsLinkedLocation  // src: PC_PDB_2019 0x1413aacc0
// Reports whether two locations are linked for a Papyrus script call.

// CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

struct BGSLocation;
struct BGSKeyword;

extern "C" {
extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_char_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor(BSFixedString* self);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* self);       // BSFixedString dtor  // src: PDB 1.10.155
void BSScript_IVirtualMachine_PostErrorToLogger_char_39_uint(IVirtualMachine* self, const char* text, unsigned int stackId, int severity);
bool BGSLocation_AreLocationsLinked(BGSLocation* self, BGSLocation* other, BGSKeyword* keyword);
}

namespace {

bool mem_Location_IsLinkedLocation(IVirtualMachine* apVM, unsigned int auiStackID, BGSLocation* apSelf,
                                   BGSLocation* arg1, BGSKeyword* arg2)  // src: PC_PDB_2019 0x1413aacc0
{
    bool result = false;
    if (arg1 == nullptr || apSelf == nullptr)
    {
        CachedErrorMessage msg;
        BSScript_ICachedErrorMessage_ctor(&msg);
        msg.vftable = BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        msg.Message = "Cannot evaluate links for None Location";
        BSFixedString_ctor(&msg.sCachedValue);

        // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
        ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
            apVM, &msg, auiStackID, 2);

        BSFixedString_dtor(&msg.sCachedValue);
        BSScript_ICachedErrorMessage_dtor(&msg);
    }
    else if (arg2 == nullptr)
    {
        BSScript_IVirtualMachine_PostErrorToLogger_char_39_uint(apVM, "Cannot evaluate links for None Keyword", auiStackID, BSScript::ErrorLogger::ERR_ERROR);
    }
    else
    {
        result = BGSLocation_AreLocationsLinked(apSelf, arg1, arg2);
    }
    return result;
}

}  // namespace
}   // namespace ns_GameScript_mem_Location_IsLinkedLocation

// @f4 0x1413aae60  game/script/bindings/BGSBGSLocationBindings.cpp:208
namespace ns_GameScript_mem_Location_SetKeywordData {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct IVirtualMachine {
    virtual void Slot00() {}
    virtual void SetLoader() {}
    virtual void SetLinkedCallback() {}
    virtual void Update() {}
    virtual void UpdateTasklets() {}
    virtual void SetOverstressed() {}
    virtual void IsCompletelyFrozen() {}
    virtual void RegisterObjectType() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void GetTypeIDForScriptObject() {}
    virtual void GetScriptObjectsWithATypeID() {}
    virtual void GetParentNativeType() {}
    virtual void TypeIsValid() {}
    virtual void ReloadType() {}
    virtual void TasksToJobs() {}
    virtual void CalculateFullReloadList() {}
    virtual void GetScriptStructType() {}
    virtual void GetScriptStructTypeNoLoad() {}
    virtual void GetChildStructTypes() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void CreateStruct() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void BindNativeMethod() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void ForEachBoundObject() {}
    virtual void FindBoundObject() {}
    virtual void MoveBoundObjects() {}
    virtual void ResetAllBoundObjects() {}
    virtual void CastObject() {}
    virtual void SetPropertyValue() {}
    virtual void GetPropertyValue() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void HandleImplementsEvent() {}
    virtual void AddEventRelay() {}
    virtual void RemoveEventRelay() {}
    virtual void RemoveAllEventRelays() {}
    virtual void SendEvent() {}
    virtual void DispatchStaticCall() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void DispatchUnboundMethodCall() {}
    virtual void IsWaitingOnLatent() {}
    virtual void ReturnFromLatent() {}
    virtual void GetErrorLogger() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void GetSavePatcherInterface() {}
    virtual void RegisterForLogEvent() {}
    virtual void UnregisterForLogEvent() {}
    virtual void RegisterForStatsEvent() {}
    virtual void UnregisterForStatsEvent() {}
    virtual void PostCachedErrorToLogger(void* errorMessage, unsigned int stackId, int severity) {}
};


struct Location;
struct BGSKeyword;

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

void BGSLocation_SetKeywordData(Location* object, BGSKeyword* keyword, float data);
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: sets the data of a keyword on the location, or reports a None keyword to the script VM.
void GameScript_mem_Location_SetKeywordData(IVirtualMachine* apVM, uint32_t auiStackID, Location* apSelf, BGSKeyword* arg1, float arg2)
{
    if (arg1 != 0) {
        BGSLocation_SetKeywordData(apSelf, arg1, arg2);
    }
    else {
        CachedErrorMessageImpl errorMessage;
        BSScript_ICachedErrorMessage_ctor(&errorMessage);
        errorMessage.vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        errorMessage.message = "Cannot set keyword data with a None keyword";
        BSFixedString_ctor(&errorMessage.name);
        apVM->PostCachedErrorToLogger(&errorMessage, auiStackID, 2);
        BSFixedString_dtor(&errorMessage.name);
        BSScript_ICachedErrorMessage_dtor(&errorMessage);
    }
}
}   // namespace ns_GameScript_mem_Location_SetKeywordData

// @f4 0x1413aaf00  game/script/bindings/BGSBGSLocationBindings.cpp:219
namespace ns_GameScript_BindBGSLocationTypeToScript {
// Provider whose eighth virtual method reads a value by index and name.  src: vtable
struct IVirtualMachine {
    virtual void slot0() = 0;
    virtual void SetLoader() = 0;
    virtual void SetLinkedCallback() = 0;
    virtual void Update() = 0;
    virtual void UpdateTasklets() = 0;
    virtual void SetOverstressed() = 0;
    virtual void IsCompletelyFrozen() = 0;
    virtual int RegisterObjectType(int index, const char* name) = 0;   // vtable entry at +0x38
};

struct BSTSmartPointer_BSScript_IVirtualMachine {
    IVirtualMachine* pPtr;
};

void GameScript_BindBGSLocationTypeToScript(BSTSmartPointer_BSScript_IVirtualMachine* apVM)
{
    apVM->pPtr->RegisterObjectType(0x6b, "Location");
}
}   // namespace ns_GameScript_BindBGSLocationTypeToScript

// @f4 0x1413aaf20  game/script/bindings/BGSBGSLocationBindings.cpp:226
namespace ns_GameScript_BindBGSLocationToScript {

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct BSTTuple_BSFixedString_BSScript_TypeInfo
{
    const char* First;
    ScriptType Second;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    BSTTuple_BSFixedString_BSScript_TypeInfo* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct IVirtualMachine
{
    virtual void Method00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Method22();
    virtual void Method23();
    virtual void CreateStruct();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_AddLinkedLocation();
NativeFunction* BSScript_NativeFunction1_ctor_BGSLocation_ArrayWrapper(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_GetAllLinkedLocations();
NativeFunction* BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData();
NativeFunction* BSScript_NativeFunction1_ctor_BGSLocationRefType(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_GetRefTypeAliveCount();
void GameScript_mem_Location_GetRefTypeDeadCount();
NativeFunction* BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_HasCommonParent();
NativeFunction* BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);
extern const void* const BSScript_NativeFunction0_BGSLocation_bool_vftable[];
void GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared();
NativeFunction* BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType();
NativeFunction* BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_IsChild();
void GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared();
void GameScript_mem_Location_IsLinkedLocation();
void GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded();
void GameScript_mem_Location_RemoveLinkedLocation();
extern const void* const BSScript_NativeFunction0_BGSLocation_void_vftable[];
void GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset();
extern const void* const BSScript_NativeFunction1_BGSLocation_void_bool_vftable[];
void GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared();
NativeFunction* BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_ctor(NativeFunction*, const char* name, const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine);
void GameScript_mem_Location_SetKeywordData();

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     IVirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, IVirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, isStatic, callback, dispatch, result) : 0;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          bool isStatic, NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(function, name, scriptClass, isStatic, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].Second = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, bool isStatic, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, isStatic, callback, dispatch, result, first) : 0;
}

void GameScript_BindBGSLocationToScript(IVirtualMachine*& apVM)
{
    AllocationContext context;
    context.Enter(0x17);

    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor, "AddLinkedLocation", "Location", GameScript_mem_Location_AddLinkedLocation, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_BGSLocation_ArrayWrapper, "GetAllLinkedLocations", "Location", GameScript_mem_Location_GetAllLinkedLocations, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ctor, "GetKeywordData", "Location", GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData, apVM));
    apVM->SetCallableFromTasklets("Location", "GetKeywordData", true);
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_BGSLocationRefType, "GetRefTypeAliveCount", "Location", GameScript_mem_Location_GetRefTypeAliveCount, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_ctor_BGSLocationRefType, "GetRefTypeDeadCount", "Location", GameScript_mem_Location_GetRefTypeDeadCount, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor, "HasCommonParent", "Location", GameScript_mem_Location_HasCommonParent, apVM));
    apVM->BindNativeMethod(NewFunction0("HasEverBeenCleared", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared, BSScript_NativeFunction0_BGSLocation_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ctor, "HasRefType", "Location", GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType, apVM));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ctor, "IsChild", "Location", GameScript_mem_Location_IsChild, apVM));
    apVM->BindNativeMethod(NewFunction0("IsCleared", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared, BSScript_NativeFunction0_BGSLocation_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_ctor, "IsLinkedLocation", "Location", GameScript_mem_Location_IsLinkedLocation, apVM));
    apVM->BindNativeMethod(NewFunction0("IsLoaded", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded, BSScript_NativeFunction0_BGSLocation_bool_vftable, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_ctor, "RemoveLinkedLocation", "Location", GameScript_mem_Location_RemoveLinkedLocation, apVM));
    apVM->BindNativeMethod(NewFunction0("Reset", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset, BSScript_NativeFunction0_BGSLocation_void_vftable, ScriptType::kNone));
    apVM->BindNativeMethod(NewFunction1("SetCleared", "Location", false, GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared, BSScript_NativeFunction1_BGSLocation_void_bool_vftable, ScriptType::kNone, ScriptType::kBoolean));
    apVM->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_ctor, "SetKeywordData", "Location", GameScript_mem_Location_SetKeywordData, apVM));
    apVM->SetCallableFromTasklets("Location", "SetKeywordData", true);

    context.Leave();
}
}   // namespace ns_GameScript_BindBGSLocationToScript

// @f4 0x1413ab790  game/script/bindings/BGSBGSLocationBindings.cpp:230
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData {
class BGSKeyword;
class BGSLocation;
void BGSLocation_GetKeywordData(void*, void*);

void GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData(void*, void*, BGSLocation* apSelf, BGSKeyword* arg1)
{
    BGSLocation_GetKeywordData(apSelf, arg1);
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_GetKeywordData_Location_GetKeywordData

// @f4 0x1413ab7b0  game/script/bindings/BGSBGSLocationBindings.cpp:234
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared {
struct BGSLocation
{
    unsigned char unknown[0x135];
    unsigned char bEverCleared;
};

unsigned char GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared(void*, void*, const BGSLocation* apSelf)
{
    return apSelf->bEverCleared;
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasEverBeenCleared_Location_HasEverBeenCleared

// @f4 0x1413ab7c0  game/script/bindings/BGSBGSLocationBindings.cpp:235
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "HasRefType" (native function of the script class Location)
bool HasRefType(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apSelf, BGSLocationRefType* arg1)
{
    return apSelf->HasRefType(arg1, 0);
}

}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_HasRefType_Location_HasRefType

// @f4 0x1413ab7e0  game/script/bindings/BGSBGSLocationBindings.cpp:237
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared {
struct BGSLocation
{
    unsigned char unknown[0x134];
    unsigned char bCleared;
};

unsigned char GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared(void*, void*, const BGSLocation* apSelf)
{
    return apSelf->bCleared;
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsCleared_Location_IsCleared

// @f4 0x1413ab7f0  game/script/bindings/BGSBGSLocationBindings.cpp:239
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded {
namespace BSScript {
class IVirtualMachine;
}

class BGSLocation : public TESForm
{
public:
    uint64_t unk20, strFullName, unk30, unk38, pKeywordsA, unk48, pParentLoc, pUnreportedCrimeFaction;
    uint64_t pMusicType, pZone, unk70, unk78, SpecialRefsA_pBuffer, unk88, unk90, UniqueNPCsA_pBuffer;
    uint64_t unka0, unka8, pOverrideData, NewUnloadedRefsA_pBuffer, unkc0, unkc8, NewSpecialRefsA_pBuffer, unkd8;
    uint64_t unke0, spPromoteRefsTask, PromotedRefsArray_pBuffer, unkf8, unk100;
    volatile int iLoadedCount;   // 0x108, changed by several threads
    unsigned int uiFileOffset;
    uint64_t KeywordDataA_pBuffer, unk118, unk120, LocLoadedLock;
    unsigned int uiLastChecked;
    bool bCleared;   // 0x134
    bool bEverCleared;   // 0x135
};

namespace GameScript {

// src: STRING "IsLoaded" (native function of the script class Location)
bool IsLoaded(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apSelf)
{
    return apSelf->iLoadedCount > 0;
}

}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_IsLoaded_Location_IsLoaded

// @f4 0x1413ab810  game/script/bindings/BGSBGSLocationBindings.cpp:241
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset {
class BGSLocation;
// Same code as 0x14088d7f0 (matched). Original: GameScript::BindBGSLocationToScript::mem_Location_Reset::Location_Reset

void BGSLocation_Reset(void*, void*, void*);

void GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset(void* apArg1, void* apArg2, BGSLocation* apSelf)
{
    BGSLocation_Reset(apSelf, apArg2, apSelf);
}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_Reset_Location_Reset

// @f4 0x1413ab820  game/script/bindings/BGSBGSLocationBindings.cpp:242
namespace ns_GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared {
namespace BSScript {
class IVirtualMachine;
}


namespace GameScript {

// src: STRING "SetCleared" (native function of the script class Location)
void SetCleared(BSScript::IVirtualMachine*, unsigned int, BGSLocation* apSelf, bool arg1)
{
    apSelf->SetLocationCleared(arg1);
}

}
}   // namespace ns_GameScript_BindBGSLocationToScript_mem_Location_SetCleared_Location_SetCleared

// @f4 0x1413ab840  bsscript/bsscripttypetraitsobject.inl:44
namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings {
struct Object {
    virtual void DeleteThis(uint32_t flag);

    long refCount;

    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }
};

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    TypeInfo() {}

    explicit TypeInfo(uint32_t code) { Init(code); }

    void Init(uint32_t code) {
        uData = 0;
        value.type = code;
    }
};

// A script variable: type descriptor and an eight byte value.
struct Variable {
    TypeInfo VarType;
    uint64_t uiValue;

    Variable() : VarType(0) { uiValue = 0; }
};

struct BSScript_Variable {
    TypeInfo VarType;
    uint64_t uiValue;
};

struct ObjectTypeInfo {
    uint8_t field_00[0x10];
    uint8_t field_10[8];
};

struct IObjectHandlePolicy {
    virtual void slot_00();
    virtual void HandleIsType();
    virtual void GetHandleType();
    virtual void IsHandleLoaded();
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void* GetHandleForObject(uint32_t code, void* name);
};

struct IVirtualMachine {
    virtual void slot_00();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void slot_08();
    virtual bool GetScriptObjectType(uint32_t code, Object** out);
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void GetTypeIDForScriptObject();
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void slot_16();
    virtual bool CreateObject(void* key, Object** out);
    virtual void CreateStruct();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void BindNativeMethod();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void ForEachBoundObject();
    virtual bool FindBoundObject(void* handle, void* key, void* arg, Object** out, bool flag);
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void slot_25();
    virtual void slot_26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* result, Object** object, int flag);
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(TypeInfo* type);
void* BSFixedString_QString(void* key);
void BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings(Object** object, void* name, IObjectHandlePolicy* factory, IVirtualMachine* context);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* result, ObjectTypeInfo* info, int flag);
void BSScript_Variable_Cleanup(BSScript_Variable* variable);
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, Object** object);
int BSScript_Object_DecRef(Object* object);
void BSScript_Object_dtor(Object* object);
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Drops one reference and frees the object when it was the last.
inline void ReleaseObject(Object* object)
{
    if (object != 0) {
        if (BSScript_Object_DecRef(object) == 0) {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }
}
// Finds or builds an object for a name and stores it in a variable.
Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings(void* name, IVirtualMachine* arVM)
{
    Variable result;
    if (name != 0) {
        Object* owner = 0;
        TypeInfo buffer;
        TypeInfo one;
        TypeInfo* source;
        if (arVM->GetScriptObjectType(0x6b, &owner)) {
            source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&buffer, &owner, 0);
        } else {
            one.Init(1);
            source = &one;
        }
        TypeInfo type = *source;
        if (owner != 0)
            owner->DecRef();
        ObjectTypeInfo* info = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        Object* pnewObj = 0;
        void* handle = arVM->GetObjectHandlePolicy()->GetHandleForObject(0x6b, name);
        void* key = BSFixedString_QString(&info->field_10);
        if (!arVM->FindBoundObject(handle, key, 0, &pnewObj, false)) {
            if (arVM->CreateObject(&info->field_10, &pnewObj)) {
                if (pnewObj != 0)
                    BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings(&pnewObj, name, arVM->GetObjectHandlePolicy(), arVM);
            }
        }
        if (pnewObj != 0) {
            TypeInfo other;
            TypeInfo newType = *BSScript_TypeInfo_ctor_ObjectTypeInfo(&other, info, 0);
            BSScript_Variable old;
            old.VarType = result.VarType;
            result.VarType = newType;
            old.uiValue = result.uiValue;
            result.uiValue = 0;
            BSScript_Variable_Cleanup(&old);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &pnewObj);
        }
        ReleaseObject(pnewObj);
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSLocation_BGSBGSLocationBindings

// @f4 0x1413aba70  bsscript/bsscripttypetraitsobject.inl:21
namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings {
namespace BSScript {

class ObjectTypeInfo {
public:
    virtual ~ObjectTypeInfo();

    volatile long refCount; // 08
    BSFixedString name;     // 10
};

class Object {
public:
    void* unk00;              // 00
    ObjectTypeInfo* typeInfo; // 08
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual bool GetHandleType(uint64_t handle, uint32_t& typeId);
    virtual bool IsHandleLoaded(uint64_t handle);
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle);
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void SetLoader();
    virtual void SetLinkedCallback();
    virtual void Update();
    virtual void UpdateTasklets();
    virtual void SetOverstressed();
    virtual void IsCompletelyFrozen();
    virtual void RegisterObjectType();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void GetScriptObjectsWithATypeID();
    virtual void GetParentNativeType();
    virtual void TypeIsValid();
    virtual void ReloadType();
    virtual void TasksToJobs();
    virtual void CalculateFullReloadList();
    virtual void GetScriptStructType();
    virtual void GetScriptStructTypeNoLoad();
    virtual void GetChildStructTypes();
    virtual void Unk16();
    virtual void Unk17();
    virtual void CreateStruct();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void BindNativeMethod();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void ForEachBoundObject();
    virtual void FindBoundObject();
    virtual void MoveBoundObjects();
    virtual void ResetAllBoundObjects();
    virtual void CastObject();
    virtual void SetPropertyValue();
    virtual void GetPropertyValue();
    virtual void Unk25();
    virtual void Unk26();
    virtual void HandleImplementsEvent();
    virtual void AddEventRelay();
    virtual void RemoveEventRelay();
    virtual void RemoveAllEventRelays();
    virtual void SendEvent();
    virtual void DispatchStaticCall();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void DispatchUnboundMethodCall();
    virtual void IsWaitingOnLatent();
    virtual void ReturnFromLatent();
    virtual void GetErrorLogger();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative(BSScript::Object** object, const void* akCObj, BSScript::IObjectHandlePolicy* akHandlePolicy,
                              BSScript::IVirtualMachine* arVM)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (arVM->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = akHandlePolicy->GetHandleForObject(0x6b, akCObj);
        if (akHandlePolicy->HandleIsType(typeId, handle) || handle == akHandlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(arVM->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSBGSLocationBindings

// @f4 0x1413abb40  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.


struct BSTScatterTableKernel
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (uiSize - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != pTerminator);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings(BSTScatterTableKernel* table, ScatterEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey, unsigned char* aValue)
{
    ScatterEntry* entry = table->FindEntry(apTable, auiHashValue, *aKey);
    bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings

// @f4 0x1413abbb0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BGSLocation_BSTScatterTableHeapAllocator {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSLocation_BSTScatterTableHeapAllocator(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* pentry = owner->entries;
    if (pentry != 0) {
        uint32_t uisize = owner->count;
        while (uisize != 0) {
            uisize--;
            if (pentry->handle != 0) {
                aFunctor(pentry, pentry->payload);
                pentry->handle = 0;
            }
            pentry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSLocation_BSTScatterTableHeapAllocator

// @f4 0x1413abef0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor {
struct BSTScatterTableEntry_BGSLocation_ptr_bool
{
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_BGSLocation_ptr_bool* pNext;
};

struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry_BGSLocation_ptr_bool* pTerminator;
};

extern BSTScatterTableEntry_BGSLocation_ptr_bool* BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSLocation_ptr_bool* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline void Fill(BSTScatterTableEntry_BGSLocation_ptr_bool* entry, BSTScatterTableEntry_BGSLocation_ptr_bool* next, const uint64_t* key, const uint8_t* value)
{
    entry->Key = *key;
    entry->Value = *value;
    entry->pNext = next;
}

inline BSTScatterTableEntry_BGSLocation_ptr_bool* Find(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSLocation_ptr_bool* start, const uint64_t* key)
{
    BSTScatterTableEntry_BGSLocation_ptr_bool* entry = start;
    do {
        if (entry->Key == *key) {
            return entry;
        }
        entry = entry->pNext;
    } while (entry != table->pTerminator);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(BSTScatterTableKernel* table, BSTScatterTableEntry_BGSLocation_ptr_bool* entries, uint32_t auiHashValue, const uint64_t* aKey, const uint8_t* aValue)
{
    bool inserted = false;
    if (entries) {
        BSTScatterTableEntry_BGSLocation_ptr_bool* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->pNext) {
            Fill(phead, table->pTerminator, aKey, aValue);
            --table->uiFree;
            inserted = true;
        } else {
            BSTScatterTableEntry_BGSLocation_ptr_bool* found = Find(table, phead, aKey);
            if (found) {
                found->Value = *aValue;
                inserted = true;
            } else {
                BSTScatterTableEntry_BGSLocation_ptr_bool* pentry = BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(table, entries);
                if (pentry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC_uint64(&residentHash, phead->Key, 0);
                    BSTScatterTableEntry_BGSLocation_ptr_bool* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
                    if (phead == pcoll) {
                        Fill(pentry, phead->pNext, aKey, aValue);
                        phead->pNext = pentry;
                    } else {
                        while (pcoll->pNext != phead) {
                            pcoll = pcoll->pNext;
                        }
                        memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                        pcoll->pNext = pentry;
                        Fill(phead, table->pTerminator, aKey, aValue);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor

// @f4 0x1413ac060  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BGSLocation_bool(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSLocation_bool(table);
    }
}

// @f4 0x1413ac0f0  bsscript/bsscriptarraywrapper.h:31
namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_IVirtualMachine {
class BGSLocation;

namespace BSScript {

class IVirtualMachine;

// The script type descriptor (8 bytes; non-trivially copyable, so it is
// returned through a hidden pointer).  src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo {
public:
    uint64_t m_uValue;

    TypeInfo(const TypeInfo& aRhs) : m_uValue(aRhs.m_uValue) {}
};

// The script variable: an 8-byte value/type union plus an object pointer.
// src: PC_PDB_2019 (BSScript::Variable)
class Variable {
public:
    Variable() {}

    Variable& operator=(TypeInfo aType);

    union {
        uint64_t m_uValue;   // +0x00
        uint32_t m_eType;    // +0x00 (low dword)
    };
    void* m_pObject;         // +0x08

private:
    void Cleanup();
};

// Installs a new type, releasing whatever value the variable held.  The old
// value is lifted out field by field, interleaved with the new one, so the
// two 8-byte halves are copied in order.
inline Variable& Variable::operator=(TypeInfo aType)
{
    Variable old;
    old.m_uValue = m_uValue;
    m_uValue = aType.m_uValue;
    old.m_pObject = m_pObject;
    m_pObject = 0;
    old.Cleanup();
    return *this;
}

// src: PC_PDB_2019 0x1413ac0f0 (BSScript::ArrayWrapper<BGSLocation*>)
template <class T>
class ArrayWrapper : public Variable {
public:
    ArrayWrapper(IVirtualMachine& arVM);

    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

}

// The array type for this element type, and the release of the old value.
// src: PC_PDB_2019 (their decorated names bind to 0x1413ae9a0 / 0x1426f0960)

template <class T>
BSScript::ArrayWrapper<T>::ArrayWrapper(BSScript::IVirtualMachine& arVM)
{
    m_uValue = 0;
    m_eType = 0;
    m_pObject = 0;

    Variable::operator=(QTypeInfo(arVM));
}

template BSScript::ArrayWrapper<BGSLocation*>::ArrayWrapper(BSScript::IVirtualMachine& arVM);
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_IVirtualMachine

// @f4 0x1413ac150  bsscript/bsscriptarraywrapper.h:57
namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_BGSBGSLocationBindings {
void BSScript_Variable_Assign(void*);

void* BSScript_ArrayWrapper_BGSLocation_ctor(void* apArg1)
{
    *(uintptr_t*)apArg1 = 0;
    *(int*)apArg1 = 0;
    *(uintptr_t*)((uint8_t*)apArg1 + 8) = 0;
    BSScript_Variable_Assign(apArg1);
    return apArg1;
}
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_ctor_BGSBGSLocationBindings

// @f4 0x1413ac290  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSLocation_void_ctor {
extern __declspec(thread) unsigned int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* apThis, const char* apName, const char* apObject, bool abStatic, unsigned int auiParams);
extern void* BSScript_NativeFunction0_BGSLocation_void_vftable[];
struct TypeInfo
{
	unsigned __int64 uiRaw;
	TypeInfo(unsigned int auiType) : uiRaw(0) { *reinterpret_cast<unsigned int*>(&uiRaw) = auiType; }
};
struct Param
{
	void* pName;
	TypeInfo kType;
};
struct ContextScope
{
	unsigned int uiSaved;
	ContextScope(unsigned int auiContext) { uiSaved = etMemContextS; etMemContextS = auiContext; }
	~ContextScope() { etMemContextS = uiSaved; }
};
struct VDescTable
{
	Param* pEntries;
	Param& operator[](unsigned int i) { return pEntries[i]; }
};
struct NativeFunction
{
	void** vptr;
	char pad08[0x20];
	TypeInfo kRetType;
	VDescTable kParams;
	char pad38[0x18];
	void* pCallback;
};

NativeFunction* BSScript_NativeFunction0_BGSLocation_void_ctor(NativeFunction* apThis, const char* asName, const char* asObjName, void* apStub,
    const BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>& apVM)
{
	BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(apThis, asName, asObjName, false, 0);
	apThis->pCallback = apStub;
	apThis->vptr = BSScript_NativeFunction0_BGSLocation_void_vftable;
	{
		ContextScope kScope(0x12);
		apThis->kRetType = TypeInfo(0);
	}
	return apThis;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_ctor

// @f4 0x1413ac310  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_ctor {
extern char BSScript_NativeFunction0_BGSLocation_bool_vftable;
extern __declspec(thread) int etMemContextS;
void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(void* object, void* first, void* second, int third, int fourth);

struct TypeInfo {
    struct Fields {
        uint32_t type;
        uint32_t field_04;
    };
    TypeInfo() { uData = 0; }
    union {
        uint64_t uData;
        Fields fields;
    };
};

struct ScopedTag {
    int previous;
    ScopedTag(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~ScopedTag() { etMemContextS = previous; }
};

struct Function {
    void* vtable;
    char field_08[0x20];
    TypeInfo kRetType;
    char field_30[0x20];
    void* callback;
};

// Constructs a function object: base setup, vtable, callback and return type.
Function* BSScript_NativeFunction0_BGSLocation_bool_ctor(Function* object, void* asName, void* asObjName, void* apStub,
    const BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>& apVM) {
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 0);
    object->callback = apStub;
    object->vtable = &BSScript_NativeFunction0_BGSLocation_bool_vftable;
    TypeInfo code;
    code.fields.type = 5;
    ScopedTag scope(5);
    object->kRetType = code;
    return object;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_ctor

// @f4 0x1413ac690  bsscript/bsscriptnativefunctionimpl.inl:56
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_ctor {
extern char BSScript_NativeFunction1_BGSLocation_void_bool_vftable;
extern __declspec(thread) int etMemContextS;

// An eight byte type descriptor: the type code and a reserved word.
union TypeInfo {
    uint64_t uData;

    struct {
        uint32_t type;
        uint32_t reserved;
    } value;

    explicit TypeInfo(uint32_t code) {
        uData = 0;
        value.type = code;
    }

    ~TypeInfo() { uData = 0; }
    TypeInfo& operator=(const TypeInfo& other) { uData = other.uData; return *this; }
};

struct BSTTuple_BSFixedString_BSScript_TypeInfo {
    uint64_t First;
    TypeInfo Second;
};

struct ScopeObject {
    void* vtable;
    uint8_t field_08[0x20];
    TypeInfo kRetType;
    BSTTuple_BSFixedString_BSScript_TypeInfo* kDescTable_pEntries;
    uint8_t field_38[0x18];
    void* pStub;
};

struct AllocationTagScope {
    int previous;
    explicit AllocationTagScope(int tag) {
        previous = etMemContextS;
        etMemContextS = tag;
    }
    ~AllocationTagScope() { etMemContextS = previous; }
};

void BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(ScopeObject* object, void* first, void* second, void* third, int flag);

// Constructs the object, then fills two type descriptors under a tag scope.
ScopeObject* BSScript_NativeFunction1_BGSLocation_void_bool_ctor(ScopeObject* object, void* asName, void* asObjName, void* apStub,
    const BSTSmartPointer<BSScript::IVirtualMachine,BSTSmartPointerIntrusiveRefCount>& apVM)
{
    BSScript_NF_util_NativeFunctionBase_ctor_BSScriptNativeFunction_2(object, asName, asObjName, 0, 1);
    object->vtable = &BSScript_NativeFunction1_BGSLocation_void_bool_vftable;
    object->pStub = apStub;
    AllocationTagScope scope(0x12);
    object->kRetType = TypeInfo(0);
    BSTTuple_BSFixedString_BSScript_TypeInfo* owner = object->kDescTable_pEntries;
    owner->Second = TypeInfo(5);
    return object;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_ctor

// @f4 0x1413acdc0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BGSLocation_bool {
struct BSTScatterTableEntry_BGSLocation_ptr_bool
{
    void* key;
    void* value;
    BSTScatterTableEntry_BGSLocation_ptr_bool* pNext;
};

struct TableSize
{
    uint32_t uiSize;
    uint32_t uiFree;
};

struct ScatterTable
{
    uint32_t allocatorFlags;
    TableSize size;
    uint32_t nextFree;
    BSTScatterTableEntry_BGSLocation_ptr_bool* chainEnd;
    void* allocator;
    BSTScatterTableEntry_BGSLocation_ptr_bool* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void BSTScatterTableKernel_NoOpFunctor_BGSLocation_bool(void** key, void** value);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeEntries(BSTScatterTableEntry_BGSLocation_ptr_bool* entries)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, entries, false);
}

void BSTScatterTableBase_dtor_BGSLocation_bool(ScatterTable* table)
{
    BSTScatterTableEntry_BGSLocation_ptr_bool* entry = table->entries;
    const uint64_t emptySize = 0;
    if (entry)
    {
        uint32_t remaining = table->size.uiSize;
        while (remaining)
        {
            --remaining;
            if (entry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSLocation_bool(&entry->key, &entry->value);
                entry->pNext = 0;
            }
            ++entry;
        }
        FreeEntries(table->entries);
        memcpy(&table->size, &emptySize, sizeof(table->size));
        table->entries = 0;
    }
    else
    {
        memcpy(&table->size, &emptySize, sizeof(table->size));
    }
    table->nextFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSLocation_bool

// @f4 0x1413acf70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_bool {
struct BSTScatterTableEntry_BGSLocation_ptr_bool { char pad00[0x10]; BSTScatterTableEntry_BGSLocation_ptr_bool* pNext; };   // the members used here

extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_bool(BSTScatterTableEntry_BGSLocation_ptr_bool* self, uint32_t flags) {
    self->pNext = nullptr;
    if (flags & 1) {
        HeapFree(reinterpret_cast<void**>(self));
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSLocation_bool

// @f4 0x1413acfc0
namespace ns_BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor {
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

class LocationNativeFunction;

void BSScript_NF_util_NativeFunctionBase_dtor(LocationNativeFunction* object);

// Papyrus native function on BGSLocation taking no arguments.
class LocationNativeFunction
{
public:
    LocationNativeFunction* BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor(uint32_t flags);
};

// Deleting destructor: runs the destructor and frees the object when asked to.
LocationNativeFunction* LocationNativeFunction::BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor(uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(this);
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_scalar_deleting_dtor

// @f4 0x1413ad020
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction0_BGSLocation_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_scalar_deleting_dtor

// @f4 0x1413ad080
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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

// @f4 0x1413ad0e0
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_BGSKeyword {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSScript_NF_util_NativeFunctionBase_dtor(void* self);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Destroys the object, then frees its memory when the low flag bit is set.
void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_BGSKeyword(void* self, uint32_t flags)
{
    BSScript_NF_util_NativeFunctionBase_dtor(self);

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }

    return self;
}
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_BGSKeyword

// @f4 0x1413ad140
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_ArrayWrapper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_ArrayWrapper(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_ArrayWrapper

// @f4 0x1413ad1a0
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_BGSLocation_void_bool_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_scalar_deleting_dtor

// @f4 0x1413ad200
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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

// @f4 0x1413ad260
namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool_BGSLocationRefType {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool_BGSLocationRefType(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction1_scalar_deleting_dtor_BGSLocation_bool_BGSLocationRefType

// @f4 0x1413ad2c0
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation

// @f4 0x1413ad320
namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_BGSKeyword_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_BGSKeyword_float(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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
}   // namespace ns_BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_BGSKeyword_float

// @f4 0x1413ad380
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_NF_util_NativeFunctionBase_dtor(void*, int);

void* BSScript_NativeFunction2_scalar_deleting_dtor_BGSLocation_bool_BGSKeyword(void* apArg1, int apArg2)
{
    BSScript_NF_util_NativeFunctionBase_dtor(apArg1, apArg2);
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

// @f4 0x1413ad3e0  bscore/BSTScatterTable.h:1665
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_bool {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSLocation_bool(ArrayAllocator*, uint32_t auiCount)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, auiCount * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSLocation_bool

// @f4 0x1413ad6b0  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0 {
extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern PapyrusVariable BSScript_Variable_QNoneValue_noneVar;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();
extern "C" int atexit_atonexit(void (*func)());
extern "C" void* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(void* stack, void* vm);
extern "C" void BSScript_Variable_Assign(PapyrusVariable* variable, const PapyrusVariable* other);
extern "C" void BSScript_Variable_Cleanup(PapyrusVariable* variable);

typedef void (*NativeFunction1413ad6b0)(void* vm, uint32_t stackID, void* argument);

// src: reasoned name (unpacks one argument, calls the static native function pointer, then resets the result to none)
bool CallNativeFunction_1413ad6b0(void* arSelf, NativeFunction1413ad6b0 apStub, void* apVM, uint32_t auiStackID, PapyrusVariable* arRetValue)
{
    bool succeeded = true;
    void* self = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self);
    else
        succeeded = false;
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.rawType = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    PapyrusVariable none;
    BSScript_Variable_Assign(&none, &BSScript_Variable_QNoneValue_noneVar);
    uint64_t swapped = arRetValue->rawType;
    arRetValue->rawType = none.rawType;
    none.rawType = swapped;
    swapped = none.value;
    none.value = arRetValue->value;
    arRetValue->value = swapped;
    BSScript_Variable_Cleanup(&none);
    return succeeded;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0

// @f4 0x1413ad790  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float {
union TypeInfo
{
    uint64_t encoding;
    uint32_t tag;

    TypeInfo() : encoding(0) { tag = 0; }
};

struct Variable
{
    TypeInfo VarType;
    uint64_t uiValue;

    Variable() : VarType(), uiValue(0) {}
};

struct ScriptObject;
struct ScriptVm;
struct ScriptArguments;
typedef void (*NativeCallback)(ScriptVm* vm, uint32_t stackId, ScriptObject* target,
                               ScriptArguments* arguments, float input);

extern Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;

ScriptObject* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable* receiver, ScriptVm* vm);
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*cleanup)());
void BSScript_Variable_Assign(Variable* destination, const Variable* source);
void BSScript_Variable_Cleanup(Variable* value);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float(const Variable* arSelf, NativeCallback apStub, ScriptArguments* p1,
                   float p2, ScriptVm* apVM, uint32_t auiStackID, Variable* arRetValue)
{
    bool invoked = true;
    ScriptObject* self = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1, p2);
    else
        invoked = false;

    const uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(static_cast<uint8_t>(flags) & 1))
    {
        BSScript_Variable_QNoneValue_noneVar.VarType.encoding = 0;
        BSScript_Variable_QNoneValue_noneVar.VarType.tag = 0;
        BSScript_Variable_QNoneValue_noneVar.uiValue = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags | 1;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }

    Variable temporary;
    BSScript_Variable_Assign(&temporary, &BSScript_Variable_QNoneValue_noneVar);
    std::swap(arRetValue->VarType.encoding, temporary.VarType.encoding);
    std::swap(temporary.uiValue, arRetValue->uiValue);
    BSScript_Variable_Cleanup(&temporary);
    return invoked;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float

// @f4 0x1413ad890  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, void* extra, void* secondExtra);

Item* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0(ItemSource* arSelf, ItemCallback apStub, void* p1, void* p2, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1, p2);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0

// @f4 0x1413ad990  bsscript/bsscriptnativefunctionimpl.inl:112
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSScript_NativeFunction1_StubHandler_CallStub_BGSSoundCategorySnapshot: looks up the item for a context and hands it to a callback with one extra float; then the script
// result is reset to a copy of the empty value (a static built on first use). Returns false when no item is found.
// Variable and TypeInfo are private stand-ins after CommonLibF4 (BSScript.h); the item and its source are opaque.

class Item;
class ItemSource;

class TypeInfo
{
public:
    TypeInfo(uint32_t type) { data.rawType = type; }

    union D
    {
        D() : uData(0) {}

        uint32_t rawType;
        void* uData;
    } data;
};

class Variable;
void BSScript_Variable_Assign(Variable* variable, const Variable* source);   // VMValue::Set (src: F4SE 0.6.23 PapyrusValue.h)
void BSScript_Variable_Cleanup(Variable* variable);                          // VMValue::Destroy (src: F4SE 0.6.23 PapyrusValue.h)

class Variable
{
public:
    Variable() : VarType(0) { uiValue.p = 0; }
    Variable(const Variable& source) : VarType(0) { uiValue.p = 0; BSScript_Variable_Assign(this, &source); }
    ~Variable() { BSScript_Variable_Cleanup(this); }

    void Swap(Variable& other)
    {
        TypeInfo type = VarType;
        VarType = other.VarType;
        other.VarType = type;
        void* p = uiValue.p;
        uiValue.p = other.uiValue.p;
        other.uiValue.p = p;
    }

    TypeInfo VarType;
    union
    {
        void* p;
    } uiValue;
};

extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;   // guard bit of the empty value
extern Variable BSScript_Variable_QNoneValue_noneVar;   // the empty value
void atexit_BSScript_Variable_QNoneValue_noneVar();            // its destructor, run at exit
int atexit_atonexit(void (*function)());   // atexit

static inline const Variable& EmptyVariable()
{
    if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        new (&BSScript_Variable_QNoneValue_noneVar) Variable;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    return BSScript_Variable_QNoneValue_noneVar;
}

typedef void (*ItemCallback)(void* context, uint32_t argument, Item* item, bool extra);

Item* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(ItemSource* source, void* context);

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings(ItemSource* arSelf, ItemCallback apStub, bool p1, void* apVM, uint32_t auiStackID,
                   Variable* arRetValue)
{
    bool found = true;
    Item* self = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, apVM);
    if (self)
        apStub(apVM, auiStackID, self, p1);
    else
        found = false;
    Variable empty(EmptyVariable());
    empty.Swap(*arRetValue);
    return found;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings

// @f4 0x1413ada70  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

namespace BSScript
{
	namespace Internal
	{
		class VirtualMachine;
	}
}

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413ada70
{
	TypeInfo_1413ada70() {}
	explicit TypeInfo_1413ada70(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413ada70(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	// src: PC_PDB_2019 BSScript::Variable
	TypeInfo_1413ada70 VarType;  // 00
	// src: PC_PDB_2019 BSScript::Variable
	uint64_t uiValue;            // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a no-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it and stores the boolean result in arRetValue.
// Returns false when the object cannot be resolved.
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool(Variable_14139e0e0& arSelf, bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*),
	BSScript::Internal::VirtualMachine* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool

// @f4 0x1413adb30  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2 {
// The object the native function is bound to.
struct Self_1413adb30;
// The native function's one argument; only passed on by reference here.
struct Param_1413adb30;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413adb30;
struct VirtualMachine_1413adb30;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413adb30
{
	TypeInfo_1413adb30() {}
	explicit TypeInfo_1413adb30(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413adb30(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413adb30 VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2(BSScript_Variable& arSelf,
	bool (*apStub)(IVirtualMachine_1413adb30*, unsigned int, Self_1413adb30*, const Param_1413adb30&), const Param_1413adb30& p1,
	VirtualMachine_1413adb30* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Self_1413adb30* self = reinterpret_cast<Self_1413adb30*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (self) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine_1413adb30*>(apVM), auiStackID, self, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2

// @f4 0x1413adc00  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword {
// src: RTTI
class Actor;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// The script virtual machine's interface as the native stubs see it; only passed on here.
struct IVirtualMachine_14139e0e0;

// The script variable as the unit's object lookup takes it; only passed on by reference here.
struct Variable_14139e0e0;

// The virtual machine as the stub handlers receive it; only passed on here.
struct VirtualMachine_1413adc00;

// The native function's two arguments; only passed on here.
struct Param1_1413adc00;
struct Param2_1413adc00;

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413adc00
{
	TypeInfo_1413adc00() {}
	explicit TypeInfo_1413adc00(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413adc00(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413adc00 VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& arVariable, IVirtualMachine_14139e0e0& arVM);

// The native call stub for a two-argument script function on an actor that returns a boolean.
// Resolves the bound object, calls the native stub on it with the two arguments and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword(Variable_14139e0e0& arSelf,
	bool (*apStub)(IVirtualMachine_14139e0e0*, unsigned int, Actor*, Param1_1413adc00*, Param2_1413adc00*),
	Param1_1413adc00* p1, Param2_1413adc00* p2,
	VirtualMachine_1413adc00* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Actor* pSelf = BSScript_TypeTraits_BGSLocation_ExtractFromVariable(arSelf, *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM));
	bool bSuccess = false;
	if (pSelf) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM), auiStackID, pSelf, p1, p2));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword

// @f4 0x1413adcd0  bsscript/bsscriptnativefunctionimpl.inl:83
namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType {
// The object the native function is bound to.
struct Self_1413adcd0;
// The native function's one argument; only passed on by reference here.
struct Param_1413adcd0;
// The virtual machine as the native stubs see it; only passed on here.
struct IVirtualMachine_1413adcd0;
struct VirtualMachine_1413adcd0;

// src: RTTI
class Actor;
struct Variable_14139e0e0;
struct IVirtualMachine_14139e0e0;

// The unit's script variable type; only passed on by address here.
struct Variable;

// Releases whatever the script variable holds and resets it to none.
void BSScript_Variable_Cleanup(Variable* variable);

// A script variable's type word: a raw type code in the low half.
struct TypeInfo_1413adcd0
{
	TypeInfo_1413adcd0() {}
	explicit TypeInfo_1413adcd0(uint32_t aeType) : uData(0) { eRawType = aeType; }

	// Returns the raw type code.
	uint32_t BSScript_TypeInfo_GetRawType() const;

	union
	{
		uint32_t eRawType;
		uint64_t uData;
	};
};

// A script variable: a type word and a value word. Releases its contents when it goes out of scope.
struct BSScript_Variable
{
	enum { kRawTypeBool = 5 };

	// Builds a boolean variable.
	explicit BSScript_Variable(int abValue)
	{
		uiValue = 0;
		VarType = TypeInfo_1413adcd0(kRawTypeBool);
		SetBool(static_cast<uint8_t>(abValue));
	}

	~BSScript_Variable() { BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(this)); }

	// Stores a boolean when the variable has the boolean type.
	void SetBool(uint8_t abValue)
	{
		if (VarType.BSScript_TypeInfo_GetRawType() == kRawTypeBool)
			uiValue = abValue != 0;
	}

	// Takes over the other variable's contents by exchanging them with its own.
	BSScript_Variable& operator=(BSScript_Variable&& arOther)
	{
		std::swap(arOther.VarType, VarType);
		std::swap(arOther.uiValue, uiValue);
		return *this;
	}

	TypeInfo_1413adcd0 VarType;  // 00
	uint64_t uiValue;          // 08
};

// Resolves the script variable holding the bound object to the native object, or null.
Actor* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const Variable_14139e0e0& apVariable, IVirtualMachine_14139e0e0& apVM);

// Resolves the bound object, calls the native stub on it with the one argument and stores the boolean
// result in arRetValue. Returns false when the object cannot be resolved.
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType(BSScript_Variable& arSelf,
	bool (*apStub)(IVirtualMachine_1413adcd0*, unsigned int, Self_1413adcd0*, const Param_1413adcd0&), const Param_1413adcd0& p1,
	VirtualMachine_1413adcd0* apVM, unsigned int auiStackID, BSScript_Variable& arRetValue)
{
	Self_1413adcd0* self = reinterpret_cast<Self_1413adcd0*>(BSScript_TypeTraits_BGSLocation_ExtractFromVariable(*reinterpret_cast<const Variable_14139e0e0*>(&arSelf), *reinterpret_cast<IVirtualMachine_14139e0e0*>(apVM)));
	bool bSuccess = false;
	if (self) {
		bSuccess = true;
		BSScript_Variable kResult(apStub(reinterpret_cast<IVirtualMachine_1413adcd0*>(apVM), auiStackID, self, p1));
		arRetValue = std::move(kResult);
	}
	return bSuccess;
}
}   // namespace ns_BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType

// @f4 0x1413addc0  bsscript/bsscripttypetraitsarray.inl:56
namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_CreateVarFromValue {
void BSScript_Variable_Assign(void*);
void BSScript_Variable_Cleanup(void*);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_CreateVarFromValue(void* apArg1, void* akValue, BSScript::IVirtualMachine&)
{
    *(void**)apArg1 = nullptr;
    *(int*)apArg1 = 0;
    *(void**)((uint8_t*)apArg1 + 8) = nullptr;
    BSScript_Variable_Assign(apArg1);
    BSScript_Variable_Cleanup(akValue);
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_CreateVarFromValue

// @f4 0x1413ade00  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLocation_bool {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSLocation_bool(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSLocation_bool

// @f4 0x1413ade50  bsscript/bsscripttypetraitsobject.inl:318
namespace ns_BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable {
struct BSTSmartPointer_BSScript_Object {
    void* pPtr;
};

struct IObjectHandlePolicy {
    virtual void Slot0();
    virtual bool HandleIsType(uint32_t typeId, uint64_t handle);
    virtual void GetHandleType();
    virtual bool IsHandleLoaded(uint64_t handle);
    virtual void IsHandleObjectAvailable();
    virtual void ShouldAttemptToCleanHandle();
    virtual void EmptyHandle();
    virtual void GetHandleForObject();
    virtual void HasParent();
    virtual void GetParentHandle();
    virtual void GetHandleScriptsMovedFrom();
    virtual void GetSaveRemappedHandle();
    virtual void* GetObjectForHandle(uint32_t typeId, uint64_t handle);
};

extern IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
extern uint32_t BSScript_TypeInfo_GetRawType(const void* var);
extern BSTSmartPointer_BSScript_Object* BSScript_Variable_AsObjectReference(const void* var);
extern uint64_t BSScript_Object_GetHandle(void* obj);

static inline bool IsObjectType_1413ade50(const void* var) {
    return BSScript_TypeInfo_GetRawType(var) == BSScript::TypeInfo_RawType::OBJECT ? true : false;
}

// src: reasoned name (unpack Papyrus object variable to form pointer for form type 0x5)
void* UnpackScriptForm_1413ade50(const void* akVar) {
    void* result = 0;
    bool valid = IsObjectType_1413ade50(akVar);
    if (valid) {
        void* obj = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (obj) {
            valid = BSScript_Object_pHandlePolicy->HandleIsType(0x5u, BSScript_Object_GetHandle(obj));
        } else {
            valid = false;
        }
    }
    if (valid) {
        void* obj2 = BSScript_Variable_AsObjectReference(akVar)->pPtr;
        if (obj2) {
            uint64_t handle = BSScript_Object_GetHandle(obj2);
            if (BSScript_Object_pHandlePolicy->IsHandleLoaded(handle)) {
                result = BSScript_Object_pHandlePolicy->GetObjectForHandle(0x5u, handle);
            }
        }
    }
    return result;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable

// @f4 0x1413adf20  bscore/BSTScatterTable.h:301
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2 {
struct BSTScatterTableKernel {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t m_next;
    TableEntry* pTerminator;

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* BSTScatterTableKernel::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2(TableEntry* apTable, uint32_t aHashValue, const uint64_t& aKey) const {
    TableEntry* presult = 0;
    if (apTable) {
        TableEntry* pentry = &apTable[aHashValue & (uiSize - 1)];
        if (pentry && pentry->next) {
            uint64_t k = aKey;
            do {
                if (pentry->key == k) {
                    presult = pentry;
                    break;
                }
                pentry = pentry->next;
            } while (pentry && pentry != pTerminator);
        }
    }
    return presult;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2

// @f4 0x1413adf80  bscore/BSTScatterTable.h:1133
namespace ns_BSTScatterTableBase_GetAtImpl_BGSLocation_bool {
struct BSTScatterTableEntry_BGSLocation_ptr_bool {
    uint64_t Key;
    uint8_t Value;
    BSTScatterTableEntry_BGSLocation_ptr_bool* pNext;
};

struct BSTScatterTableBase {
    uint32_t unk00;
    uint32_t uiSize;
    uint64_t unk08;
    BSTScatterTableEntry_BGSLocation_ptr_bool* pTerminator;
    uint64_t unk18;
    BSTScatterTableEntry_BGSLocation_ptr_bool* pTable;

    bool BSTScatterTableBase_GetAtImpl_BGSLocation_bool(const uint64_t* key, uint8_t* outVal);
};

extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase::BSTScatterTableBase_GetAtImpl_BGSLocation_bool(const uint64_t* aKey, uint8_t* aValue) {
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    BSTScatterTableEntry_BGSLocation_ptr_bool* found = 0;
    if (pTable) {
        BSTScatterTableEntry_BGSLocation_ptr_bool* nd = &pTable[(uiSize - 1) & hash];
        if (nd && nd->pNext) {
            do {
                if (nd->Key == *aKey) {
                    found = nd;
                    break;
                }
                nd = nd->pNext;
            } while (nd && nd != pTerminator);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *aValue = found->Value;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSLocation_bool

// @f4 0x1413ae020  bsscript/bsscripttypetraitsobject.inl:340
// src: PDB 1.10.155 name BSScript::TypeTraits::GetFromStackFrame.
// BSScript::Stack::GetStackFrameVariable(frame, index, pageHint): the argument's variable slot
void* BSScript_Stack_GetStackFrameVariable(void* stack, BSScriptStackFrame* frame, uint32_t index, uint32_t pageHint);
// unpacks one script variable into the native argument; returns the unpacked value
void* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(void* variable, void* out);

// description (ours): fetch native-call argument <index> from the papyrus stack frame and unpack it (null past the end)
void* BSScript_TypeTraits_BGSLocationRefType_ptr_GetFromStackFrame(BSScriptStackFrame* akFrame, uint32_t auiIndex, uint32_t auiPageHint, void* arVM)
{
    if (auiIndex < akFrame->size) {
        return BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(akFrame->parent, akFrame, auiIndex, auiPageHint), arVM);
    }
    return nullptr;
}

// @f4 0x1413ae060  bscore/BSTScatterTable.h:236
// BSTScatterTableEntry<BGSLocation*, bool>: one slot of the hash table.
struct BGSLocationBoolEntry {
    void* Key;
    bool Value;
    BGSLocationBoolEntry* pNext;
};

// BSTScatterTableKernel for keys BGSLocation* and values bool: the counts of a hash table.
struct BGSLocationBoolEntryKernel {
    uint32_t pad00;
    uint32_t uiSize;   // a power of two
    uint32_t uiFree;
    uint32_t uiLastFree;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSLocationBoolEntry* GetNewEntry(BGSLocationBoolEntry* apTable);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSLocationBoolEntry* BGSLocationBoolEntryKernel::GetNewEntry(BGSLocationBoolEntry* apTable)
{
    BGSLocationBoolEntry* presult = nullptr;
    if (uiFree) {
        uint32_t mask = uiSize - 1;
        do {
            uiLastFree = (uiLastFree - 1) & mask;
            if (!apTable[uiLastFree].pNext) {
                presult = &apTable[uiLastFree];
            }
        } while (!presult);
        --uiFree;
    }
    return presult;
}

// @f4 0x1413ae0c0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSLocation_void_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_BGSLocation {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSLocation_void_HasStub(BSScript_NativeFunction0_BGSLocation* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_HasStub

// @f4 0x1413ae0d0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction0_BGSLocation_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction0_BGSLocation_bool_HasStub(BSScript_NativeFunction0_BGSLocation_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_HasStub

// @f4 0x1413ae0e0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSLocationRefType {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSLocationRefType(BSScript_NativeFunction1* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSLocationRefType

// @f4 0x1413ae0f0  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_HasStub(BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_HasStub

// @f4 0x1413ae100  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_HasStub_BGSLocation_ArrayWrapper {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_HasStub_BGSLocation_ArrayWrapper(BSScript_NativeFunction1* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_HasStub_BGSLocation_ArrayWrapper

// @f4 0x1413ae110  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSLocation_void_bool {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_void_bool_HasStub(BSScript_NativeFunction1_BGSLocation_void_bool* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_HasStub

// @f4 0x1413ae120  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_HasStub(BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocation_HasStub

// @f4 0x1413ae130  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ptr {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_HasStub(BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_ptr* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_bool_BGSLocationRefType_HasStub

// @f4 0x1413ae140  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_HasStub(BSScript_NativeFunction2* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSLocation_BGSKeyword_HasStub

// @f4 0x1413ae150  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_ptr_float {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_HasStub(BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_ptr_float* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_void_BGSKeyword_float_HasStub

// @f4 0x1413ae160  bsscript/bsscriptnativefunctionimpl.inl:160
namespace ns_BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_HasStub {
// Private stand-in (Q5 debt): object with an optional attached resource.
struct BSScript_NativeFunction2 {
    unsigned long long f0000[10];
    void* pStub;              // 0x50
};

// True while the attached resource is live.
bool BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_HasStub(BSScript_NativeFunction2* self)
{
    return self->pStub != NULL;
}
}   // namespace ns_BSScript_NativeFunction2_BGSLocation_bool_BGSLocation_BGSKeyword_HasStub

// @f4 0x1413ae170  bscore/BSTScatterTable.h:217
namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings {
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings(layout::BSTScatterTableKernel_BGSLocation_bool* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings

// @f4 0x1413ae190  bscore/BSTScatterTable.h:215
extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BSTScatterTableTraits_BGSLocation_bool_BGSBGSLocationBindings_2(layout::BSTScatterTableKernel_BGSLocation_bool* rcx, uint64_t apTable, uint32_t auiHashValue) {
    uint32_t val = rcx->uiSize;

    uint64_t mask = static_cast<uint64_t>(auiHashValue);
    uint64_t intermediate = static_cast<uint64_t>(val - 1) & mask;

    uint64_t offset = intermediate + (intermediate * 2);

    return apTable + (offset * 8);
}

// @f4 0x1413ae1b0  bscore/BSTScatterTable.h:213
namespace ns_BSTScatterTableKernel_HashToIndex_BGSLocation_bool {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSLocation_bool(layout::BSTScatterTableKernel_BGSLocation_bool* ring, unsigned int auiHashValue)
{
    return (ring->uiSize - 1) & auiHashValue;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSLocation_bool

// @f4 0x1413ae1c0  bscore/BSTScatterTable.h:701
struct ArrayObject
{
    int32_t unk0;
    int32_t count;
};

void BSTScatterTableKernel_InitializeTable_BGSLocation_bool(ArrayObject* obj, void** apTable)
{
    if (!apTable)
        return;
    if (obj->count == 0)
        return;

    void** p = (void**)((uint8_t*)apTable + 0x10);
    unsigned int uisize = obj->count;
    while (uisize--)
    {
        *p = nullptr;
        p = (void**)((uint8_t*)p + 0x18);
    }
}

// @f4 0x1413ae1e0  bsscript/bsscripttypetraits.h:94
namespace ns_BSScript_SelfTraits_BGSLocation_IsValid {
class NiObject {
public:
    bool BSScript_SelfTraits_BGSLocation_IsValid();

    void* vtable;
};

bool NiObject::BSScript_SelfTraits_BGSLocation_IsValid()
{
    return vtable != 0;
}
}   // namespace ns_BSScript_SelfTraits_BGSLocation_IsValid

// @f4 0x1413ae1f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSLocation_void_MarshallAndDispatch {
class BGSLocation;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocation, void>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_0(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSLocation, void>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_void_MarshallAndDispatch

// @f4 0x1413ae250  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction0_BGSLocation_bool_MarshallAndDispatch {
class BGSLocation;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 0 arguments.  src: RTTI (BSScript::NativeFunction0<Base, R>)
template <class Base, class R>
class NativeFunction0 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
bool BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool(BSScript::Variable& baseValue, BSScript::NativeFunction0<BGSLocation, bool>::Callback callback,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Calls the native function; it takes no arguments from the caller's stack frame.  src: modding community
template <class Base, class R>
bool NativeFunction0<Base, R>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                   Variable& arRetVal, const StackFrame& arStackFrame) const
{
    BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    return BSScript_NativeFunction0_StubHandler_CallStub_BGSLocation_bool(arSelf, pStub, arVM, auiStackID, arRetVal);
}

template bool NativeFunction0<BGSLocation, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction0_BGSLocation_bool_MarshallAndDispatch

// @f4 0x1413ae2b0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation {
class BGSLocation;
class BGSLocationRefType;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSLocationRefType* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSLocationRefType_0(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, unsigned int, BGSLocationRefType*>::Callback callback, BGSLocationRefType* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSLocationRefType_0(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, unsigned int, BGSLocationRefType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation

// @f4 0x1413ae350  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword {
class BGSKeyword;
struct VMValue;
struct VMStack;
struct VirtualMachine;

// One call frame on a script stack; argCount sits at 0x38.
struct StackFrame
{
    VMValue& GetVariable(uint32_t auiIndex, uint32_t auiPageHint);
    VMStack* rkParent;
    uint8_t pad08[0x30];
    uint32_t uiSize;  // 0x38
};

typedef float (*LocationKeywordCallback)();

uint32_t BSScript_Stack_GetPageForFrame(VMStack* stack, StackFrame* frame);
VMValue* BSScript_Stack_GetStackFrameVariable(VMStack* stack, StackFrame* frame, uint32_t index, uint32_t pageHint);
inline VMValue& StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(VMValue* value, VirtualMachine* vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSKeyword(VMValue* result, LocationKeywordCallback callback, BGSKeyword* keyword, VirtualMachine* vm,
                   uint32_t stackID, void* baseValue);

// Papyrus native function binding taking one BGSKeyword argument on a BGSLocation and returning a float.
struct BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ptr
{
    uint8_t pad00[0x50];
    LocationKeywordCallback pStub;  // 0x50

    bool BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword(VMValue* result, VirtualMachine* vm, uint32_t stackID, void* baseValue, StackFrame* frame);
};

// Unpacks the keyword argument from the frame and invokes the bound callback.
bool BSScript_NativeFunction1_BGSLocation_float_BGSKeyword_ptr::BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword(VMValue* arSelf, VirtualMachine* arVM, uint32_t auiStackID,
                                                  void* arRetVal, StackFrame* arStackFrame)
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame->rkParent, arStackFrame);
    BGSKeyword* p1;
    if (arStackFrame->uiSize > 0)
        p1 = BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(&arStackFrame->GetVariable(0, uipageHint), arVM);
    else
        p1 = 0;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_BGSKeyword(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_BGSKeyword

// @f4 0x1413ae3f0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_ArrayWrapper {
class BGSKeyword;
class BGSLocation;

namespace BSScript {

class IVirtualMachine;
class Stack;

template <class T>
class ArrayWrapper {};

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_ArrayWrapper(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1>
class NativeFunction1 {
public:
    virtual ~NativeFunction1() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction1<BGSLocation, BSScript::ArrayWrapper<BGSLocation*>, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSKeyword* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_ArrayWrapper(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_ArrayWrapper

// @f4 0x1413ae490  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_MarshallAndDispatch {
class BGSLocation;

namespace BSScript {

// A script value: its raw type, then the value.  src: modding community (CommonLibF4 BSScript::Variable layout)
class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        uint64_t raw;
    } uiValue;
};

class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with 1 argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
uint32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* variable);

inline bool UnpackBool(BSScript::Variable* variable)
{
    return BSScript_TypeInfo_GetRawType(variable) == ::BSScript::TypeInfo_RawType::BOOL ? variable->uiValue.raw != 0 : false;
}

bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, void, bool>::Callback callback, bool arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the arguments from the caller's stack frame and calls the native function with them.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? UnpackBool(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint)) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, void, bool>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_BGSLocation_void_bool_MarshallAndDispatch

// @f4 0x1413ae540  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool {
class BGSLocation;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, bool, BGSLocation*>::Callback callback, BGSLocation* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_0_BGSBGSLocationBindings_2(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, bool, BGSLocation*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool

// @f4 0x1413ae5e0  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool_BGSLocationRefType {
class BGSLocation;
class BGSLocationRefType;

namespace BSScript {

class Variable;
class IVirtualMachine;
class Stack;

// One call's frame on a script stack.  src: modding community (CommonLibF4 BSScript::StackFrame layout)
struct StackFrame {
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
    Stack* rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    uint32_t uiIP;
    uint64_t kSelf_VarType;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

// A native Papyrus function with one argument.  src: RTTI (BSScript::NativeFunction1<Base, R, A1>)
template <class Base, class R, class A1>
class NativeFunction1 {
public:
    typedef R (*Callback)(IVirtualMachine&, uint32_t, Base*, A1);

    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result,
                             const StackFrame& frame) const;

    uint64_t unk00;
    uint64_t unk08;
    uint64_t sName;
    uint64_t sObjName;
    uint64_t sStateName;
    uint64_t kRetType;
    uint64_t kDescTable_pEntries;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t sDocString;
    Callback pStub;
};

}  // namespace BSScript

uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
BGSLocationRefType* BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(BSScript::Variable* variable, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType(BSScript::Variable& baseValue, BSScript::NativeFunction1<BGSLocation, bool, BGSLocationRefType*>::Callback callback, BGSLocationRefType* arg1,
                   BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);

namespace BSScript {

// Reads the argument from the caller's stack frame and calls the native function with it.  src: modding community
template <class Base, class R, class A1>
bool NativeFunction1<Base, R, A1>::MarshallAndDispatch(Variable& arSelf, IVirtualMachine& arVM, uint32_t auiStackID,
                                                       Variable& arRetVal, const StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    A1 p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSLocationRefType_ExtractFromVariable(&arStackFrame.GetVariable(0, uipageHint), arVM) : A1();
    return BSScript_NativeFunction1_StubHandler_CallStub_BGSLocation_bool_BGSLocationRefType(arSelf, pStub, p1, arVM, auiStackID, arRetVal);
}

template bool NativeFunction1<BGSLocation, bool, BGSLocationRefType*>::MarshallAndDispatch(
    Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

}  // namespace BSScript
}   // namespace ns_BSScript_NativeFunction1_MarshallAndDispatch_BGSLocation_bool_BGSLocationRefType

// @f4 0x1413ae680  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation {
class BGSKeyword;
class BGSLocation;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0(BSScript::Variable& baseValue, void* callback, BGSLocation* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BGSLocation, void, BGSLocation*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSLocation* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    BGSKeyword* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_0(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation

// @f4 0x1413ae760  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_BGSKeyword_float {
class BGSKeyword;
class BGSLocation;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Variable& GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const;
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
inline BSScript::Variable& BSScript::StackFrame::GetVariable(uint32_t auiIndex, uint32_t auiPageHint) const { return *BSScript_Stack_GetStackFrameVariable(rkParent, this, auiIndex, auiPageHint); }
int32_t BSScript_TypeInfo_GetRawType(const BSScript::Variable* var);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float(BSScript::Variable& baseValue, void* callback, BGSKeyword* arg1, float arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

static inline float UnpackFloat(const BSScript::Variable* v) {
    return BSScript_TypeInfo_GetRawType(v) == ::BSScript::TypeInfo_RawType::FLOAT ? v->uiValue.f : 0.0f;
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BGSLocation, void, BGSKeyword*, float>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSKeyword* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(&arStackFrame.GetVariable(0, uipageHint), arVM) : nullptr;
    float p2 = 1 < arStackFrame.uiSize ? UnpackFloat(&arStackFrame.GetVariable(1, uipageHint)) : 0.0f;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_BGSKeyword_float(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_BGSKeyword_float

// @f4 0x1413ae850  bsscript/bsscriptnativefunctionimpl.inl:149
namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_bool_BGSKeyword {
class BGSKeyword;
class BGSLocation;

namespace BSScript {

class IVirtualMachine;
class Stack;

class Variable {
public:
    uint64_t VarType;
    union {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        void* p;
        uint64_t raw;
    } uiValue;
};

class StackFrame {
public:
    Stack* rkParent;
    void* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    void* instructions;
    uint32_t instructionCount;
    uint32_t ip;
    uint64_t kSelf_uiValue;
    uint32_t uiSize;
};

} // namespace BSScript

extern "C" {
uint32_t BSScript_Stack_GetPageForFrame(BSScript::Stack* stack, const BSScript::StackFrame* frame);
BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t page);
BGSKeyword* BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
BGSLocation* BSScript_TypeTraits_BGSLocation_ExtractFromVariable(const BSScript::Variable* var, BSScript::IVirtualMachine& vm);
bool BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword(BSScript::Variable& baseValue, void* callback, BGSLocation* arg1, BGSKeyword* arg2, BSScript::IVirtualMachine& vm, uint32_t stackID, BSScript::Variable& result);
}

namespace BSScript {

template <class Base, class R, class A1, class A2>
class NativeFunction2 {
public:
    virtual ~NativeFunction2() {}
    bool MarshallAndDispatch(Variable& baseValue, IVirtualMachine& vm, uint32_t stackID, Variable& result, const StackFrame& frame) const;

    uint64_t vtable_placeholder[9];
    void* pStub;
};

} // namespace BSScript

// src: RTTI
bool BSScript::NativeFunction2<BGSLocation, bool, BGSLocation*, BGSKeyword*>::MarshallAndDispatch(
    BSScript::Variable& arSelf,
    BSScript::IVirtualMachine& arVM,
    uint32_t auiStackID,
    BSScript::Variable& arRetVal,
    const BSScript::StackFrame& arStackFrame) const
{
    uint32_t uipageHint = BSScript_Stack_GetPageForFrame(arStackFrame.rkParent, &arStackFrame);
    BGSLocation* p1 = 0 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSLocation_ExtractFromVariable(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 0, uipageHint), arVM) : nullptr;
    BGSKeyword* p2 = 1 < arStackFrame.uiSize ? BSScript_TypeTraits_BGSKeyword_ExtractFromVariable_BGSActorBindings(BSScript_Stack_GetStackFrameVariable(arStackFrame.rkParent, &arStackFrame, 1, uipageHint), arVM) : nullptr;
    return BSScript_NativeFunction2_StubHandler_CallStub_BGSLocation_bool_BGSKeyword(arSelf, pStub, p1, p2, arVM, auiStackID, arRetVal);
}
}   // namespace ns_BSScript_NativeFunction2_MarshallAndDispatch_BGSLocation_bool_BGSKeyword

// @f4 0x1413ae930  bscore/BSTScatterTable.h:148
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSLocation_bool()
{
}

// @f4 0x1413ae940  bscore/BSTScatterTable.h:1615
namespace ns_BSTScatterTableDefaultKVStorage_BGSLocation_bool_QKey {
// Returns the object it is given. src: reasoned name (identity accessor)
void* BSTScatterTableDefaultKVStorage_BGSLocation_bool_QKey(void* self)
{
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BGSLocation_bool_QKey

// @f4 0x1413ae950  bscore/BSTScatterTable.h:77
void* BSTScatterTableEntry_QKey_BGSLocation_bool(void* value)
{
    return value;
}

// @f4 0x1413ae960  shared/tesforms/world/BGSLocation.h:284
// movzx eax, byte ptr [rcx + 0x135]. // src: reasoned name

unsigned char BGSLocation_QLocationEverCleared(void* self, void* a2)
{
    return *(unsigned char *)&((fields::BGSLocation *)self)->bEverCleared;
}

// @f4 0x1413ae970  bscore/bsthashmap.h:309
namespace ns_BSTHashMapBase_QSize_BGSLocation {
struct BSTHashMapBase {
    char m_pad_0x0[0xc];
    int uiSize;
    int uiFree;
};
int BSTHashMapBase_QSize_BGSLocation(BSTHashMapBase* self) { return self->uiSize - self->uiFree; }
}   // namespace ns_BSTHashMapBase_QSize_BGSLocation

// @f4 0x1413ae980  bscore/BSTScatterTable.h:1243
namespace ns_BSTScatterTableBase_QSizeImpl_BGSLocation {
struct BSTScatterTableBase
{
    unsigned int unk00;
    unsigned int uiSize;
    unsigned int uiFree;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSLocation(const BSTScatterTableBase* record)
{
    return record->uiSize - record->uiFree;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSLocation

// @f4 0x1413ae990  bscore/BSTScatterTable.h:163
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool {
extern char BSTScatterTableKernel_deadbeef_BGSLocation_bool;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool() const
{
    return &BSTScatterTableKernel_deadbeef_BGSLocation_bool;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSLocation_bool

// @f4 0x1413aea60  bsscript/bsscripttypetraitsobject.inl:287
namespace ns_BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSBGSLocationBindings {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSBGSLocationBindings(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 5, &p)) {
        src = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&tmp1, &p, 0);
    } else {
        tmp2 = 0;
        *reinterpret_cast<uint32_t*>(&tmp2) = 1;
        src = &tmp2;
    }
    void* q = p;
    *out = *src;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return out;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocationRefType_QTypeInfo_BGSBGSLocationBindings

// @f4 0x1413aeae0  bsscript/bsscripttypetraitsarray.inl:23
void BSScript_ArrayWrapper_BGSLocation_QTypeInfo(void* apThis);

void* BSScript_TypeTraits_BSScript_ArrayWrapper_BGSLocation_QTypeInfo(void* apThis)
{
	BSScript_ArrayWrapper_BGSLocation_QTypeInfo(apThis);
	return apThis;
}

// @f4 0x1413aeb20  bsscript/bsscriptarraywrapper.h:67
namespace ns_BSScript_ArrayWrapper_BGSLocation_QVariable {
void BSScript_Variable_Assign(char*, void*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* BSScript_ArrayWrapper_BGSLocation_QVariable(void* p0, char* p1)
{
    *reinterpret_cast<char**>(p1) = 0;
    *reinterpret_cast<uint32_t*>(p1) = 0;
    *reinterpret_cast<char**>((p1 + 0x8)) = 0;
    BSScript_Variable_Assign(p1, p0);
    return p1;
}
}   // namespace ns_BSScript_ArrayWrapper_BGSLocation_QVariable

// @f4 0x1413aeb50  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_BGSLocation_bool {

struct BSTScatterTableEntry_BGSLocation_ptr_bool
{
	void* Key;
	void* value;
	BSTScatterTableEntry_BGSLocation_ptr_bool* pNext;
};

struct BSTScatterTableBase
{
	uint32_t unk00;
	uint32_t uiSize;
	uint32_t uiFree;
	uint32_t uiLastFree;
	BSTScatterTableEntry_BGSLocation_ptr_bool* pTerminator;
	void* unk18;
	BSTScatterTableEntry_BGSLocation_ptr_bool* pTable;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator(BSTScatterTableBase* table, BSTScatterTableEntry_BGSLocation_ptr_bool* entries, uint32_t hash, BSTScatterTableEntry_BGSLocation_ptr_bool* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSLocation_bool(BSTScatterTableBase* table)
{
	uint32_t oldCapacity = table->uiSize;
	BSTScatterTableEntry_BGSLocation_ptr_bool* poldTable = table->pTable;
	uint32_t uinewsize = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	BSTScatterTableEntry_BGSLocation_ptr_bool* entries = static_cast<BSTScatterTableEntry_BGSLocation_ptr_bool*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, uinewsize * sizeof(BSTScatterTableEntry_BGSLocation_ptr_bool), 0, false));
	table->uiSize = uinewsize;
	table->uiFree = uinewsize;
	table->pTable = entries;
	table->uiLastFree = uinewsize;
	if (entries)
	{
		BSTScatterTableEntry_BGSLocation_ptr_bool* slot = entries;
		for (uint32_t n = uinewsize; n != 0; --n)
		{
			slot->pNext = NULL;
			++slot;
		}
	}
	if (!poldTable)
		return;
	BSTScatterTableEntry_BGSLocation_ptr_bool* pentry = poldTable;
	uint32_t uioldsize = oldCapacity;
	while (uioldsize)
	{
		--uioldsize;
		if (pentry->pNext)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_uint64(&hash, pentry->Key, 0);
			BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator(table, table->pTable, hash, pentry);
		}
		++pentry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, poldTable, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSLocation_bool

// @f4 0x1413aec70  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator {
struct BSTScatterTableKernel
{
    uint32_t unknown;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(BSTScatterTableKernel* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator(BSTScatterTableKernel* table, ScatterEntry* entries, uint32_t auiHashValue, const ScatterEntry* apEntry)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* phead = &entries[size_t(auiHashValue) & (table->uiSize - 1)];
        if (!phead->next) {
            memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
            phead->next = table->pTerminator;
            --table->uiFree;
            inserted = true;
        } else {
            ScatterEntry* pentry = BSTScatterTableKernel_GetNewEntry_BGSLocation_bool(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_uint64(&residentHash, phead->key, 0);
            ScatterEntry* pcoll = &entries[size_t(residentHash) & (table->uiSize - 1)];
            if (phead == pcoll) {
                memcpy_s(pentry, sizeof(*pentry), apEntry, sizeof(*apEntry));
                pentry->next = phead->next;
                phead->next = pentry;
            } else {
                while (pcoll->next != phead) {
                    pcoll = pcoll->next;
                }
                memcpy_s(pentry, sizeof(*pentry), phead, sizeof(*phead));
                pcoll->next = pentry;
                memcpy_s(phead, sizeof(*phead), apEntry, sizeof(*apEntry));
                phead->next = table->pTerminator;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSLocation_bool_BSTScatterTableHeapAllocator

// @f4 0x1413aedc0  bscore/BSTScatterTable.h:1077
namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableHeapAllocator {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSLocation_bool(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableHeapAllocator(HashMap* map, void** aKey, void** aValue)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSLocation_bool_NoOpPreviousValueFunctor(map, map->entries, keyHash, aKey, aValue, &result))
        BSTScatterTableBase_Rehash_BGSLocation_bool(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSLocation_bool_BSTScatterTableHeapAllocator

// @f4 0x1413aee80  bsscript/bsscripttypetraitsobject.inl:299
namespace ns_BSScript_TypeTraits_BGSLocationRefType_TypeMatches {
extern "C" {
    int __fastcall BSScript_TypeInfo_GetRawType(void* obj);
    void** __fastcall BSScript_Variable_AsObjectReference(void* obj);
    void* __fastcall BSScript_Object_GetHandle(void* sub);
}

struct IObjectHandlePolicy {
    virtual void v0();
    virtual bool HandleIsType(uint32_t id, void* val);
};

extern "C" IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

// Checks whether the entry passes slot validation via the manager callback.
// src: reasoned name
bool __fastcall CheckSlot(void* akVar) {
    bool bisObj = (BSScript_TypeInfo_GetRawType(akVar) == BSScript::TypeInfo_RawType::OBJECT);
    const bool& cond = bisObj;
    if (cond) {
        void* sub = *BSScript_Variable_AsObjectReference(akVar);
        if (sub && BSScript_Object_pHandlePolicy->HandleIsType(0x5, BSScript_Object_GetHandle(sub))) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_BSScript_TypeTraits_BGSLocationRefType_TypeMatches

// @f4 0x142ad6f20  bsscript/bsscriptconstants.h:46
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSBGSLocationBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSBGSLocationBindings, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings

// @f4 0x142ad6f50  bsscript/bsscriptconstants.h:42
extern unsigned char sEmptyStateNameC_BGSBGSLocationBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings();

void init_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSBGSLocationBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings);
}

// @f4 0x142ad6f80  bsscript/bsscriptconstants.h:45
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSBGSLocationBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSBGSLocationBindings, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings

// @f4 0x142ad6fb0  bsscript/bsscriptconstants.h:44
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSBGSLocationBindings;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSBGSLocationBindings, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings

// @f4 0x142ad6fe0  bsscript/bsscriptconstants.h:43
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings {
extern unsigned char sUngroupedPropertyGroupNameC_BGSBGSLocationBindings[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSBGSLocationBindings, "");
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings

// @f4 0x142bf8a40
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sBaseObjectNameC'

extern char sBaseObjectNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sBaseObjectNameC_BGSBGSLocationBindings); }

// @f4 0x142bf8a50
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sEmptyStateNameC'

extern char sEmptyStateNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sEmptyStateNameC_BGSBGSLocationBindings); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSBGSLocationBindings

// @f4 0x142bf8a60
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sSelfVarNameC'

extern char sSelfVarNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sSelfVarNameC_BGSBGSLocationBindings); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSBGSLocationBindings

// @f4 0x142bf8a70
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings {
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sStateVarNameC'

extern char sStateVarNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sStateVarNameC_BGSBGSLocationBindings); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSBGSLocationBindings

// @f4 0x142bf8a80
// Same code as 0x142a62da0 (matched). Original: dynamic atexit destructor for 'BSScript::Constants::sUngroupedPropertyGroupNameC'

extern char sUngroupedPropertyGroupNameC_BGSBGSLocationBindings;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSBGSLocationBindings() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSBGSLocationBindings); }
