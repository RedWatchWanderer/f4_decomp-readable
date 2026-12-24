// Functions of game/script/eventhandlers/BGSGameScriptInventoryEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <utility>
#include "BSScrapArray.h"
#include "Setting.h"
#include <new>
#include "MemoryManager.h"
#include <functional>

// @f4 0x141326980
namespace ns_GameScript_InventoryEventHandler_ctor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct HolotapeChatterEvent;
struct HolotapePlayEvent;
struct TESContainerChangedEvent;
struct TESEquipEvent;

template <class Event>
class __declspec(novtable) BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
    virtual void ProcessEvent(const Event* event, void* source) = 0;
};

namespace BSScript
{
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();
        volatile long refCount;     // 0x08
    };
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    BSTSmartPointer& operator=(T* p)
    {
        T* old = ptr;
        if (p != old)
        {
            if (p)
                _InterlockedIncrement(&p->refCount);
            ptr = p;
            if (old && AtomicDecrement(&old->refCount) == 0)
                delete old;
        }
        return *this;
    }
    T* ptr;
};

namespace GameScript
{
    class HandlePolicy;
    class InventoryEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[1];                      // 0x1e0
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_45;       // GameVM* pinstanceS
extern GameScript::InventoryEventHandler* BSTSingletonSDMBase_pinstanceS_314;    // InventoryEventHandler* pinstanceS
extern char BSTScatterTableKernel_deadbeef_289;          // 0xdeadbeef marker

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_314 = static_cast<T*>(this); }
    char pad;
};

struct InventoryFilterLock_141326980 : BSSpinLock
{
    InventoryFilterLock_141326980() throw() { owningThread = 0; lockCount = 0; }
};

struct InventoryFilters_141326980
{
    InventoryFilters_141326980() throw() : f54(0), f58(0), f5c(0), marker(&BSTScatterTableKernel_deadbeef_289), pTable(0) {}
    char pad48[0x0c];
    uint32_t f54;
    uint32_t f58;
    uint32_t f5c;
    void* marker;       // 0x60
    char pad68[8];
    void* pTable;       // 0x70
};

namespace GameScript
{
    class InventoryEventHandler
        : public BSTEventSink<HolotapeChatterEvent>,
          public BSTEventSink<HolotapePlayEvent>,
          public BSTEventSink<TESContainerChangedEvent>,
          public BSTEventSink<TESEquipEvent>,
          public BSTSingletonSDM<InventoryEventHandler>
    {
    public:
        InventoryEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const HolotapeChatterEvent* event, void* source);
        virtual void ProcessEvent(const HolotapePlayEvent* event, void* source);
        virtual void ProcessEvent(const TESContainerChangedEvent* event, void* source);
        virtual void ProcessEvent(const TESEquipEvent* event, void* source);

        GameVM& rGameVM;                            // 0x28
        HandlePolicy& rHandlePolicy;                // 0x30
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;   // 0x38
        InventoryFilterLock_141326980 InventoryFilterLock;   // 0x40
        InventoryFilters_141326980 InventoryFilters;     // 0x48
    };

    // src: PC_PDB_2019 0x141326980
    InventoryEventHandler::InventoryEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        pVM = BSTSingletonSDMBase_pinstanceS_45->pImpl;
    }
}
}   // namespace ns_GameScript_InventoryEventHandler_ctor

// @f4 0x141326a50
namespace ns_GameScript_InventoryEventHandler_dtor {
uint64_t BSTScatterTableBase_dtor_BGSGameScriptInventoryEventHandler(uint64_t);
class DispatchInterface_55 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char GameScript_InventoryEventHandler_vftable[];
extern unsigned char GameScript_InventoryEventHandler_vftable_2[];
extern unsigned char GameScript_InventoryEventHandler_vftable_3[];
extern unsigned char GameScript_InventoryEventHandler_vftable_4[];
extern unsigned char BSTEventSink_TESEquipEvent_vftable[];
extern unsigned char BSTEventSink_TESContainerChangedEvent_vftable[];
extern unsigned char BSTEventSink_HolotapePlayEvent_vftable[];
extern unsigned char BSTEventSink_HolotapeChatterEvent_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_314;

uint64_t GameScript_InventoryEventHandler_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x50) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x48) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable_2);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x40) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable_3);
    *reinterpret_cast<uint64_t*>((arg1 + 0x50) - 0x38) = reinterpret_cast<uintptr_t>(GameScript_InventoryEventHandler_vftable_4);
    BSTScatterTableBase_dtor_BGSGameScriptInventoryEventHandler((arg1 + 0x50));
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (value6 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(BSTEventSink_TESEquipEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_TESContainerChangedEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapePlayEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_314 = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
    }
    const uint32_t atomicValue7 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value6 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue7 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(BSTEventSink_TESEquipEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_TESContainerChangedEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapePlayEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_314 = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
    }
    reinterpret_cast<DispatchInterface_55*>(value6)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(BSTEventSink_TESEquipEvent_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_TESContainerChangedEvent_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapePlayEvent_vftable);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
    BSTSingletonSDMBase_pinstanceS_314 = 0;
    return reinterpret_cast<uintptr_t>(BSTEventSink_HolotapeChatterEvent_vftable);
}
}   // namespace ns_GameScript_InventoryEventHandler_dtor

// @f4 0x141326af0
namespace ns_GameScript_InventoryEventHandler_RegisterForAllGameEvents {
void TESObjectREFR_Events_RegisterForContainerChanged(void*);
void TESObjectREFR_Events_RegisterForEquip(void*);
void TESObjectREFR_Events_RegisterForHolotapeChatter(void*);
void TESObjectREFR_Events_RegisterForHolotapePlay(void*);

void GameScript_InventoryEventHandler_RegisterForAllGameEvents(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    TESObjectREFR_Events_RegisterForContainerChanged(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    TESObjectREFR_Events_RegisterForEquip(v2);
    TESObjectREFR_Events_RegisterForHolotapeChatter(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    TESObjectREFR_Events_RegisterForHolotapePlay(v3);
}
}   // namespace ns_GameScript_InventoryEventHandler_RegisterForAllGameEvents

// @f4 0x141326b50
namespace ns_GameScript_InventoryEventHandler_UnregisterForAllGameEvents {
void TESObjectREFR_Events_UnregisterForContainerChanged(void*);
void TESObjectREFR_Events_UnregisterForEquip(void*);
void TESObjectREFR_Events_UnregisterForHolotapeChatter(void*);
void TESObjectREFR_Events_UnregisterForHolotapePlay(void*);

void GameScript_InventoryEventHandler_UnregisterForAllGameEvents(void* apArg1)
{
    void* v1 = apArg1 ? (char*)apArg1 + 0x10 : nullptr;
    TESObjectREFR_Events_UnregisterForContainerChanged(v1);
    void* v2 = apArg1 ? (char*)apArg1 + 0x18 : nullptr;
    TESObjectREFR_Events_UnregisterForEquip(v2);
    TESObjectREFR_Events_UnregisterForHolotapeChatter(apArg1);
    void* v3 = apArg1 ? (char*)apArg1 + 8 : nullptr;
    TESObjectREFR_Events_UnregisterForHolotapePlay(v3);
}
}   // namespace ns_GameScript_InventoryEventHandler_UnregisterForAllGameEvents

// @f4 0x141327600
namespace ns_GameScript_InventoryEventHandler_ValidInventoryFilter {
struct TESForm
{
    uint8_t pad00[0x1a];
    uint8_t cFormType;
};

extern "C" bool TESContainer_ContainerCanHoldType(uint32_t type);

class GameScript
{
public:
    class InventoryEventHandler
    {
    public:
        bool ValidInventoryFilter(TESForm const* apFilter);
    };
};

// src: PC_PDB_2019 0x141327600
bool GameScript::InventoryEventHandler::ValidInventoryFilter(TESForm const* apFilter)
{
    bool result = (apFilter == nullptr);
    if (!result)
    {
        uint32_t type = apFilter->cFormType;
        result = (type == 0x5e || type == 4 || type == 8 || TESContainer_ContainerCanHoldType(type) != false);
    }
    return result;
}
}   // namespace ns_GameScript_InventoryEventHandler_ValidInventoryFilter

// @f4 0x141328a50
namespace ns_GameScript_InventoryEventHandler_DumpEventInformationToLog {
// src: PC_PDB_2019 0x140a18c60
class FixedLengthMemoryManagementPol {};

template <class Char, unsigned int Capacity, class MemoryPolicy>
class BSStringT {
public:
    BSStringT() : heapBuffer(0), length(0), capacity(0) {}
    int SPrintF(const char* format, ...);

private:
    Char localBuffer[Capacity]; // src: reasoned name for the inline string buffer
    Char* heapBuffer;
    unsigned short length;
    unsigned short capacity;
};

typedef BSStringT<char, 64, FixedLengthMemoryManagementPol> IndentedPrefix;

extern "C" const char string_1048[];

// src: PC_PDB_2019, string lifetime operations
extern "C" void BSFixedString_ctor_void(BSFixedString* string);
extern "C" void BSFixedString_ctor_BSFixedString(BSFixedString* string, const BSFixedString& source);
extern "C" void BSFixedString_dtor(BSFixedString* string);

namespace BSScript {
class Object;
class IVirtualMachine;

// src: PC_PDB_2019, cached error message interface
struct CachedErrorMessageDispatch;
extern "C" const CachedErrorMessageDispatch BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;

// src: PC_PDB_2019, cached error message lifetime operations
class ICachedErrorMessage {
public:
    const CachedErrorMessageDispatch* dispatch;
};
}

extern "C" void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage* message);
extern "C" void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage* message);

namespace BSScript {
namespace Internal {
// src: reasoned name for the cached message that captures the line prefix
struct CachedPrefixMessage : ICachedErrorMessage {
    const char* const* capturedPrefix;
    BSFixedString cachedMessage;
};
}

// src: PC_PDB_2019 0x14270a8f0
class ErrorLogger;
}

extern "C" void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(BSScript::ErrorLogger* logger, const BSScript::ICachedErrorMessage& message,
                    unsigned int severity);

class GameVM;
class HolotapeChatterEvent;
class HolotapePlayEvent;
class TESContainerChangedEvent;
class TESEquipEvent;

// src: PC_PDB_2019, inventory event sink bases
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

namespace GameScript {
class HandlePolicy;
namespace Internal { class InventoryFilter; }

// src: reasoned names for the inventory-filter map fields
struct InventoryFilterEntry {
    BSScript::Object* object;
    Internal::InventoryFilter* filter;
    InventoryFilterEntry* next;
};

struct InventoryFilterMap {
    uint64_t tableState;
    unsigned int sizeMask;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const InventoryFilterEntry* sentinel;
    void* allocator;
    InventoryFilterEntry* table;
};

// src: reasoned names for the visitor's captures and return values
enum VisitResult { Stop, Continue };

struct LogInventoryFilter {
    unsigned __int64 object;
    BSFixedString script;
    BSScript::ErrorLogger* logger;
    const IndentedPrefix* indentedPrefix;
};

// src: PC_PDB_2019 0x141328a50
class InventoryEventHandler : public BSTEventSink<HolotapeChatterEvent>,
                              public BSTEventSink<HolotapePlayEvent>,
                              public BSTEventSink<TESContainerChangedEvent>,
                              public BSTEventSink<TESEquipEvent> {
public:
    void DumpEventInformationToLog(const char* apLinePrefix, unsigned __int64 aObject,
                                   const BSFixedString& aScriptName, BSScript::ErrorLogger& arLogger) const;

private:
    void* singletonState; // src: PC_PDB_2019, singleton base
    GameVM& rGameVM;
    HandlePolicy& rHandlePolicy;
    BSScript::IVirtualMachine* pVM;
    BSSpinLock InventoryFilterLock;
    InventoryFilterMap InventoryFilters;
};
}

extern "C" GameScript::VisitResult lambda_cfa19c96_operator_call(const GameScript::LogInventoryFilter* visitor,
                                     BSScript::Object* const& object,
                                     GameScript::Internal::InventoryFilter* const& filter);

// src: PC_PDB_2019 0x141328a50
void GameScript::InventoryEventHandler::DumpEventInformationToLog(
    const char* apLinePrefix, unsigned __int64 aObject, const BSFixedString& aScriptName,
    BSScript::ErrorLogger& arLogger) const {
    IndentedPrefix indentedPrefix;
    indentedPrefix.SPrintF(string_1048, apLinePrefix);

    const char* const linePrefix = apLinePrefix;
    BSScript::Internal::CachedPrefixMessage message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.dispatch = &BSScript::BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;
    message.capturedPrefix = &linePrefix;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(&arLogger, message, 0);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);

    BSSpinLock* lock = const_cast<BSSpinLock*>(&InventoryFilterLock);
    struct LockGuardState {
        BSSpinLock* lock;
    } guard = { lock };
    guard.lock->Lock();

    LogInventoryFilter logFilter;
    logFilter.object = aObject;
    BSFixedString_ctor_BSFixedString(&logFilter.script, aScriptName);
    logFilter.logger = &arLogger;
    logFilter.indentedPrefix = &indentedPrefix;

    const InventoryFilterEntry* current = 0;
    const InventoryFilterEntry* scanEnd = 0;
    if (InventoryFilters.table) {
        current = InventoryFilters.table;
        scanEnd = InventoryFilters.table + InventoryFilters.capacity;
        // Q14: Keep the scan state separate from advancing the entry.
        bool advance = true;
        while (advance) {
            advance = current < scanEnd && !current->next;
            if (advance) {
                ++current;
            }
        }
    }

    const InventoryFilterEntry* const end =
        InventoryFilters.table ? InventoryFilters.table + InventoryFilters.capacity : 0;
    VisitResult result = Continue;
    while (current != end && result == Continue) {
        result = lambda_cfa19c96_operator_call(&logFilter, current->object, current->filter);
        do {
            ++current;
        } while (current < scanEnd && !current->next);
    }

    BSFixedString_dtor(&logFilter.script);
    if (guard.lock) {
        guard.lock->Unlock();
    }
}
}   // namespace ns_GameScript_InventoryEventHandler_DumpEventInformationToLog

// @f4 0x141328c00
namespace ns_SimpleFormPassesFilter {
class TESForm;
class BGSKeyword;
class TBO_InstanceData;
template <class T1, class T2> struct BSTTuple;
template <class T, class Allocator> class BSTArray;

namespace BGSTypedFormValuePair
{
union SharedVal;
unsigned int GetFormValue(BSTArray<BSTTuple<TESForm*, SharedVal>, BSTArrayHeapAllocator>* apArray, const TESForm* apForm);
}

typedef BSTArray<BSTTuple<TESForm*, BGSTypedFormValuePair::SharedVal>, BSTArrayHeapAllocator> FormValueArray;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
};

enum ENUM_FORM_ID
{
    kKeywordType = 4,
    kComponentType = 8,
    kMiscObjectType = 0x23
};

class TESForm : public BaseFormComponent
{
public:
    void* pSourceFiles;
    unsigned int iFormFlags;
    unsigned int iFormID;
    unsigned short sInGameFormFlags;
    unsigned char cFormType;

    ENUM_FORM_ID GetFormType() const { return static_cast<ENUM_FORM_ID>(cFormType); }
};

class BGSKeyword : public TESForm
{
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    static const BGSKeywordForm* GetFormAsKeywordFormConst(const TESForm* apForm);
};

class TESObjectREFR : public TESForm
{
public:
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    IKeywordFormBase keywordBase;
};

class TESObjectMISC : public TESForm
{
public:
    uint64_t unk020; uint64_t unk028; uint64_t unk030; uint64_t unk038;
    uint64_t unk040; uint64_t unk048; uint64_t unk050; uint64_t unk058;
    uint64_t unk060; uint64_t unk068; uint64_t unk070; uint64_t unk078;
    uint64_t unk080; uint64_t unk088; uint64_t unk090; uint64_t unk098;
    uint64_t unk0a0; uint64_t unk0a8; uint64_t unk0b0; uint64_t unk0b8;
    uint64_t unk0c0; uint64_t unk0c8; uint64_t unk0d0; uint64_t unk0d8;
    uint64_t unk0e0; uint64_t unk0e8; uint64_t unk0f0; uint64_t unk0f8;
    uint64_t unk100; uint64_t unk108; uint64_t unk110; uint64_t unk118;
    uint64_t unk120; uint64_t unk128; uint64_t unk130; uint64_t unk138;
    uint64_t unk140; uint64_t unk148; uint64_t unk150;
    FormValueArray* pFormValues;
};

// src: PC_PDB_2019 0x141328c00
bool SimpleFormPassesFilter(const TESForm& aBaseObjectToCheck, const TESObjectREFR* apRefrToCheck, const TESForm* apFormToCheckAgainst)
{
    bool bPasses = apFormToCheckAgainst != 0;
    if (bPasses)
    {
        if (aBaseObjectToCheck.iFormID == apFormToCheckAgainst->iFormID
            || (apRefrToCheck && apRefrToCheck->iFormID == apFormToCheckAgainst->iFormID))
        {
            bPasses = true;
        }
        else
        {
            bPasses = false;
            switch (apFormToCheckAgainst->GetFormType())
            {
            case kKeywordType:
                if (apRefrToCheck)
                {
                    bPasses = apRefrToCheck->keywordBase.HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                }
                if (!bPasses)
                {
                    const BGSKeywordForm* pKeywords = BGSKeywordForm::GetFormAsKeywordFormConst(&aBaseObjectToCheck);
                    if (pKeywords)
                    {
                        bPasses = pKeywords->HasKeyword(static_cast<const BGSKeyword*>(apFormToCheckAgainst), 0);
                    }
                }
                break;
            case kComponentType:
                if (aBaseObjectToCheck.GetFormType() == kMiscObjectType)
                {
                    bPasses = BGSTypedFormValuePair::GetFormValue(static_cast<const TESObjectMISC&>(aBaseObjectToCheck).pFormValues, apFormToCheckAgainst) != 0;
                }
                break;
            default:
                break;
            }
        }
    }
    return bPasses;
}
}   // namespace ns_SimpleFormPassesFilter

// @f4 0x141328cf0
namespace ns_FormPassesFilter {
struct TESForm
{
    uint8_t pad0[0x1a];
    uint8_t cFormType;
};

struct TESObjectREFR;

bool SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst);
void BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(TESForm const* form, void** args);

namespace {
// src: PC_PDB_2019 0x141328cf0
bool FormPassesFilter(TESForm const* apBaseObjectToCheck, TESObjectREFR const* apRefrToCheck, TESForm const* apFormToCheckAgainst)
{
    bool bretVal = apFormToCheckAgainst == 0;
    if (bretVal || !apBaseObjectToCheck)
        return bretVal;
    if (apFormToCheckAgainst->cFormType == 0x5e)
    {
        void* args[3] = { &bretVal, &apBaseObjectToCheck, &apRefrToCheck };
        BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(apFormToCheckAgainst, args);
    }
    else
    {
        return SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm(apBaseObjectToCheck, apRefrToCheck, apFormToCheckAgainst);
    }
    return bretVal;
}
}
}   // namespace ns_FormPassesFilter

// @f4 0x141328d80
namespace ns_lambda_e8f792d5_operator_call {
struct CompareContext
{
    uint8_t* result;
    struct Left
    {
        uint8_t* value;
    }* left;
    struct Right
    {
        uint8_t* value;
    }* right;
};

uint8_t SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm(void* left, void* right);

bool lambda_e8f792d5_operator_call(CompareContext* context)
{
    uint8_t compared = SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm(context->left->value, context->right->value);
    *context->result = compared;
    return *context->result == 0;
}
}   // namespace ns_lambda_e8f792d5_operator_call

// @f4 0x141328dc0
namespace ns_GameScript_Internal_InventoryFilter_AddFilter {
// GameScript::Internal::InventoryFilter::AddFilter (0x141328dc0): adds a form's id (0 for none) to the filter set.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void Insert(uint32_t auiIndex, const T& arItem)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(this);
        if (InsertUninitialized(kFunctor, data, capacity, auiIndex, sizeof(T)))
        {
            T* pItem = &static_cast<T*>(data)[auiIndex];
            if (pItem)
                *pItem = arItem;
        }
    }
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

struct BSTSetKeyValuePolicy
{
};

template <class Key>
struct BSTSetEntry
{
    Key kKey;
    BSTSetEntry* pNext;
};

// The scatter table of a BSTSet.
template <class Key>
class BSTSetTable
{
public:
    typedef BSTSetEntry<Key> entry_type;

    void BSTScatterTableBase_Rehash_ExtraDataList();   // Rehash

    // Adds the key unless it is already there; false if it was.
    __forceinline bool Insert(const Key& kKey)
    {
        unsigned int uiHash = BSTScatterTableDefaultHashPolicy<Key>()(kKey);
        for (;;)
        {
            entry_type* pTable = pEntries;
            if (pTable)
            {
                const unsigned int uiMask = uiCapacity - 1;
                entry_type* pBucket = &pTable[uiHash & (uiCapacity - 1)];
                if (!pBucket->pNext)
                {
                    pBucket->pNext = pSentinel;
                    pBucket->kKey = kKey;
                    --uiFree;
                    return true;
                }
                entry_type* pEntry = pBucket;
                do
                {
                    if (pEntry->kKey == kKey)
                        return false;
                    pEntry = pEntry->pNext;
                } while (pEntry != pSentinel);

                entry_type* pFree = 0;
                const unsigned int uiFreeCount = uiFree;
                if (uiFreeCount)
                {
                    do
                    {
                        uiGood = (uiGood - 1) & uiMask;
                        entry_type* pCandidate = &pTable[uiGood];
                        if (!pCandidate->pNext)
                            pFree = pCandidate;
                    } while (!pFree);
                    uiFree = uiFreeCount - 1;

                    entry_type* pHome = &pTable[BSTScatterTableDefaultHashPolicy<Key>()(pBucket->kKey) & (uiCapacity - 1)];
                    if (pBucket == pHome)
                    {
                        pFree->pNext = pBucket->pNext;
                        pFree->kKey = kKey;
                        pBucket->pNext = pFree;
                    }
                    else
                    {
                        entry_type* pPrev = pHome;
                        while (pPrev->pNext != pBucket)
                            pPrev = pPrev->pNext;
                        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
                        pPrev->pNext = pFree;
                        pBucket->pNext = pSentinel;
                        pBucket->kKey = kKey;
                    }
                    return true;
                }
            }
            BSTScatterTableBase_Rehash_ExtraDataList();
        }
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;    // 04
    unsigned int uiFree;        // 08
    unsigned int uiGood;        // 0c
    entry_type* pSentinel;      // 10
    unsigned __int64 uiAllocatorPad;    // 18
    entry_type* pEntries;       // 20
};

template <class Key, template <class> class HashPolicy>
class BSTSet : public HashPolicy<Key>, public BSTSetKeyValuePolicy, public BSTSetTable<Key>
{
};


class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

namespace GameScript
{
    namespace Internal
    {
        class InventoryFilter : public BSIntrusiveRefCounted
        {
        public:
            void AddFilter(const TESForm* apFilterForm);

            BSTSet<unsigned int, BSTScatterTableDefaultHashPolicy> Filters;    // 08
        };
    }
}

// src: PC_PDB_2019 0x141328dc0
void GameScript::Internal::InventoryFilter::AddFilter(const TESForm* apFilterForm)
{
    if (apFilterForm)
    {
        const unsigned int uiFormID = apFilterForm->iFormID;
        Filters.Insert(uiFormID);
    }
    else
        Filters.Insert(0);
}
}   // namespace ns_GameScript_Internal_InventoryFilter_AddFilter

// @f4 0x141329080
namespace ns_GameScript_Internal_InventoryFilter_RemoveFilter {
struct FilterEntry
{
    uint32_t key;
    uint32_t unk04;
    FilterEntry* next;
};

struct FormRecord
{
    uint8_t unk00[0x14];
    uint32_t formId;
};

struct InventoryFilter
{
    uint8_t unk00[0x14];
    uint32_t bucketCount;
    uint32_t count;
    uint8_t unk1c[4];
    FilterEntry* sentinel;
    uint8_t unk28[8];
    FilterEntry* table;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t& crc, uint32_t value, uint32_t seed);

void GameScript_Internal_InventoryFilter_RemoveFilter(InventoryFilter* filter, FormRecord* form)
{
    uint32_t crc;
    if (form != 0) {
        uint32_t formId = form->formId;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, formId, 0);

        FilterEntry* table = filter->table;
        if (table == 0)
            return;

        uint32_t index = (filter->bucketCount - 1) & crc;
        FilterEntry* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry* empty = 0;
        FilterEntry* previous = empty;
        for (;;) {
            if (entry->key == formId)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&filter->sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&filter->sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&filter->sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry), nextEntry, sizeof(FilterEntry));
            (&nextEntry->next)[0] = empty;
        }
        (&filter->count)[0]++;
    } else {
        BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, 0, 0);

        FilterEntry* table = filter->table;
        if (table == 0)
            return;

        uint32_t index = (filter->bucketCount - 1) & crc;
        FilterEntry* entry = &table[index];
        if ((&entry->next)[0] == 0)
            return;

        FilterEntry* empty = 0;
        uint32_t key = (uint32_t)(uintptr_t)empty;
        FilterEntry* previous = empty;
        for (;;) {
            if (entry->key == key)
                break;
            previous = entry;
            entry = (&entry->next)[0];
            if (entry != (&filter->sentinel)[0])
                continue;
            return;
        }

        if ((&entry->next)[0] == (&filter->sentinel)[0]) {
            if (previous != 0)
                (&previous->next)[0] = (&filter->sentinel)[0];
            (&entry->next)[0] = empty;
        } else {
            FilterEntry* nextEntry = (&entry->next)[0];
            (&entry->next)[0] = empty;
            memcpy_s(entry, sizeof(FilterEntry), nextEntry, sizeof(FilterEntry));
            (&nextEntry->next)[0] = empty;
        }
        (&filter->count)[0]++;
    }
}
}   // namespace ns_GameScript_Internal_InventoryFilter_RemoveFilter

// @f4 0x1413291c0
namespace ns_GameScript_Internal_InventoryFilter_PassesFilter {
class TESForm;
class TESObjectREFR;

// BSTScatterTableEntry<unsigned int, unsigned int, BSTSetKeyValuePolicy>  // src: PDB 1.10.155
struct FilterEntry
{
    unsigned int uiFormID;
    FilterEntry* pNext;
};

// BSTScatterTable<unsigned int, unsigned int, ...> holding the filter's form IDs  // src: PDB 1.10.155
struct FilterSet
{
    char pad00[0x0C];
    unsigned int uiSize;     // +0x0C
    char pad10[0x18];
    FilterEntry* pTable;     // +0x28
};

// Arguments the visitor lambda works on.
struct FilterMatcher
{
    bool* pbfound;
    const TESForm** ppBaseObject;
    const TESObjectREFR** ppRefr;
};

extern int lambda_eef4d553_operator_call(FilterMatcher* matcher, unsigned int uiFormID);

namespace GameScript
{
namespace Internal
{
class InventoryFilter
{
public:
    bool PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const;

private:
    char pad00[0x08];        // BSIntrusiveRefCounted base  // src: PDB 1.10.155
    FilterSet Filters;       // +0x08  // src: PDB 1.10.155
};
}
}

// src: PC_PDB_2019 0x1413291c0
bool GameScript::Internal::InventoryFilter::PassesFilter(TESForm const* apBaseObject, TESObjectREFR const* apRefr) const
{
    bool bfound = false;
    if (apBaseObject == nullptr && apRefr == nullptr)
        return false;

    FilterMatcher matcher;
    matcher.pbfound = &bfound;
    matcher.ppBaseObject = &apBaseObject;
    matcher.ppRefr = &apRefr;

    FilterEntry* pTable = Filters.pTable;
    FilterEntry* pEnd = nullptr;
    FilterEntry* pCurr = nullptr;
    FilterEntry* pLast = nullptr;

    if (pTable != nullptr)
    {
        pCurr = Filters.pTable;
        pLast = &pTable[Filters.uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false)
            ++pCurr;
    }

    if (Filters.pTable != nullptr)
        pEnd = &pTable[Filters.uiSize];

    int iResult = 1;
    if (pCurr != pEnd)
    {
        do
        {
            if (iResult != 1)
                break;
            iResult = lambda_eef4d553_operator_call(&matcher, pCurr->uiFormID);
            do
                ++pCurr;
            while (pCurr < pLast && pCurr->pNext == nullptr);
        } while (pCurr != pEnd);
        return bfound;
    }

    return false;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_PassesFilter

// @f4 0x1413292c0
namespace ns_GameScript_Internal_InventoryFilter_Save {
struct BSIntrusiveRefCounted
{
    uint32_t uiRefCount;
};

namespace BSStorageDefs
{
    struct StreamBuffer
    {
        uint64_t Capacity;
        void* Buffer;
        uint8_t* pHead;
    };
}

class BSStorage : public BSIntrusiveRefCounted
{
public:
    virtual ~BSStorage() {}
    virtual uint64_t GetSize() = 0;
    virtual uint64_t GetPosition() = 0;
    virtual uint32_t Seek(int64_t offset, uint32_t mode) = 0;
    virtual uint32_t Read(uint64_t size, uint8_t* data) = 0;
    virtual uint32_t Write(uint64_t size, const uint8_t* data) = 0;

    BSStorageDefs::StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

uint32_t BSStorage_PrepareStreamBuffer(BSStorage* storage, uint64_t size);

struct ScatterEntry;

struct FilterSet
{
    uint8_t pad00[4];
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    ScatterEntry* pTerminator;
    ScatterEntry* pTable;
};

namespace GameScript
{
namespace Internal
{

class InventoryFilter : public BSIntrusiveRefCounted
{
public:
    uint8_t pad08[8];
    FilterSet Filters;

    bool Save(BSStorage& arStorage) const;
};

}
}

struct WriteFunctor
{
    bool* bretVal;
    BSStorage* arStorage;
};

union WriteSlot
{
    uint32_t count;
    WriteFunctor* functor;
};

void BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2(const FilterSet* filters, WriteSlot* slot);

// src: PC_PDB_2019 0x1413292c0
bool GameScript::Internal::InventoryFilter::Save(BSStorage& arStorage) const
{
    const FilterSet* filters = &Filters;
    WriteSlot slot;
    slot.count = filters->uiSize - filters->uiFree;

    uint32_t errorCode;
    if (arStorage.UseStreamBuffer && arStorage.upStreamBuffer)
    {
        errorCode = BSStorage_PrepareStreamBuffer(&arStorage, 4);
        if (errorCode == 0)
        {
            BSStorageDefs::StreamBuffer* buffer = arStorage.upStreamBuffer;
            *reinterpret_cast<uint32_t*>(buffer->pHead) = slot.count;
            buffer->pHead += 4;
        }
    }
    else
    {
        errorCode = arStorage.Write(4, reinterpret_cast<const uint8_t*>(&slot.count));
    }

    bool bretVal = (errorCode == 0);
    if (bretVal)
    {
        WriteFunctor writeFunctor;
        writeFunctor.bretVal = &bretVal;
        writeFunctor.arStorage = &arStorage;
        slot.functor = &writeFunctor;
        BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2(filters, &slot);
    }
    return bretVal;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_Save

// @f4 0x141329370
namespace ns_GameScript_Internal_InventoryFilter_SaveEmpty {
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

bool GameScript_Internal_InventoryFilter_SaveEmpty(Object* object)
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
}   // namespace ns_GameScript_Internal_InventoryFilter_SaveEmpty

// @f4 0x1413293f0
namespace ns_GameScript_Internal_InventoryFilter_Load {
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void _01();
    virtual void _02();
    virtual void _03();
    virtual int Read(uint64_t aSize, void* apBuffer) const;
};

namespace GameScript {
    bool ReadFormIDFromSave(const BSStorage& arStorage, uint32_t& arFormID);
}

namespace BSCRC32 {
    void GenerateCRC(uint32_t& arCRC, uint32_t aValue, uint32_t aSeed);
}

struct BSTSetKeyValuePolicy {};
template <typename K> struct BSTScatterTableDefaultHashPolicy {};
template <typename K, typename V, typename Policy>
struct BSTScatterTableEntry {
    K key;
    BSTScatterTableEntry* next;
};
template <typename Entry> struct BSTScatterTableHeapAllocator {};
template <typename K, typename V, typename Policy, typename Hash, typename Alloc, uint32_t N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<uint32_t, uint32_t, BSTSetKeyValuePolicy> SetEntry;

template <typename Traits>
class BSTScatterTableBase {
public:
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    SetEntry* sentinel;
    uint64_t pad18;
    SetEntry* entries;

    static __forceinline uint32_t Hash(const uint32_t& key) {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        return crc;
    }

    static __forceinline void Construct(SetEntry* e, const uint32_t& k, SetEntry* n) {
        e->key = k;
        e->next = n;
    }

    __forceinline SetEntry* GetFreeEntry(SetEntry* table) {
        SetEntry* result = 0;
        if (freeCount) {
            do {
                lastFree = (lastFree - 1) & (capacity - 1);
                SetEntry* cand = &table[lastFree];
                if (!cand->next) {
                    result = cand;
                }
            } while (!result);
            --freeCount;
        }
        return result;
    }

    __forceinline bool SetAt(SetEntry* table, uint32_t hash, const uint32_t& key) {
        if (!table) {
            return false;
        }
        uint32_t mask = capacity - 1;
        SetEntry* entry = &table[hash & mask];
        if (!entry->next) {
            Construct(entry, key, sentinel);
            --freeCount;
            return true;
        }
        SetEntry* cur = entry;
        do {
            if (cur->key == key) {
                return true;
            }
            cur = cur->next;
        } while (cur != sentinel);

        SetEntry* freeEntry = GetFreeEntry(table);
        if (!freeEntry) {
            return false;
        }

        SetEntry* home = &table[Hash(entry->key) & (capacity - 1)];
        if (entry == home) {
            Construct(freeEntry, key, entry->next);
            entry->next = freeEntry;
        } else {
            SetEntry* prev = home;
            while (prev->next != entry) {
                prev = prev->next;
            }
            memcpy_s(freeEntry, sizeof(SetEntry), entry, sizeof(SetEntry));
            prev->next = freeEntry;
            Construct(entry, key, sentinel);
        }
        return true;
    }

    __forceinline void Insert(const uint32_t& key) {
        uint32_t hash = Hash(key);
        while (!SetAt(entries, hash, key)) {
            Rehash();
        }
    }

private:
    void Rehash();
};

typedef BSTScatterTableTraits<
    uint32_t,
    uint32_t,
    BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<uint32_t>,
    BSTScatterTableHeapAllocator<SetEntry>,
    8> FormSetTraits;

struct FormIDSetOwner {
    uint8_t pad00[0x10];
    BSTScatterTableBase<FormSetTraits> set;
};

static __forceinline bool ReadCount(const BSStorage& storage, uint32_t& count) {
    __declspec(align(8)) uint32_t raw;
    int err = storage.Read(4, &raw);
    if (err == 0) {
        count = raw;
    }
    return err == 0;
}

bool GameScript_Internal_InventoryFilter_Load(FormIDSetOwner* self, const BSStorage& storage, uint16_t version) {
    uint32_t count2 = 0;
    uint32_t count1 = 0;
    bool ok = ReadCount(storage, count1);
    if (ok && version < 2) {
        ok = ReadCount(storage, count2);
    }
    uint32_t formID = 0;
    for (uint32_t i = 0; ok && i < count1; ++i) {
        ok = GameScript::ReadFormIDFromSave(storage, formID);
        if (ok) {
            self->set.Insert(formID);
        }
    }
    if (ok && version < 2) {
        for (uint32_t i = 0; ok && i < count2; ++i) {
            ok = GameScript::ReadFormIDFromSave(storage, formID);
            if (ok) {
                self->set.Insert(formID);
            }
        }
    }
    return ok;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_Load

// @f4 0x1413297a0
namespace ns_GameScript_Internal_InventoryFilter_DumpEventInformationToLog {
struct Context
{
    uint8_t m_auGap00[0x10];
};

struct Capture
{
    void*  m_pA3;
    void** m_ppA2;
};

extern "C" void BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler(void* ctx, Capture** ppCapture);

void GameScript_Internal_InventoryFilter_DumpEventInformationToLog(Context* self, void* a2, void* a3)
{
    Capture cap;
    cap.m_pA3 = a3;
    cap.m_ppA2 = &a2;

    Capture* pCap = &cap;
    BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler((char*)self + 0x10, &pCap);
}
}   // namespace ns_GameScript_Internal_InventoryFilter_DumpEventInformationToLog

// @f4 0x141329800
namespace ns_lambda_eef4d553_operator_call {
struct EvalNode
{
    uint8_t unk00[0x1a];
    uint8_t unk1a;
};

struct EvalContext
{
    bool* status;
    void** left;
    void** right;
};

EvalNode* TESForm_GetFormByNumericID(int type);
void BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(EvalNode* node, void** args);
bool SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm(void* left, void* right);

bool lambda_eef4d553_operator_call(EvalContext* context, int type)
{
    EvalNode* node = TESForm_GetFormByNumericID(type);
    void* rightValue = *context->right;
    void* leftValue = *context->left;
    bool failed = node == 0;

    if (!failed && leftValue != 0)
    {
        if (node->unk1a == 0x5e)
        {
            void* args[3];
            args[0] = &failed;
            args[1] = &leftValue;
            args[2] = &rightValue;
            BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(node, args);
        }
        else
        {
            failed = SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm(leftValue, rightValue);
        }
    }

    *context->status = failed;
    return *context->status == 0;
}
}   // namespace ns_lambda_eef4d553_operator_call

// @f4 0x1413298c0
namespace ns_lambda_1db04ca2_operator_call {
bool GameScript_WriteFormIDToSave(void* arg);

struct PendingState {
    char* active;
    void* owner;
};

int lambda_1db04ca2_operator_call(PendingState* self)
{
    int value = (*self->active != 0) && GameScript_WriteFormIDToSave(self->owner);
    *self->active = (char)value;
    return *self->active != 0;
}
}   // namespace ns_lambda_1db04ca2_operator_call

// @f4 0x1413299e0
namespace ns_lambda_5eb4f15b_operator_call {
int BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(uint8_t *, char *, uint64_t, char *, uint32_t, ...);
uint8_t * BSFixedString_operator_shl(uint8_t *, char *);

void lambda_5eb4f15b_operator_call(uint64_t *a1,uint8_t *a2)
{
    int64_t *v1;
    char *v2;
    uint32_t v3;
    struct { uint8_t f0[1024]; char *f1; uint32_t f2; } m_s418;

    v1 = (int64_t *)a1[1];
    m_s418.f1 = (char *)0x0;
    v3 = 0;
    m_s418.f2 = 0;
    if (v1 != (int64_t *)0x0) {
        v3 = *(uint32_t *)((int64_t)v1 + 0x14);
        v2 = (char *)(*(uint64_t (**)(int64_t *))(*v1 + 0x1d0))(v1);
    }
    else {
        v2 = "<null form>";
    }
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(m_s418.f0,"%s%s (%08X)",*a1,v2,v3);
    v2 = "";
    if (m_s418.f1 != (char *)0x0) {
        v2 = m_s418.f1;
    }
    BSFixedString_operator_shl(a2,v2);
    return;
}
}   // namespace ns_lambda_5eb4f15b_operator_call

// @f4 0x141329aa0
namespace ns_lambda_131d4fd0_operator_call {
namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSStorageDefs {
    enum ErrorCode {
        kNone = 0
    };
    struct StreamBuffer {
        uint64_t unk00;
        uint64_t unk08;
        uint8_t* pCurrent;

        template <typename T>
        void Write(const T& arVal)
        {
            *reinterpret_cast<T*>(pCurrent) = arVal;
            pCurrent += sizeof(T);
        }
    };
}

class BSStorage {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual BSStorageDefs::ErrorCode Write(uint32_t auiSize, const void* apData) = 0;

    template <typename T>
    BSStorageDefs::ErrorCode WriteValue(const T& arVal)
    {
        if (bUseStreamBuffer && pStreamBuffer) {
            BSStorageDefs::ErrorCode eErr = PrepareStreamBuffer(sizeof(T));
            if (eErr != BSStorageDefs::kNone)
                return eErr;
            pStreamBuffer->Write(arVal);
            return BSStorageDefs::kNone;
        }
        return Write(sizeof(T), &arVal);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t auiSize);

public:
    uint64_t unk08_data;
    BSStorageDefs::StreamBuffer* pStreamBuffer;
    bool bUseStreamBuffer;
};

namespace GameScript {
namespace Internal {
    class InventoryFilter {
    public:
        bool Save(BSStorage& arStorage) const;
        static bool SaveEmpty(BSStorage& arStorage);
    };
}
}

class IObjectHandlePolicy {
public:
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual uint64_t GetHandle(const void* apObject) const = 0;
};

struct lambda_131d4fd078bb4d82eb8320ba562fe43d {
    bool& rbSuccess;
    BSStorage& rStorage;
    const IObjectHandlePolicy* pHandlePolicy;

    BSContainer::ForEachResult operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const;
};

// src: PC_PDB_2019 0x141329aa0
BSContainer::ForEachResult lambda_131d4fd078bb4d82eb8320ba562fe43d::operator()(void* const& apObject, const GameScript::Internal::InventoryFilter* const& apFilter) const
{
    rbSuccess = rbSuccess && (rStorage.WriteValue(pHandlePolicy->GetHandle(apObject)) == BSStorageDefs::kNone);
    if (apFilter) {
        rbSuccess = rbSuccess && apFilter->Save(rStorage);
    } else {
        rbSuccess = rbSuccess && GameScript::Internal::InventoryFilter::SaveEmpty(rStorage);
    }
    return rbSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_lambda_131d4fd0_operator_call

// @f4 0x141329bb0
namespace ns_lambda_ded7290a_operator_call {
extern "C" {
    extern const char string_1074[];
    extern const char string_2[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct _FmtBuf_141329bb0 {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    _FmtBuf_141329bb0() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : string_2; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    _FmtBuf_141329bb0 b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, string_1074, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}
}   // namespace ns_lambda_ded7290a_operator_call

// @f4 0x141329c30
namespace ns_lambda_3786e970_operator_call {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class TESObjectREFR;
class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(TESObjectREFR* apRef, void* apVM) throw();

struct Holder { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct Lambda_141329c30
{
    TESObjectREFR*& rpFirst;
    Holder& rHolder;
    TESObjectREFR*& rpSecond;

    bool lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool Lambda_141329c30::lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace ns_lambda_3786e970_operator_call

// @f4 0x14132a090
namespace ns_lambda_0bc23d5b_operator_call {
extern __declspec(thread) uint32_t etMemContextS_2;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~ScopedMemoryContext() throw() { etMemContextS_2 = saved; }

    uint32_t saved;
};

class TESObjectREFR;
class ScrapHeap;

namespace BSScript
{
    class TypeInfo
    {
    public:
        uint64_t uiRawType;
    };

    class Variable
    {
    public:
        ~Variable() throw() { Cleanup(); }
        Variable& operator=(Variable&& aRhs) throw()
        {
            std::swap(aRhs.VarType, VarType);
            std::swap(aRhs.uValue.p, uValue.p);
            return *this;
        }
        TypeInfo VarType;       // 0x00
        union
        {
            int64_t i;
            void* p;
        } uValue;               // 0x08

    private:
        void Cleanup() throw();
    };
}

class BSScrapArrayAllocator
{
public:
    ScrapHeap* pAllocator;      // 0x00
    void* pData;                // 0x08
    uint32_t uiCapacity;        // 0x10
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t auiSize) throw();
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->pData)[aIndex]; }
};

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(TESObjectREFR* apRef, void* apVM) throw();
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler(TESObjectREFR* apRef, void* apVM) throw();

struct Holder { char pad[0x38]; void* pVM; };

// Lambda in BGSGameScriptInventoryEventHandler.cpp; captures by reference.
struct Lambda_141329c30
{
    TESObjectREFR*& rpFirst;
    Holder& rHolder;
    TESObjectREFR*& rpSecond;

    bool lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141329c30 (<lambda>::operator())
bool Lambda_141329c30::lambda_3786e970_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext scope(0x12);
    arArgs.SetSize(2);
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptInventoryEventHandler(rpFirst, rHolder.pVM);
        arArgs[0] = std::move(var);
    }
    {
        BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(rpSecond, rHolder.pVM);
        arArgs[1] = std::move(var);
    }
    return true;
}
}   // namespace ns_lambda_0bc23d5b_operator_call

// @f4 0x14132a1c0
namespace ns_lambda_ce7b2ef8_operator_call {
namespace BSScript {
class TypeInfo {
public:
    enum RawType { kNone = 0, kString = 2, kFloat = 4 };
    TypeInfo(RawType t) { data.bits = 0; data.raw = t; }
    RawType GetRawType() const;
    union {
        RawType raw;
        uint64_t bits;
    } data;
};

class Variable {
public:
    Variable(const TypeInfo& t) : type(t), data(0) {}
    void ReplaceWith(Variable& other) {
        std::swap(other.type, type);
        std::swap(other.data, data);
        other.Cleanup();
    }
    void FromString(const BSFixedString& value);
    void FromFloat(float f) {
        if (type.GetRawType() == TypeInfo::kFloat)
            data = *(uint32_t*)&f;
    }
private:
    void Cleanup();
    TypeInfo type;
    uint64_t data;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int count);
    T& operator[](unsigned int index) {
        return static_cast<T*>(this->QBuffer())[index];
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

struct HolotapeChatterEvent {
    void* source;
    BSFixedString chatter;
    float time;
};

class ThreadMemoryContext {
public:
    explicit ThreadMemoryContext(uint32_t context) : previousContext(etMemContextS_2) {
        etMemContextS_2 = context;
    }
    void Restore() const {
        etMemContextS_2 = previousContext;
    }
private:
    uint32_t previousContext;
};

struct HolotapeChatterCallback {
    bool lambda_ce7b2ef8_operator_call(BSScrapArray<BSScript::Variable>& arArgs) const;
    const HolotapeChatterEvent* event;
};

// src: PC_PDB_2019 0x14132a1c0 (lambda operator() in BGSGameScriptInventoryEventHandler.cpp)
bool HolotapeChatterCallback::lambda_ce7b2ef8_operator_call(BSScrapArray<BSScript::Variable>& arArgs) const {
    ThreadMemoryContext ctx(18);
    arArgs.SetSize(2);
    {
        BSScript::Variable argument(BSScript::TypeInfo::kString);
        argument.FromString(event->chatter);
        arArgs[0].ReplaceWith(argument);
    }
    {
        const float time = event->time;
        BSScript::Variable argument(BSScript::TypeInfo::kFloat);
        argument.FromFloat(time);
        arArgs[1].ReplaceWith(argument);
    }
    ctx.Restore();
    return true;
}
}   // namespace ns_lambda_ce7b2ef8_operator_call

// @f4 0x14132a320
namespace ns_lambda_4e0beadb_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_4e0beadb_operator_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "%sInventory Filters:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace ns_lambda_4e0beadb_operator_call

// @f4 0x14132a380
namespace ns_lambda_cfa19c96_ctor {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t lambda_cfa19c96_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4, uint64_t arg5)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>((arg1 + 8) - 0x8) = value1;
    BSFixedString_ctor_BSFixedString((arg1 + 8), arg3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg4;
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = arg5;
    return arg1;
}
}   // namespace ns_lambda_cfa19c96_ctor

// @f4 0x14132a3d0
namespace ns_lambda_cfa19c96_operator_call {
struct Target {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct Output {
    Target* target;
};

struct Info {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

struct Context {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    Info* unk18;
};

struct Message {
    void* function;
};

struct FixedString {
    void* data;
    uint32_t length;
};

struct Slots {
    void* first;
    void* second;
};

struct CachedError {
    void* vtable;
    Slots* args;
};

struct MessageData {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    FixedString name;
};

extern "C" {
extern uint8_t BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
extern uint8_t string_2;
extern uint8_t string_1048;

void* BSScript_Object_GetHandle(void* function);
int BSFixedString_QLength(uint64_t* guard);
bool BSScript_IsTypeOrParentType(uint64_t* guard, void* function);
void BSScript_ICachedErrorMessage_ctor(CachedError* error);
void BSFixedString_ctor_void(FixedString* string);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* object, CachedError* error, int flags);
void BSFixedString_dtor(FixedString* string);
void BSScript_ICachedErrorMessage_dtor(CachedError* error);
void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(MessageData* data, void* format, void* name);
void BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler(void* target, Slots** indirect);
}

int lambda_cfa19c96_operator_call(Context* context, Message* message, Output* output)
{
    if (message->function != 0 && BSScript_Object_GetHandle(message->function) == context->unk00 &&
        (!BSFixedString_QLength(&context->unk08) || BSScript_IsTypeOrParentType(&context->unk08, message->function)))
    {

    Slots slots;
    slots.first = context->unk18;
    slots.second = message;
    void* object = context->unk10;

    CachedError error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
    error.args = &slots;

    FixedString formatted;
    BSFixedString_ctor_void(&formatted);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(object, &error, 0);
    BSFixedString_dtor(&formatted);
    BSScript_ICachedErrorMessage_dtor(&error);

    void* fallback = &string_2;
    MessageData data;
    data.name.data = 0;
    data.name.length = 0;

    void* name = fallback;
    if (context->unk18->unk40 != 0)
        name = context->unk18->unk40;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(&data, &string_1048, name);

    if (data.name.data != 0)
        fallback = data.name.data;

    slots.first = context->unk10;
    void* finalName = fallback;
    slots.second = &finalName;
    Slots* indirect = &slots;
    BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler(&output->target->unk10, &indirect);

    }
    return 1;
}
}   // namespace ns_lambda_cfa19c96_operator_call

// @f4 0x14132a570
namespace ns_lambda_93e4c1ed_operator_call {
// The game's interned string type; its assignment operator is out of line.
class BSFixedString
{
public:
    BSFixedString& operator=(const char* rhs);
};

extern const char string_2; // empty fallback string

extern void BSScript_Object_CastToString(void* source, char* buffer, uint32_t length, int flags);
extern void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* self, const char* format, ...);

struct NameHolder
{
    uint8_t pad00[0x40];
    const char* name; // +0x40
};

struct DataHolder
{
    void* value; // +0x00
};

class InventoryRef
{
public:
    NameHolder* nameHolder; // +0x00
    DataHolder* dataHolder; // +0x08
};

// Fixed-capacity text builder the engine's formatting helper writes through.
struct TextBuffer
{
    char buffer[0x400];   // +0x000
    const char* data;     // +0x400
    uint32_t length;      // +0x408

    TextBuffer() : data(0), length(0) {}

    const char* c_str() const { return data ? data : &string_2; }
};

BSFixedString& lambda_93e4c1ed_operator_call(InventoryRef* self, BSFixedString& out)
{
    char name[0x400];

    BSScript_Object_CastToString(self->dataHolder->value, name, 0x400, 0);

    TextBuffer text;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, "%s%s contains inventory filters:",
                  self->nameHolder->name ? self->nameHolder->name : &string_2,
                  name);

    return out = text.c_str();
}
}   // namespace ns_lambda_93e4c1ed_operator_call

// @f4 0x14132a630
namespace ns_lambda_06971695_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_06971695_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_06971695_operator_call

// @f4 0x14132a6b0
namespace ns_lambda_d1a4e331_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d1a4e331_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_d1a4e331_operator_call

// @f4 0x14132a720
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor_BSScriptTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject_BSScriptVariable(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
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
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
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
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject_BSScriptVariable(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptInventoryEventHandler

// @f4 0x14132aba0
namespace ns_lambda_9d351c54_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d351c54_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_9d351c54_operator_call

// @f4 0x14132abf0
namespace ns_lambda_9d351c54_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_9d351c54_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_9d351c54_helper_func_cdecl

// @f4 0x14132ac70
namespace ns_lambda_36e9de4b_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_36e9de4b_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_36e9de4b_operator_call

// @f4 0x14132ac90
namespace ns_lambda_36e9de4b_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool lambda_36e9de4b_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, apArg);
	return true;
}
}   // namespace ns_lambda_36e9de4b_helper_func_cdecl

// @f4 0x14132acc0
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler {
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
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
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptInventoryEventHandler

// @f4 0x14132ad90
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler {
struct BSFixedString {
    const char* data;
};

struct NiRefObject {
    virtual ~NiRefObject();
    volatile long refCount;  // 08
};

struct NiObjectNET : NiRefObject {
    BSFixedString name;  // 10
};

struct OwnerData {
    void* unk00;          // 00
    NiObjectNET* object;  // 08
};

struct Owner {
    OwnerData* data;  // 00
};

struct Container {
    virtual void Unk00();
    virtual bool IsValidIndex(uint32_t index, void* item);  // 08
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetEnd();                       // 30
    virtual void* Find(void* key, void* value);   // 38
};

struct Registry {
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
    virtual bool Lookup(BSFixedString* name, uint32_t* index);  // 60
};

struct RegistryEx : Registry {
    virtual void Unk68(); virtual void Unk70(); virtual void Unk78(); virtual void Unk80();
    virtual void Unk88(); virtual void Unk90(); virtual void Unk98(); virtual void UnkA0();
    virtual void UnkA8(); virtual void UnkB0(); virtual void UnkB8(); virtual void UnkC0();
    virtual void UnkC8(); virtual void UnkD0(); virtual void UnkD8(); virtual void UnkE0();
    virtual void UnkE8(); virtual void UnkF0(); virtual void UnkF8(); virtual void Unk100();
    virtual void Unk108(); virtual void Unk110(); virtual void Unk118(); virtual void Unk120();
    virtual void Unk128(); virtual void Unk130(); virtual void Unk138(); virtual void Unk140();
    virtual void Unk148(); virtual void Unk150(); virtual void Unk158(); virtual void Unk160();
    virtual void Unk168(); virtual void Unk170(); virtual void Unk178(); virtual void Unk180();
    virtual void Unk188(); virtual void Unk190(); virtual void Unk198(); virtual void Unk1A0();
    virtual void* GetManager();  // 1A8
};

void BSScript_ObjectBindPolicy_BindObject(void* manager, Owner* owner, void* item);

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler(Owner* owner, void* key, Container* container, RegistryEx* registry)
{
    uint32_t index = 0;
    NiObjectNET* object = 0;
    if (owner->data->object) {
        object = owner->data->object;
        _InterlockedIncrement(&object->refCount);
    }
    if (registry->Lookup(&object->name, &index)) {
        void* item = container->Find(0, key);
        if (container->IsValidIndex(index, item) || item == container->GetEnd()) {
            BSScript_ObjectBindPolicy_BindObject(registry->GetManager(), owner, item);
        }
    }
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptInventoryEventHandler

// @f4 0x14132b890
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptInventoryEventHandler {
struct Params {
    uint64_t v0, v1, v2, v3, v4;
    Params() {}
    Params(const Params& o) : v0(o.v0), v1(o.v1), v2(o.v2), v3(o.v3), v4(o.v4) {}
};
extern "C" void std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler(void* self, Params params, bool* result);
void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptInventoryEventHandler(void* self, Params params)
{
    bool result;
    std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler(self, params, &result);
    return self;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptInventoryEventHandler

// @f4 0x14132b910
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptInventoryEventHandler_4 {
void std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler(char*, char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptInventoryEventHandler_4(char* arg0, char* arg1, char* arg2, char* arg3)
{
    uint64_t out1;
    std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler(arg0, arg3, &out1);
    return arg0;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132b9a0
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(ScatterTableKey* key);

struct ScatterTableEntry
{
    ScatterTableKey key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const ScatterTableKey* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler

// @f4 0x14132bc70
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptInventoryEventHandler {
// src: reasoned name. Copies a five-word descriptor then registers it.
void std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler(void* self, const void* descriptor, void** resultOut);

struct Descriptor
{
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

void* BSCore_CreateThreadScrapFunction_BGSGameScriptInventoryEventHandler(void* self, const Descriptor* src)
{
    Descriptor copy = *src;
    void* result;
    std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler(self, &copy, &result);
    return self;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptInventoryEventHandler

// @f4 0x14132bd70
namespace ns_BSTSetBase_ForEach_lambda_1db04ca2 {
void BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2(void* self, void** value);

void BSTSetBase_ForEach_lambda_1db04ca2(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_1db04ca2

// @f4 0x14132bd90
namespace ns_BSTSetBase_ForEach_lambda_8d8b4e27 {
void BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler(void* self, void** value);

void BSTSetBase_ForEach_lambda_8d8b4e27(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_8d8b4e27

// @f4 0x14132bdc0
namespace ns_BSTSetBase_ForEach_lambda_eef4d553 {
extern "C" uint32_t lambda_eef4d553_operator_call(void* visitor, uint32_t key);

struct _14132bdc0_Entry {
    uint32_t key;
    uint32_t padKey;
    _14132bdc0_Entry* next;
};

struct _14132bdc0_Iter {
    _14132bdc0_Entry* cur;
    _14132bdc0_Entry* end;

    _14132bdc0_Iter(_14132bdc0_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _14132bdc0_Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    _14132bdc0_Entry* entries;

    _14132bdc0_Iter Begin() const {
        return _14132bdc0_Iter(entries, cap);
    }

    _14132bdc0_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until visitor returns 0.
// src: reasoned name
void _14132bdc0_TraverseEntries(_14132bdc0_Table* table, void* visitor) {
    _14132bdc0_Iter it = table->Begin();
    _14132bdc0_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_eef4d553_operator_call(visitor, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_eef4d553

// @f4 0x14132be60
namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5 {
struct IndexBuffer {
    uint32_t* values;
    uint64_t unk08;
    uint32_t count;
};

struct Source {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void** items;
    uint64_t unk28;
    uint32_t count;
    IndexBuffer* indices;
};

struct State {
    uint8_t* result;
    void** first;
    void** second;
};

uint8_t SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm(void* a, void* b);
void* TESForm_GetFormByNumericID(uint32_t index);

void BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5(Source* source, State* state)
{
    int ok = 1;
    uint32_t i = 0;

    for (; i < source->count && ok == 1; ++i) {
        void* item = source->items[i];
        void** second = state->second;
        void** first = state->first;
        *state->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm)(*first, *second, item);
        ok = (*state->result == 0);
    }

    if (source->indices && ok == 1) {
        for (i = 0; i < source->indices->count && ok == 1; ++i) {
            void* item = TESForm_GetFormByNumericID(source->indices->values[i]);
            void** second = state->second;
            void** first = state->first;
            *state->result = reinterpret_cast<uint8_t (*)(void*, void*, void*)>(SimpleFormPassesFilter_TESForm_TESObjectREFR_TESForm)(*first, *second, item);
            ok = (*state->result == 0);
        }
    }
}
}   // namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_e8f792d5

// @f4 0x14132bf20
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_131d4fd0 {
int lambda_131d4fd0_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_131d4fd0(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_131d4fd0_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_131d4fd0

// @f4 0x14132bfc0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfa19c96 {
// BSTScatterTableEntry  // src: PDB 1.10.155
struct BSTScatterTableEntry
{
    void* key;
    void* value;
    BSTScatterTableEntry* pNext;
};

// BSTScatterTableBase  // src: PDB 1.10.155
struct BSTScatterTableBase
{
    char pad0[4];
    unsigned int uiSize;
    char pad8[24];
    BSTScatterTableEntry* pTable;
};

// <lambda_cfa19c96500b466a7c679b8b487a537f>::operator()  // src: PDB 1.10.155
int lambda_cfa19c96_operator_call(const void* aFunctor, const void* apKey, void* apValue);

// BSTScatterTableBase::ForEachImpl  // src: PDB 1.10.155
void BSTScatterTableBase_ForEachImpl_lambda_cfa19c96(BSTScatterTableBase* apThis, const void* aFunctor)
{
    BSTScatterTableEntry* pTable = apThis->pTable;
    BSTScatterTableEntry* pEnd = nullptr;
    BSTScatterTableEntry* pCurr = nullptr;
    BSTScatterTableEntry* pLast = nullptr;

    if (pTable != nullptr) {
        pCurr = apThis->pTable;
        pLast = &pTable[apThis->uiSize];
        while (pCurr < pLast ? pCurr->pNext == nullptr : false) {
            ++pCurr;
        }
    }

    if (apThis->pTable != nullptr) {
        pEnd = &pTable[apThis->uiSize];
    }

    int result = 1;
    while (pCurr != pEnd) {
        if (result != 1) {
            break;
        }
        result = lambda_cfa19c96_operator_call(aFunctor, pCurr, &pCurr->value);
        do {
            ++pCurr;
        } while (pCurr < pLast && pCurr->pNext == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_cfa19c96

// @f4 0x14132c060
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler {
// src: PC_PDB_2019 0x14132c060
//
// Iteration over the set of form IDs whose inventory event could not be handled. The table is a
// scatter table of 16-byte entries; empty slots are marked by a null link field. For every live
// entry the form is resolved and a cached error message naming that form is posted.

extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable[];                  // cached-error-message vftable
extern "C" void BSScript_ICachedErrorMessage_ctor(void* apMessage);   // BSScript::ICachedErrorMessage ctor
extern "C" void BSScript_ICachedErrorMessage_dtor(void* apMessage);   // BSScript::ICachedErrorMessage dtor
extern "C" void BSFixedString_ctor_void(void* apString);    // BSFixedString ctor
extern "C" void BSFixedString_dtor(void* apString);    // BSFixedString dtor
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* apLogger, void const* apMessage, bool abError);

class TESForm {
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
};

class BSFixedString {
public:
    void* m_data;
};

struct InventoryTableEntry {
    unsigned int key;
    unsigned int value;
    void* next;
};

class InventoryFormSetTable {
public:
    unsigned char pad0[4];
    unsigned int uiSize;
    unsigned char pad1[0x18];
    InventoryTableEntry* pTable;
};

static_assert(sizeof(InventoryTableEntry) == 16, "entry stride");
static_assert(sizeof(InventoryFormSetTable) == 40, "table layout");

// State the shim functor closes over.
struct InventoryErrorSource {
    void* m_logger;
    BSFixedString* m_text;
};

// The functor's captured values: the message text and the offending form.
struct InventoryErrorValues {
    void* m_text;
    TESForm* m_form;
};

// A cached error message: vtable, the values it formats with, and the output string.
struct CachedInventoryErrorMessage {
    void const* m_vtable;
    InventoryErrorValues const* m_values;
    BSFixedString m_msg;
};

struct InventoryEventForEachFunctor {
    InventoryErrorSource* m_source;
};

void BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler(InventoryFormSetTable const* self, InventoryEventForEachFunctor const* aFunctor)
{
    InventoryTableEntry* p = 0;
    InventoryTableEntry* end1 = 0;
    if (self->pTable) {
        end1 = self->pTable + self->uiSize;
        p = self->pTable;
        bool done = false;
        do {
            if (p >= end1) { done = true; break; }
            if (p->next != 0) { done = true; break; }
            p += 1;
        } while (!done);
    }
    InventoryTableEntry* end2 = self->pTable ? self->pTable + self->uiSize : 0;
    if (p == end2)
        return;

    do {
        void* pSrcLog = aFunctor->m_source;
        TESForm* pForm = TESForm::GetFormByNumericID(p->key);
        void* pText = ((void**)pSrcLog)[1];
        void* pTextData = *(void**)pText;
        pSrcLog = *(void**)pSrcLog;

        InventoryErrorValues kValues;
        kValues.m_text = pTextData;
        kValues.m_form = pForm;

        CachedInventoryErrorMessage kCached;
        BSScript_ICachedErrorMessage_ctor(&kCached);
        kCached.m_values = &kValues;
        kCached.m_vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;
        BSFixedString_ctor_void(&kCached.m_msg);
        BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity((void*)pSrcLog, &kCached, false);
        BSFixedString_dtor(&kCached.m_msg);
        BSScript_ICachedErrorMessage_dtor(&kCached);

        do { p += 1; } while (p < end1 && p->next == 0);
    } while (p != end2);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler

// @f4 0x14132c170
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2 {
extern "C" uint32_t lambda_eef4d553_operator_call(void* visitor, uint32_t key);

struct _14132c170_Entry {
    uint32_t key;
    uint32_t padKey;
    _14132c170_Entry* next;
};

struct _14132c170_Iter {
    _14132c170_Entry* cur;
    _14132c170_Entry* end;

    _14132c170_Iter(_14132c170_Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct _14132c170_Table {
    uint32_t pad0;
    uint32_t cap;
    uint8_t pad1[0x18];
    _14132c170_Entry* entries;

    _14132c170_Iter Begin() const {
        return _14132c170_Iter(entries, cap);
    }

    _14132c170_Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries until indirect visitor returns 0.
// src: reasoned name
void _14132c170_TraverseEntries(_14132c170_Table* table, void** visitorPtr) {
    _14132c170_Iter it = table->Begin();
    _14132c170_Entry* end = table->End();
    uint32_t cont = 1;
    while (it.cur != end && cont == 1) {
        cont = lambda_eef4d553_operator_call(*visitorPtr, it.cur->key);
        it.Advance();
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132c210
namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_3 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A store that script data is written to.  src: modding community (Buffout 4 PDB, name)
class BSStorage;

namespace GameScript {
// GameScript::WriteFormIDToSave  // src: modding community (Buffout 4 PDB)
bool WriteFormIDToSave(BSStorage& storage, uint32_t formID);
}

// A hash table: a set of form ids.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FormIDSet {
public:
    struct Entry {
        uint32_t key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<uint,BSTScatterTableDefaultHashPolicy,BSTScatterTableH  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_1db04ca2823299075effd8511c5ece2a_: writes each form id until one fails (its type has no name in C++).
struct WriteFormIDs {
    BSContainer::ForEachResult operator()(const uint32_t& formID)
    {
        ok = ok && GameScript::WriteFormIDToSave(storage, formID);
        return ok ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool& ok;
    BSStorage& storage;
};

// BSTSetBase<...>::SetForEachShimFunctor: calls a set functor and passes on what it says.  src: modding community (Buffout 4 PDB, name)
template <class F>
struct SetForEachShimFunctor {
    BSContainer::ForEachResult operator()(uint32_t& key)
    {
        return functor(key);
    }

    F& functor;
};

// Calls the functor on each used entry until it says to stop.
template <>
void FormIDSet::BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_2<SetForEachShimFunctor<WriteFormIDs>>(SetForEachShimFunctor<WriteFormIDs>& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132c2e0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptInventoryEventHandler {
struct ChainNode {
    uint64_t key;
    void* value;
    ChainNode* next;
};

struct ChainTable {
    uint32_t field_00;
    uint32_t bucket_count;
    uint64_t field_08;
    ChainNode* end_marker;
};

void BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BGSGameScriptInventoryEventHandler(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
    ChainNode* found = 0;
    if (buckets != 0) {
        ChainNode* node = &buckets[(table->bucket_count - 1) & hash];
        if (node != 0 && node->next != 0) {
            do {
                if (node->key == *key) {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != 0 && node != table->end_marker);
        }
    }
    bool ok = found != 0;
    if (ok) {
        BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptInventoryEventHandler

// @f4 0x14132c350
namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptInventoryEventHandler {
struct Slot {
    void* field_00;
    void* field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Slot* data;
};

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(Slot* slot);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback over each occupied slot, optionally frees the storage, then syncs the counters.
void BSTScatterTableBase_KillTable_BGSGameScriptInventoryEventHandler(Container* container, void (*callback)(Slot*, void**), bool release)
{
    Slot* slot = container->data;
    if (slot) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->field_10) {
                    callback(slot, &slot->field_08);
                    slot->field_10 = 0;
                    BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(slot);
                }
                ++slot;
            } while (remaining != 0);
        }
        if (release) {
            void* memory = container->data;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            container->count = 0;
            container->data = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSGameScriptInventoryEventHandler

// @f4 0x14132c410
namespace ns_BSScript_ErrorLogger_PostError_lambda_4e0beadb {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_4e0beadb(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_4e0beadb

// @f4 0x14132c490
namespace ns_BSScript_ErrorLogger_PostError_lambda_5eb4f15b {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_5eb4f15b(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_5eb4f15b

// @f4 0x14132c510
namespace ns_BSScript_ErrorLogger_PostError_lambda_93e4c1ed {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;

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

void BSScript_ErrorLogger_PostError_lambda_93e4c1ed(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_93e4c1ed

// @f4 0x14132c590
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ded7290a {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor_void(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_ded7290a(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;
    message.text = text;
    BSFixedString_ctor_void(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_ded7290a

// @f4 0x14132c610
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler {
// BSScript::Object: only its reference-count increment is used here.
struct ScriptObject {
    void BSScript_Object_IncRef() throw();   // BSScript::Object::IncRef
};

// The key: BSTSmartPointer<BSScript::Object>.
struct FixedStr {
    ScriptObject* pData;
    __forceinline FixedStr(const FixedStr& o) : pData(o.pData) {
        if (o.pData) { o.pData->BSScript_Object_IncRef(); }
    }
};

// GameScript::Internal::InventoryFilter: an intrusive count, then a set at +0x10 that its destructor tears down.
struct RefObj {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    uint64_t member10;
};

extern "C" {
void BSTScatterTableBase_dtor_ExtraDataList(uint64_t* m);   // the filter set's BSTScatterTableBase destructor
}

struct SmartPtr {
    RefObj* ptr;

    __forceinline SmartPtr& operator=(const SmartPtr& other) {
        RefObj* old = ptr;
        RefObj* p = other.ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old && _InterlockedDecrement(&old->refCount) == 0) {
                BSTScatterTableBase_dtor_ExtraDataList(&old->member10);
                MemoryManager::Instance().Deallocate(old, false);
            }
        }
        return *this;
    }

    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) { _InterlockedIncrement(&other.ptr->refCount); }
    }
};

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BGSGameScriptInventoryEventHandler(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptInventoryEventHandler(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14132c610 (sibling 0x14016e920 is the BSFixedString-keyed table)
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const SmartPtr* value) {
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
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptInventoryEventHandler(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptInventoryEventHandler(freeEntry, entry->next, key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BGSGameScriptInventoryEventHandler(entry, sentinel, key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler

// @f4 0x14132c7e0
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptInventoryEventHandler {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BGSGameScriptInventoryEventHandler(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptInventoryEventHandler(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BGSGameScriptInventoryEventHandler(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptInventoryEventHandler

// @f4 0x14132c8c0
namespace ns_std_Func_class_Do_alloc_lambda_0bc23d5b_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_86;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_86), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_0bc23d5b_BSTThreadScrapSTLAllocator_void

// @f4 0x14132c960
namespace ns_std_Func_class_Do_alloc_lambda_3786e970_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_83;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_83), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_3786e970_BSTThreadScrapSTLAllocator_void

// @f4 0x14132ca00
namespace ns_std_Func_class_Do_alloc_lambda_ce7b2ef8_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_87;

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

// The lambda's two captures.
struct ScriptArrayCallbackLambda2 {
    void* capture0;
    void* capture1;
};

// The stored function object for this lambda: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl_ce7b2ef8 {
    explicit ScriptArrayCallbackImpl_ce7b2ef8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_87), capture0(lambda.capture0), capture1(lambda.capture1) {}
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_ce7b2ef8_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_ce7b2ef8));
    function->impl = new (block) ScriptArrayCallbackImpl_ce7b2ef8(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_ce7b2ef8_BSTThreadScrapSTLAllocator_void

// @f4 0x14132caa0
namespace ns_std_Func_class_Do_alloc_lambda_fde5815b_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_85;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_85), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_fde5815b_BSTThreadScrapSTLAllocator_void

// @f4 0x14132cb40
namespace ns_std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_84[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

struct BSTThreadScrapSTLAllocator {
    BSTThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct InventoryEventBinding {
    void* field00;
    void* field08;
    void* field10;
    void* field18;
    void* field20;
};

struct InventoryEventImpl {
    const void* vtable;
    InventoryEventBinding binding;
    uint8_t pad30[0x10];
};

struct InventoryEventFunction {
    void* storage[3];
    InventoryEventImpl* impl;
};

// src: PC_PDB_2019 0x14132cb40
void std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler(InventoryEventFunction* self, const InventoryEventBinding& _Val, BSTThreadScrapSTLAllocator _Ax)
{
    BSTThreadScrapSTLAllocator allocator;
    InventoryEventImpl* result = 0;
    void* block = allocator.allocate(sizeof(InventoryEventImpl));
    if (block) {
        result = new (block) InventoryEventImpl;
        result->vtable = std_Func_impl_vftable_84;
        result->binding = _Val;
    }
    self->impl = result;
}
}   // namespace ns_std_Func_class_Do_alloc_BGSGameScriptInventoryEventHandler

// @f4 0x14132cc10
namespace ns_std_Func_class_Reset_alloc_lambda_0bc23d5b_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_86;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_0bc23d5b {
    explicit ScriptArrayCallbackImpl_0bc23d5b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_86), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_0bc23d5b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_0bc23d5b));
    function->impl = new (block) ScriptArrayCallbackImpl_0bc23d5b(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_0bc23d5b_BSTThreadScrapSTLAllocator_void

// @f4 0x14132ccb0
namespace ns_std_Func_class_Reset_alloc_lambda_3786e970_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_83;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_3786e970 {
    explicit ScriptArrayCallbackImpl_3786e970(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_83), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_3786e970_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_3786e970));
    function->impl = new (block) ScriptArrayCallbackImpl_3786e970(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_3786e970_BSTThreadScrapSTLAllocator_void

// @f4 0x14132cdf0
namespace ns_std_Func_class_Reset_alloc_lambda_fde5815b_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_85;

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

// The lambda's three captures.
struct ScriptArrayCallbackLambda3 {
    void* capture0;
    void* capture1;
    void* capture2;
};

// The stored function object for this lambda: the vtable followed by a copy of the lambda.
struct ScriptArrayCallbackImpl_fde5815b {
    explicit ScriptArrayCallbackImpl_fde5815b(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_85), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_fde5815b_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_fde5815b));
    function->impl = new (block) ScriptArrayCallbackImpl_fde5815b(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_fde5815b_BSTThreadScrapSTLAllocator_void

// @f4 0x14132d220
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptInventoryEventHandler {
extern "C" long _InterlockedIncrement(volatile long* addend);

namespace BSScript { struct Object; }

namespace GameScript { namespace Internal {
// InventoryFilter ref-count word at offset zero. // src: PDB 1.10.155
struct InventoryFilter
{
    long refCount;
};
}}

// BSScript::Object::IncRef // src: PDB 1.10.155
void BSScript_Object_IncRef(BSScript::Object* aObject);

// BSTScatterTableDefaultKVStorage<BSTSmartPointer<BSScript::Object>,
// BSTSmartPointer<GameScript::Internal::InventoryFilter> > // src: PDB 1.10.155
struct ScatterTableKVStorage
{
    BSScript::Object* key;
    GameScript::Internal::InventoryFilter* value;
};

// BSTScatterTableDefaultKVStorage<...>::BSTScatterTableDefaultKVStorage // src: PDB 1.10.155
ScatterTableKVStorage* BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptInventoryEventHandler(ScatterTableKVStorage* thisPtr,
                                     BSScript::Object* const* aKey,
                                     GameScript::Internal::InventoryFilter* const* aValue)
{
    thisPtr->key = *aKey;
    if (*aKey != nullptr)
        BSScript_Object_IncRef(*aKey);
    thisPtr->value = *aValue;
    if (*aValue != nullptr)
        _InterlockedIncrement(&(*aValue)->refCount);
    return thisPtr;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BGSGameScriptInventoryEventHandler

// @f4 0x14132d270
namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptInventoryEventHandler {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_BGSGameScriptInventoryEventHandler(char* arg0, char* arg1, char* arg2, char* arg3)
{
    char* value1 = *reinterpret_cast<char**>(arg2);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg2);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    char* value5 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value5;
    char* value6 = *reinterpret_cast<char**>(arg3);
    if (value6 != 0) {
        long value7 = _InterlockedIncrement(reinterpret_cast<long*>(value6));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BGSGameScriptInventoryEventHandler

// @f4 0x14132d450
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_ctor

// @f4 0x14132d490
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_ctor

// @f4 0x14132d4d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_ctor

// @f4 0x14132d510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor_void(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_vftable;
    BSFixedString_ctor_void(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_ctor

// @f4 0x14132d880
namespace ns_BSTScatterTableBase_dtor_BGSGameScriptInventoryEventHandler {
struct TableEntry
{
    void* key;
    void* value;
    TableEntry* next;
};

struct EntryTable
{
    uint32_t unknown000;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    uint8_t unknown010[0x10];
    TableEntry* entries;
};

struct MemoryPool;

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptInventoryEventHandler(TableEntry* entry, void** value);
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(TableEntry* entry);
void MemoryManager_UpdateInitState(MemoryPool* pool, int* initState);
void MemoryManager_Deallocate(MemoryPool* pool, void* memory, int flags);  // MemoryManager::Deallocate (src: CommonLibF4 id 1582181)

extern MemoryPool MemoryManager_Instance_cbuffer;  // g_mainHeap (src: F4SE 0.6.23 GameAPI.cpp)
extern int MemoryManager_Instance_uiinitFence;

inline void FreeMemory(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
}

// Releases every used entry, frees the entry block and leaves the table empty.
void BSTScatterTableBase_dtor_BGSGameScriptInventoryEventHandler(EntryTable* table)
{
    TableEntry* entry = table->entries;
    if (entry != NULL)
    {
        uint32_t remaining = table->capacity;
        while (remaining-- > 0)
        {
            if (entry->next != NULL)
            {
                BSTScatterTableKernel_NoOpFunctor_BGSGameScriptInventoryEventHandler(entry, &entry->value);
                entry->next = NULL;
                BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(entry);
            }
            ++entry;
        }

        FreeMemory(table->entries);
        table->capacity = 0;
        table->freeCount = 0;
        table->entries = NULL;
        table->lastFree = 0;
    }
    else
    {
        table->capacity = 0;
        table->freeCount = 0;
        table->lastFree = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132d950
namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler {
// Releases the two references held by a small holder: a shared block at +08, then an object at +00.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// The payload of the shared block; the class is not identified yet.
struct Unknown_Payload;
void BSTScatterTableBase_dtor_ExtraDataList(Unknown_Payload* payload);

// A shared block: a reference count followed by its payload at +10.
struct Unknown_Shared
{
    long refCount;
    uint32_t unk04;
    uint64_t unk08;
};

struct Unknown_Holder
{
    Unknown_Object* object;
    Unknown_Shared* shared;
};

void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(Unknown_Holder* holder)
{
    Unknown_Shared* shared = holder->shared;
    if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
        BSTScatterTableBase_dtor_ExtraDataList(reinterpret_cast<Unknown_Payload*>(shared + 1));
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(shared, false);
    }

    Unknown_Object* object = holder->object;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132da60
namespace ns_BSTSmartPointer_dtor_BGSGameScriptInventoryEventHandler {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_ExtraDataList(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointer_dtor_BGSGameScriptInventoryEventHandler(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>(value1));
        if (value2 == 0) {
            BSTScatterTableBase_dtor_ExtraDataList((value1 + 0x10));
            int value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(value1, false);
        }
        return;
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132db10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_dtor

// @f4 0x14132db30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_dtor

// @f4 0x14132db50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_dtor

// @f4 0x14132db70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_dtor {
void BSFixedString_dtor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);

// src: REASONED; Destroys the embedded member before the base.
void BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_dtor(void* object) {
    BSFixedString_dtor(static_cast<unsigned char*>(object) + 0x10);
    BSScript_ICachedErrorMessage_dtor(object);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_dtor

// @f4 0x14132dc30
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager* GetMemoryManager() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct SharedPayload {
    void BSTScatterTableBase_dtor_ExtraDataList();
};

struct SharedData {
    volatile long refCount;
    uint32_t pad04;
    uint64_t unk08;
    SharedPayload payload;
};

struct SharedPointer {
    SharedPointer& BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler(const SharedPointer& other);

    SharedData* data;
};

// Assigns other, releasing the old data.
SharedPointer& SharedPointer::BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler(const SharedPointer& other) {
    SharedData* incoming = other.data;
    SharedData* old = data;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        data = incoming;
        if (old && !_InterlockedDecrement(&old->refCount)) {
            old->payload.BSTScatterTableBase_dtor_ExtraDataList();
            GetMemoryManager()->Deallocate(old, false);
        }
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler

// @f4 0x14132dd70
namespace ns_BSTSetBase_SetForEachShimFunctor_lambda_1db04ca2_operator_call {
class BSStorage;

namespace GameScript {
    bool WriteFormIDToSave(BSStorage& storage, uint32_t formId);
}

struct SaveContext {
    bool* ok;
    BSStorage* storage;
};

struct SaveFunctor {
    SaveContext* ctx;
};

extern "C" uint32_t BSTSetBase_SetForEachShimFunctor_lambda_1db04ca2_operator_call(SaveFunctor* self, const uint32_t* formId) {
    SaveContext* ctx = self->ctx;
    *ctx->ok = *ctx->ok && GameScript::WriteFormIDToSave(*ctx->storage, *formId);
    return *ctx->ok ? 1 : 0;
}
}   // namespace ns_BSTSetBase_SetForEachShimFunctor_lambda_1db04ca2_operator_call

// @f4 0x14132ddc4
namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase {
    virtual ~InventoryEventHandlerPrimaryBase();
};

struct InventoryEventHandlerSecondaryBase {
    virtual ~InventoryEventHandlerSecondaryBase();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase, public InventoryEventHandlerSecondaryBase {
public:
    // src: RTTI 0x14132ddc4
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GameScript::InventoryEventHandler>();
}   // namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor

// @f4 0x14132ddd0
namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_2 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase {
    virtual ~InventoryEventHandlerPrimaryBase();
    char pad[0x8];
};

struct InventoryEventHandlerSecondaryBase {
    virtual ~InventoryEventHandlerSecondaryBase();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase, public InventoryEventHandlerSecondaryBase {
public:
    // src: RTTI 0x14132ddd0
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GameScript::InventoryEventHandler>();
}   // namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_2

// @f4 0x14132dddc
namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_3 {
namespace GameScript {

struct InventoryEventHandlerPrimaryBase {
    virtual ~InventoryEventHandlerPrimaryBase();
    char pad[0x10];
};

struct InventoryEventHandlerSecondaryBase {
    virtual ~InventoryEventHandlerSecondaryBase();
};

class InventoryEventHandler : public InventoryEventHandlerPrimaryBase, public InventoryEventHandlerSecondaryBase {
public:
    // src: RTTI 0x14132dddc
    virtual ~InventoryEventHandler();
};

} // namespace GameScript

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GameScript::InventoryEventHandler>();
}   // namespace ns_GameScript_InventoryEventHandler_vector_deleting_dtor_3

// @f4 0x14132ddf0
namespace ns_BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HolotapeChatterEvent;

// src: RTTI (BSTEventSink<HolotapeChatterEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapeChatterEvent>::BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HolotapeChatterEvent_scalar_deleting_dtor

// @f4 0x14132de40
namespace ns_BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct HolotapePlayEvent;

// src: RTTI (BSTEventSink<HolotapePlayEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<HolotapePlayEvent>::BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_HolotapePlayEvent_scalar_deleting_dtor

// @f4 0x14132de90
namespace ns_BSTEventSink_TESEquipEvent_scalar_deleting_dtor {
struct TESEquipEvent;
struct MemoryManager;

template<class Event>
struct BSTEventSink {
    virtual ~BSTEventSink() {}
    virtual uint32_t ProcessEvent(const Event*, void*);
};

extern "C" {
    extern int32_t MemoryManager_Instance_uiinitFence;
    extern MemoryManager MemoryManager_Instance_cbuffer;
    void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
    void MemoryManager_Deallocate(MemoryManager*, void*, bool);
}

typedef BSTEventSink<TESEquipEvent> EquipEventSink;

EquipEventSink* BSTEventSink_TESEquipEvent_scalar_deleting_dtor(EquipEventSink* sink, unsigned flags)
{
    sink->EquipEventSink::~EquipEventSink();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, false);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESEquipEvent_scalar_deleting_dtor

// @f4 0x14132dee0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_BGSGameScriptInventoryEventHandler(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132df40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl14132df40 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl14132df40* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl14132df40* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl14132df40* CachedErrorMessageImpl14132df40::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132dfb0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_2 {
struct MemoryManager;
struct CachedErrorMessage;

struct InternedString
{
    const char* text;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSFixedString_dtor(InternedString* text);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);

struct CachedErrorMessage
{
    const void* vtable;
    const void* formatterContext;
    InternedString cachedText;

    CachedErrorMessage* BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler(uint32_t destructionFlags);
};

CachedErrorMessage* CachedErrorMessage::BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler(uint32_t destructionFlags)
{
    BSFixedString_dtor(&cachedText);
    BSScript_ICachedErrorMessage_dtor(this);
    if (destructionFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132e020
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl14132e020 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl14132e020* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl14132e020* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl14132e020* CachedErrorMessageImpl14132e020::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132e090
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_4 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl14132e090 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl14132e090* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl14132e090* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl14132e090* CachedErrorMessageImpl14132e090::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132e100
namespace ns_std_Func_base_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_28[];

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

    EventSink* std_Func_base_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_base_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler(uint32_t flags)
{
    vftable = std_Func_base_vftable_28;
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
}   // namespace ns_std_Func_base_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132e150
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler {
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

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler(uint32_t flags)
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler

// @f4 0x14132e1a0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_2 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t      MemoryManager_Instance_uiinitFence; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

namespace BSScript
{
    class Variable;
}

// src: RTTI
template <class T>
class BSScrapArray;

typedef std::_Func_base<bool, BSScrapArray<BSScript::Variable>&> CallbackBase;

// A stored callback taking the script's argument array.
struct Callback : CallbackBase
{
    Callback* std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_2(uint32_t flags);
};

// Deleting destructor: runs the base destructor and frees the callback when bit 0 is set.
Callback* Callback::std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_2(uint32_t flags)
{
    this->CallbackBase::~CallbackBase();
    if (flags & 1)
    {
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132e1f0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_3 {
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

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_3(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_3(uint32_t flags)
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132e240
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_4 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_28[];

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

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_4(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_4(uint32_t flags)
{
    vftable = std_Func_base_vftable_28;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132e290
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_5 {
struct ScriptCallableBase
{
    const void* dispatch;

    ScriptCallableBase* std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_5(uint32_t flags);
};

struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_9[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

ScriptCallableBase* ScriptCallableBase::std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_5(uint32_t flags)
{
    dispatch = std_Func_base_vftable_9;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132e2e0
namespace ns_GameScript_InventoryEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_InventoryEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_InventoryEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_InventoryEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_InventoryEventHandler_scalar_deleting_dtor

// @f4 0x14132e340
namespace ns_GameScript_Internal_InventoryFilter_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableBase_dtor_ExtraDataList(void*);

void* GameScript_Internal_InventoryFilter_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTScatterTableBase_dtor_ExtraDataList((char*)apArg1 + 0x10);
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
}   // namespace ns_GameScript_Internal_InventoryFilter_scalar_deleting_dtor

// @f4 0x14132e3b0
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptInventoryEventHandler {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptInventoryEventHandler(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptInventoryEventHandler

// @f4 0x14132e470
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptInventoryEventHandler {
struct TargetObject
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

void BSScript_Object_IncRef(void* ptr);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BGSGameScriptInventoryEventHandler(TargetObject* object, void* value, void** source, void** refCount)
{
    if (object == NULL)
        return;
    object->unknown000 = *source;
    if (*source != NULL)
        BSScript_Object_IncRef(*source);
    object->unknown008 = *refCount;
    if (*refCount != NULL)
        _InterlockedIncrement((long*)*refCount);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSGameScriptInventoryEventHandler

// @f4 0x14132e4d0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptInventoryEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptInventoryEventHandler(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptInventoryEventHandler

// @f4 0x14132e560
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptInventoryEventHandler_2 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BGSGameScriptInventoryEventHandler_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132e5c0
namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptInventoryEventHandler {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BGSGameScriptInventoryEventHandler(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BGSGameScriptInventoryEventHandler(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSGameScriptInventoryEventHandler

// @f4 0x14132e660
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_GetErrorMsg {
// src: PC_PDB_2019 0x14132e660
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, for the inventory filters message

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

    char cBuffer[SIZE];        // 000
    char* pString;             // 400
    unsigned int uiLength;     // 408
};

typedef BSStringT<char, 1024, FixedLengthMemoryManagementPol> ErrorText;

struct InventoryFiltersMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sInventory Filters:", apPrefix);
        arMessage = message.c_str();
    }

    void operator()(BSFixedString& arMessage) const { Print(arMessage, *ppPrefix); }

    const char* const* ppPrefix;    // reference capture
};

class __declspec(novtable) ICachedErrorMessage
{
public:
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& arMessage) const;
};

class CachedInventoryFiltersMessage : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    InventoryFiltersMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;          // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // empty BSFixedString
void atexit_BSFixedString_QEmptyString_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedInventoryFiltersMessage::GetErrorMsg(BSFixedString& arMessage) const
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_4e0beadb_GetErrorMsg

// @f4 0x14132e730
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_GetErrorMsg {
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
void lambda_5eb4f15b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_5eb4f15b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5eb4f15b_GetErrorMsg

// @f4 0x14132e7b0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_GetErrorMsg {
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
void lambda_93e4c1ed_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_93e4c1ed_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_93e4c1ed_GetErrorMsg

// @f4 0x14132e830
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_GetErrorMsg {
// Engine string handle, stored as one pointer-sized field.
struct BSFixedString {
    const char* handle;
};

struct CachedErrorMessageStandIn {
    void* field_00;
    void*** field_08;
    BSFixedString name;
};

struct FormattedMessageBuffer {
    char text[0x400];
    const char* formatted;
    int length;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;
extern char string_2[];
extern char string_1074[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign_BSFixedString(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = string_2;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if ((guard & 1) == 0) {
        guard |= 1;
        BSFixedString_QEmptyString_local_static_guard = guard;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, text);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (self->name.handle == BSFixedString_QEmptyString_empty.handle) {
        FormattedMessageBuffer buffer;
        buffer.formatted = 0;
        buffer.length = 0;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, string_1074, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign_BSFixedString(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_ded7290a_GetErrorMsg

// @f4 0x14132e900
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptInventoryEventHandler {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::Internal::InventoryFilter,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Internal_InventoryFilterBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptInventoryEventHandler

// @f4 0x14132e9f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptInventoryEventHandler {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptInventoryEventHandler()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea00
namespace ns_GameScript_Internal_InventoryFilter_QHasFilters {
struct Record
{
    unsigned __int64 field00, field08;
    unsigned int field10;
    unsigned int first;
    unsigned int second;
};

// src: reasoned - tests whether the record's two integer values differ.
bool RecordValuesDiffer(const Record* record)
{
    return (record->first - record->second) != 0;
}
}   // namespace ns_GameScript_Internal_InventoryFilter_QHasFilters

// @f4 0x14132ea10
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptInventoryEventHandler {
extern char BSTSingletonSDMBase_pinstanceS_314;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BGSGameScriptInventoryEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BGSGameScriptInventoryEventHandler() const
{
    return &BSTSingletonSDMBase_pinstanceS_314;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea20
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptInventoryEventHandler {
void* BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea30
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptInventoryEventHandler {
void* BSTScatterTableEntry_QKey_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea40
namespace ns_BSTHashMapBase_QSize_BGSGameScriptInventoryEventHandler {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptInventoryEventHandler(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea50
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptInventoryEventHandler {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptInventoryEventHandler(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea60
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptInventoryEventHandler {
extern char BSTScatterTableKernel_deadbeef_289;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptInventoryEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptInventoryEventHandler() const
{
    return &BSTScatterTableKernel_deadbeef_289;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea70
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptInventoryEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptInventoryEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea80
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptInventoryEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptInventoryEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptInventoryEventHandler

// @f4 0x14132ea90
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptInventoryEventHandler {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BGSGameScriptInventoryEventHandler(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptInventoryEventHandler

// @f4 0x14132eba0
namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_InventoryFilter {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void BSTScatterTableBase_dtor_ExtraDataList(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_InventoryFilter(char* arg0)
{
    if (arg0 != 0) {
        long value1 = _InterlockedDecrement(reinterpret_cast<long*>(arg0));
        if (value1 == 0) {
            BSTScatterTableBase_dtor_ExtraDataList((arg0 + 0x10));
            int value3 = MemoryManager_Instance_uiinitFence;
            if (value3 != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
        }
    }
}
}   // namespace ns_BSTSmartPointerIntrusiveRefCount_Release_GameScript_Internal_InventoryFilter

// @f4 0x14132ebf0
namespace ns_BSTHashMapBase_Remove_BGSGameScriptInventoryEventHandler {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BGSGameScriptInventoryEventHandler(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptInventoryEventHandler

// @f4 0x14132ec40
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptInventoryEventHandler {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BGSGameScriptInventoryEventHandler(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BGSGameScriptInventoryEventHandler(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler(table, hash, key, removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptInventoryEventHandler

// @f4 0x14132ec60
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptInventoryEventHandler {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BGSGameScriptInventoryEventHandler(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptInventoryEventHandler(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptInventoryEventHandler

// @f4 0x14132ecc0
namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptInventoryEventHandler {
// Lock-ceremony globals (claim 115 family).
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

extern void MemoryManager_UpdateInitState(void*, void*);
extern void* MemoryManager_Allocate(void*, int64_t, int, int);

// 0x18-byte element with a zeroed qword at +0x10.
struct Elem185 {
    char pad1[0x10];        // Q4 debt
    uint64_t f10;           // +0x10
};

// Holder: buffer at +0x20, counts at +0x04/+0x08/+0x0c.
struct H185 {
    char pad1[4];           // Q4 debt (0x00-0x03)
    uint32_t f04;           // +0x04
    uint32_t f08;           // +0x08
    uint32_t fc;            // +0x0c
    char pad2[0x10];        // Q4 debt (0x10-0x1f)
    void* f20;              // +0x20
};

void BSTScatterTableBase_ReserveImpl_BGSGameScriptInventoryEventHandler(H185* h, uint32_t count)
{
    if (count == 0) {
        return;
    }
    if (h->f20 != 0 || h->f04 != 0) {
        return;
    }
    uint32_t n = 1;
    uint32_t k = n + 30;
    while (n < count && k--) {
        n += n;
    }
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (int64_t)n * 24, 0, 0);
    h->f20 = mem;
    if (mem) {
        h->f04 = n;
        h->f08 = n;
        h->fc = n;
        if (n) {
            Elem185* e = (Elem185*)mem;
            do {
                e->f10 = 0;
                ++e;
            } while (--n);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BGSGameScriptInventoryEventHandler

// @f4 0x14132edc0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler_2 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptInventoryEventHandler(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSGameScriptInventoryEventHandler(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132ef10
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptInventoryEventHandler_2 {
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler(HashMap* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_BGSGameScriptInventoryEventHandler(HashMap* map);

void BSTScatterTableBase_SetAtImpl_BGSGameScriptInventoryEventHandler_2(HashMap* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptInventoryEventHandler(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_BGSGameScriptInventoryEventHandler(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132efd0
namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_86;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_0bc23d5b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_86;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler

// @f4 0x14132f060
namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_83;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_83;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f0f0
namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_87;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_87;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132f170
namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_85;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Copy(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_85;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132f200
namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_5 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_84[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate_u_int64_u_int64(void*, int, int);

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_BGSGameScriptInventoryEventHandler(void* src, void* mem)
{
    Scratch scratch;
    scratch.value = 0;
    if (mem == nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        mem = ScrapHeap_Allocate_u_int64_u_int64(heap, 0x40, 8);
    }
    if (mem != nullptr)
    {
        ((void**)mem)[0] = (void*)std_Func_impl_vftable_84;
        ((void**)mem)[1] = ((void**)src)[1];
        ((void**)mem)[2] = ((void**)src)[2];
        ((void**)mem)[3] = ((void**)src)[3];
        ((void**)mem)[4] = ((void**)src)[4];
        ((void**)mem)[5] = ((void**)src)[5];
    }
    return mem;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132f2a0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_0bc23d5b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda0bc23d5bFuncImpl
{
    virtual Lambda0bc23d5bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda0bc23d5bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda0bc23d5bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda0bc23d5bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler

// @f4 0x14132f300
namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_2 {
// std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler: std::function implementation slot 4 (delete this) for a callable stored with the
// thread scrap allocator: destroys the callable, then frees its block to the scrap heap when
// a_deallocate is set.

struct PoolState
{
    int state;
};

struct InstancePool
{
    unsigned char pad00[0x10];
};

extern InstancePool MemoryManager_Instance_cbuffer;
extern PoolState MemoryManager_Instance_uiinitFence;

struct ScrapHeap;

void MemoryManager_UpdateInitState(InstancePool* a_pool, PoolState* a_state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(InstancePool* a_pool);
void ScrapHeap_Deallocate(ScrapHeap* a_heap, void* a_block);

class ScrapFunctionImpl
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler(bool a_deallocate);
    virtual void Destroy(bool a_deallocate);
};

void ScrapFunctionImpl::std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler(bool a_deallocate)
{
    Destroy(false);
    if (a_deallocate) {
        if (MemoryManager_Instance_uiinitFence.state != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), this);
    }
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f360
namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ce7b2ef8...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdace7b2ef8FuncImpl
{
    virtual Lambdace7b2ef8FuncImpl* _Copy(void* where) = 0;
    virtual Lambdace7b2ef8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdace7b2ef8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdace7b2ef8FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132f3c0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_fde5815b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdafde5815bFuncImpl
{
    virtual Lambdafde5815bFuncImpl* _Copy(void* where) = 0;
    virtual Lambdafde5815bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdafde5815bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdafde5815bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132f420
namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ffd3f523...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaffd3f523FuncImpl
{
    virtual Lambdaffd3f523FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaffd3f523FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaffd3f523FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaffd3f523FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132f480
namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_0bc23d5b_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler(Object* apArg1)
{
    lambda_0bc23d5b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler

// @f4 0x14132f490
namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_3786e970_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_2(Object* apArg1)
{
    lambda_3786e970_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f4a0
namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_3 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_ce7b2ef8_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_3(Object* apArg1)
{
    lambda_ce7b2ef8_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132f4b0
namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_fde5815b_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_4(Object* apArg1)
{
    lambda_fde5815b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132f4c0
namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_5 {
void lambda_ffd3f523_operator_call(char*, void*, char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_5(char* p0, void* p1)
{
    char* v1 = *reinterpret_cast<char**>((p0 + 0x28));
    lambda_ffd3f523_operator_call((p0 + 0x8), p1, v1);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132f4d0
namespace ns_std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler {
void* std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler

// @f4 0x14132f4e0
namespace ns_std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler_2 {
void* std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_0bc23d5b_0_Get_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f4f0
namespace ns_std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler {
void* std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler

// @f4 0x14132f500
namespace ns_std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler_2 {
void* std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_3786e970_0_Get_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f510
namespace ns_std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler {
void* std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler

// @f4 0x14132f520
namespace ns_std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler_2 {
void* std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_ce7b2ef8_0_Get_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f530
namespace ns_std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler {
void* std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler

// @f4 0x14132f540
namespace ns_std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler_2 {
void* std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_fde5815b_0_Get_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f550
namespace ns_std_Callable_base_Get_BGSGameScriptInventoryEventHandler {
void* std_Callable_base_Get_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptInventoryEventHandler

// @f4 0x14132f560
namespace ns_std_Callable_base_Get_BGSGameScriptInventoryEventHandler_2 {
void* std_Callable_base_Get_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_Get_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f570
namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptInventoryEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler

// @f4 0x14132f580
namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptInventoryEventHandler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f590
namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptInventoryEventHandler_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132f5a0
namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptInventoryEventHandler_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132f5b0
namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptInventoryEventHandler_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132f5c0
namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler {
void* std_tuple_Get_rest_BGSGameScriptInventoryEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler

// @f4 0x14132f5d0
namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_2 {
void* std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f5e0
namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_3 {
void* std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_3(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132f5f0
namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_4 {
void* std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_4(void* value)
{
    return value;
}
}   // namespace ns_std_tuple_Get_rest_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132f600
namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_86;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_0bc23d5b7c7de87ef94325d843ed86e3>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_0bc23d5b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_86;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler

// @f4 0x14132f690
namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_83;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_3786e9703307cff26b8fe5f52b4734d0>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_3786e970_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_83;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f720
namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_87;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ce7b2ef8d4e279bcf8c6300eb2f2a029>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ce7b2ef8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_87;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132f7a0
namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_85;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_fde5815b1f49c19cc09e8cd360ecf410>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl3* ThreadScrapFunction_fde5815b_Move(const ScriptArrayCallbackImpl3* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl3* copy = static_cast<ScriptArrayCallbackImpl3*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl3*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl3)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_85;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132f830
namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_5 {
extern const void* const std_Func_impl_vftable_84;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_32f830 {
    ThreadScrapSTLAllocator_32f830() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct InventoryEventCallbackImpl {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator_32f830 allocator;
    uint8_t pad50[8];
};

// src: PC_PDB_2019 0x14132f830
InventoryEventCallbackImpl* std_Func_impl_Move_BGSGameScriptInventoryEventHandler(InventoryEventCallbackImpl* impl, void* _Where)
{
    ThreadScrapSTLAllocator_32f830 allocator;
    InventoryEventCallbackImpl* copy = static_cast<InventoryEventCallbackImpl*>(_Where);
    if (!copy) {
        copy = static_cast<InventoryEventCallbackImpl*>(allocator.allocate(sizeof(InventoryEventCallbackImpl)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_84;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132f8d0
namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler {
// src: reasoned name

extern unsigned char lambda_0bc23d5b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler()
{
    return lambda_0bc23d5b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler

// @f4 0x14132f8e0
namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_2 {
// src: reasoned name

extern unsigned char lambda_3786e970_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_2()
{
    return lambda_3786e970_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f8f0
namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_3 {
// src: reasoned name

extern unsigned char lambda_ce7b2ef8_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_3()
{
    return lambda_ce7b2ef8_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132f900
namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_4 {
// src: reasoned name

extern unsigned char lambda_fde5815b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_4()
{
    return lambda_fde5815b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132f910
namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_5 {
// src: reasoned name

extern unsigned char std_Bind[];

void* std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_5()
{
    return std_Bind;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132f920
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler

// @f4 0x14132f970
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132f9c0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132fa10
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132fa60
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 64;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptInventoryEventHandler_5

// @f4 0x14132fab0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler

// @f4 0x14132fb00
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_2

// @f4 0x14132fb50
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_3(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_3

// @f4 0x14132fba0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_4(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_4

// @f4 0x14132fbf0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_5(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptInventoryEventHandler_5

// @f4 0x142ad35d0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler

// @f4 0x142ad35e0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2

// @f4 0x142ad35f0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryEventHandler {
extern unsigned char EmptyIdentifierSC_BGSGameScriptInventoryEventHandler[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryEventHandler()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptInventoryEventHandler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3600
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptInventoryEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3620
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptInventoryEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3650
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptInventoryEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptInventoryEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3680
namespace ns_init_sOnContainerChangedEventC {
struct BSFixedString;
extern BSFixedString sOnContainerChangedEventC_BGSGameScriptInventoryEventHandler;

void BSFixedString_ctor_char(BSFixedString* value, const char* text);
void atexit_sOnContainerChangedEventC();
int atexit_atonexit(void (*cleanup)());

int init_sOnContainerChangedEventC()
{
    BSFixedString_ctor_char(&sOnContainerChangedEventC_BGSGameScriptInventoryEventHandler, "OnContainerChanged");
    return atexit_atonexit(atexit_sOnContainerChangedEventC);
}
}   // namespace ns_init_sOnContainerChangedEventC

// @f4 0x142ad36b0
namespace ns_init_sOnEquippedEventC {
class BSFixedString;

extern BSFixedString sOnEquippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnEquippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnEquippedEventC()
{
    BSFixedString_ctor_char(&sOnEquippedEventC, "OnEquipped");
    atexit_atonexit(atexit_sOnEquippedEventC);
}
}   // namespace ns_init_sOnEquippedEventC

// @f4 0x142ad36e0
namespace ns_init_sOnHolotapeChatterEventC {
class BSFixedString;

extern BSFixedString sOnHolotapeChatterEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnHolotapeChatterEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnHolotapeChatterEventC()
{
    BSFixedString_ctor_char(&sOnHolotapeChatterEventC, "OnHolotapeChatter");
    atexit_atonexit(atexit_sOnHolotapeChatterEventC);
}
}   // namespace ns_init_sOnHolotapeChatterEventC

// @f4 0x142ad3710
namespace ns_init_sOnHolotapePlayEventC {
class BSFixedString;

extern BSFixedString sOnHolotapePlayEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnHolotapePlayEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnHolotapePlayEventC()
{
    BSFixedString_ctor_char(&sOnHolotapePlayEventC, "OnHolotapePlay");
    atexit_atonexit(atexit_sOnHolotapePlayEventC);
}
}   // namespace ns_init_sOnHolotapePlayEventC

// @f4 0x142ad3740
namespace ns_init_sOnItemAddedEventC {
class BSFixedString;

extern BSFixedString sOnItemAddedEventC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemAddedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemAddedEventC()
{
    BSFixedString_ctor_char(&sOnItemAddedEventC_BGSGameScriptInventoryEventHandler, "OnItemAdded");
    atexit_atonexit(atexit_sOnItemAddedEventC);
}
}   // namespace ns_init_sOnItemAddedEventC

// @f4 0x142ad3770
namespace ns_init_sOnItemEquippedEventC {
class BSFixedString;

extern BSFixedString sOnItemEquippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemEquippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemEquippedEventC()
{
    BSFixedString_ctor_char(&sOnItemEquippedEventC, "OnItemEquipped");
    atexit_atonexit(atexit_sOnItemEquippedEventC);
}
}   // namespace ns_init_sOnItemEquippedEventC

// @f4 0x142ad37a0
namespace ns_init_sOnItemRemovedEventC {
class BSFixedString;

extern BSFixedString sOnItemRemovedEventC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemRemovedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemRemovedEventC()
{
    BSFixedString_ctor_char(&sOnItemRemovedEventC_BGSGameScriptInventoryEventHandler, "OnItemRemoved");
    atexit_atonexit(atexit_sOnItemRemovedEventC);
}
}   // namespace ns_init_sOnItemRemovedEventC

// @f4 0x142ad37d0
namespace ns_init_sOnItemUnequippedEventC {
class BSFixedString;

extern BSFixedString sOnItemUnequippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnItemUnequippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnItemUnequippedEventC()
{
    BSFixedString_ctor_char(&sOnItemUnequippedEventC, "OnItemUnequipped");
    atexit_atonexit(atexit_sOnItemUnequippedEventC);
}
}   // namespace ns_init_sOnItemUnequippedEventC

// @f4 0x142ad3800
namespace ns_init_sOnUnequippedEventC {
class BSFixedString;

extern BSFixedString sOnUnequippedEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_sOnUnequippedEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_sOnUnequippedEventC()
{
    BSFixedString_ctor_char(&sOnUnequippedEventC, "OnUnequipped");
    atexit_atonexit(atexit_sOnUnequippedEventC);
}
}   // namespace ns_init_sOnUnequippedEventC

// @f4 0x142ad3830
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptInventoryEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3860
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptInventoryEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3890
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad38c0
namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler {
class BSFixedString;

extern BSFixedString sUserFlagConditional_BGSGameScriptInventoryEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler()
{
    BSFixedString_ctor_char(&sUserFlagConditional_BGSGameScriptInventoryEventHandler, "conditional");
    atexit_atonexit(atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler);
}
}   // namespace ns_init_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler

// @f4 0x142ad38f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptInventoryEventHandler = fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler = fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler = fBS2HkScaleSC_BGSGameScriptInventoryEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptInventoryEventHandler

// @f4 0x142ad3920
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptInventoryEventHandler = fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptInventoryEventHandler = fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptInventoryEventHandler = fHk2BSScaleSC_BGSGameScriptInventoryEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7550
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7560
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptInventoryEventHandler_2

// @f4 0x142bf7570
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7580
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7590
namespace ns_atexit_sOnContainerChangedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnContainerChangedEventC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnContainerChangedEventC() { BSFixedString_dtor(&sOnContainerChangedEventC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_sOnContainerChangedEventC

// @f4 0x142bf75a0
namespace ns_atexit_sOnEquippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnEquippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnEquippedEventC() { BSFixedString_dtor(&sOnEquippedEventC); }
}   // namespace ns_atexit_sOnEquippedEventC

// @f4 0x142bf75b0
namespace ns_atexit_sOnHolotapeChatterEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHolotapeChatterEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnHolotapeChatterEventC() { BSFixedString_dtor(&sOnHolotapeChatterEventC); }
}   // namespace ns_atexit_sOnHolotapeChatterEventC

// @f4 0x142bf75c0
namespace ns_atexit_sOnHolotapePlayEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnHolotapePlayEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnHolotapePlayEventC() { BSFixedString_dtor(&sOnHolotapePlayEventC); }
}   // namespace ns_atexit_sOnHolotapePlayEventC

// @f4 0x142bf75d0
namespace ns_atexit_sOnItemAddedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemAddedEventC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnItemAddedEventC() { BSFixedString_dtor(&sOnItemAddedEventC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_sOnItemAddedEventC

// @f4 0x142bf75e0
namespace ns_atexit_sOnItemEquippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemEquippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnItemEquippedEventC() { BSFixedString_dtor(&sOnItemEquippedEventC); }
}   // namespace ns_atexit_sOnItemEquippedEventC

// @f4 0x142bf75f0
namespace ns_atexit_sOnItemRemovedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemRemovedEventC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_sOnItemRemovedEventC() { BSFixedString_dtor(&sOnItemRemovedEventC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_sOnItemRemovedEventC

// @f4 0x142bf7600
namespace ns_atexit_sOnItemUnequippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnItemUnequippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnItemUnequippedEventC() { BSFixedString_dtor(&sOnItemUnequippedEventC); }
}   // namespace ns_atexit_sOnItemUnequippedEventC

// @f4 0x142bf7610
namespace ns_atexit_sOnUnequippedEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sOnUnequippedEventC;
void BSFixedString_dtor(void *object);

void atexit_sOnUnequippedEventC() { BSFixedString_dtor(&sOnUnequippedEventC); }
}   // namespace ns_atexit_sOnUnequippedEventC

// @f4 0x142bf7620
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7630
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7640
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptInventoryEventHandler

// @f4 0x142bf7650
namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUserFlagConditional_BGSGameScriptInventoryEventHandler;
void BSFixedString_dtor(void *object);

void atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler() { BSFixedString_dtor(&sUserFlagConditional_BGSGameScriptInventoryEventHandler); }
}   // namespace ns_atexit_ScriptShared_sUserFlagConditional_BGSGameScriptInventoryEventHandler
