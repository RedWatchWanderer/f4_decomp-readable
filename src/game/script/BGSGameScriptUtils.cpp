// Functions of game/script/BGSGameScriptUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdint.h>
#include <stdlib.h>
#include "BSScrapArray.h"
#include <functional>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <utility>
#include <cstdint>
#include <stdarg.h>
#include <string.h>
#include <stdio.h>

// @f4 0x141359110
namespace ns_GameScript_LogFormError_BGSGameScriptUtils {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSFixedString: one pointer wide string handle.  // src: PDB 1.10.155
struct BSFixedString
{
    unsigned __int64 data;
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

extern "C"
{
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor_void(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359110
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void GameScript_LogFormError_BGSGameScriptUtils(
    const BGSBaseAlias* apAlias,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apAlias;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    BSScript_ICachedErrorMessage_ctor(&locals.msg);
    locals.msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
    locals.msg.Functor = &locals.capturePtr;
    BSFixedString_ctor_void(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    BSFixedString_dtor(&locals.msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&locals.msg);
}
}   // namespace ns_GameScript_LogFormError_BGSGameScriptUtils

// @f4 0x1413591a0
namespace ns_GameScript_LogFormError_BGSGameScriptUtils_2 {
struct Object;

struct Vtable {
    uint8_t unk00[0x1e0];
    void (*unk1e0)(void* self, void* message, uint32_t stackId, uint32_t severity);
};

struct Object2 {
    Vtable* vtable;
};

struct LambdaState {
    const Object* form;
    uint16_t uniqueId;
    LambdaState* self;
    const char* error;
};

struct Object3 {
    uint64_t unk00;
};

struct Object4 {
    void* vtablePtr;
    void* callback;
    Object3 text;
};

struct CombinedFrame {
    LambdaState state;
    Object4 message;
};

extern "C" {
    extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    void GameScript_LogFormError_BGSGameScriptUtils(const Object* form, const char* error, Object2* vm, uint32_t stackId, uint32_t severity);
    void BSScript_ICachedErrorMessage_ctor(Object4* message);
    void BSFixedString_ctor_void(Object3* text);
    void BSFixedString_dtor(Object3* text);
    void BSScript_ICachedErrorMessage_dtor(Object4* message);
}

void GameScript_LogFormError_BGSGameScriptUtils_2(const Object* form, uint16_t uniqueId, const char* error, Object2* vm, uint32_t stackId, uint32_t severity)
{
    if (uniqueId == 0)
        GameScript_LogFormError_BGSGameScriptUtils(form, error, vm, stackId, severity);
    else {
        CombinedFrame frame;
        frame.state.form = form;
        frame.state.uniqueId = uniqueId;
        frame.state.self = &frame.state;
        frame.state.error = error;

        BSScript_ICachedErrorMessage_ctor(&frame.message);
        frame.message.vtablePtr = &BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
        frame.message.callback = &frame.state.self;
        BSFixedString_ctor_void(&frame.message.text);

        vm->vtable->unk1e0(vm, &frame.message, stackId, severity);

        BSFixedString_dtor(&frame.message.text);
        BSScript_ICachedErrorMessage_dtor(&frame.message);
    }
}
}   // namespace ns_GameScript_LogFormError_BGSGameScriptUtils_2

// @f4 0x141359260
namespace ns_GameScript_LogFormError_BGSGameScriptUtils_3 {
extern "C" void GameScript_LogFormError_BGSGameScriptUtils(void* self, void* a, void* b, uint32_t c, uint32_t d);
extern "C" void GameScript_LogFormError_BGSGameScriptUtils_2(void* a, uint16_t b, void* c, void* d, uint32_t e, uint32_t f);

struct Obj {
    void* unk00;
    void* unk08;
    uint16_t unk10;
};

extern "C" void GameScript_LogFormError_BGSGameScriptUtils_3(Obj* self, void* a, void* b, uint32_t c, uint32_t d)
{
    void* p = self->unk00;
    if (p != nullptr) {
        GameScript_LogFormError_BGSGameScriptUtils(p, a, b, c, d);
        return;
    }
    GameScript_LogFormError_BGSGameScriptUtils_2(self->unk08, self->unk10, a, b, c, d);
}
}   // namespace ns_GameScript_LogFormError_BGSGameScriptUtils_3

// @f4 0x1413592b0
namespace ns_GameScript_LogFormError_BGSGameScriptUtils_4 {
class TESForm;
class TESObjectREFR;

namespace BSScript {
class IVirtualMachine;
namespace ErrorLogger {
enum Severity { kInfo, kWarning, kError, kFatal };
}
}

namespace GameScript {

class FormOrInventoryObj
{
public:
    TESForm* GetForm() const;
    TESObjectREFR* GetContainer() const;
    uint16_t GetUniqueID() const;

    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

void LogFormError(const TESForm* aForm, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogFormError(const TESForm* aForm, uint16_t aUniqueID, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 0x1413592b0
void LogFormError(const FormOrInventoryObj& aObj, const char* asError, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity)
{
    TESForm* form = aObj.GetForm();
    if (form)
        LogFormError(form, asError, apVM, auiStackID, aeSeverity);
    else
        LogFormError((const TESForm*)aObj.GetContainer(), aObj.GetUniqueID(), asError, apVM, auiStackID, aeSeverity);
}

}
}   // namespace ns_GameScript_LogFormError_BGSGameScriptUtils_4

// @f4 0x141359350
namespace ns_GameScript_LogAliasError {
// BGSBaseAlias: polymorphic alias reference.  // src: PDB 1.10.155
struct BGSBaseAlias;

// BSScript::IVirtualMachine: script VM interface.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;  // +0x00
};

// BSScript::ErrorLogger::Severity: error severity level.  // src: PDB 1.10.155
enum class Severity : int
{
    kWarning = 0,
    kError = 1,
    kFatal = 2,
};

// BSFixedString: one pointer wide string handle.  // src: PDB 1.10.155
struct BSFixedString
{
    unsigned __int64 data;
};

// BSScript::ICachedErrorMessage: cached error message for lambda-based formatting.  // src: PDB 1.10.155
struct CachedErrorMessage
{
    const void* vftable;         // +0x00
    const void* Functor;         // +0x08 the formatting lambda capture
    BSFixedString sCachedValue;  // +0x10 cached text
};

// Stack locals matching the original layout (0x38 bytes, plus 0x28 shadow = 0x60).
struct LogAliasErrorLocals
{
    const BGSBaseAlias* captureAlias;   // +0x00
    IVirtualMachine* captureVM;         // +0x08
    const void* capturePtr;             // +0x10
    const char* captureError;           // +0x18
    CachedErrorMessage msg;             // +0x20 (vftable at +0x28, Functor at +0x30, sCachedValue at +0x38)
};

// The lambda vtable for CachedErrorMessageImpl.  // src: PDB 1.10.155
extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

extern "C"
{
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* apThis);  // ICachedErrorMessage ctor  // src: PDB 1.10.155
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* apThis);  // ICachedErrorMessage dtor  // src: PDB 1.10.155
void BSFixedString_ctor_void(BSFixedString* apThis);       // BSFixedString ctor  // src: PDB 1.10.155
void BSFixedString_dtor(BSFixedString* apThis);       // BSFixedString dtor  // src: PDB 1.10.155
}

// GameScript::LogAliasError  // src: PC_PDB_2019 0x141359350
// Logs an alias resolution error through the script VM's cached error mechanism.
extern "C" void GameScript_LogAliasError(
    const BGSBaseAlias* apAlias,
    const char* apError,
    IVirtualMachine* apVM,
    unsigned int aStackID,
    Severity aSeverity)
{
    LogAliasErrorLocals locals;
    locals.captureAlias = apAlias;
    locals.captureVM = apVM;
    locals.capturePtr = &locals.captureAlias;
    locals.captureError = apError;

    BSScript_ICachedErrorMessage_ctor(&locals.msg);
    locals.msg.vftable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
    locals.msg.Functor = &locals.capturePtr;
    BSFixedString_ctor_void(&locals.msg.sCachedValue);

    // PostCachedErrorToLogger at vtable slot 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, Severity))apVM->__vftable[60])(
        apVM, &locals.msg, aStackID, aSeverity);

    BSFixedString_dtor(&locals.msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&locals.msg);
}
}   // namespace ns_GameScript_LogAliasError

// @f4 0x1413593e0
namespace ns_GameScript_LogHandleError {
namespace BSScript
{
    class IVirtualMachine;

    class ErrorLogger
    {
    public:
        enum Severity : int;
    };
}

struct HandleCapture
{
    BSScript::IVirtualMachine* vm;
    uint64_t handle;
};

struct ErrorFormatter
{
    HandleCapture* object;
    const char* error;
};

struct CachedHandleError
{
    const void* vtable;
    ErrorFormatter* formatter;
    const void* cachedString;
};

struct VirtualMachineMethods
{
    void* precedingMethods[60];
    void (*reportError)(BSScript::IVirtualMachine*, CachedHandleError&, uint32_t,
                        BSScript::ErrorLogger::Severity);
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        const VirtualMachineMethods* methods;
    };
}

extern const unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedHandleError* message);
void BSScript_ICachedErrorMessage_dtor(CachedHandleError* message);
void BSFixedString_ctor_void(const void** string);
void BSFixedString_dtor(const void** string);

namespace GameScript
{
    // src: PC_PDB_2019 0x1413593e0
    void LogHandleError(uint64_t aObjHandle, const char* apError, BSScript::IVirtualMachine* apVM,
                        uint32_t aStackID, BSScript::ErrorLogger::Severity aSeverity)
    {
        HandleCapture object;
        object.handle = aObjHandle;
        object.vm = apVM;
        ErrorFormatter formatter = { &object, apError };

        CachedHandleError message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
        message.formatter = &formatter;
        BSFixedString_ctor_void(&message.cachedString);
        apVM->methods->reportError(apVM, message, aStackID, aSeverity);
        BSFixedString_dtor(&message.cachedString);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace ns_GameScript_LogHandleError

// @f4 0x141359470
namespace ns_GameScript_WriteFormIDToSave {
struct Result
{
    uint8_t unknown000;
    uint8_t unknown001;
    uint8_t unknown002;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int kind, Result* result);
};

void BGSNumericIDIndex_SetNumericID(Result* result);

bool GameScript_WriteFormIDToSave(Object* object)
{
    Result result = {0, 0, 0};
    BGSNumericIDIndex_SetNumericID(&result);
    return object->unknown028(3, &result) == 0;
}
}   // namespace ns_GameScript_WriteFormIDToSave

// @f4 0x1413594c0
namespace ns_GameScript_ReadFormIDFromSave {
class BSStorage
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual int Read(uint32_t auiSize, void* apBuffer) const;   // slot 4
};

class BGSNumericIDIndex
{
public:
    uint32_t GetNumericID();
    uint8_t ucData[3];
};

namespace GameScript
{
    class HandlePolicy
    {
    public:
        uint32_t GetSaveRemappedFormID(uint32_t auiFormID) const;
    };
}

class GameVM
{
public:
    char pad[0x1e0];
    GameScript::HandlePolicy HandlePolicyInst;
};

extern GameVM* BSTSingletonSDMBase_pinstanceS_45;

namespace GameScript
{
    bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID);
}

// src: PC_PDB_2019 0x1413594c0
bool GameScript::ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& arFormID)
{
    BGSNumericIDIndex index;
    index.ucData[0] = 0;
    index.ucData[1] = 0;
    index.ucData[2] = 0;
    bool bSuccess = aStorage.Read(3, &index) == 0;
    if (bSuccess)
        arFormID = BSTSingletonSDMBase_pinstanceS_45->HandlePolicyInst.GetSaveRemappedFormID(index.GetNumericID());
    return bSuccess;
}
}   // namespace ns_GameScript_ReadFormIDFromSave

// @f4 0x141359530
namespace ns_GameScript_ReadFormIDFromSaveNoRemap {
// Reads a three-byte packed value from the load stream and, when the read succeeds, stores its decoded form in
// a_out. Returns whether the read succeeded.

struct Packed24
{
	uint8_t byte0;  // 00
	uint8_t byte1;  // 01
	uint8_t byte2;  // 02

	uint32_t BGSNumericIDIndex_GetNumericID() const;
};

struct LoadStream
{
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual int32_t Read(uint32_t a_size, void* a_buffer);

	bool GameScript_ReadFormIDFromSaveNoRemap(uint32_t* a_out);
};

bool LoadStream::GameScript_ReadFormIDFromSaveNoRemap(uint32_t* a_out)
{
	Packed24 packed;
	packed.byte0 = 0;
	packed.byte1 = 0;
	packed.byte2 = 0;
	bool ok = Read(3, &packed) == 0;
	if (ok)
		*a_out = packed.BGSNumericIDIndex_GetNumericID();
	return ok;
}
}   // namespace ns_GameScript_ReadFormIDFromSaveNoRemap

// @f4 0x14135b680
namespace ns_GameScript_DetectionLOSToTarget {
struct Actor;

struct Form
{
    void* dispatch;
    void* sourceFiles;
    uint32_t flags;
    uint32_t formId;
    uint16_t runtimeFlags;
    uint8_t formType;

    Actor* AsActor()
    {
        return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0;
    }
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer_2;

bool PlayerCharacter_HasLOSToTarget(Actor* actor, Form* target, bool& valid);
bool Actor_RequestLOS(Actor* actor, Actor* target, uint32_t interaction);

bool GameScript_DetectionLOSToTarget(Actor* actor, Form* target, bool& valid)
{
    valid = false;
    if (actor && target)
    {
        if (actor == TESObjectREFR_pPlayerRefr)
        {
            return PlayerCharacter_HasLOSToTarget(pPlayer_2, target, valid);
        }
        Actor* targetActor = target->AsActor();
        if (targetActor)
        {
            valid = true;
            return Actor_RequestLOS(actor, targetActor, 3);
        }
    }
    return false;
}
}   // namespace ns_GameScript_DetectionLOSToTarget

// @f4 0x14135ba10
namespace ns_GameScript_LoadObjectReferenceHandle {
// src: PDB 1.10.155
struct BSStorage;

// src: PDB 1.10.155
struct BSStorageVtbl
{
    char pad[0x20];
    unsigned int (*Read)(BSStorage* self, unsigned __int64 size, unsigned char* dst);
};

// src: PDB 1.10.155
struct BSStorage
{
    BSStorageVtbl* vtable;
};

// src: PDB 1.10.155
struct BGSNumericIDIndex
{
    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

// src: PDB 1.10.155
struct BSPointerHandle
{
    unsigned int iBits;
};

struct TESObjectREFR;
struct TESForm;

// src: PDB 1.10.155
struct TESFormVtbl
{
    char pad[0x198];
    TESObjectREFR* (*IsReference_2)(TESForm* self);
};

// src: PDB 1.10.155
struct TESForm
{
    TESFormVtbl* vtable;
};

// GetNumericID // src: PDB 1.10.155
extern unsigned int BGSNumericIDIndex_GetNumericID(BGSNumericIDIndex* index);

extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_45;

// GetSaveRemappedFormID // src: PDB 1.10.155
extern unsigned int GameScript_HandlePolicy_GetSaveRemappedFormID(void* handlePolicy, unsigned int numericId);

// GetFormByNumericID // src: PDB 1.10.155
extern TESForm* TESForm_GetFormByNumericID(unsigned int formId);

// GetHandle // src: PDB 1.10.155
extern BSPointerHandle* TESObjectREFR_GetHandle(TESObjectREFR* reference, BSPointerHandle* handle);

// GameScript::LoadObjectReferenceHandle // src: PDB 1.10.155
bool GameScript_LoadObjectReferenceHandle(BSStorage* aStorage, BSPointerHandle* arObj, bool* arDataValid)
{
    BSStorageVtbl* vtable = aStorage->vtable;
    BGSNumericIDIndex numericId;
    numericId.cData1 = 0;
    numericId.cData2 = 0;
    numericId.cData3 = 0;
    unsigned int status = vtable->Read(aStorage, 3, (unsigned char*)&numericId);
    bool readOk = status == 0;

    if (readOk)
    {
        unsigned int numericID = BGSNumericIDIndex_GetNumericID(&numericId);
        void* handlePolicy = (void*)(BSTSingletonSDMBase_pinstanceS_45 + 0x1e0);
        unsigned int savedFormId = GameScript_HandlePolicy_GetSaveRemappedFormID(handlePolicy, numericID);
        if (savedFormId != 0)
        {
            TESForm* form = TESForm_GetFormByNumericID(savedFormId);
            bool valid = form != nullptr;
            if (valid)
            {
                TESObjectREFR* reference = form->vtable->IsReference_2(form);
                if (reference != nullptr)
                    arObj->iBits = TESObjectREFR_GetHandle(reference, (BSPointerHandle*)&numericId)->iBits;
                else
                    valid = false;
            }
            *arDataValid = *arDataValid && valid;
        }
    }
    return readOk;
}
}   // namespace ns_GameScript_LoadObjectReferenceHandle

// @f4 0x14135bec0
namespace ns_GameScript_SortBySaveIDFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    void* m0;
};

int GameScript_SortBySaveIDFunctor_operator_call(Object2* apArg1, Object* apArg2, Object4* apArg3)
{
    void* result = apArg1->m0->vf8(apArg2->m0);
    void* hoist0 = apArg3->m0;
    void* result2 = apArg1->m0->vf8(hoist0);
    int result3 = 0;
    if ((unsigned __int64)(void*)result < (unsigned __int64)(void*)result2)
    {
        result3 = -1;
    }
    else if ((unsigned __int64)(void*)result > (unsigned __int64)(void*)result2)
    {
        result3 = 1;
    }
    return result3;
}
}   // namespace ns_GameScript_SortBySaveIDFunctor_operator_call

// @f4 0x14135bf30
namespace ns_GameScript_SaveEmptyMap {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool GameScript_SaveEmptyMap(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace ns_GameScript_SaveEmptyMap

// @f4 0x14135bfb0
namespace ns_GameScript_SaveEmptySet {
struct WriteBuffer
{
    uint8_t unknown000[0x10];
    int* writePointer;
};

class Object
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual int unknown028(int count, int* value);

    uint8_t unknown008Bytes[0x8];
    WriteBuffer* buffer;
    uint8_t flag;
};

int BSStorage_PrepareStreamBuffer(Object* object, int count);

bool GameScript_SaveEmptySet(Object* object)
{
    int value = 0;
    if (object->flag == 0 || object->buffer == 0)
        return object->unknown028(4, &value) == 0;

    int result = BSStorage_PrepareStreamBuffer(object, 4);
    if (result == 0)
    {
        WriteBuffer* buffer = object->buffer;
        *buffer->writePointer = value;
        ++buffer->writePointer;
    }
    return result == 0;
}
}   // namespace ns_GameScript_SaveEmptySet

// @f4 0x14135d490
namespace ns_lambda_7294799d_operator_call {
// src: PC_PDB_2019 0x14135d490

extern "C" {
    extern __declspec(thread) uint32_t etMemContextS_2;
    extern char string_2[];
    void BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF(void*, const char*, const char*, const char*);
    void BSFixedString_ctor_void(void*);
    void BSFixedString_dtor(void*);
    void BSFixedString_operator_shl(void*, const char*);
    const char* BSFixedString_QString(const void*);
}

struct ErrorBuffer {
    char data[520];
    const char* ptr;
    uint32_t length;
};

struct MessageObject;
struct ScriptContext;

struct Holder {
    ScriptContext* object;
    const char* name;
};

struct ScriptContext {
    virtual void p00(), p01(), p02(), p03(), p04(), p05(), p06(), p07(), p08(), p09();
    virtual void p10(), p11(), p12(), p13(), p14(), p15(), p16(), p17(), p18(), p19();
    virtual void p20(), p21(), p22(), p23(), p24(), p25(), p26(), p27(), p28(), p29();
    virtual void p30(), p31(), p32(), p33(), p34(), p35(), p36(), p37(), p38(), p39();
    virtual void p40(), p41(), p42(), p43(), p44(), p45(), p46(), p47(), p48(), p49();
    virtual void p50();
    virtual MessageObject* getMessage();
    const char* name;
};

struct MessageObject {
    virtual void q00(), q01(), q02(), q03(), q04(), q05(), q06(), q07(), q08(), q09();
    virtual void q10(), q11(), q12(), q13(), q14();
    virtual void format(const char*, BSFixedString&);
};

struct Captures {
    Holder* holder;
    const char* name;
};

void lambda_7294799d_operator_call(Captures* self, BSFixedString& result)
{
    BSFixedString messageBuffer;
    BSFixedString_ctor_void(&messageBuffer);

    Holder* holder = self->holder;
    const uint32_t previousContext = etMemContextS_2;
    etMemContextS_2 = 18;

    MessageObject* messageObject = holder->object->getMessage();
    messageObject->format(holder->name, messageBuffer);

    etMemContextS_2 = previousContext;

    char objectName[260];
    strncpy_s(objectName, sizeof(objectName), self->name, sizeof(objectName) - 1);

    objectName[259] = 0;
    ErrorBuffer errorBuffer;
    errorBuffer.ptr = 0;
    errorBuffer.length = 0;

    const char* messageText = BSFixedString_QString(&messageBuffer);
    BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF(&errorBuffer, "%s: %s.", messageText, objectName);

    const char* text = errorBuffer.ptr ? errorBuffer.ptr : string_2;
    BSFixedString_operator_shl(&result, text);

    errorBuffer.ptr = 0;
    BSFixedString_dtor(&messageBuffer);
}
}   // namespace ns_lambda_7294799d_operator_call

// @f4 0x14135d5b0
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptUtils

// @f4 0x14135d680
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils {
// Binds a script object to the handle of a native object: if the virtual machine knows the object's script type
// and the handle is of that type (or empty), the bind policy attaches the object to the handle.

class ScriptTypeInfo
{
public:
	virtual ~ScriptTypeInfo();

	long refCount;       // 08
	BSFixedString name;  // 10
};

struct ScriptTypeInfoRef
{
	ScriptTypeInfoRef(const ScriptTypeInfoRef& a_rhs) :
		ptr(0)
	{
		if (a_rhs.ptr) {
			ptr = a_rhs.ptr;
			_InterlockedIncrement(&ptr->refCount);
		}
	}

	void Release()
	{
		if (ptr && _InterlockedDecrement(&ptr->refCount) == 0)
			delete ptr;
	}

	ScriptTypeInfo* ptr;
};

struct ScriptObject
{
	uint64_t unk00;          // 00
	ScriptTypeInfoRef type;  // 08
};

struct ScriptObjectPtr
{
	ScriptObject* ptr;  // 00
};

class IObjectHandlePolicy
{
public:
	virtual ~IObjectHandlePolicy();
	virtual bool HandleIsType(uint32_t a_typeID, uint64_t a_handle);
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual uint64_t EmptyHandle();
	virtual uint64_t GetHandleForObject(uint32_t a_typeID, const void* a_object);
};

struct ObjectBindPolicy
{
	void BSScript_ObjectBindPolicy_BindObject(ScriptObjectPtr& a_object, uint64_t a_handle);
};

class IVirtualMachine
{
public:
	virtual void Unk00();
	virtual void Unk08();
	virtual void Unk10();
	virtual void Unk18();
	virtual void Unk20();
	virtual void Unk28();
	virtual void Unk30();
	virtual void Unk38();
	virtual void Unk40();
	virtual void Unk48();
	virtual void Unk50();
	virtual void Unk58();
	virtual bool GetScriptObjectType(const BSFixedString& a_name, uint32_t& a_typeID);
	virtual void Unk68();
	virtual void Unk70();
	virtual void Unk78();
	virtual void Unk80();
	virtual void Unk88();
	virtual void Unk90();
	virtual void Unk98();
	virtual void UnkA0();
	virtual void UnkA8();
	virtual void UnkB0();
	virtual void UnkB8();
	virtual void UnkC0();
	virtual void UnkC8();
	virtual void UnkD0();
	virtual void UnkD8();
	virtual void UnkE0();
	virtual void UnkE8();
	virtual void UnkF0();
	virtual void UnkF8();
	virtual void Unk100();
	virtual void Unk108();
	virtual void Unk110();
	virtual void Unk118();
	virtual void Unk120();
	virtual void Unk128();
	virtual void Unk130();
	virtual void Unk138();
	virtual void Unk140();
	virtual void Unk148();
	virtual void Unk150();
	virtual void Unk158();
	virtual void Unk160();
	virtual void Unk168();
	virtual void Unk170();
	virtual void Unk178();
	virtual void Unk180();
	virtual void Unk188();
	virtual void Unk190();
	virtual void Unk198();
	virtual void Unk1A0();
	virtual ObjectBindPolicy* GetObjectBindPolicy();
};

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils(ScriptObjectPtr& a_object, const void* a_native, IObjectHandlePolicy& a_policy,
	IVirtualMachine& a_vm)
{
	uint32_t typeID = 0;
	ScriptTypeInfoRef type(a_object.ptr->type);
	if (a_vm.GetScriptObjectType(type.ptr->name, typeID)) {
		uint64_t handle = a_policy.GetHandleForObject(0, a_native);
		if (a_policy.HandleIsType(typeID, handle) || handle == a_policy.EmptyHandle()) {
			a_vm.GetObjectBindPolicy()->BSScript_ObjectBindPolicy_BindObject(a_object, handle);
		}
	}
	type.Release();
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils

// @f4 0x14135d750
namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils {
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
    virtual bool IsHandleObjectAvailable(uint64_t handle);
    virtual bool Unk03();
    virtual bool Unk04();
    virtual bool Unk05();
    virtual uint64_t EmptyHandle();
    virtual uint64_t GetHandleForObject(uint32_t typeId, const void* object);
};

class IObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual bool GetTypeIDForScriptObject(const BSFixedString& className, uint32_t& typeId);
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual IObjectBindPolicy* GetObjectBindPolicy();
};

} // namespace BSScript

void BSScript_ObjectBindPolicy_BindObject(BSScript::IObjectBindPolicy* policy, BSScript::Object** object, uint64_t handle);

// src: reasoned name (binds a script object to the handle of its native object when the handle fits the script type)
void BindScriptObjectToNative(BSScript::Object** object, const void* native, BSScript::IObjectHandlePolicy* handlePolicy,
                              BSScript::IVirtualMachine* vm)
{
    uint32_t typeId = 0;
    BSScript::ObjectTypeInfo* typeInfo = 0;
    if ((*object)->typeInfo) {
        typeInfo = (*object)->typeInfo;
        _InterlockedIncrement(&typeInfo->refCount);
    }
    if (vm->GetTypeIDForScriptObject(typeInfo->name, typeId)) {
        uint64_t handle = handlePolicy->GetHandleForObject(0x6b, native);
        if (handlePolicy->HandleIsType(typeId, handle) || handle == handlePolicy->EmptyHandle()) {
            BSScript_ObjectBindPolicy_BindObject(vm->GetObjectBindPolicy(), object, handle);
        }
    }
    if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0) {
        delete typeInfo;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSLocation_BGSGameScriptUtils

// @f4 0x14135d820
namespace ns_BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils {
class Target
{
public:
    void BSScript_ObjectBindPolicy_BindObject(void* self, uint64_t value);
};

class Stream
{
public:
    virtual void d0();
    virtual bool Check(uint32_t value, uint64_t pos);
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual uint64_t GetEnd();
    virtual uint64_t Seek(uint32_t count, uint64_t pos);
};

class Owner
{
public:
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual void d3();
    virtual void d4();
    virtual void d5();
    virtual void d6();
    virtual void d7();
    virtual void d8();
    virtual void d9();
    virtual void d10();
    virtual void d11();
    virtual bool Lookup(void* key, uint32_t* out);
    virtual void d13();
    virtual void d14();
    virtual void d15();
    virtual void d16();
    virtual void d17();
    virtual void d18();
    virtual void d19();
    virtual void d20();
    virtual void d21();
    virtual void d22();
    virtual void d23();
    virtual void d24();
    virtual void d25();
    virtual void d26();
    virtual void d27();
    virtual void d28();
    virtual void d29();
    virtual void d30();
    virtual void d31();
    virtual void d32();
    virtual void d33();
    virtual void d34();
    virtual void d35();
    virtual void d36();
    virtual void d37();
    virtual void d38();
    virtual void d39();
    virtual void d40();
    virtual void d41();
    virtual void d42();
    virtual void d43();
    virtual void d44();
    virtual void d45();
    virtual void d46();
    virtual void d47();
    virtual void d48();
    virtual void d49();
    virtual void d50();
    virtual void d51();
    virtual void d52();
    virtual Target* GetTarget();
};

class Counted
{
public:
    virtual void* Destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t pad0c;
    char key[1];
};

struct Inner
{
    uint64_t pad;
    Counted* counted;
};

struct Holder
{
    Inner* inner;

    void BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(uint64_t pos, Stream* stream, Owner* owner);
};

void Holder::BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(uint64_t pos, Stream* stream, Owner* owner)
{
    Counted* c = 0;
    uint32_t value = 0;
    if (inner->counted)
    {
        c = inner->counted;
        _InterlockedIncrement((long*)&c->refCount);
    }
    if (owner->Lookup(c->key, &value))
    {
        uint64_t p = stream->Seek(4, pos);
        if (stream->Check(value, p) || p == stream->GetEnd())
            owner->GetTarget()->BSScript_ObjectBindPolicy_BindObject(this, p);
    }
    if (c && _InterlockedDecrement((long*)&c->refCount) == 0)
        c->Destroy(1);
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils

// @f4 0x14135f4e0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_106[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_106), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils

// @f4 0x14135f660
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2 {
void std_Func_class_Do_alloc_BGSGameScriptUtils_2(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2(char* arg0, char* arg1)
{
    struct Local20 {
        uint32_t f0;
        uint32_t f4;
        uint32_t f8;
        uint32_t fC;
        uint32_t f10;
        uint32_t f14;
        char* f18;
        char* f20;
        uint32_t f28;
    };
    Local20 out1;
    uint64_t out2;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1.f0 = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    out1.f4 = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    out1.f8 = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    out1.fC = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    out1.f10 = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    out1.f14 = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x18));
    out1.f18 = value7;
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x20));
    out1.f20 = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    out1.f28 = value9;
    std_Func_class_Do_alloc_BGSGameScriptUtils_2(arg0, &out1, &out2);
    return arg0;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2

// @f4 0x14135f710
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_2(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_2(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_2

// @f4 0x14135f730
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_98[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_98), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3

// @f4 0x14135f8b0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4 {
void BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_3(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4(void* apThis)
{
	BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_3(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_4

// @f4 0x14135f9b0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    uint8_t unknown010[0x8];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_5(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_5(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5

// @f4 0x14135fa40
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_5(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_5(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5

// @f4 0x14135fa60
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    uint8_t unknown00c[0x4];
    void* unknown010;
    void* unknown018;
    int unknown020;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_6(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_6(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6

// @f4 0x14135fae0
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_6(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_6(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_6

// @f4 0x14135fb00
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7 {
void BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_6(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7(void* apThis)
{
	BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_6(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_7

// @f4 0x14135fc00
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8 {
void BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_7(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8(void* apThis)
{
	BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_7(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_8

// @f4 0x14135fd00
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_9(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_9(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9

// @f4 0x14135fda0
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_9(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_9(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9

// @f4 0x14135fdc0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_10(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_10(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10

// @f4 0x14135fe50
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_10(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_10(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10

// @f4 0x14135fe70
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_11(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_11(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11

// @f4 0x14135ff00
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_11(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_11(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11

// @f4 0x14135ff20
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_12(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src* src)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_BGSGameScriptUtils_12(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12

// @f4 0x14135ffa0
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_12(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_12(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12

// @f4 0x14135ffc0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_13(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_13(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13

// @f4 0x141360050
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_13(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_13(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13

// @f4 0x141360070
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_14(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_14(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14

// @f4 0x141360110
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_14(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_14(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14

// @f4 0x141360130
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_15(Object* object, Source* request, Result* result);

Object* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_15(object, &request, &result);
    return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15

// @f4 0x1413601d0
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_15(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_15(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_15

// @f4 0x1413601f0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_16(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_16(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16

// @f4 0x141360280
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_16(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_16(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16

// @f4 0x1413602a0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_17(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_17(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17

// @f4 0x141360330
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_17(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_17(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17

// @f4 0x141360350
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18 {
void BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_17(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18(void* apThis)
{
	BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_17(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_18

// @f4 0x141360450
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_110[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_110), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19

// @f4 0x1413605d0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20 {
void BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20(void* apThis)
{
	BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_20

// @f4 0x1413606d0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_21(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_21(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21

// @f4 0x141360760
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_21(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_21(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21

// @f4 0x141360780
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_22(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src* src)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_BGSGameScriptUtils_22(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22

// @f4 0x141360800
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_22(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_22(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_22

// @f4 0x141360820
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23 {
void BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_21(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23(void* apThis)
{
	BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_21(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_23

// @f4 0x141360920
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_24(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src* src)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_BGSGameScriptUtils_24(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24

// @f4 0x1413609a0
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_24(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_BGSGameScriptUtils_24(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24

// @f4 0x1413609c0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_25 {
void BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_23();

void *BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_25(void *object) {
  BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_23();
  return object;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_25

// @f4 0x141360ac0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_26 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_108[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_108), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_26

// @f4 0x141360e20
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_106[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_106), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Form_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils

// @f4 0x141360ed0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_2 {
void std_Func_class_Do_alloc_BGSGameScriptUtils_2(char*, void*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils(char* arg0, char* arg1)
{
    struct Local20 {
        uint32_t f0;
        uint32_t f4;
        uint32_t f8;
        uint32_t fC;
        uint32_t f10;
        uint32_t f14;
        char* f18;
        char* f20;
        uint32_t f28;
    };
    Local20 out1;
    uint64_t out2;
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arg1);
    out1.f0 = value1;
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x4));
    out1.f4 = value2;
    uint32_t value3 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    out1.f8 = value3;
    uint32_t value4 = *reinterpret_cast<uint32_t*>((arg1 + 0xC));
    out1.fC = value4;
    uint32_t value5 = *reinterpret_cast<uint32_t*>((arg1 + 0x10));
    out1.f10 = value5;
    uint32_t value6 = *reinterpret_cast<uint32_t*>((arg1 + 0x14));
    out1.f14 = value6;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x18));
    out1.f18 = value7;
    char* value8 = *reinterpret_cast<char**>((arg1 + 0x20));
    out1.f20 = value8;
    uint32_t value9 = *reinterpret_cast<uint32_t*>((arg1 + 0x28));
    out1.f28 = value9;
    std_Func_class_Do_alloc_BGSGameScriptUtils_2(arg0, &out1, &out2);
    return arg0;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_2

// @f4 0x141360f40
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_3 {
// BSCore::CreateThreadScrapFunction<StoryEventArguments>  // src: PDB 1.10.155

extern const unsigned char std_Func_impl_vftable_98[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* buffer);
extern void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

struct StoryEventArguments
{
    unsigned int uiVarIndex;      // 0x00
    unsigned char pad0[0x0C];     // 0x04
    const void* TheEvent;         // 0x10
    void* rVM;                    // 0x18
    unsigned int uiArgCount;      // 0x20
    unsigned char pad1[0x0C];     // 0x24
};

struct ScrapFunctionImpl
{
    const void* vftable;          // 0x00
    unsigned int uiVarIndex;      // 0x08
    unsigned char pad0[0x0C];     // 0x0C
    const void* TheEvent;         // 0x18
    void* rVM;                    // 0x20
    unsigned int uiArgCount;      // 0x28
    unsigned char pad1[0x0C];     // 0x2C
};

struct ThreadScrapFunction
{
    unsigned char pad0[0x18];     // 0x00
    ScrapFunctionImpl* impl;      // 0x18
};

ThreadScrapFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_2(ThreadScrapFunction* result, StoryEventArguments* arFunctor)
{
    Guard guard;
    guard.state = 0;

    unsigned int uiVarIndex = arFunctor->uiVarIndex;
    const void* TheEvent = arFunctor->TheEvent;
    void* rVM = arFunctor->rVM;
    unsigned int uiArgCount = arFunctor->uiArgCount;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    ScrapFunctionImpl* impl = (ScrapFunctionImpl*)ScrapHeap_Allocate_u_int64_u_int64(heap, 0x38, 8);
    if (impl != nullptr)
    {
        const void** vt = &impl->vftable;
        *vt = std_Func_impl_vftable_98;
        impl->uiVarIndex = uiVarIndex;
        impl->TheEvent = TheEvent;
        impl->rVM = rVM;
        impl->uiArgCount = uiArgCount;
        result->impl = impl;
    }
    else
    {
        result->impl = nullptr;
    }
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_3

// @f4 0x141360ff0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_4 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_115[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_115), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_4

// @f4 0x1413610b0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_5 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_5(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_4(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_5(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_5

// @f4 0x141361110
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_6 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_6(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_5(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src* src)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_BGSGameScriptUtils_6(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_6

// @f4 0x141361160
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_7 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_101[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_101), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Location_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_7

// @f4 0x141361220
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_8 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_104[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_104), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_8

// @f4 0x1413612e0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_9 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_9(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_8(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_9(object, &request, &result);
    return object;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_9

// @f4 0x141361340
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_10 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_10(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_9(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_10(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_10

// @f4 0x1413613a0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_11 {
struct ReferenceArgument
{
    uint32_t handle;
    uint32_t formId;

    ReferenceArgument(const ReferenceArgument& source)
        : handle(source.handle), formId(source.formId) {}

};
struct EmptyArgument {};
struct Location;
struct ScriptObject;

struct StoryEventArguments
{
    ReferenceArgument subject;
    ReferenceArgument target;
    EmptyArgument placeholder;
    const Location* location;
    const ScriptObject* context;
    uint32_t condition;

    StoryEventArguments(const StoryEventArguments& source)
        : subject(source.subject), target(source.target), location(source.location),
          context(source.context), condition(source.condition)
    {
    }
};

struct StoryArgumentFunction;
struct ScrapAllocator {};

void std_Func_class_Do_alloc_BGSGameScriptUtils_11(StoryArgumentFunction* function, StoryEventArguments arguments,
                   const ScrapAllocator& allocator);

StoryArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_10(StoryArgumentFunction* function,
                                    const StoryEventArguments& arguments)
{
    ScrapAllocator allocator;
    std_Func_class_Do_alloc_BGSGameScriptUtils_11(function, arguments, allocator);
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_11

// @f4 0x141361400
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_12 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_12(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_11(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src* src)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_BGSGameScriptUtils_12(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_12

// @f4 0x141361450
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_13 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_13(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_12(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_13(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_13

// @f4 0x1413614b0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_14 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_14(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_13(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_14(object, &request, &result);
    return object;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_14

// @f4 0x141361510
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_15 {
struct Object;

struct Source {
    int unknown000;
    int unknown004;
    int unknown008;
    int unknown00c;
    int unknown010;
    uint8_t unknown014[0x4];
    void* unknown018;
    void* unknown020;
    int unknown028;
};

struct Result {
    int unknown000;
};

void std_Func_class_Do_alloc_BGSGameScriptUtils_15(Object* object, Source* request, Result* result);

Object* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_14(Object* object, const Source* source)
{
    Source request;
    request.unknown000 = source->unknown000;
    request.unknown004 = source->unknown004;
    request.unknown008 = source->unknown008;
    request.unknown00c = source->unknown00c;
    request.unknown010 = source->unknown010;
    request.unknown018 = source->unknown018;
    request.unknown020 = source->unknown020;
    request.unknown028 = source->unknown028;

    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_15(object, &request, &result);
    return object;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_15

// @f4 0x141361570
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_16 {
struct Params
{
    Params(const Params& other)
    {
        a = other.a;
        b = other.b;
        c = other.c;
        d = other.d;
        e = other.e;
        f = other.f;
        g = other.g;
    }

    uint32_t a;     // 0x00
    uint32_t b;     // 0x04
    uint32_t c;     // 0x08
    uint32_t d;     // 0x0c
    char pad10[8];
    uint64_t e;     // 0x18
    uint64_t f;     // 0x20
    uint32_t g;     // 0x28
};

struct Result
{
    void* value;
};

struct Target;

Target* std_Func_class_Do_alloc_BGSGameScriptUtils_16(Target* self, Params params, Result* result);

Target* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_15(Target* self, Params params)
{
    Result result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_16(self, params, &result);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_16

// @f4 0x1413615d0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_17 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_17(void* self, void* src, void* out);

struct Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

struct Tmp {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" void* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_16(void* self, Src* src)
{
    Tmp tmp;
    tmp.unk00 = src->unk00;
    tmp.unk04 = src->unk04;
    tmp.unk08 = src->unk08;
    tmp.unk0c = src->unk0c;
    tmp.unk18 = src->unk18;
    tmp.unk20 = src->unk20;
    tmp.unk28 = src->unk28;
    std_Func_class_Do_alloc_BGSGameScriptUtils_17(self, &tmp, (uint8_t*)&tmp + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_17

// @f4 0x141361630
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_120[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_120), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18

// @f4 0x1413616f0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_19 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_110[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_110), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_19

// @f4 0x1413617a0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_20 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_105[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_105), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_20

// @f4 0x141361860
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_21 {
// Request settings; the field at 0x10 is not carried over when copied.
struct Settings
{
    Settings(const Settings& other) :
        unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }

    uint32_t unk00; // 0x00
    uint32_t unk04; // 0x04
    uint32_t unk08; // 0x08
    uint32_t unk0C; // 0x0C
    uint64_t unk10; // 0x10
    uint64_t unk18; // 0x18
    uint64_t unk20; // 0x20
    uint32_t unk28; // 0x28
};

struct Object
{
    Object* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_19(const Settings& settings);
    void              std_Func_class_Do_alloc_BGSGameScriptUtils_21(Settings* settings, uint32_t* result); // applies a copy of the settings
};

// Applies a copy of the settings and returns this.
Object* Object::BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_19(const Settings& settings)
{
    Settings copy(settings);
    uint32_t result;
    std_Func_class_Do_alloc_BGSGameScriptUtils_21(&copy, &result);
    return this;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_21

// @f4 0x1413618c0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_22 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_22(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_20(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src* src)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_BGSGameScriptUtils_22(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_22

// @f4 0x141361910
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_23 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_118[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_118), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_23

// @f4 0x1413619d0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_24 {
extern "C" void std_Func_class_Do_alloc_BGSGameScriptUtils_24(void* self, void* src, void* out);

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint32_t unk20;
};

struct BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
};

extern "C" BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_22(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Dst* self, BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src* src)
{
    BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12_Src local;
    local.unk00 = src->unk00;
    local.unk04 = src->unk04;
    local.unk08 = src->unk08;
    local.unk10 = src->unk10;
    local.unk18 = src->unk18;
    local.unk20 = src->unk20;
    std_Func_class_Do_alloc_BGSGameScriptUtils_24(self, &local, (uint8_t*)&local + 0x40);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_24

// @f4 0x141361a20
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_25 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_111[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint32_t field04;
    uint8_t unknown08[0x8];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field04(other.field04), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_111), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_Ref_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_25

// @f4 0x141361ae0
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_26 {
// src: RTTI vtable std::_Func_impl<_Callable_obj<StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_108[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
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

// The empty BSTThreadScrapSTLAllocator<void> copy the function object keeps.
struct ThreadScrapAllocatorCopy {
};

// GameScript StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, ...> (anonymous namespace): the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct StoryEventArgumentsCallable {
    uint32_t field00;
    uint8_t unknown04[0xc];
    uint64_t field10;
    uint64_t field18;
    uint32_t field20;
    StoryEventArgumentsCallable(const StoryEventArgumentsCallable& other)
        : field00(other.field00), field10(other.field10), field18(other.field18), field20(other.field20) {}
};

// The stored function object for this callable.
struct StoryEventFunctionImpl {
    const void* vtable;
    StoryEventArgumentsCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit StoryEventFunctionImpl(const StoryEventArgumentsCallable& source) : vtable(std_Func_impl_vftable_108), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the StoryEventArguments callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* StoryEventFunction_UInt_Construct(ScriptArrayCallbackFunction* function, const StoryEventArgumentsCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    StoryEventArgumentsCallable callable(source);
    void* block = allocator.allocate(sizeof(StoryEventFunctionImpl));
    function->impl = block ? new (block) StoryEventFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_26

// @f4 0x141361b90
namespace ns_BSTArray_ForEach_GameScript_SaveSuspendedScriptArrayFunctor {
class BSStorage;

namespace GameScript {
class SuspendedScript {
public:
    bool Save(BSStorage& arStorage) const;
    unsigned char pad00[0x10];
};
}

struct SaveFunctor {
    int operator()(const GameScript::SuspendedScript& arScript)
    {
        bOK = bOK && arScript.Save(*pStorage);
        return bOK ? 1 : 0;
    }
    bool bOK;
    BSStorage* pStorage;
};

struct ScriptArray {
    GameScript::SuspendedScript* pData;
    uint32_t uiCapacity;
    uint32_t uiPad0c;
    uint32_t uiSize;
};

// src: PC_PDB_2019 0x141361b90
int BSTArray_ForEach_GameScript_SaveSuspendedScriptArrayFunctor(ScriptArray* apArray, SaveFunctor* apFunctor)
{
    GameScript::SuspendedScript* pIter = !apArray->uiSize ? 0 : apArray->pData;
    GameScript::SuspendedScript* pEnd = !apArray->uiSize ? 0 : apArray->pData + apArray->uiSize;
    int iResult = 1;
    for (; pIter != pEnd; ++pIter) {
        iResult = (*apFunctor)(*pIter);
        if (iResult != 1)
            break;
    }
    return iResult;
}
}   // namespace ns_BSTArray_ForEach_GameScript_SaveSuspendedScriptArrayFunctor

// @f4 0x141361c30
namespace ns_GameScript_LogObjectError_lambda_669174e3 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_669174e3(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor_void(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_669174e3

// @f4 0x141361cb0
namespace ns_GameScript_LogObjectError_lambda_a1c4875e {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_a1c4875e(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor_void(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_a1c4875e

// @f4 0x141361d30
namespace ns_GameScript_LogObjectError_lambda_c5ed8583 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_c5ed8583(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor_void(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_c5ed8583

// @f4 0x141361db0
namespace ns_GameScript_LogObjectError_lambda_c64b4243 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void** lambda;
    void* cachedMessage;
};

struct LambdaCapture {
    void* arg0;
    void* arg1;
};

struct ErrorHandler {
    void* vtable;
};

void GameScript_LogObjectError_lambda_c64b4243(void* arg0, void* arg1, ErrorHandler* handler, uint32_t severity, uint32_t extra)
{
    LambdaCapture capture;
    capture.arg0 = arg0;
    capture.arg1 = arg1;

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
    message.lambda = (void**)&capture;
    BSFixedString_ctor_void(&message.cachedMessage);

    void** vtable = *(void***)handler;
    typedef void (*HandlerFn)(ErrorHandler*, void*, uint32_t, uint32_t);
    HandlerFn fn = (HandlerFn)vtable[0x1e0 / 8];
    fn(handler, &message, severity, extra);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_GameScript_LogObjectError_lambda_c64b4243

// @f4 0x141361fe0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_336031de {
struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_336031de(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_336031de

// @f4 0x141362060
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_3f05b228 {

struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_3f05b228(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_3f05b228

// @f4 0x141362200
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b3124df4 {

struct StringHandle {
    void* field_0;
};
struct MessageObject {
    void* vtable;
    char* text;
    StringHandle name;
};
// The receiving object: Report is virtual slot 0x3d.
class Target {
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
    virtual void Slot3C();
    virtual void Report(MessageObject* message, uint32_t flags);
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_b3124df4(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_b3124df4

// @f4 0x141362280
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a {
struct ErrorContext;
struct ScriptMachine;

struct FixedString
{
    const char* text;
};

struct CachedErrorMessage
{
    const void* dispatch;
    const ErrorContext* context;
    FixedString cachedText;
};

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable[];

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor_void(FixedString* text);
void BSFixedString_dtor(FixedString* text);

struct ScriptMachine
{
    typedef void (*ReportError)(ScriptMachine*, CachedErrorMessage*, uint32_t, uint32_t);
    static const size_t reportErrorSlot = 60;
    const ReportError* dispatch;

    void BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a(const ErrorContext* context, uint32_t severity, uint32_t stackId);
};

void ScriptMachine::BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a(const ErrorContext* context, uint32_t severity, uint32_t stackId)
{
    CachedErrorMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.context = context;
    message.dispatch = BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    BSFixedString_ctor_void(&message.cachedText);
    dispatch[reportErrorSlot](this, &message, severity, stackId);
    BSFixedString_dtor(&message.cachedText);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d523c09a

// @f4 0x141364bf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_ctor

// @f4 0x141364c30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_ctor

// @f4 0x141364c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_ctor

// @f4 0x141364cb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_ctor

// @f4 0x141364cf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_ctor

// @f4 0x141364d30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_ctor

// @f4 0x141364d70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_ctor

// @f4 0x141364e00
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils {
struct IndexTable;

IndexTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_GetEventMemberIndex(IndexTable* table, uint32_t index, int value);

struct Source
{
    uint32_t unk00;
    uint32_t index;
};

struct Result
{
    int value;
    uint32_t unk04;
    uint64_t unk08;
    Source* source;
    void* context;
    uint32_t valid;
};

Result* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils(Result* out, Source* source, void* context, const int8_t* bytes)
{
    uint32_t index = source->index;
    int key = (bytes[1] << 8) + bytes[0];
    int& slot = out->value;
    slot = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), index, key);
    out->source = source;
    out->context = context;
    out->valid = 1;
    return out;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils

// @f4 0x141364f00
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2 {
// src: PC_PDB_2019 0x141364f00
class BGSStoryEvent
{
public:
    unsigned int uiID;
    unsigned int uiIndex;
    uint64_t MemberArray[6];
};

namespace BSScript
{
class IVirtualMachine;
}

// src: PC_PDB_2019 0x1407ed300
class BGSStoryEventManager
{
public:
    unsigned int GetEventMemberIndex(unsigned int eventIndex, unsigned int memberID) const;
};

// src: PC_PDB_2019 0x14038ad70
template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

namespace GameScript
{
namespace
{
// src: reasoned from the two-character member ID and event index lookup
inline unsigned int FindStoryEventMemberIndex(unsigned int eventIndex, const char* name)
{
    return BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(
        eventIndex, name[1] * 256 + name[0]);
}

// src: reasoned from the shared member-index state of the argument converters
class StoryEventArgConverter
{
public:
    StoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : memberIndex(FindStoryEventMemberIndex(event.uiIndex, name))
    {
    }

private:
    unsigned int memberIndex;
};

// src: PC_PDB_2019 0x141364f00
class KeywordStoryEventArgConverter : public StoryEventArgConverter
{
public:
    KeywordStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class LocationStoryEventArgConverter : public StoryEventArgConverter
{
public:
    LocationStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class RefStoryEventArgConverter : public StoryEventArgConverter
{
public:
    RefStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

class UIntStoryEventArgConverter : public StoryEventArgConverter
{
public:
    UIntStoryEventArgConverter(const BGSStoryEvent& event, const char* name)
        : StoryEventArgConverter(event, name)
    {
    }
};

// src: PC_PDB_2019 0x141364f00
template <class Arg1, class Arg2, class Arg3, class Arg4, class Arg5, class Arg6>
class StoryEventArguments
{
public:
    StoryEventArguments(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM,
                        const char* asArg1Name, const char* asArg2Name, const char* asArg3Name,
                        const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

private:
    // src: reasoned from the six member lookups and the saved event and VM
    Arg1 arg1;
    Arg2 arg2;
    Arg3 arg3;
    Arg4 arg4;
    Arg5 arg5;
    Arg6 arg6;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    unsigned int argCount;
};

template <>
StoryEventArguments<KeywordStoryEventArgConverter, LocationStoryEventArgConverter,
                    RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                    UIntStoryEventArgConverter>::StoryEventArguments(
    const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name,
    const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name,
    const char* asArg6Name)
    : arg1(aEvent, asArg1Name),
      arg2(aEvent, asArg2Name),
      arg3(aEvent, asArg3Name),
      arg4(aEvent, asArg4Name),
      arg5(aEvent, asArg5Name),
      arg6(aEvent, asArg6Name),
      event(aEvent), vm(arVM), argCount(6)
{
}
}
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2

// @f4 0x141365090
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(void*, Object2*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_2(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_BGSStoryEventManager_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3

// @f4 0x141365170
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4 {
struct Context
{
    uint32_t field_00;
    uint32_t field_04;
};

extern void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern uint32_t BGSStoryEventManager_GetEventMemberIndex(void* source, uint32_t seed, int value);

struct Entry
{
    uint32_t id;

    Entry(Context* context, const char* bytes)
    {
        uint32_t seed = context->field_04;
        int value = (bytes[1] << 8) + bytes[0];
        id = BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), seed, value);
    }
};

struct Result
{
    Entry first;
    Entry second;
    uint64_t field_08;
    Context* context;
    void* extra;
    uint32_t kind;

    Result(Context* inContext, void* inExtra, const char* low, const char* high);
};

// Builds a result record from two 16-bit little-endian values read from signed bytes.
Result::Result(Context* inContext, void* inExtra, const char* low, const char* high)
    : first(inContext, low),
      second(inContext, high),
      context(inContext),
      extra(inExtra),
      kind(2)
{
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4

// @f4 0x141365280
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5 {
// The object whose id the four channels are resolved against.
struct ChannelSource
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365280;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(ChannelSource* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};

ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280* table, uint32_t id, int32_t tag);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4(ChannelSet* self, ChannelSource* source,
                                    ChannelOwner* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel(source->id, tag0);
    self->channels[1] = ResolveChannel(source->id, tag1);
    self->channels[2] = ResolveChannel(source->id, tag2);
    self->channels[3] = ResolveChannel(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5

// @f4 0x1413653e0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" int BGSStoryEventManager_GetEventMemberIndex(void* self, int a, int b);

struct Cls {
    int i00;
    int i04;
    int i08;
    uint32_t pad0c;
    void* p10;
    void* p18;
    int i20;
};

extern "C" Cls* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_5(Cls* self, void* a2, void* a3, uint8_t* a4, uint8_t* a5, uint8_t* a6)
{
    int ebx = (int)(int8_t)a4[1];
    int eax = (int)(int8_t)a4[0];
    int edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (ebx << 8) + eax;
    void* rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i00 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a5[1];
    eax = (int)(int8_t)a5[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i04 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a6[1];
    eax = (int)(int8_t)a6[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i08 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    (&self->p10)[0] = a2;
    self->p18 = a3;
    self->i20 = 3;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6

// @f4 0x141365510
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7

// @f4 0x141365620
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8 {
struct ChannelTable_141365280;

struct BytePair
{
    int8_t low;
    int8_t high;
};

struct Source
{
    uint32_t unk00;
    uint32_t code;
};

struct Result
{
    int32_t first;
    int32_t second;
    uint64_t unk08;
    Source* source;
    void* extra;
    int32_t count;
};
ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*, uint32_t, int32_t);

static inline int ReadPair(const BytePair* pair)
{
    const int high = pair->high;
    const int low = pair->low;
    return (high << 8) + low;
}

Result* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6(Result* result, Source* source, void* extra, const BytePair* firstPair, const BytePair* secondPair)
{
    uint32_t code = source->code;
    const int firstValue = ReadPair(firstPair);
    result->first = BGSStoryEventManager_GetEventMemberIndex(reinterpret_cast<ChannelTable_141365280*>(reinterpret_cast<void*>(BSTSingletonImplicit_BGSStoryEventManager_QInstance())), code, firstValue);

    code = source->code;
    const int secondValue = (secondPair->high << 8) + secondPair->low;
    (&result->second)[0] = BGSStoryEventManager_GetEventMemberIndex(reinterpret_cast<ChannelTable_141365280*>(reinterpret_cast<void*>(BSTSingletonImplicit_BGSStoryEventManager_QInstance())), code, secondValue);

    result->source = source;
    result->extra = extra;
    result->count = 2;
    return result;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8

// @f4 0x141365750
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);

struct Src {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7(Dst* self, Src* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9

// @f4 0x1413658d0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_1413658d0;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(ChannelSource* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8(ChannelSet* self, ChannelSource* source,
                                    ChannelOwner* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel(source->id, tag0);
    self->channels[1] = ResolveChannel(source->id, tag1);
    self->channels[2] = ResolveChannel(source->id, tag2);
    self->channels[3] = ResolveChannel(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10

// @f4 0x141365a30
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365a30;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(ChannelSource* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9(ChannelSet* self, ChannelSource* source,
                                    ChannelOwner* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel(source->id, tag0);
    self->channels[1] = ResolveChannel(source->id, tag1);
    self->channels[2] = ResolveChannel(source->id, tag2);
    self->channels[3] = ResolveChannel(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11

// @f4 0x141365b90
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12 {
class BGSStoryEvent {
public:
	unsigned int uiID;
	unsigned int uiIndex;
	unsigned __int64 MemberArray[6];
};

class BGSStoryEventManager {
public:
	unsigned int GetEventMemberIndex(unsigned int auiEventIndex, unsigned int auiMemberName) const;
};

template <class T>
class BSTSingletonImplicit {
public:
	static T& QInstance();
};

namespace BSScript {
	class IVirtualMachine;
}

// Converts one story event member (named by a two-character code) to a script argument.
struct StoryEventArgConverter {
	StoryEventArgConverter(const BGSStoryEvent& aEvent, const char* asName)
	{
		unsigned int uiEventIndex = aEvent.uiIndex;
		unsigned int uiName = (asName[1] << 8) + asName[0];
		uiMemberIndex = BSTSingletonImplicit<BGSStoryEventManager>::QInstance().GetEventMemberIndex(uiEventIndex, uiName);
	}
	unsigned int uiMemberIndex;
};

// GameScript::`anonymous namespace'::StoryEventArguments<Ref, Ref, Location, Empty, Empty, Empty>
class GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10_ {
public:
	GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10_(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name);

	StoryEventArgConverter Arg1;
	StoryEventArgConverter Arg2;
	StoryEventArgConverter Arg3;
	const BGSStoryEvent* pEvent;
	BSScript::IVirtualMachine* pVM;
	unsigned int uiArgCount;
};

// src: PC_PDB_2019 0x141365b90
GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10_::GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10_(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, const char* asArg1Name, const char* asArg2Name, const char* asArg3Name, const char* asArg4Name, const char* asArg5Name, const char* asArg6Name)
	: Arg1(aEvent, asArg1Name), Arg2(aEvent, asArg2Name), Arg3(aEvent, asArg3Name), pEvent(&aEvent), pVM(&arVM), uiArgCount(3)
{
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12

// @f4 0x141365cc0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_13 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141365cc0;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(ChannelSource* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11(ChannelSet* self, ChannelSource* source,
                                    ChannelOwner* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel(source->id, tag0);
    self->channels[1] = ResolveChannel(source->id, tag1);
    self->channels[2] = ResolveChannel(source->id, tag2);
    self->channels[3] = ResolveChannel(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_13

// @f4 0x141365e40
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);

struct Src {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12(Dst* self, Src* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14

// @f4 0x141365fe0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_15 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" uint32_t BGSStoryEventManager_GetEventMemberIndex(void* self, uint32_t a, uint32_t b);

struct Src {
    uint8_t unk00[4];
    uint32_t unk04;
};

struct Dst {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint8_t unk14[4];
    Src* unk18;
    void* unk20;
    uint32_t unk28;
};

extern "C" Dst* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_13(Dst* self, Src* src, void* a3, int8_t* a4, int8_t* a5, int8_t* a6, int8_t* a7, int8_t* a8)
{
    uint32_t v = src->unk04;

    int b0 = a4[1];
    int b1 = a4[0];
    uint32_t key0 = (uint32_t)((b0 << 8) + b1);
    void* h0 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk00 = BGSStoryEventManager_GetEventMemberIndex(h0, v, key0);

    uint32_t v1 = src->unk04;
    int c0 = a5[1];
    int c1 = a5[0];
    uint32_t key1 = (uint32_t)((c0 << 8) + c1);
    void* h1 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk04 = BGSStoryEventManager_GetEventMemberIndex(h1, v1, key1);

    uint32_t v2 = src->unk04;
    int d0 = a6[1];
    int d1 = a6[0];
    uint32_t key2 = (uint32_t)((d0 << 8) + d1);
    void* h2 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk08 = BGSStoryEventManager_GetEventMemberIndex(h2, v2, key2);

    uint32_t v3 = src->unk04;
    int e0 = a7[1];
    int e1 = a7[0];
    uint32_t key3 = (uint32_t)((e0 << 8) + e1);
    void* h3 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->unk0c = BGSStoryEventManager_GetEventMemberIndex(h3, v3, key3);

    uint32_t v4 = src->unk04;
    int f0 = a8[1];
    int f1 = a8[0];
    uint32_t key4 = (uint32_t)((f0 << 8) + f1);
    void* h4 = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    (&self->unk10)[0] = BGSStoryEventManager_GetEventMemberIndex(h4, v4, key4);

    self->unk18 = src;
    self->unk20 = a3;
    self->unk28 = 5;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_15

// @f4 0x141366160
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_16 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141366160;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(ChannelSource* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14(ChannelSet* self, ChannelSource* source,
                                    ChannelOwner* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel(source->id, tag0);
    self->channels[1] = ResolveChannel(source->id, tag1);
    self->channels[2] = ResolveChannel(source->id, tag2);
    self->channels[3] = ResolveChannel(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_16

// @f4 0x1413662c0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_17 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_1413662c0;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(ChannelSource* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_15(ChannelSet* self, ChannelSource* source,
                                    ChannelOwner* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel(source->id, tag0);
    self->channels[1] = ResolveChannel(source->id, tag1);
    self->channels[2] = ResolveChannel(source->id, tag2);
    self->channels[3] = ResolveChannel(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_17

// @f4 0x141366420
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_18 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_18

// @f4 0x141366510
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_19 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(void*, Object2*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_17(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_BGSStoryEventManager_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_19

// @f4 0x1413665f0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_20 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_20

// @f4 0x141366700
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_21 {
struct ChannelTable_141365280;

// The object whose id the four channels are resolved against.
struct ChannelSource
{
    uint32_t unk00;                  // 0x00
    uint32_t id;                     // 0x04
};

struct ChannelTable_141366700;
struct ChannelOwner;

// Holds four resolved channels, their source and owner.
struct ChannelSet
{
    int32_t channels[4];             // 0x00
    uint64_t unk10;                  // 0x10
    // Where the channels came from.
    struct Binding
    {
        void Set(ChannelSource* newSource, ChannelOwner* newOwner, uint32_t count)
        {
            source = newSource;
            owner = newOwner;
            channelCount = count;
        }

        ChannelSource* source; // 0x18
        ChannelOwner* owner;   // 0x20
        uint32_t channelCount;           // 0x28
    } binding;
};
ChannelTable_141365280* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(ChannelTable_141365280*,uint32_t,int32_t);

// Packs a two-character channel tag.
static inline int32_t PackTag(const char* tag)
{
    return (tag[1] << 8) + tag[0];
}

// Looks up the channel with this tag.
static inline int32_t ResolveChannel(uint32_t id, const char* tag)
{
    return BGSStoryEventManager_GetEventMemberIndex((ChannelTable_141365280*)(BSTSingletonImplicit_BGSStoryEventManager_QInstance()), id, PackTag(tag));
}

// Resolves the four tagged channels of source.
ChannelSet* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_19(ChannelSet* self, ChannelSource* source,
                                    ChannelOwner* owner, const char* tag0, const char* tag1,
                                    const char* tag2, const char* tag3)
{
    self->channels[0] = ResolveChannel(source->id, tag0);
    self->channels[1] = ResolveChannel(source->id, tag1);
    self->channels[2] = ResolveChannel(source->id, tag2);
    self->channels[3] = ResolveChannel(source->id, tag3);
    self->binding.Set(source, owner, 4);
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_21

// @f4 0x141366860
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_22 {
extern "C" void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
extern "C" int BGSStoryEventManager_GetEventMemberIndex(void* self, int a, int b);

struct Cls {
    int i00;
    int i04;
    int i08;
    uint32_t pad0c;
    void* p10;
    void* p18;
    int i20;
};

extern "C" Cls* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_20(Cls* self, void* a2, void* a3, uint8_t* a4, uint8_t* a5, uint8_t* a6)
{
    int ebx = (int)(int8_t)a4[1];
    int eax = (int)(int8_t)a4[0];
    int edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (ebx << 8) + eax;
    void* rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i00 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a5[1];
    eax = (int)(int8_t)a5[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i04 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    edi = *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(a2) + 4);
    ebx = (int)(int8_t)a6[1];
    eax = (int)(int8_t)a6[0];
    ebx = (ebx << 8) + eax;
    rax = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    self->i08 = BGSStoryEventManager_GetEventMemberIndex(rax, edi, ebx);

    (&self->p10)[0] = a2;
    self->p18 = a3;
    self->i20 = 3;
    return self;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_22

// @f4 0x141366990
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_23 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_23

// @f4 0x141366aa0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_24 {
struct Source {
    uint32_t unk00;
    uint32_t unk04;
};

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Source* source;
    void* unk18;
    uint32_t unk20;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int BGSStoryEventManager_GetEventMemberIndex(void* context, uint32_t index, int value);

static inline int Lookup(const uint8_t* pair, uint32_t index)
{
    int value = (int8_t)pair[1];
    value <<= 8;
    value += (int8_t)pair[0];
    return BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), index, value);
}

// src: PC_PDB_2019 0x141366aa0
Result* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_22(Result* result, Source* source, void* arg, const uint8_t* pair0, const uint8_t* pair1, const uint8_t* pair2)
{
    result->unk00 = Lookup(pair0, source->unk04);
    result->unk04 = Lookup(pair1, source->unk04);
    (&result->unk08)[0] = Lookup(pair2, source->unk04);
    result->source = source;
    result->unk18 = arg;
    result->unk20 = 3;
    return result;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_24

// @f4 0x141366bd0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_25 {
// The object the two-character codes are looked up in.  src: reasoned name
struct CodeTable {
    uint32_t BGSStoryEventManager_GetEventMemberIndex(uint32_t group, int code);
};
CodeTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// src: reasoned name
struct CodeSource {
    uint32_t unknown00;
    uint32_t group;
};

// A pair of resolved two-character codes.  src: reasoned name
struct CodePair {
    uint32_t first;
    uint32_t second;
    char unknown08[8];
    // src: reasoned name
    struct Origin {
        CodeSource* source;
        void* context;
        uint32_t kind;
        void Set(CodeSource* s, void* c) { source = s; context = c; kind = 2; }
    } origin;

    // Looks a two-character code up in the source's group.
    static uint32_t Resolve(CodeSource* source, const char* code)
    {
        uint32_t group = source->group;
        int value = (code[1] << 8) + code[0];
        return BSTSingletonImplicit_BGSStoryEventManager_QInstance()->BGSStoryEventManager_GetEventMemberIndex(group, value);
    }

    CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode);
};

CodePair::CodePair(CodeSource* source, void* context, const char* firstCode, const char* secondCode)
{
    first = Resolve(source, firstCode);
    second = Resolve(source, secondCode);
    origin.Set(source, context);
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_25

// @f4 0x141366cc0
namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_26 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    signed char m0; // +0x0
    signed char m1; // +0x1
};

struct Object2
{
    char pad0[0x4];
    int m4; // +0x4
};

struct Object3
{
    int m0; // +0x0
    uint8_t pad4[0xc];
    void* m10; // +0x10
    void* m18; // +0x18
    int m20; // +0x20
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(void*, Object2*, void*, Object*);
int BGSStoryEventManager_GetEventMemberIndex(void*, int, int);

void* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_24(Object3* __restrict aEvent, Object2* __restrict arVM, void* asArg1Name, Object* asArg2Name)
{
    auto t1 = asArg2Name->m0;
    int32_t value2 = arVM->m4;
    int value = t1 + (asArg2Name->m1 << 8);
    void* result;
    result = BSTSingletonImplicit_BGSStoryEventManager_QInstance(aEvent, arVM, asArg1Name, asArg2Name);
    int result2 = BGSStoryEventManager_GetEventMemberIndex(result, value2, value);
    aEvent->m0 = result2;
    (&aEvent->m10)[0] = arVM;
    aEvent->m18 = asArg1Name;
    aEvent->m20 = 1;
    return aEvent;
}
}   // namespace ns_GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_26

// @f4 0x141367710
namespace ns_GameScript_BoolStoryEventArgConverter_ctor {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_BoolStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace ns_GameScript_BoolStoryEventArgConverter_ctor

// @f4 0x141367790
namespace ns_GameScript_FormStoryEventArgConverter_ctor {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_FormStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace ns_GameScript_FormStoryEventArgConverter_ctor

// @f4 0x1413677f0
namespace ns_GameScript_KeywordStoryEventArgConverter_ctor {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_KeywordStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace ns_GameScript_KeywordStoryEventArgConverter_ctor

// @f4 0x141367850
namespace ns_GameScript_LocationStoryEventArgConverter_ctor {
struct LookupTable;

LookupTable* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
int32_t BGSStoryEventManager_GetEventMemberIndex(LookupTable* table, uint32_t category, int32_t key);

struct LookupResult
{
    int32_t index;
};

LookupResult* GameScript_LocationStoryEventArgConverter_ctor(LookupResult* result, uint32_t category, const int8_t* encodedKey)
{
    int32_t key = encodedKey[1] * 256 + encodedKey[0];
    LookupTable* table = BSTSingletonImplicit_BGSStoryEventManager_QInstance();
    result->index = BGSStoryEventManager_GetEventMemberIndex(table, category, key);
    return result;
}
}   // namespace ns_GameScript_LocationStoryEventArgConverter_ctor

// @f4 0x1413678b0
namespace ns_GameScript_RefStoryEventArgConverter_ctor {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_RefStoryEventArgConverter_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace ns_GameScript_RefStoryEventArgConverter_ctor

// @f4 0x141367920
namespace ns_GameScript_StoryEventArgConverterBase_ctor {
struct Result
{
    uint32_t unknown000;
};

struct Source
{
    int8_t unknown000;
    int8_t unknown001;
};

void* BSTSingletonImplicit_BGSStoryEventManager_QInstance(Result* result, uint32_t value, const Source* source);
uint32_t BGSStoryEventManager_GetEventMemberIndex(void* object, uint32_t value, int32_t combined);

Result* GameScript_StoryEventArgConverterBase_ctor(Result* result, uint32_t value, const Source* source)
{
    int32_t combined = (source->unknown001 << 8) + source->unknown000;
    void* object = BSTSingletonImplicit_BGSStoryEventManager_QInstance(result, value, source);
    result->unknown000 = BGSStoryEventManager_GetEventMemberIndex(object, value, combined);
    return result;
}
}   // namespace ns_GameScript_StoryEventArgConverterBase_ctor

// @f4 0x141367990
namespace ns_GameScript_UIntStoryEventArgConverter_ctor {
struct Table;

struct Handle {
    Handle(uint32_t handleValue) : value(handleValue) {}

    uint32_t value;
};

Table* BSTSingletonImplicit_BGSStoryEventManager_QInstance();
uint32_t BGSStoryEventManager_GetEventMemberIndex(Table* table, uint32_t id, int32_t code);

// Looks up the entry for an id and a two-letter code.
Handle GameScript_UIntStoryEventArgConverter_ctor(uint32_t id, const char* code)
{
    int32_t packed = (code[1] << 8) + code[0];
    return Handle(BGSStoryEventManager_GetEventMemberIndex(BSTSingletonImplicit_BGSStoryEventManager_QInstance(), id, packed));
}
}   // namespace ns_GameScript_UIntStoryEventArgConverter_ctor

// @f4 0x141367bd0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_dtor

// @f4 0x141367bf0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_dtor

// @f4 0x141367c10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_dtor

// @f4 0x141367c30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_dtor

// @f4 0x141367c50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_dtor

// @f4 0x141367c70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_dtor

// @f4 0x141367c90
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_dtor

// @f4 0x141368d40
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8 {
struct Object3
{
    uint8_t pad0[0x8];
    struct Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10;
    uint8_t pad11[0xf];
    unsigned char m20;
    uint8_t pad21[0xf];
    unsigned char m30;
    uint8_t pad31[0xf];
    unsigned char m40;
    uint8_t pad41[0xf];
    unsigned char m50;
};

extern __declspec(thread) int etMemContextS_2;

struct TlsGuard
{
    int saved;
    TlsGuard(int val)
    {
        saved = etMemContextS_2;
        etMemContextS_2 = val;
    }
    ~TlsGuard()
    {
        etMemContextS_2 = saved;
    }
};

extern int BSScript_Variable_QNoneValue_local_static_guard;
extern void* BSScript_Variable_QNoneValue_noneVar;
extern void* noneVar_uiValue;
extern unsigned char atexit_BSScript_Variable_QNoneValue_noneVar[];
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void*, uint32_t) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(void*, void*, void*, void*) throw();
void BSScript_Variable_Assign(void*, void*) throw();
int atexit(void (__cdecl*)(void)) throw();

struct Object2
{
    uint8_t pad0[0x4];
    unsigned char m4;
    uint8_t pad5[0xb];
    void* m10;
    void* m18;
    unsigned int m20;

    bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8(Object3* arArgs);
};

bool Object2::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8(Object3* arArgs)
{
    TlsGuard guard(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, m20);
    GameScript_RefStoryEventArgConverter_ConvertVariable(this, m10, m18, arArgs->m8);
    if (m20 > 1)
    {
        GameScript_RefStoryEventArgConverter_ConvertVariable(&m4, m10, m18, (uint8_t*)arArgs->m8 + 0x10);
    }
    if (m20 > 2)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m20, &BSScript_Variable_QNoneValue_noneVar);
    }
    if (m20 > 3)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m30, &BSScript_Variable_QNoneValue_noneVar);
    }
    if (m20 > 4)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m40, &BSScript_Variable_QNoneValue_noneVar);
    }
    if (m20 > 5)
    {
        int g = BSScript_Variable_QNoneValue_local_static_guard;
        Object4* p = arArgs->m8;
        if ((g & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar = 0;
            *(int*)&BSScript_Variable_QNoneValue_noneVar = 0;
            noneVar_uiValue = 0;
            BSScript_Variable_QNoneValue_local_static_guard = g | 1;
            atexit((void (__cdecl*)(void))(void*)atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        BSScript_Variable_Assign(&p->m50, &BSScript_Variable_QNoneValue_noneVar);
    }
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8

// @f4 0x141368f20
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9 {
class TESForm;
class BGSKeyword;
class BSTArrayVariableTag;

namespace GameScript {
namespace {
struct EmptyStoryEventArgConverter;
}
}

namespace BSScript {
class IVirtualMachine;

class Variable {
public:
    ~Variable() { Cleanup(); }
    friend struct GameScript::EmptyStoryEventArgConverter;

    Variable()
    {
        type.raw = 0;
        type.kind = 0;
        value = 0;
    }
    union Type {
        uint64_t raw;
        uint32_t kind;
    };
    Type type;
    uint64_t value;

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

}

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    BGSKeyword* QKeyword(uint32_t index) const throw();
};

template <class T, class Allocator> class BSTArray;

template <> class BSTArray<BSScript::Variable, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize) throw();
    BSScript::Variable* QBuffer() { return static_cast<BSScript::Variable*>(data); }
};

typedef BSTArray<BSScript::Variable, BSScrapArrayAllocator> VariableScrapArray;

// The shared "none" variable (noneVar), its init guard and its exit destructor.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
void atexit_BSScript_Variable_QNoneValue_noneVar();

extern __declspec(thread) uint32_t etMemContextS_2;

namespace GameScript {
namespace {

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

inline void SwapWords(uint64_t& a, uint64_t& b)
{
    uint64_t t = b;
    b = a;
    a = t;
}

struct RefStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct UIntStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct FormStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(
            reinterpret_cast<TESForm*>(event.QKeyword(index)), vm);
        SwapWords(var.type.raw, out.type.raw);
        SwapWords(out.value, var.value);
    }
    uint32_t index;
};

struct EmptyStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& out) const {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable();
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        out.Assign(BSScript_Variable_QNoneValue_noneVar);
    }
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct StoryEventArguments {
    A0 conv0;
    A1 conv1;
    A2 conv2;
    A3 conv3;
    A4 conv4;
    A5 conv5;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    uint32_t count;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
    UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> StoryEventArgs;

}
}

// src: PC_PDB_2019 0x141368f20
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
{
    GameScript::MemoryContextScope scope(0x12);
    arArgs.SetSize(self->count);
    self->conv0.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[0]);
    if (self->count > 1) self->conv1.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[1]);
    if (self->count > 2) self->conv2.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[2]);
    if (self->count > 3) self->conv3.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[3]);
    if (self->count > 4) self->conv4.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[4]);
    if (self->count > 5) self->conv5.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[5]);
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9

// @f4 0x1413690b0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10 {
// src: PC_PDB_2019 0x1413690b0

extern __declspec(thread) int32_t etMemContextS_2;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
Form* BGSStoryEvent_QForm(StoryEvent* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(Variable* output, Form* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10(Invocation* invocation, VariableArray* arguments)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arguments->data;
        void* context = invocation->context;

        Form* form = BGSStoryEvent_QForm(event, index);
        Variable temp;
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10

// @f4 0x141369270
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11 {
// src: PC_PDB_2019 0x141369270

extern __declspec(thread) int32_t etMemContextS_2;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
Form* BGSStoryEvent_QLocation(StoryEvent* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(Variable* output, Form* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11(Invocation* invocation, VariableArray* arguments)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arguments->data;
        void* context = invocation->context;

        Form* form = BGSStoryEvent_QLocation(event, index);
        Variable temp;
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_BoolStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11

// @f4 0x141369620
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13 {
// src: PC_PDB_2019 0x141369620

extern __declspec(thread) int32_t etMemContextS_2;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void* BGSStoryEvent_QLocation(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(void* output, void* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void* BGSStoryEvent_QForm(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(void* output, void* form, void* context);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13(Invocation* invocation, VariableArray* arguments)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    Variable temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QLocation(event, index);
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent* event = invocation->event;
        Variable* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QForm(event, index);
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13

// @f4 0x141369810
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14 {
// src: PC_PDB_2019 0x141369810

extern __declspec(thread) int32_t etMemContextS_2;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

struct StoryEvent;
struct Form;

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    StoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void* BGSStoryEvent_QLocation(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(void* output, void* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void* BGSStoryEvent_QForm(void* event, uint32_t index);
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(void* output, void* form, void* context);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, void* event, void* context, void* variable);
void GameScript_BoolStoryEventArgConverter_ConvertVariable(uint32_t* slot, StoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14(Invocation* invocation, VariableArray* arguments)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    Variable temp;

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        StoryEvent* event = invocation->event;
        Variable* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QLocation(event, index);
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct BF { uint64_t v; };
        BF fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.v;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
    {
        uint32_t index = invocation->unk0c;
        StoryEvent* event = invocation->event;
        Variable* data = arguments->data;
        void* context = invocation->context;

        void* form = BGSStoryEvent_QForm(event, index);
        BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[3].unk00;
        struct BF2 { uint64_t v; };
        BF2 fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[3].unk00 = fresh0.v;
        uint64_t held1 = data[3].unk08;
        data[3].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 4)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk10, invocation->event, invocation->context, arguments->data + 4);

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14

// @f4 0x1413699d0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15 {
class TESForm;
class BGSKeyword;
class BSTArrayVariableTag;

namespace GameScript {
namespace {
struct EmptyStoryEventArgConverter;
}
}

namespace BSScript {
class IVirtualMachine;

class Variable {
public:
    ~Variable() { Cleanup(); }
    friend struct GameScript::EmptyStoryEventArgConverter;

    Variable()
    {
        type.raw = 0;
        type.kind = 0;
        value = 0;
    }
    union Type {
        uint64_t raw;
        uint32_t kind;
    };
    Type type;
    uint64_t value;

private:
    void Assign(const Variable& other) throw();
    void Cleanup() throw();
};

}

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(TESForm* form, BSScript::IVirtualMachine& vm) throw();

class BGSStoryEvent {
public:
    TESForm* QForm(uint32_t index) const throw();
};

template <class T, class Allocator> class BSTArray;

template <> class BSTArray<BSScript::Variable, BSScrapArrayAllocator> : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    bool SetSize(uint32_t newSize) throw();
    BSScript::Variable* QBuffer() { return static_cast<BSScript::Variable*>(data); }
};

typedef BSTArray<BSScript::Variable, BSScrapArrayAllocator> VariableScrapArray;

// The shared "none" variable (noneVar), its init guard and its exit destructor.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
void atexit_BSScript_Variable_QNoneValue_noneVar_address();

extern __declspec(thread) uint32_t etMemContextS_2;

namespace GameScript {
namespace {

class MemoryContextScope {
public:
    explicit MemoryContextScope(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = previous; }

private:
    uint32_t previous;
};

inline void SwapWords(uint64_t& a, uint64_t& b)
{
    uint64_t t = b;
    b = a;
    a = t;
}

struct RefStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct UIntStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const throw();
    uint32_t index;
};

struct FormStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent& event, BSScript::IVirtualMachine& vm, BSScript::Variable& out) const {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(
            event.QForm(index), vm);
        SwapWords(var.type.raw, out.type.raw);
        SwapWords(out.value, var.value);
    }
    uint32_t index;
};

struct EmptyStoryEventArgConverter {
    void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& out) const {
        if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
            BSScript_Variable_QNoneValue_local_static_guard |= 1;
            new (&BSScript_Variable_QNoneValue_noneVar) BSScript::Variable();
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
        }
        out.Assign(BSScript_Variable_QNoneValue_noneVar);
    }
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct StoryEventArguments {
    A0 conv0;
    A1 conv1;
    A2 conv2;
    A3 conv3;
    A4 conv4;
    A5 conv5;
    const BGSStoryEvent& event;
    BSScript::IVirtualMachine& vm;
    uint32_t count;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter,
    UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> StoryEventArgs;

}
}

// src: PC_PDB_2019 0x1413699d0
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15(const GameScript::StoryEventArgs* self, VariableScrapArray& arArgs)
{
    GameScript::MemoryContextScope scope(0x12);
    arArgs.SetSize(self->count);
    self->conv0.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[0]);
    if (self->count > 1) self->conv1.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[1]);
    if (self->count > 2) self->conv2.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[2]);
    if (self->count > 3) self->conv3.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[3]);
    if (self->count > 4) self->conv4.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[4]);
    if (self->count > 5) self->conv5.ConvertVariable(self->event, self->vm, arArgs.QBuffer()[5]);
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15

// @f4 0x141369b60
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16 {
extern __declspec(thread) int32_t etMemContextS_2;

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }
    void Leave() { etMemContextS_2 = previous; }
};

class TESForm;
class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int index) const;
};

struct Variable
{
    volatile uint64_t unk00;
    volatile uint64_t unk08;
};

struct VariableArray
{
    void* unk00;
    Variable* data;
};

struct Invocation
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eventIndex;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    BGSStoryEvent* event;
    void* context;
    uint32_t argCount;
};

struct NoneGlobal
{
    union {
        uint64_t unk00;
        uint32_t unk00Low;
    };
    uint64_t unk08;
};

extern NoneGlobal BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern char atexit_BSScript_Variable_QNoneValue_noneVar_address;

bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VariableArray* array, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(uint32_t* slot, BGSStoryEvent* event, void* context, Variable* variable);
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(Variable* output, TESForm* form, void* context);
void BSScript_Variable_Cleanup(Variable* variable);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(uint32_t* slot, BGSStoryEvent* event, void* context, Variable* variable);
void atexit_atonexit(char* data);
void BSScript_Variable_Assign(Variable* destination, const NoneGlobal* source);

static inline void EnsureNoneVariable(uint32_t flags)
{
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSScript_Variable_QNoneValue_noneVar.unk00 = 0;
        BSScript_Variable_QNoneValue_noneVar.unk00Low = 0;
        BSScript_Variable_QNoneValue_noneVar.unk08 = 0;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
}

// Serializes the story-event arguments into the script VM argument array.
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16(Invocation* invocation, VariableArray* arguments)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arguments, invocation->argCount);

    GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk00, invocation->event, invocation->context, arguments->data);

    if (invocation->argCount > 1)
        GameScript_RefStoryEventArgConverter_ConvertVariable(&invocation->unk04, invocation->event, invocation->context, arguments->data + 1);

    if (invocation->argCount > 2)
    {
        uint32_t index = invocation->eventIndex;
        BGSStoryEvent* event = invocation->event;
        Variable* data = arguments->data;
        void* context = invocation->context;

        TESForm* form = event->QForm(index);
        Variable temp;
        BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&temp, form, context);

        uint64_t held0 = data[2].unk00;
        struct TypeWord { uint64_t value; };
        TypeWord fresh0 = { temp.unk00 };
        temp.unk00 = held0;
        uint64_t fresh1 = temp.unk08;
        data[2].unk00 = fresh0.value;
        uint64_t held1 = data[2].unk08;
        data[2].unk08 = fresh1;
        temp.unk08 = held1;

        BSScript_Variable_Cleanup(&temp);
    }

    if (invocation->argCount > 3)
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&invocation->unk0c, invocation->event, invocation->context, arguments->data + 3);

    if (invocation->argCount > 4)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[4], &BSScript_Variable_QNoneValue_noneVar);
    }

    if (invocation->argCount > 5)
    {
        uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
        Variable* data = arguments->data;
        EnsureNoneVariable(flags);
        BSScript_Variable_Assign(&data[5], &BSScript_Variable_QNoneValue_noneVar);
    }

    scope.Leave();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16

// @f4 0x141369ea0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18 {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int etMemContextS_2;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    ~StoryEventMemoryContext() { etMemContextS_2 = previous; }

private:
    int previous;
};

extern int BSScript_Variable_QNoneValue_local_static_guard;
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit(void (__cdecl*)(void)) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* GameScript_BoolStoryEventArgConverter_ConvertVariable(const bool*, void*, void*, BSScript::Variable*) throw();

struct RefBoolStoryEventArguments
{
    uint32_t reference;
    bool boolean;
    uint8_t unusedConverters[11];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x141369ea0 (ref/bool specialization of StoryEventArguments::operator())
bool RefBoolStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    GameScript_RefStoryEventArgConverter_ConvertVariable(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        GameScript_BoolStoryEventArgConverter_ConvertVariable(&boolean, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[2].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 3)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[3].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 4)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[4].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 5)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[5].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18

// @f4 0x14136a080
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19 {
// GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19: under memory context 0x12, prepares the output, fills it from
// this object's data, then resets output slots 1 to 5 (those below this object's
// count) to the shared empty value. Always returns true.

extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19
{
    explicit ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct SlotValue
{
    union
    {
        uint64_t raw;            // 00
        uint32_t type;           // 00
    };
    void* data;                  // 08
};

struct SlotOutput
{
    uint8_t pad00[0x08];
    SlotValue* values;           // 08
};

struct SlotSource
{
    uint8_t pad00[0x10];
    void* first;                 // 10
    void* second;                // 18
    uint32_t count;              // 20
};

extern SlotValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar_address();
void atexit_atonexit(void (*func)());
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(SlotOutput* output, uint32_t count);
void GameScript_RefStoryEventArgConverter_ConvertVariable(SlotSource* source, void* first, void* second, SlotValue* values);
void BSScript_Variable_Assign(SlotValue* slot, const SlotValue* value);

inline const SlotValue* EmptySlotValue()
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
    {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.raw = 0;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.data = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
    }
    return &BSScript_Variable_QNoneValue_noneVar;
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(SlotSource* source, SlotOutput* output)
{
    ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19 context(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(output, source->count);
    GameScript_RefStoryEventArgConverter_ConvertVariable(source, source->first, source->second, output->values);
    if (source->count > 1)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 1, EmptySlotValue());
    }
    if (source->count > 2)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 2, EmptySlotValue());
    }
    if (source->count > 3)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 3, EmptySlotValue());
    }
    if (source->count > 4)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 4, EmptySlotValue());
    }
    if (source->count > 5)
    {
        SlotValue* values = output->values;
        BSScript_Variable_Assign(values + 5, EmptySlotValue());
    }
    context.Restore();
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19

// @f4 0x14136a4a0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_21 {
// Thread-local allocation tag (.tls + 0x9c0).  // src: PDB 1.10.155
extern unsigned tls_index;                  // _tls_index  // src: PDB 1.10.155
extern __declspec(thread) int etMemContextS_2;

class BGSStoryEvent;
class TESForm;
class BGSLocation;

namespace BSScript
{
	class IComplexType;
	class IVirtualMachine;

	class TypeInfo
	{
	public:
		enum RawType : unsigned int
		{
			kNone = 0
		};

		union UData
		{
			RawType eRawType;
			IComplexType* pComplexTypeInfo;
		};

		UData uData;  // 00
	};

	// One script value: its type tag and a 64-bit payload.  // src: PDB 1.10.155
	class Variable
	{
	public:
		TypeInfo VarType;           // 00
		unsigned __int64 uiValue;   // 08

		// Exchanges the type tag and payload with another variable.  // src: PDB 1.10.155
		void Swap(Variable& a_other)
		{
			TypeInfo savedType = VarType;
			VarType = a_other.VarType;
			unsigned __int64 savedValue = uiValue;
			a_other.VarType = savedType;
			unsigned __int64 otherValue = a_other.uiValue;
			a_other.uiValue = savedValue;
			uiValue = otherValue;
		}
	};
}

// BSScrapArray<BSScript::Variable>: the array of script call arguments.  // src: PDB 1.10.155
struct BSScrapArray
{
	void* pScrapHeap;                 // 00  BSScrapArrayAllocator::pScrapHeap
	BSScript::Variable* pBuffer;      // 08  BSScrapArrayAllocator::pBuffer
	unsigned int uiAllocSize;         // 10  BSScrapArrayAllocator::uiAllocSize
	unsigned int padSize;             // 14
	unsigned int iSize;               // 18  BSTArrayBase::iSize
};

extern "C"
{
	extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;  // QNoneValue's cached none value  // src: PDB 1.10.155
	extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;        // its one-time init guard  // src: PDB 1.10.155
}

// BSTArray<BSScript::Variable,BSScrapArrayAllocator>::SetSize  // src: PDB 1.10.155
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(BSScrapArray* apArgs, unsigned int auiSize);

namespace GameScript
{
	// Converters that pull one argument out of the story event.  // src: PDB 1.10.155
	struct RefStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct FormStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct LocationStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct UIntStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};

	struct EmptyStoryEventArgConverter
	{
		unsigned int uiVarIndex;  // 00
	};
}

// BGSStoryEvent::QForm  // src: PDB 1.10.155
TESForm* BGSStoryEvent_QForm(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BGSStoryEvent::QLocation  // src: PDB 1.10.155
BGSLocation* BGSStoryEvent_QLocation(const BGSStoryEvent* apEvent, unsigned int auiIndex);

// BSScript::Internal::CreateVarFromValue<TESForm>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(BSScript::Variable* apVar, TESForm* apObject, BSScript::IVirtualMachine* apVM);

// BSScript::Internal::CreateVarFromValue<BGSLocation>  // src: PDB 1.10.155
void BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BSScript::Variable* apVar, BGSLocation* apObject, BSScript::IVirtualMachine* apVM);

// RefStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void GameScript_RefStoryEventArgConverter_ConvertVariable(
	const GameScript::RefStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// UIntStoryEventArgConverter::ConvertVariable  // src: PDB 1.10.155
void GameScript_UIntStoryEventArgConverter_ConvertVariable(
	const GameScript::UIntStoryEventArgConverter* apConverter,
	BGSStoryEvent* apEvent,
	BSScript::IVirtualMachine* apVM,
	BSScript::Variable* apDest);

// BSScript::Variable::Cleanup  // src: PDB 1.10.155
void BSScript_Variable_Cleanup(BSScript::Variable* a_var);

// BSScript::Variable::Assign  // src: PDB 1.10.155
void BSScript_Variable_Assign(BSScript::Variable* a_this, BSScript::Variable* a_rhs);

// atexit destructor of the cached none value  // src: PDB 1.10.155
void __cdecl atexit_BSScript_Variable_QNoneValue_noneVar(void);

// atexit  // src: PDB 1.10.155
int __cdecl atexit_atonexit(void (__cdecl*)(void));

// Saves the thread-local allocation tag on construction.  // src: PDB 1.10.155
struct AllocationTagScope
{
	int saved;
	AllocationTagScope(int tag) : saved(etMemContextS_2) { etMemContextS_2 = tag; }
};

namespace GameScript
{
	// The story event plus one converter per script argument.  // src: PDB 1.10.155
	class StoryEventArguments
	{
	public:
		RefStoryEventArgConverter Arg1Converter;       // 00
		FormStoryEventArgConverter Arg2Converter;      // 04
		LocationStoryEventArgConverter Arg3Converter;  // 08
		UIntStoryEventArgConverter Arg4Converter;      // 0c
		EmptyStoryEventArgConverter Arg5Converter;     // 10
		EmptyStoryEventArgConverter Arg6Converter;     // 14
		BGSStoryEvent* TheEvent;                       // 18
		BSScript::IVirtualMachine* rVM;                // 20
		unsigned int uiArgCount;                       // 28

		bool operator()(BSScrapArray& arArgs) const;
	};
}

// GameScript::StoryEventArguments::operator()  // src: PC_PDB_2019 0x14136a4a0
bool GameScript::StoryEventArguments::operator()(BSScrapArray& arArgs) const
{
	BSScript::Variable varValue;
	AllocationTagScope scope(18);

	BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arArgs, uiArgCount);

	GameScript_RefStoryEventArgConverter_ConvertVariable(&Arg1Converter, TheEvent, rVM, arArgs.pBuffer);

	if (uiArgCount > 1)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 1;
		BSScript::IVirtualMachine* pVM = rVM;
		BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(&varValue, BGSStoryEvent_QForm(TheEvent, Arg2Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		BSScript_Variable_Cleanup(&varValue);
	}

	if (uiArgCount > 2)
	{
		BSScript::Variable* pDest = arArgs.pBuffer + 2;
		BSScript::IVirtualMachine* pVM = rVM;
		BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(&varValue, BGSStoryEvent_QLocation(TheEvent, Arg3Converter.uiVarIndex), pVM);
		varValue.Swap(*pDest);
		BSScript_Variable_Cleanup(&varValue);
	}

	if (uiArgCount > 3)
		GameScript_UIntStoryEventArgConverter_ConvertVariable(&Arg4Converter, TheEvent, rVM, arArgs.pBuffer + 3);

	if (uiArgCount > 4)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
		{
			BSScript_Variable_QNoneValue_local_static_guard |= 1;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.pComplexTypeInfo = nullptr;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			BSScript_Variable_QNoneValue_noneVar.uiValue = 0;
			atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
		}
		BSScript_Variable_Assign(pArgs + 4, &BSScript_Variable_QNoneValue_noneVar);
	}

	if (uiArgCount > 5)
	{
		BSScript::Variable* pArgs = arArgs.pBuffer;
		if ((BSScript_Variable_QNoneValue_local_static_guard & 1) == 0)
		{
			BSScript_Variable_QNoneValue_local_static_guard |= 1;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.pComplexTypeInfo = nullptr;
			BSScript_Variable_QNoneValue_noneVar.VarType.uData.eRawType = BSScript::TypeInfo::kNone;
			BSScript_Variable_QNoneValue_noneVar.uiValue = 0;
			atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
		}
		BSScript_Variable_Assign(pArgs + 5, &BSScript_Variable_QNoneValue_noneVar);
	}

	etMemContextS_2 = scope.saved;
	return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_21

// @f4 0x14136ace0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_25 {
namespace BSScript
{
class Variable
{
public:
    void SetFrom(const Variable& other) throw() { Assign(other); }

    union
    {
        uint64_t raw;
        uint32_t id;
    } type;
    uint64_t data;

private:
    void Assign(const Variable& other) throw();
};
}

class BSScrapArrayAllocator;

template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(unsigned int size) throw();

    void* allocator;
    T* data;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{};

extern __declspec(thread) int etMemContextS_2;

class StoryEventMemoryContext
{
public:
    explicit StoryEventMemoryContext(int context)
    {
        previous = etMemContextS_2;
        etMemContextS_2 = context;
    }

    ~StoryEventMemoryContext() { etMemContextS_2 = previous; }

private:
    int previous;
};

extern int BSScript_Variable_QNoneValue_local_static_guard;
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit(void (__cdecl*)(void)) throw();
void* GameScript_RefStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();
void* GameScript_UIntStoryEventArgConverter_ConvertVariable(const uint32_t*, void*, void*, BSScript::Variable*) throw();

struct RefUIntStoryEventArguments
{
    uint32_t reference;
    uint32_t unsignedValue;
    uint8_t unusedConverters[8];
    void* context;
    void* stringContext;
    unsigned int argumentCount;

    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;
};

// src: PC_PDB_2019 0x14136ace0 (ref/unsigned specialization of StoryEventArguments::operator())
bool RefUIntStoryEventArguments::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    StoryEventMemoryContext memoryContext(0x12);
    arArgs.SetSize(argumentCount);
    GameScript_RefStoryEventArgConverter_ConvertVariable(&reference, context, stringContext, &arArgs.data[0]);
    if (argumentCount > 1)
    {
        GameScript_UIntStoryEventArgConverter_ConvertVariable(&unsignedValue, context, stringContext, &arArgs.data[1]);
    }
    if (argumentCount > 2)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[2].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 3)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[3].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 4)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[4].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    if (argumentCount > 5)
    {
        const int guard = BSScript_Variable_QNoneValue_local_static_guard;
        BSScript::Variable* variables = arArgs.data;
        if ((guard & 1) == 0)
        {
            BSScript_Variable_QNoneValue_noneVar.type.raw = 0;
            BSScript_Variable_QNoneValue_noneVar.type.id = 0;
            BSScript_Variable_QNoneValue_noneVar.data = 0;
            BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
            atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
        }
        variables[5].SetFrom(BSScript_Variable_QNoneValue_noneVar);
    }
    return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_25

// @f4 0x14136aec0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26 {
extern __declspec(thread) uint32_t etMemContextS_2;

struct ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26
{
	explicit ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26(uint32_t a_context) : old(etMemContextS_2) { etMemContextS_2 = a_context; }
	void Restore() { etMemContextS_2 = old; }
	uint32_t old;
};

struct SlotValue
{
	union
	{
		void* data;
		uint32_t count;
	};
	void* extra;
};

struct SlotArray
{
	SlotValue slots[6];
};

struct SlotTarget
{
	void* unk00;
	SlotArray* slots;
};

struct SlotSource
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	uint32_t slotCount;
};

extern SlotValue BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar_address();

void atexit_atonexit(void (*func)());
void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(SlotTarget* target, uint32_t count);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(SlotSource* source, void* a, void* b, SlotArray* slots);
void BSScript_Variable_Assign(SlotValue* dest, const SlotValue* src);

static const SlotValue& EmptySlot()
{
	if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
	{
		BSScript_Variable_QNoneValue_local_static_guard |= 1;
		BSScript_Variable_QNoneValue_noneVar.data = 0;
		BSScript_Variable_QNoneValue_noneVar.count = 0;
		BSScript_Variable_QNoneValue_noneVar.extra = 0;
		atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar_address);
	}
	return BSScript_Variable_QNoneValue_noneVar;
}

bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26(SlotSource* source, SlotTarget* target)
{
	ContextSave_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26 save(0x12);
	BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(target, source->slotCount);
	GameScript_UIntStoryEventArgConverter_ConvertVariable(source, source->unk10, source->unk18, target->slots);
	if (source->slotCount > 1)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[1];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 2)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[2];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 3)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[3];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 4)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[4];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	if (source->slotCount > 5)
	{
		SlotArray* slots = target->slots;
		EmptySlot();
		SlotValue* dest = &slots->slots[5];
		BSScript_Variable_Assign(dest, &BSScript_Variable_QNoneValue_noneVar);
	}
	save.Restore();
	return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26

// @f4 0x14136b0d0
namespace ns_GameScript_SaveSuspendedScriptArrayFunctor_operator_call {
bool GameScript_SuspendedScript_Save(void* argument, void* item);

struct Condition {
    uint32_t GameScript_SaveSuspendedScriptArrayFunctor_operator_call(void* argument);

    bool enabled;
    void* item;
};

// Re-evaluates the condition: it stays enabled only while it already was and the probe of its item still holds.
// Returns the new state as an integer.
uint32_t Condition::GameScript_SaveSuspendedScriptArrayFunctor_operator_call(void* argument)
{
    enabled = enabled && GameScript_SuspendedScript_Save(argument, item);
    return enabled != false;
}
}   // namespace ns_GameScript_SaveSuspendedScriptArrayFunctor_operator_call

// @f4 0x14136b110
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_336031de {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_336031de* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_336031de* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_336031de* CachedErrorMessageImpl_336031de::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils

// @f4 0x14136b180
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_2 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_3f05b228 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_3f05b228* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_3f05b228* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_3f05b228* CachedErrorMessageImpl_3f05b228::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_2

// @f4 0x14136b1f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4ae70dc3 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4ae70dc3* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4ae70dc3* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4ae70dc3* CachedErrorMessageImpl_4ae70dc3::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_3

// @f4 0x14136b260
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_7294799d {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_7294799d* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_7294799d* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_7294799d* CachedErrorMessageImpl_7294799d::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_4

// @f4 0x14136b2d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_5 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_b3124df4 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_b3124df4* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_b3124df4* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_b3124df4* CachedErrorMessageImpl_b3124df4::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_5

// @f4 0x14136b340
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_6 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d523c09a {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d523c09a* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d523c09a* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d523c09a* CachedErrorMessageImpl_d523c09a::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_6

// @f4 0x14136b3b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_7 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_d889a3e5 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_d889a3e5* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_d889a3e5* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_d889a3e5* CachedErrorMessageImpl_d889a3e5::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptUtils_7

// @f4 0x14136b420
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils

// @f4 0x14136b470
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_2 {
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

namespace BSScript
{
class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class StoryEventArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    StoryEventArgumentsCallback* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_2(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
StoryEventArgumentsCallback* StoryEventArgumentsCallback::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_2(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_2

// @f4 0x14136b4c0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_3 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_3(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_3

// @f4 0x14136b510
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_4 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_4(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_4

// @f4 0x14136b560
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_5 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_5(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_5

// @f4 0x14136b5b0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_6 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_6(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_6

// @f4 0x14136b600
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_7 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_7

// @f4 0x14136b650
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_8 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_8(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_8

// @f4 0x14136b6a0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_9 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_9[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptArrayCallable
{
    const void* const* dispatch;
    ScriptArrayCallable* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_9(uint32_t flags);
};

ScriptArrayCallable* ScriptArrayCallable::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_9(uint32_t flags)
{
    dispatch = std_Func_base_vftable_9;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_9

// @f4 0x14136b6f0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_10 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_10(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_10

// @f4 0x14136b740
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_11 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_11(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_11

// @f4 0x14136b790
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_12 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_12(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_12

// @f4 0x14136b7e0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_13 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_13(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_13

// @f4 0x14136b830
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_14 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_14(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_14

// @f4 0x14136b880
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_15 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_15(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_15

// @f4 0x14136b8d0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_16 {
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

namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ScriptArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ScriptArgumentsCallback* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_16(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ScriptArgumentsCallback* ScriptArgumentsCallback::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_16(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_16

// @f4 0x14136b920
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_17 {
extern char std_Func_base_vftable_9;                 // ??_7?$_Func_base@_NAEAV?$BSScrapArray@VVariable@BSScript@@@@...@@std@@6B@
extern int MemoryManager_Instance_uiinitFence;
extern BSSpinLock MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(BSSpinLock*, int*);
extern void MemoryManager_Deallocate(BSSpinLock*, void*, int);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    void* vtbl;             // +0x00

    Cls* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_17(uint32_t flags);
};

Cls* Cls::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_17(uint32_t flags)
{
    vtbl = &std_Func_base_vftable_9;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, 0);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_17

// @f4 0x14136b970
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_18 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_18(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_18

// @f4 0x14136b9c0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_19 {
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

namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

// The stored callable of a std::function<bool(BSScrapArray<BSScript::Variable>&)> that lives on the game heap.
class ScriptArgumentsCallback : public std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>
{
public:
    ScriptArgumentsCallback* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_19(uint32_t flags);
};

// Deleting destructor: tears down to the std::function base and frees the object when asked to.
ScriptArgumentsCallback* ScriptArgumentsCallback::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_19(uint32_t flags)
{
    this->std::_Func_base<bool, BSScrapArray<BSScript::Variable>&>::~_Func_base();
    if (flags & 1)
        GameHeapFree(this);
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_19

// @f4 0x14136ba10
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_20 {
namespace BSScript
{
    class Variable;
}

template <class T>
class BSScrapArray;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> StoryEventCallable;

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

StoryEventCallable* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_20(StoryEventCallable* callable, uint32_t destructionFlags)
{
    callable->StoryEventCallable::~StoryEventCallable();
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callable, false);
    }
    return callable;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_20

// @f4 0x14136ba60
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_21 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_21(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_21

// @f4 0x14136bab0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_22 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_9[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_22(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_22(uint32_t flags)
{
    vftable = std_Func_base_vftable_9;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_22

// @f4 0x14136bb00
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_23 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_23(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_23

// @f4 0x14136bb50
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_24 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_24(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_24

// @f4 0x14136bba0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_25 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_9[];

// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink {
    const void* const* vftable;

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_25(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_25(uint32_t flags)
{
    vftable = std_Func_base_vftable_9;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_25

// @f4 0x14136bbf0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_26 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_9[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptCallback
{
    const void* const* dispatch;
    ScriptCallback* std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_26(uint32_t deletionFlags);
};

ScriptCallback* ScriptCallback::std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_26(uint32_t deletionFlags)
{
    dispatch = std_Func_base_vftable_9;
    if (deletionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptUtils_26

// @f4 0x14136bc40
namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptUtils {
struct Object;
struct Arg1;
struct Elem2_0;
struct Type3_8;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Elem2_0
{
	unsigned int u0;
	char pad04[0x4];
	Type3_8* p8;
};

struct Type3_8
{
	char pad00[0x8];
	volatile long u8;
};

unsigned int BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptUtils(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x10);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->p8 = apArg1->p8;
	Type3_8* v2 = (Type3_8*)apArg1->p8;
	if (v2)
	{
	_InterlockedIncrement(&v2->u8);
	}
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_GameScript_SuspendedScript_BSTArrayHeapAllocator_Add_BGSGameScriptUtils

// @f4 0x14136bd60
namespace ns_GameScript_EmptyStoryEventArgConverter_ConvertVariable {
// GameScript_EmptyStoryEventArgConverter_ConvertVariable: script native returning "none": hands a shared empty script variable (created
// on first use and destroyed at exit) to the result.

struct EmptyVariable
{
    union
    {
        unsigned long long type;
        unsigned int typeLow;
    };
    unsigned long long value;
};

extern unsigned int BSScript_Variable_QNoneValue_local_static_guard;
extern EmptyVariable BSScript_Variable_QNoneValue_noneVar;
void atexit_BSScript_Variable_QNoneValue_noneVar();
int atexit_atonexit(void (*a_function)());

struct VariableResult;

void BSScript_Variable_Assign(VariableResult* a_result, const EmptyVariable* a_value);

void GameScript_EmptyStoryEventArgConverter_ConvertVariable(void* a_vm, unsigned int a_stackID, void* a_unused, VariableResult* a_result)
{
    if (!(BSScript_Variable_QNoneValue_local_static_guard & 1)) {
        BSScript_Variable_QNoneValue_local_static_guard |= 1;
        BSScript_Variable_QNoneValue_noneVar.type = 0;
        BSScript_Variable_QNoneValue_noneVar.typeLow = 0;
        BSScript_Variable_QNoneValue_noneVar.value = 0;
        atexit_atonexit(atexit_BSScript_Variable_QNoneValue_noneVar);
    }
    BSScript_Variable_Assign(a_result, &BSScript_Variable_QNoneValue_noneVar);
}
}   // namespace ns_GameScript_EmptyStoryEventArgConverter_ConvertVariable

// @f4 0x14136bdc0
namespace ns_GameScript_FormStoryEventArgConverter_ConvertVariable {
// The two type names below are the ones the binary's own symbol map uses in the call's mangled name,
// and the call is reproduced with that name so it binds to its original address.

struct _14135c860_Variable
{
    void* first;
    void* second;
};

struct _14135c860_VM;

struct _14136bdc0_Context
{
    uint32_t type;
};

void* BGSStoryEvent_QForm(void* object, uint32_t type);
_14135c860_Variable* BindScriptObject(_14135c860_Variable* variable, void* object, _14135c860_VM* vm);
void BSScript_Variable_Cleanup(_14135c860_Variable* variable);

// Exchanges the two words of each variable.
static inline void SwapVariable(_14135c860_Variable& left, _14135c860_Variable& right)
{
    void* first = left.first;
    left.first = right.first;
    right.first = first;

    void* second = right.second;
    right.second = left.second;
    left.second = second;
}

void GameScript_FormStoryEventArgConverter_ConvertVariable(_14136bdc0_Context* context, void* object, _14135c860_VM* vm, _14135c860_Variable* result)
{
    _14135c860_Variable value;
    BindScriptObject(&value, BGSStoryEvent_QForm(object, context->type), vm);
    SwapVariable(*result, value);
    BSScript_Variable_Cleanup(&value);
}
}   // namespace ns_GameScript_FormStoryEventArgConverter_ConvertVariable

// @f4 0x14136bea0
namespace ns_GameScript_LocationStoryEventArgConverter_ConvertVariable {
class TESForm;
class BGSLocation;

class BGSStoryEvent
{
public:
    TESForm* QForm(uint32_t auiIndex) const;

    uint32_t uiID;                  // 0x00
    uint32_t uiIndex;               // 0x04
    uint64_t MemberArray[6];        // 0x08
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        Variable() throw() {}
        ~Variable() throw() { Cleanup(); }

        void Swap(Variable& arOther) throw()
        {
            std::swap(VarType, arOther.VarType);
            std::swap(uiValue, arOther.uiValue);
        }

    private:
        void Cleanup();

    public:
        TypeInfo VarType;           // 0x00
        uint64_t uiValue;           // 0x08
    };
}

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM) throw();

struct LocationStoryEventArgConverter_14136bea0
{
    uint32_t uiIndex;

    void GameScript_LocationStoryEventArgConverter_ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const;
};

// GameScript::`anonymous namespace'::LocationStoryEventArgConverter::ConvertVariable (PC_PDB_2019 0x14136bea0)
void LocationStoryEventArgConverter_14136bea0::GameScript_LocationStoryEventArgConverter_ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const
{
    BSScript::Variable var(BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(aEvent.QForm(uiIndex), arVM));
    var.Swap(arVariable);
}
}   // namespace ns_GameScript_LocationStoryEventArgConverter_ConvertVariable

// @f4 0x14136c0a0
namespace ns_BSScript_TypeTraits_BGSKeyword_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSKeyword(void* apThis);

void* BSScript_TypeTraits_BGSKeyword_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSKeyword(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_CreateVarFromValue

// @f4 0x14136c0d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_GetErrorMsg {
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
void lambda_336031de_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_336031de_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_GetErrorMsg

// @f4 0x14136c150
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_GetErrorMsg {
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
void lambda_3f05b228_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_3f05b228_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_GetErrorMsg

// @f4 0x14136c1d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_GetErrorMsg {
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
void lambda_4ae70dc3_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_4ae70dc3_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_GetErrorMsg

// @f4 0x14136c250
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_GetErrorMsg {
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
void lambda_7294799d_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_7294799d_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_GetErrorMsg

// @f4 0x14136c2d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_GetErrorMsg {
void BSFixedString_dtor(void* apString) throw();  // BSFixedString destructor

class BSFixedString
{
public:
    BSFixedString(const char* apString) throw();
    ~BSFixedString() { BSFixedString_dtor(this); }

    BSFixedString& operator=(const char* apString);
    BSFixedString& operator=(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    const char* pData;
};

class FixedLengthMemoryManagementPol
{
};

template <class T, unsigned int SIZE, class POLICY>
class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    const char* c_str() const { return pString ? pString : ""; }

    char cBuffer[SIZE];
    char* pString;
    unsigned int uiLength;
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct QuestTrackingErrorFunctor
{
    static void Print(BSFixedString& arMessage, const char* apTypeName)
    {
        ErrorText message;
        message.SPrintF("Cannot convert \"%s\" to a form for quest tracking - no quest will be tracked", apTypeName);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppTypeName); }

    const char* const* ppTypeName;
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedQuestTrackingErrorMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    QuestTrackingErrorFunctor functor;
    mutable BSFixedString sCachedMessage;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
void atexit_BSFixedString_QEmptyString_empty();
extern "C" int atexit(void (*apFunc)());

// src: PC_PDB_2019 0x14136c2d0 (GetErrorMsg specialization for the quest-tracking lambda)
void CachedQuestTrackingErrorMessage::GetErrorMsg(BSFixedString& arMessage) const
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (sCachedMessage == BSFixedString_QEmptyString_empty) {
        functor(sCachedMessage);
    }
    arMessage = sCachedMessage;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_GetErrorMsg

// @f4 0x14136c3a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_GetErrorMsg {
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
void lambda_d523c09a_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_d523c09a_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d523c09a_GetErrorMsg

// @f4 0x14136c420
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_GetErrorMsg {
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
void lambda_d889a3e5_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_d889a3e5_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_GetErrorMsg

// @f4 0x14136c570
namespace ns_BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSGameScriptUtils {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSGameScriptUtils(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 4, &p)) {
        src = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp1, &p, 0);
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
}   // namespace ns_BSScript_TypeTraits_BGSKeyword_QTypeInfo_BGSGameScriptUtils

// @f4 0x14136c5f0
namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF {
void BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF: it packs its arguments into a va_list and forwards them).
void BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF(void* target, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF(target, format, args);
    va_end(args);
}
}   // namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_SPrintF

// @f4 0x14136c620
namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_Set {
struct _14136c620_StaticString {
    char buf[0x208];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set(const char* src, size_t maxLen);
};


bool _14136c620_StaticString::Set(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x208;
        if (maxLen > 0x208) {
            maxLen = 0x208;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_Set

// @f4 0x14136c780
namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF {
struct _14136c780_BSString {
    uint8_t inlineBuf[0x208];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Formats into a stack buffer, truncating oversized format strings, and assigns into inline or heap storage.
    // src: reasoned name
    int Format(char* fmt, va_list args);
};

int _14136c780_BSString::Format(char* fmt, va_list args) {
    char buf[0x1000];
    if (strlen(fmt) > 0x1000) {
        fmt[0xfff] = '\0';
    }
    int r = vsprintf_s(buf, 0x1000, fmt, args);
    size_t slen = strlen(buf);
    size_t needed = slen + 1;
    if (needed > cap) {
        size_t target = 0x208;
        data = (char*)this;
        cap = (uint16_t)target;
        if (needed > target) {
            needed = target;
        }
    }
    if (needed <= slen) {
        slen = needed - 1;
    }
    if (data) {
        if (cap >= 1) {
            size_t dstSize = (cap < slen) ? cap : slen;
            if (buf + slen > data && data + dstSize > buf) {
                memmove_s(data, dstSize, buf, slen);
            } else {
                memcpy_s(data, dstSize, buf, slen);
            }
            data[slen] = '\0';
            len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
        } else {
            len = 0;
        }
    }
    return r;
}
}   // namespace ns_BSStringT_char_520_FixedLengthMemoryManagementPol_VSPrintF

// @f4 0x14136c8b0
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_106[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_106), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils

// @f4 0x14136c940
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_2 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_99[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	int f14;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f14(o.f14), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_99), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_2

// @f4 0x14136c9f0
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_3 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_98[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_98), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_3(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_3

// @f4 0x14136ca80
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_4 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_115[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_115), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_4(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_4

// @f4 0x14136cb10
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_5 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_114[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_114), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_5(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_5

// @f4 0x14136cbb0
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_6 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_100[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_100), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_6(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_6

// @f4 0x14136cc50
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_7 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_101[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_101), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_7(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_7

// @f4 0x14136cce0
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_8 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_104[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_104), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_8(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_8

// @f4 0x14136cd70
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_9 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_116[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_116), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_9(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_9

// @f4 0x14136ce10
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_10 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_112[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_112), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_10(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_10

// @f4 0x14136ceb0
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_11 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_119[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_119), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_11(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_11

// @f4 0x14136cf50
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_12 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_107[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_107), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_12(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_12

// @f4 0x14136cff0
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_13 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_117[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_117), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptUtils_13(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_13

// @f4 0x14136d730
namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_25 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct StoryEventScrapAllocator {
    StoryEventScrapAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// vtable of std::_Func_impl<_Callable_obj<GameScript::StoryEventArguments<Ref, UInt, Empty, Empty, Empty, Empty>>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_111;

// GameScript::StoryEventArguments<Ref, UInt, Empty...>, the callable the function object holds.
struct RefUIntStoryEventArguments {
    uint32_t eventType;
    uint32_t refHandle;
    uint64_t emptyConverters;
    void* vm;
    void* questObject;
    uint32_t value;
};

struct RefUIntStoryEventFuncImpl {
    const void* vtable;
    RefUIntStoryEventArguments callable;
    StoryEventScrapAllocator allocator;

    RefUIntStoryEventFuncImpl* _Copy(void* where) const;
};

// src: RTTI (std::_Func_impl<_Callable_obj<GameScript::StoryEventArguments<...>>, ...>::_Copy): clones the callable
// into the given storage or a new block from the thread's scrap heap
RefUIntStoryEventFuncImpl* RefUIntStoryEventFuncImpl::_Copy(void* where) const
{
    StoryEventScrapAllocator allocator;
    RefUIntStoryEventFuncImpl* copy = static_cast<RefUIntStoryEventFuncImpl*>(where);
    if (!copy) {
        copy = static_cast<RefUIntStoryEventFuncImpl*>(allocator.allocate(sizeof(RefUIntStoryEventFuncImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_111;
        copy->callable.eventType = this->callable.eventType;
        copy->callable.refHandle = this->callable.refHandle;
        copy->callable.vm = this->callable.vm;
        copy->callable.questObject = this->callable.questObject;
        copy->callable.value = this->callable.value;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptUtils_25

// @f4 0x14136d850
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct FormStoryEventArgumentsFuncImpl
{
    virtual FormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual FormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~FormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void FormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils

// @f4 0x14136d8b0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct KeywordStoryEventArgumentsFuncImpl
{
    virtual KeywordStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual KeywordStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~KeywordStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void KeywordStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_2

// @f4 0x14136d910
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_3 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* state);
void* MemoryManager_GetThreadScrapHeap(void* heap);
void ScrapHeap_Deallocate(void* block, void* object);

struct FunctionImpl {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Destroy(bool freeMemory);
};

// Destroys the object through its virtual destructor slot, then, when asked, returns its memory to the heap.
void std_Func_impl_Delete_this_BGSGameScriptUtils(FunctionImpl* object, bool freeMemory)
{
    object->Destroy(false);

    if (freeMemory)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), object);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_3

// @f4 0x14136d970
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct LocationFormStoryEventArgumentsFuncImpl
{
    virtual LocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_4

// @f4 0x14136d9d0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct LocationFormUIntUIntStoryEventArgumentsFuncImpl
{
    virtual LocationFormUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationFormUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationFormUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationFormUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_5

// @f4 0x14136da30
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct LocationRefRefStoryEventArgumentsFuncImpl
{
    virtual LocationRefRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationRefRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationRefRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationRefRefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_6

// @f4 0x14136da90
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct LocationRefStoryEventArgumentsFuncImpl
{
    virtual LocationRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual LocationRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~LocationRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void LocationRefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_7

// @f4 0x14136daf0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefStoryEventArgumentsFuncImpl
{
    virtual RefRefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_8

// @f4 0x14136db50
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefFormUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefFormUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefFormUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefFormUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefFormUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_9

// @f4 0x14136dbb0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefFormUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefFormUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefFormUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefFormUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefFormUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_10

// @f4 0x14136dc10
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_11 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefLocationBoolStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationBoolStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationBoolStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationBoolStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationBoolStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_11

// @f4 0x14136dc70
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_12 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefLocationStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_12

// @f4 0x14136dcd0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_13 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefLocationFormStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_13

// @f4 0x14136dd30
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_14 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefLocationFormUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationFormUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationFormUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationFormUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationFormUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_14

// @f4 0x14136dd90
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_15 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefLocationUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_15

// @f4 0x14136ddf0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_16 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefLocationUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefLocationUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefLocationUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefLocationUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefLocationUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_16

// @f4 0x14136de50
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_17 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefRefUIntUIntStoryEventArgumentsFuncImpl
{
    virtual RefRefUIntUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefRefUIntUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefRefUIntUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefRefUIntUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_17

// @f4 0x14136deb0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_18 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefBoolStoryEventArgumentsFuncImpl
{
    virtual RefBoolStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefBoolStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefBoolStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefBoolStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_18

// @f4 0x14136df10
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_19 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefStoryEventArgumentsFuncImpl
{
    virtual RefStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_19

// @f4 0x14136df70
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_20 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefFormStoryEventArgumentsFuncImpl
{
    virtual RefFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_20

// @f4 0x14136dfd0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_21 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefFormLocationUIntStoryEventArgumentsFuncImpl
{
    virtual RefFormLocationUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefFormLocationUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefFormLocationUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefFormLocationUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_21

// @f4 0x14136e030
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_22 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefLocationLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_22

// @f4 0x14136e090
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_23 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefLocationStoryEventArgumentsFuncImpl
{
    virtual RefLocationStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_23

// @f4 0x14136e0f0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_24 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefLocationFormStoryEventArgumentsFuncImpl
{
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefLocationFormStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefLocationFormStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefLocationFormStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_24

// @f4 0x14136e150
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_25 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct RefUIntStoryEventArgumentsFuncImpl
{
    virtual RefUIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual RefUIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~RefUIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void RefUIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_25

// @f4 0x14136e1b0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_26 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct UIntStoryEventArgumentsFuncImpl
{
    virtual UIntStoryEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual UIntStoryEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~UIntStoryEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void UIntStoryEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptUtils_26

// @f4 0x14136e210
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils

// @f4 0x14136e220
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_2(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_2

// @f4 0x14136e230
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_3(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_3

// @f4 0x14136e240
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_4(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_4

// @f4 0x14136e250
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_5(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_5

// @f4 0x14136e260
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_6(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_6

// @f4 0x14136e270
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_7 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_7(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_7

// @f4 0x14136e280
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_8(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_8(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_8

// @f4 0x14136e290
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_9(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_9(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_9

// @f4 0x14136e2a0
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_10(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_10(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_10

// @f4 0x14136e2b0
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_11 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_11(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_11(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_11

// @f4 0x14136e2c0
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_12(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_12

// @f4 0x14136e2d0
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_13 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_13(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_13(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_13

// @f4 0x14136e2e0
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_14 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_14(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_14(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_14

// @f4 0x14136e2f0
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_15 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_15(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_15(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_15

// @f4 0x14136e300
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_16(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_16(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_16

// @f4 0x14136e310
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_17 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_17(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_17

// @f4 0x14136e320
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_18 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_18(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_18(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_18

// @f4 0x14136e330
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_19 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_19(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_19(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_19

// @f4 0x14136e340
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_20 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_20(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_20

// @f4 0x14136e350
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_21 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_21(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_21(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_21(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_21

// @f4 0x14136e360
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_22 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_22(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_22(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_22(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_22

// @f4 0x14136e370
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_23 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_23(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_23(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_23(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_23

// @f4 0x14136e380
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_24 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_24(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_24(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_24(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_24

// @f4 0x14136e390
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_25 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_25(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_25(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_25(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_25

// @f4 0x14136e3a0
namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_26 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26(void*);

void std_Func_impl_Do_call_BGSGameScriptUtils_26(Object* apArg1)
{
    GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_26(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptUtils_26

// @f4 0x14136e3b0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils {
void* std_Callable_base_Get_BGSGameScriptUtils(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils

// @f4 0x14136e3c0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_2 {
// Returns the object it is given. src: reasoned name (identity accessor)
void* std_Callable_base_Get_BGSGameScriptUtils_2(void* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_2

// @f4 0x14136e3d0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_3 {
void* std_Callable_base_Get_BGSGameScriptUtils_3(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_3

// @f4 0x14136e3e0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_4 {
void* std_Callable_base_Get_BGSGameScriptUtils_4(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_4

// @f4 0x14136e3f0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_5 {
void* std_Callable_base_Get_BGSGameScriptUtils_5(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_5

// @f4 0x14136e400
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_6 {
void* std_Callable_base_Get_BGSGameScriptUtils_6(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_6

// @f4 0x14136e410
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_7 {
void* std_Callable_base_Get_BGSGameScriptUtils_7(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_7

// @f4 0x14136e420
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_8 {
void* std_Callable_base_Get_BGSGameScriptUtils_8(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_8

// @f4 0x14136e430
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_9 {
void* std_Callable_base_Get_BGSGameScriptUtils_9(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_9

// @f4 0x14136e440
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_10 {
void* std_Callable_base_Get_BGSGameScriptUtils_10(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_10

// @f4 0x14136e450
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_11 {
void* std_Callable_base_Get_BGSGameScriptUtils_11(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_11

// @f4 0x14136e460
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_12 {
void* std_Callable_base_Get_BGSGameScriptUtils_12(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_12

// @f4 0x14136e470
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_13 {
void* std_Callable_base_Get_BGSGameScriptUtils_13(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_13

// @f4 0x14136e480
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_14 {
void* std_Callable_base_Get_BGSGameScriptUtils_14(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_14

// @f4 0x14136e490
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_15 {
void* std_Callable_base_Get_BGSGameScriptUtils_15(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_15

// @f4 0x14136e4a0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_16 {
void* std_Callable_base_Get_BGSGameScriptUtils_16(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_16

// @f4 0x14136e4b0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_17 {
void* std_Callable_base_Get_BGSGameScriptUtils_17(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_17

// @f4 0x14136e4c0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_18 {
void* std_Callable_base_Get_BGSGameScriptUtils_18(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_18

// @f4 0x14136e4d0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_19 {
void* std_Callable_base_Get_BGSGameScriptUtils_19(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_19

// @f4 0x14136e4e0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_20 {
void* std_Callable_base_Get_BGSGameScriptUtils_20(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_20

// @f4 0x14136e4f0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_21 {
void* std_Callable_base_Get_BGSGameScriptUtils_21(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_21

// @f4 0x14136e500
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_22 {
void* std_Callable_base_Get_BGSGameScriptUtils_22(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_22

// @f4 0x14136e510
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_23 {
void* std_Callable_base_Get_BGSGameScriptUtils_23(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_23

// @f4 0x14136e520
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_24 {
// Returns the given pointer unchanged.
void* std_Callable_base_Get_BGSGameScriptUtils_24(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_24

// @f4 0x14136e530
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_25 {
// Returns the given pointer unchanged.
void* std_Callable_base_Get_BGSGameScriptUtils_25(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_25

// @f4 0x14136e540
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_26 {
void* std_Callable_base_Get_BGSGameScriptUtils_26(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_26

// @f4 0x14136e550
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_27 {
void* std_Callable_base_Get_BGSGameScriptUtils_27(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_27

// @f4 0x14136e560
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_28 {
void* std_Callable_base_Get_BGSGameScriptUtils_28(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_28

// @f4 0x14136e570
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_29 {
void* std_Callable_base_Get_BGSGameScriptUtils_29(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_29

// @f4 0x14136e580
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_30 {
void* std_Callable_base_Get_BGSGameScriptUtils_30(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_30

// @f4 0x14136e590
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_31 {
void* std_Callable_base_Get_BGSGameScriptUtils_31(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_31

// @f4 0x14136e5a0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_32 {
void* std_Callable_base_Get_BGSGameScriptUtils_32(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_32

// @f4 0x14136e5b0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_33 {
void* std_Callable_base_Get_BGSGameScriptUtils_33(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_33

// @f4 0x14136e5c0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_34 {
void* std_Callable_base_Get_BGSGameScriptUtils_34(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_34

// @f4 0x14136e5d0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_35 {
void* std_Callable_base_Get_BGSGameScriptUtils_35(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_35

// @f4 0x14136e5e0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_36 {
void* std_Callable_base_Get_BGSGameScriptUtils_36(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_36

// @f4 0x14136e5f0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_37 {
void* std_Callable_base_Get_BGSGameScriptUtils_37(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_37

// @f4 0x14136e600
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_38 {
void* std_Callable_base_Get_BGSGameScriptUtils_38(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_38

// @f4 0x14136e610
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_39 {
void* std_Callable_base_Get_BGSGameScriptUtils_39(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_39

// @f4 0x14136e620
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_40 {
void* std_Callable_base_Get_BGSGameScriptUtils_40(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_40

// @f4 0x14136e630
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_41 {
void* std_Callable_base_Get_BGSGameScriptUtils_41(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_41

// @f4 0x14136e640
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_42 {
void* std_Callable_base_Get_BGSGameScriptUtils_42(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_42

// @f4 0x14136e650
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_43 {
void* std_Callable_base_Get_BGSGameScriptUtils_43(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_43

// @f4 0x14136e660
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_44 {
void* std_Callable_base_Get_BGSGameScriptUtils_44(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_44

// @f4 0x14136e670
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_45 {
void* std_Callable_base_Get_BGSGameScriptUtils_45(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_45

// @f4 0x14136e680
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_46 {
void* std_Callable_base_Get_BGSGameScriptUtils_46(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_46

// @f4 0x14136e690
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_47 {
void* std_Callable_base_Get_BGSGameScriptUtils_47(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_47

// @f4 0x14136e6a0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_48 {
void* std_Callable_base_Get_BGSGameScriptUtils_48(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_48

// @f4 0x14136e6b0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_49 {
void* std_Callable_base_Get_BGSGameScriptUtils_49(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_49

// @f4 0x14136e6c0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_50 {
void* std_Callable_base_Get_BGSGameScriptUtils_50(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_50

// @f4 0x14136e6d0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_51 {
void* std_Callable_base_Get_BGSGameScriptUtils_51(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_51

// @f4 0x14136e6e0
namespace ns_std_Callable_base_Get_BGSGameScriptUtils_52 {
void* std_Callable_base_Get_BGSGameScriptUtils_52(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptUtils_52

// @f4 0x14136e6f0
namespace ns_std_Func_impl_Get_BGSGameScriptUtils {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils

// @f4 0x14136e700
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_2

// @f4 0x14136e710
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_3

// @f4 0x14136e720
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_4

// @f4 0x14136e730
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_5

// @f4 0x14136e740
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_6

// @f4 0x14136e750
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_7

// @f4 0x14136e760
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_8

// @f4 0x14136e770
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_9

// @f4 0x14136e780
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_10

// @f4 0x14136e790
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_11 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_11

// @f4 0x14136e7a0
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_12 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_12

// @f4 0x14136e7b0
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_13 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_13

// @f4 0x14136e7c0
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_14 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_14

// @f4 0x14136e7d0
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_15 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_15

// @f4 0x14136e7e0
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_16 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_16

// @f4 0x14136e7f0
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_17 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_17(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_17

// @f4 0x14136e800
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_18 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_18(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_18

// @f4 0x14136e810
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_19 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_19(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_19

// @f4 0x14136e820
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_20 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_20(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_20

// @f4 0x14136e830
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_21 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_21(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_21

// @f4 0x14136e840
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_22 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_22(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_22

// @f4 0x14136e850
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_23 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_23(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_23

// @f4 0x14136e860
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_24 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_24(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_24

// @f4 0x14136e870
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_25 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_25(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_25

// @f4 0x14136e880
namespace ns_std_Func_impl_Get_BGSGameScriptUtils_26 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptUtils_26(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptUtils_26

// @f4 0x14136e890
namespace ns_std_Func_impl_Move_BGSGameScriptUtils {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_106[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_106), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils

// @f4 0x14136e920
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_2 {
struct HeapManager;
extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, uint32_t size, uint32_t alignment);

// std::_Func_impl<_Callable_obj<StoryEventArguments<Keyword, Location, Ref, Ref, UInt, UInt>>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&> vtable.
extern const void* std_Func_impl_vftable_99[];

// BSTThreadScrapSTLAllocator<void>: allocates from the thread's scrap heap.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}

    void* Allocate(uint32_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), size, 8);
    }
};

// The callable: the story event argument converters and their state.
struct StoryEventArguments {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    const void* unk18;
    const void* unk20;
    uint32_t unk28;

    StoryEventArguments(const StoryEventArguments& other)
        : unk00(other.unk00), unk04(other.unk04), unk08(other.unk08), unk0C(other.unk0C), unk10(other.unk10),
          unk14(other.unk14), unk18(other.unk18), unk20(other.unk20), unk28(other.unk28)
    {
    }
};

struct FuncBase {
    const void* const* vtable;

    FuncBase(const void* const* table) : vtable(table) {}
};

struct StoryEventFuncImpl : FuncBase {
    StoryEventArguments callee;
    ScrapAllocator allocator;

    StoryEventFuncImpl(const StoryEventArguments& value, const ScrapAllocator& alloc = ScrapAllocator())
        : FuncBase(std_Func_impl_vftable_99), callee(value), allocator(alloc)
    {
    }

    StoryEventFuncImpl* std_Func_impl_Move_BGSGameScriptUtils_2(void* where);
};

// _Copy: copies this function object into where, or into a new scrap-heap block when where is null.
StoryEventFuncImpl* StoryEventFuncImpl::std_Func_impl_Move_BGSGameScriptUtils_2(void* where)
{
    where = where ? where : ScrapAllocator().Allocate(sizeof(StoryEventFuncImpl));
    ::new (where) StoryEventFuncImpl(callee);
    return static_cast<StoryEventFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_2

// @f4 0x14136e9d0
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_3 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_98[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	Gap<12> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_98), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_3(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_3

// @f4 0x14136ea60
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_4 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_115[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_115), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_4(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_4

// @f4 0x14136eaf0
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_5 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_114[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_114), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_5(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_5

// @f4 0x14136eb90
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_6 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_100[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_100), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_6(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_6

// @f4 0x14136ec30
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_7 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_101[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_101), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_7(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_7

// @f4 0x14136ecc0
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_8 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_104[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
template <int N> struct Gap { char c[N]; Gap() {} Gap(const Gap&) {} };
struct Lambda
{
	int f0;
	int f4;
	Gap<8> kGap0;
	void* f10;
	void* f18;
	int f20;
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_104), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_8(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_8

// @f4 0x14136ed50
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_9 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_116[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	int fc;
	int f10;
	void* f18;
	void* f20;
	int f28;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), fc(o.fc), f10(o.f10), f18(o.f18), f20(o.f20), f28(o.f28) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_116), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_9(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_9

// @f4 0x14136edf0
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_10 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_112[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_112), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_10(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_10

// @f4 0x14136ee90
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_11 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_119[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_119), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_11(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_11

// @f4 0x14136ef30
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_12 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_107[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Lambda
{
	int f0;
	int f4;
	int f8;
	void* f10;
	void* f18;
	int f20;
	Lambda(const Lambda& o) : f0(o.f0), f4(o.f4), f8(o.f8), f10(o.f10), f18(o.f18), f20(o.f20) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_107), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_12(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_12

// @f4 0x14136efd0
namespace ns_std_Func_impl_Move_BGSGameScriptUtils_13 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_117[];
inline void* operator new(unsigned __int64 auiSize, ScrapHeap* apHeap) { return ScrapHeap_Allocate_u_int64_u_int64(apHeap, static_cast<unsigned int>(auiSize), 8); }
void operator delete(void*, ScrapHeap*);
inline void* operator new(unsigned __int64, void* p) { return p; }
inline void operator delete(void*, void*) {}
inline ScrapHeap* Heap() { if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); return MemoryManager_Instance_cbuffer.GetThreadScrapHeap(); }
struct Allocator
{
	Allocator() {}
	~Allocator() {}
};
struct Conv { Conv() {} Conv(const Conv&) {} };
struct Callable { int a, b, c, d; Conv kConv; void* e; void* f; int g; };
struct FuncImpl
{
	void** vptr;
	Callable kCallable;
	Allocator kAlloc;
	FuncImpl(const Callable& a, const Allocator&) : vptr(std_Func_impl_vftable_117), kCallable(a) {}
};

void* std_Func_impl_Move_BGSGameScriptUtils_13(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptUtils_13

// @f4 0x14136f830
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_12[];

void* std_Func_impl_Target_type_BGSGameScriptUtils()
{
    return GameScript_StoryEventArguments_12;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils

// @f4 0x14136f840
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_2 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_5[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_2()
{
    return GameScript_StoryEventArguments_5;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_2

// @f4 0x14136f850
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_3 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_4[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_3()
{
    return GameScript_StoryEventArguments_4;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_3

// @f4 0x14136f860
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_4 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_21[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_4()
{
    return GameScript_StoryEventArguments_21;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_4

// @f4 0x14136f870
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_5 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_20[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_5()
{
    return GameScript_StoryEventArguments_20;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_5

// @f4 0x14136f880
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_6 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_6[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_6()
{
    return GameScript_StoryEventArguments_6;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_6

// @f4 0x14136f890
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_7 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_7[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_7()
{
    return GameScript_StoryEventArguments_7;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_7

// @f4 0x14136f8a0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_8 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_10[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_8()
{
    return GameScript_StoryEventArguments_10;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_8

// @f4 0x14136f8b0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_9 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_22[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_9()
{
    return GameScript_StoryEventArguments_22;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_9

// @f4 0x14136f8c0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_10 {
extern char GameScript_StoryEventArguments_18;

char *std_Func_impl_Target_type_BGSGameScriptUtils_10() { return &GameScript_StoryEventArguments_18; }
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_10

// @f4 0x14136f8d0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_11 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_25[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_11()
{
    return GameScript_StoryEventArguments_25;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_11

// @f4 0x14136f8e0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_12 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_13[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_12()
{
    return GameScript_StoryEventArguments_13;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_12

// @f4 0x14136f8f0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_13 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_23[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_13()
{
    return GameScript_StoryEventArguments_23;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_13

// @f4 0x14136f900
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_14 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_8[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_14()
{
    return GameScript_StoryEventArguments_8;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_14

// @f4 0x14136f910
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_15 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_15()
{
    return GameScript_StoryEventArguments;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_15

// @f4 0x14136f920
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_16 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_2[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_16()
{
    return GameScript_StoryEventArguments_2;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_16

// @f4 0x14136f930
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_17 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_15[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_17()
{
    return GameScript_StoryEventArguments_15;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_17

// @f4 0x14136f940
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_18 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_26[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_18()
{
    return GameScript_StoryEventArguments_26;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_18

// @f4 0x14136f950
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_19 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_16[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_19()
{
    return GameScript_StoryEventArguments_16;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_19

// @f4 0x14136f960
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_20 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_11[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_20()
{
    return GameScript_StoryEventArguments_11;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_20

// @f4 0x14136f970
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_21 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_19[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_21()
{
    return GameScript_StoryEventArguments_19;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_21

// @f4 0x14136f980
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_22 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_3[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_22()
{
    return GameScript_StoryEventArguments_3;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_22

// @f4 0x14136f990
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_23 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_24[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_23()
{
    return GameScript_StoryEventArguments_24;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_23

// @f4 0x14136f9a0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_24 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_9[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_24()
{
    return GameScript_StoryEventArguments_9;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_24

// @f4 0x14136f9b0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_25 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_17[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_25()
{
    return GameScript_StoryEventArguments_17;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_25

// @f4 0x14136f9c0
namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_26 {
// src: reasoned name

extern unsigned char GameScript_StoryEventArguments_14[];

void* std_Func_impl_Target_type_BGSGameScriptUtils_26()
{
    return GameScript_StoryEventArguments_14;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptUtils_26

// @f4 0x14136f9d0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils

// @f4 0x14136fa20
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_2

// @f4 0x14136fa70
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_3

// @f4 0x14136fac0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_4

// @f4 0x14136fb10
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_5

// @f4 0x14136fb60
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_6

// @f4 0x14136fbb0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_7(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_7

// @f4 0x14136fc00
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_8(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_8

// @f4 0x14136fc50
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_9

// @f4 0x14136fca0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_10

// @f4 0x14136fcf0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_11(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_11

// @f4 0x14136fd40
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_12 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_12(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptUtils_12
