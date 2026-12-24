// Functions of game/script/eventhandlers/BGSGameScriptFragmentEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <utility>
#include "Setting.h"
#include <new>
#include <functional>
#include <stdint.h>
#include <cstdint>
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x141307560
namespace ns_lambda_3917b636_operator_call_BGSGameScriptFragmentEventHandler {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_3917b636_operator_call_BGSGameScriptFragmentEventHandler(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper((char*)BSTSingletonSDMBase_pinstanceS_4 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSGameScriptFragmentEventHandler

// @f4 0x1413075b0
namespace ns_lambda_4b841932_operator_call_BGSGameScriptFragmentEventHandler {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSGameScriptFragmentEventHandler(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSGameScriptFragmentEventHandler

// @f4 0x141307600
namespace ns_lambda_f0f42286_operator_call {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_f0f42286_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_lambda_f0f42286_operator_call

// @f4 0x141307630
namespace ns_lambda_f0f42286_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_f0f42286_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_f0f42286_helper_func_cdecl

// @f4 0x141307660
namespace ns_GameScript_FragmentEventHandler_ctor {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct TerminalMenuItemRunEvent;
struct TESPackageEvent;
struct TESPerkEntryRunEvent;
struct TESQuestStageEvent;
struct TESSceneActionEvent;
struct TESSceneEvent;
struct TESScenePhaseEvent;
struct TESTopicInfoEvent;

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
    class FragmentSystem;
    class HandlePolicy;
    class FragmentEventHandler;
}

class GameVM
{
public:
    char pad00[0xb0];
    BSScript::IVirtualMachine* pImpl;           // 0xb0
    char padb8[0x1e0 - 0xb8];
    char kHandlePolicy[0x368 - 0x1e0];          // 0x1e0
    char kFragmentSystem[1];                    // 0x368
};
extern GameVM* BSTSingletonSDMBase_pinstanceS_45;       // GameVM* pinstanceS
extern GameScript::FragmentEventHandler* BSTSingletonSDMBase_pinstanceS_312;    // FragmentEventHandler* pinstanceS

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_312 = static_cast<T*>(this); }
    char pad;
};

namespace GameScript
{
    class FragmentEventHandler
        : public BSTEventSink<TerminalMenuItemRunEvent>,
          public BSTEventSink<TESPackageEvent>,
          public BSTEventSink<TESPerkEntryRunEvent>,
          public BSTEventSink<TESQuestStageEvent>,
          public BSTEventSink<TESSceneActionEvent>,
          public BSTEventSink<TESSceneEvent>,
          public BSTEventSink<TESScenePhaseEvent>,
          public BSTEventSink<TESTopicInfoEvent>,
          public BSTSingletonSDM<FragmentEventHandler>
    {
    public:
        FragmentEventHandler(GameVM* apGameVM);
        virtual void ProcessEvent(const TerminalMenuItemRunEvent* event, void* source);
        virtual void ProcessEvent(const TESPackageEvent* event, void* source);
        virtual void ProcessEvent(const TESPerkEntryRunEvent* event, void* source);
        virtual void ProcessEvent(const TESQuestStageEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneActionEvent* event, void* source);
        virtual void ProcessEvent(const TESSceneEvent* event, void* source);
        virtual void ProcessEvent(const TESScenePhaseEvent* event, void* source);
        virtual void ProcessEvent(const TESTopicInfoEvent* event, void* source);

        GameVM& rGameVM;                            // 0x48
        FragmentSystem& rFragmentSystem;            // 0x50
        HandlePolicy& rHandlePolicy;                // 0x58
        BSTSmartPointer<BSScript::IVirtualMachine> spVM;   // 0x60
    };

    // src: PC_PDB_2019 0x141307660
    FragmentEventHandler::FragmentEventHandler(GameVM* apGameVM)
        : rGameVM(*apGameVM),
          rFragmentSystem(*(FragmentSystem*)apGameVM->kFragmentSystem),
          rHandlePolicy(*(HandlePolicy*)apGameVM->kHandlePolicy)
    {
        spVM = BSTSingletonSDMBase_pinstanceS_45->pImpl;
    }
}
}   // namespace ns_GameScript_FragmentEventHandler_ctor

// @f4 0x141307720
namespace ns_GameScript_FragmentEventHandler_dtor {
extern char BSTEventSink_TerminalMenuItemRunEvent_vftable[];
extern char BSTEventSink_TESPackageEvent_vftable[];
extern char BSTEventSink_TESPerkEntryRunEvent_vftable[];
extern char BSTEventSink_TESQuestStageEvent_vftable[];
extern char BSTEventSink_TESSceneActionEvent_vftable[];
extern char BSTEventSink_TESSceneEvent_vftable[];
extern char BSTEventSink_TESScenePhaseEvent_vftable[];
extern char BSTEventSink_TESTopicInfoEvent_vftable[];
extern char GameScript_FragmentEventHandler_vftable[];
extern char GameScript_FragmentEventHandler_vftable_2[];
extern char GameScript_FragmentEventHandler_vftable_3[];
extern char GameScript_FragmentEventHandler_vftable_4[];
extern char GameScript_FragmentEventHandler_vftable_5[];
extern char GameScript_FragmentEventHandler_vftable_6[];
extern char GameScript_FragmentEventHandler_vftable_7[];
extern char GameScript_FragmentEventHandler_vftable_8[];
extern char* BSTSingletonSDMBase_pinstanceS_312;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_FragmentEventHandler_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = GameScript_FragmentEventHandler_vftable;
    *reinterpret_cast<char**>((arg0 + 0x8)) = GameScript_FragmentEventHandler_vftable_2;
    *reinterpret_cast<char**>((arg0 + 0x10)) = GameScript_FragmentEventHandler_vftable_3;
    *reinterpret_cast<char**>((arg0 + 0x18)) = GameScript_FragmentEventHandler_vftable_4;
    *reinterpret_cast<char**>((arg0 + 0x20)) = GameScript_FragmentEventHandler_vftable_5;
    *reinterpret_cast<char**>((arg0 + 0x28)) = GameScript_FragmentEventHandler_vftable_6;
    *reinterpret_cast<char**>((arg0 + 0x30)) = GameScript_FragmentEventHandler_vftable_7;
    *reinterpret_cast<char**>((arg0 + 0x38)) = GameScript_FragmentEventHandler_vftable_8;
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    if (value1 != 0) {
        long value2 = _InterlockedDecrement(reinterpret_cast<long*>((value1 + 0x8)));
        if (value2 == 0) {
            char* value3 = *reinterpret_cast<char**>(value1);
            (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 1);
        }
    }
    *reinterpret_cast<char**>((arg0 + 0x38)) = BSTEventSink_TESTopicInfoEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x30)) = BSTEventSink_TESScenePhaseEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x28)) = BSTEventSink_TESSceneEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x20)) = BSTEventSink_TESSceneActionEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x18)) = BSTEventSink_TESQuestStageEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x10)) = BSTEventSink_TESPerkEntryRunEvent_vftable;
    *reinterpret_cast<char**>((arg0 + 0x8)) = BSTEventSink_TESPackageEvent_vftable;
    *reinterpret_cast<char**>(arg0) = BSTEventSink_TerminalMenuItemRunEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_312 = 0;
}
}   // namespace ns_GameScript_FragmentEventHandler_dtor

// @f4 0x141307810
namespace ns_GameScript_FragmentEventHandler_RegisterForAllGameEvents {
struct Obj {
    char b0[8];
    char m8[8];
    char m10[8];
    char m18[8];
    char m20[8];
    char m28[8];
    char m30[8];
    char m38[8];
};

void TESObjectREFR_Events_RegisterForPackage(void* p) throw();
void TESObjectREFR_Events_RegisterForPerkEntryRun(void* p) throw();
void TESObjectREFR_Events_RegisterForQuestStage(void* p) throw();
void TESObjectREFR_Events_RegisterForScene(void* p) throw();
void TESObjectREFR_Events_RegisterForSceneAction(void* p) throw();
void TESObjectREFR_Events_RegisterForScenePhase(void* p) throw();
void TESObjectREFR_Events_RegisterForTerminalMenuItemRun(void* p) throw();
void* TESObjectREFR_Events_RegisterForTopicInfo(void* p) throw();

void* GameScript_FragmentEventHandler_RegisterForAllGameEvents(Obj* self) {
    TESObjectREFR_Events_RegisterForPackage(self ? self->m8 : 0);
    TESObjectREFR_Events_RegisterForPerkEntryRun(self ? self->m10 : 0);
    TESObjectREFR_Events_RegisterForQuestStage(self ? self->m18 : 0);
    TESObjectREFR_Events_RegisterForScene(self ? self->m28 : 0);
    TESObjectREFR_Events_RegisterForSceneAction(self ? self->m20 : 0);
    TESObjectREFR_Events_RegisterForScenePhase(self ? self->m30 : 0);
    TESObjectREFR_Events_RegisterForTerminalMenuItemRun(self);
    return TESObjectREFR_Events_RegisterForTopicInfo(self ? self->m38 : 0);
}
}   // namespace ns_GameScript_FragmentEventHandler_RegisterForAllGameEvents

// @f4 0x1413078b0
namespace ns_GameScript_FragmentEventHandler_UnregisterForAllGameEvents {
extern "C" void TESObjectREFR_Events_UnregisterForPackage(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForPerkEntryRun(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForQuestStage(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForScene(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForSceneAction(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForScenePhase(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForTopicInfo(void* self);

struct Cls {
    uint8_t unk00[8];
    uint8_t unk08[8];
    uint8_t unk10[8];
    uint8_t unk18[8];
    uint8_t unk20[8];
    uint8_t unk28[8];
    uint8_t unk30[8];
    uint8_t unk38[8];
};

extern "C" void GameScript_FragmentEventHandler_UnregisterForAllGameEvents(Cls* self)
{
    void* rcx;
    if (self != nullptr) {
        rcx = self->unk08;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForPackage(rcx);

    if (self != nullptr) {
        rcx = self->unk10;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForPerkEntryRun(rcx);

    if (self != nullptr) {
        rcx = self->unk18;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForQuestStage(rcx);

    if (self != nullptr) {
        rcx = self->unk28;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForScene(rcx);

    if (self != nullptr) {
        rcx = self->unk20;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForSceneAction(rcx);

    if (self != nullptr) {
        rcx = self->unk30;
    } else {
        rcx = nullptr;
    }
    TESObjectREFR_Events_UnregisterForScenePhase(rcx);

    TESObjectREFR_Events_UnregisterForTerminalMenuItemRun(self);

    void* rdi;
    if (self != nullptr) {
        rdi = self->unk38;
    } else {
        rdi = nullptr;
    }
    TESObjectREFR_Events_UnregisterForTopicInfo(rdi);
}
}   // namespace ns_GameScript_FragmentEventHandler_UnregisterForAllGameEvents

// @f4 0x141308d90
namespace ns_TopicInfoEventArguments_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(void* var, const void* a1, const void* a2);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemCtx() { etMemContextS_2 = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Src {
    const void* p0;
    bool b8;
    uint8_t pad[7];
    const void* p10;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x141308d90
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 2);
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(&tmp, src.p0, src.p10);
        tmp.Swap(outArr.data[0]);
    }
    {
        bool b1 = src.b8;
        Variable tmp(TypeInfo(5));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 5) {
            tmp.value = b1 ? 1ull : 0ull;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace ns_TopicInfoEventArguments_operator_call

// @f4 0x141308ed0
namespace ns_lambda_44d85ecd_operator_call {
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

BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(void* apVM, TESObjectREFR* apRef) throw();

struct Holder { char pad[8]; void* pVM; };
struct Event { char pad[0x60]; TESObjectREFR* pRef; };

// Lambda in BGSGameScriptFragmentEventHandler.cpp; captures by reference.
struct Lambda_141308ed0
{
    Holder& rHolder;
    Event& rEvent;

    bool lambda_44d85ecd_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw();
};

// src: PC_PDB_2019 0x141308ed0 (<lambda>::operator())
bool Lambda_141308ed0::lambda_44d85ecd_operator_call(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) throw()
{
    ScopedMemoryContext scope(0x12);
    arArgs.SetSize(1);
    BSScript::Variable var = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(rHolder.pVM, rEvent.pRef);
    arArgs[0] = std::move(var);
    return true;
}
}   // namespace ns_lambda_44d85ecd_operator_call

// @f4 0x141308fb0
namespace ns_lambda_17fdcae3_operator_call {
extern __declspec(thread) uint32_t etMemContextS_2;   // the thread's memory context

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

namespace BSScript {

// src: PC_PDB_2019 (BSScript::TypeInfo, reduced)
class TypeInfo
{
public:
    enum RawType
    {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    TypeInfo() : uiRawType(0) {}
    TypeInfo(RawType aeType) { uiRawType = 0; eRawType = aeType; }

    RawType GetRawType() const throw();

    union
    {
        RawType eRawType;
        unsigned __int64 uiRawType;
    };
};

// src: PC_PDB_2019 (BSScript::Variable, 16 bytes; its destructor releases the value)
class Variable
{
public:
    Variable() : uiValue(0) {}
    explicit Variable(const TypeInfo& arType) : VarType(arType), uiValue(0) {}
    ~Variable() { Cleanup(); }

    void SetUInt(unsigned int auiValue)
    {
        if (VarType.GetRawType() == TypeInfo::kInt)
            uiValue = auiValue;
    }

    Variable& operator=(Variable&& arRHS)
    {
        TypeInfo type = arRHS.VarType;
        arRHS.VarType = VarType;
        VarType = type;
        unsigned __int64 value = arRHS.uiValue;
        arRHS.uiValue = uiValue;
        uiValue = value;
        return *this;
    }

    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08

private:
    void Cleanup() throw();
};

}   // namespace BSScript

// src: PC_PDB_2019 (BSScrapArrayAllocator)
class BSScrapArrayAllocator
{
public:
    void* pScrapHeap;          // 00
    void* pData;               // 08
    unsigned int uiCapacity;   // 10
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, reduced)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize) throw();
    T& operator[](unsigned int auiIndex) { return ((T*)this->pData)[auiIndex]; }
};

// src: PC_PDB_2019 (BSScrapArray<T>)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// The script event whose 16-bit value is sent as the fragment's single int argument (reduced).
struct ScriptFragmentEventData
{
    char unk00[0x14];
    unsigned short usValue;   // 14
};

// Packs the event's value as the script call's single int argument (BGSGameScriptFragmentEventHandler.cpp).
struct ScriptFragmentIntArgument
{
    bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

    const ScriptFragmentEventData* pEvent;   // 00
};

// src: reasoned (address 0x141308fb0)
bool ScriptFragmentIntArgument::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
{
    MemoryContextScope scope(0x12);
    arArgs.SetSize(1);
    unsigned int uiValue = pEvent->usValue;
    BSScript::TypeInfo kType(BSScript::TypeInfo::kInt);
    BSScript::Variable kArg(kType);
    kArg.SetUInt(uiValue);
    arArgs[0] = static_cast<BSScript::Variable&&>(kArg);
    return true;
}
}   // namespace ns_lambda_17fdcae3_operator_call

// @f4 0x141309390
namespace ns_lambda_cd67d977_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Variable_Cleanup(void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemCtx() { etMemContextS_2 = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint8_t pad[0x14];
    uint16_t f14;
};
struct Src {
    const Inner0* p0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x141309390
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 1);
    {
        uint32_t v0 = src.p0->f14;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    return true;
}
}   // namespace ns_lambda_cd67d977_operator_call

// @f4 0x1413094d0
namespace ns_lambda_eaa26a7c_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemCtx() { etMemContextS_2 = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Inner0 {
    uint8_t pad[0xc];
    uint16_t f0c;
    uint8_t f0e;
};
struct Src {
    const Inner0* p0;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1413094d0
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 2);
    {
        uint32_t v0 = src.p0->f0c;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    {
        uint32_t v1 = src.p0->f0e;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v1;
        }
        tmp.Swap(outArr.data[1]);
    }
    return true;
}
}   // namespace ns_lambda_eaa26a7c_operator_call

// @f4 0x1413097b0
namespace ns_lambda_2389b5b4_operator_call {
// src: PC_PDB_2019 0x1413097b0 (Game/Script/EventHandlers/BGSGameScriptFragmentEventHandler.cpp)
// <lambda>::operator()(BSScrapArray<BSScript::Variable>& arArgs): packs the captured int (the fragment's index) as the
// single script argument, under memory context 0x12.

namespace BSScript {
    class TypeInfo;
    class Variable;
}

uint32_t BSScript_TypeInfo_GetRawType(const BSScript::TypeInfo* type) throw();   // BSScript::TypeInfo::GetRawType
void BSScript_Variable_Cleanup(BSScript::Variable* variable) throw();          // BSScript::Variable::Cleanup

namespace BSScript {
    // The type word of a Papyrus value.  src: modding community (BSScript::TypeInfo)
    class TypeInfo {
    public:
        enum RawType {
            kNone = 0,
            kInt = 3
        };

        TypeInfo(RawType rawType) : raw(0) { type = rawType; }

        RawType GetRawType() const { return static_cast<RawType>(BSScript_TypeInfo_GetRawType(this)); }

        union {
            uint64_t raw;
            uint32_t type;
        };
    };

    // A Papyrus value: its type and its payload.  src: RTTI (BSScrapArray<BSScript::Variable>)
    class Variable {
    public:
        Variable(const TypeInfo& type) : varType(type) { value.raw = 0; }
        ~Variable() { BSScript_Variable_Cleanup(this); }

        void SetInt(uint32_t i)
        {
            if (varType.GetRawType() == TypeInfo::kInt)
                value.raw = i;
        }

        TypeInfo varType;
        union {
            void* object;
            uint64_t raw;
            int32_t i;
        } value;
    };
}

// BSTArray<BSScript::Variable, BSScrapArrayAllocator>
class ScriptArgumentArray {
public:
    bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(uint32_t auiNewSize) throw();   // SetSize

    void* pScrapHeap;
    BSScript::Variable* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
};

struct FragmentStageData {
    uint32_t uiQuest;
    uint32_t uiStage;
};

// Files the allocations made in its scope under a memory context.  src: reasoned name
struct MemoryContextScope {
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class FragmentArgsLambda {
public:
    bool lambda_2389b5b4_operator_call(ScriptArgumentArray& arArgs) const;

    const FragmentStageData* pData;
};

bool FragmentArgsLambda::lambda_2389b5b4_operator_call(ScriptArgumentArray& arArgs) const
{
    MemoryContextScope context(0x12);
    arArgs.BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(1);
    uint32_t uiStage = pData->uiStage;
    BSScript::Variable var = BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kInt));
    var.SetInt(uiStage);
    BSScript::Variable& rArg = arArgs.pData[0];
    BSScript::TypeInfo type = var.varType;
    var.varType = rArg.varType;
    rArg.varType = type;
    uint64_t value = var.value.raw;
    var.value.raw = rArg.value.raw;
    rArg.value.raw = value;
    return true;
}
}   // namespace ns_lambda_2389b5b4_operator_call

// @f4 0x1413098e0
namespace ns_lambda_c7271046_operator_call {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string) throw();

    const char* data;
};

extern const char string_2[];
extern const char string_218[];   // "<null>"
extern const char string_1057[];   // string_1057

struct FormatBuffer
{
    char buffer[0x400];     // 0x000
    char* pString;          // 0x400
    uint32_t length;        // 0x408
};

class Form
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual const char* GetName();
};

struct SceneAction
{
    uint32_t formID;
    uint32_t action;
};

Form* TESForm_GetFormByNumericID(uint32_t id);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* out, const char* format, ...);

void lambda_c7271046_operator_call(SceneAction** data, BSFixedString* result)
{
    Form* form = TESForm_GetFormByNumericID((*data)->formID);
    FormatBuffer text;
    text.pString = 0;
    text.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, string_1057, !form ? string_218 : form->GetName(), (*data)->formID, (*data)->action);
    *result = text.pString ? text.pString : string_2;
}
}   // namespace ns_lambda_c7271046_operator_call

// @f4 0x141309990
namespace ns_lambda_5b7ab3e5_operator_call {
// <lambda_5b7ab3e59f7cb440b252086626e4a60d>::operator()
// src: PC_PDB_2019 0x141309990
extern const char string_2[]; // ""
extern const char string_218[]; // "<null>"
extern const char string_1058[]; // "begin"
extern const char string_1059[]; // "end"
extern const char string_1060[]; // "scene %s (%08X) %s"

class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27(); virtual void V28(); virtual void V29();
    virtual void V30(); virtual void V31(); virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39(); virtual void V40(); virtual void V41();
    virtual void V42(); virtual void V43(); virtual void V44(); virtual void V45(); virtual void V46(); virtual void V47();
    virtual void V48(); virtual void V49(); virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual const char* GetFormEditorID() const; // slot 58 (+0x1d0)
};

class FixedLengthMemoryManagementPol;

template <class T, int N, class P> class BSStringT
{
public:
    BSStringT() : pString(0), uiLength(0) {}
    int SPrintF(const char* apFormat, ...);
    operator const char*() const { return pString ? pString : string_2; }
    T cBuffer[N];
    T* pString;
    unsigned int uiLength;
};

class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);
    void* pData;
};

struct SceneInfo
{
    unsigned int uiFormID;
    int iState;
};

struct Lambda
{
    SceneInfo* pInfo;
    void operator()(BSFixedString& arOut) const;
};

void Lambda::operator()(BSFixedString& arOut) const
{
    TESForm* pForm = TESForm::GetFormByNumericID(pInfo->uiFormID);
    BSStringT<char, 1024, FixedLengthMemoryManagementPol> buffer;
    buffer.SPrintF(string_1060, !pForm ? string_218 : pForm->GetFormEditorID(), pInfo->uiFormID, pInfo->iState == 0 ? string_1058 : string_1059);
    arOut = buffer;
}
}   // namespace ns_lambda_5b7ab3e5_operator_call

// @f4 0x141309a60
namespace ns_lambda_10a9a02b_operator_call {
class BSFixedString
{
public:
	~BSFixedString();
	BSFixedString& operator=(const char* text);

	void* data;
};

extern const char string_2[];

struct SceneForm_lambda_10a9a02b_operator_call;

struct SceneFormVtbl_lambda_10a9a02b_operator_call
{
	void* pad[0x3a];
	const char* (*GetEditorName)(SceneForm_lambda_10a9a02b_operator_call* form);
};

struct SceneForm_lambda_10a9a02b_operator_call
{
	SceneFormVtbl_lambda_10a9a02b_operator_call* vt;
};

struct SceneState_lambda_10a9a02b_operator_call
{
	uint32_t formId;
	uint32_t phase;
};

struct TextBuffer_lambda_10a9a02b_operator_call
{
	TextBuffer_lambda_10a9a02b_operator_call() : overflow(0), length(0) {}
	char data[0x400];
	char* overflow;
	int32_t length;
};

SceneForm_lambda_10a9a02b_operator_call* TESForm_GetFormByNumericID(uint32_t formId);
void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(TextBuffer_lambda_10a9a02b_operator_call* buffer, const char* format, ...);

static const char* NameOf(SceneForm_lambda_10a9a02b_operator_call* form)
{
	if (!form)
		return "<null>";
	return form->vt->GetEditorName(form);
}

struct SceneRef_lambda_10a9a02b_operator_call
{
	SceneState_lambda_10a9a02b_operator_call* state;

	BSFixedString& lambda_10a9a02b_operator_call(BSFixedString* out);
};

BSFixedString& SceneRef_lambda_10a9a02b_operator_call::lambda_10a9a02b_operator_call(BSFixedString* out)
{
	SceneForm_lambda_10a9a02b_operator_call* form = TESForm_GetFormByNumericID(state->formId);
	TextBuffer_lambda_10a9a02b_operator_call buffer;
	const char* name = NameOf(form);
	BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "scene %s (%08X) phase %u", name, state->formId, state->phase + 1);
	return *out = buffer.overflow ? buffer.overflow : string_2;
}
}   // namespace ns_lambda_10a9a02b_operator_call

// @f4 0x141309b10
namespace ns_lambda_837b3483_operator_call {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);
};

struct lambda_837b3483_operator_call_Info {
    char unknown0[0x10];
    uint32_t id;
    uint32_t hasText;
};

struct lambda_837b3483_operator_call_Owner {
    lambda_837b3483_operator_call_Info* info;

    void lambda_837b3483_operator_call(BSFixedString* result);
};

struct lambda_837b3483_operator_call_Buffer {
    char inlineData[0x400];
    const char* text;
    uint32_t length;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(lambda_837b3483_operator_call_Buffer* buffer, const char* format, uint32_t id, const char* name);

extern const char string_1059[];
extern const char string_2[];

// Formats a topic-info description with its id and begin marker into a buffer and stores it in the result string.
void lambda_837b3483_operator_call_Owner::lambda_837b3483_operator_call(BSFixedString* result)
{
    lambda_837b3483_operator_call_Buffer buffer;
    buffer.text = 0;
    buffer.length = 0;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, "topic info %08X %s", info->id, info->hasText == 0 ? "begin" : string_1059);
    *result = buffer.text ? buffer.text : string_2;
}
}   // namespace ns_lambda_837b3483_operator_call

// @f4 0x141309ba0
namespace ns_lambda_0dad5ffc_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_0dad5ffc_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_0dad5ffc_operator_call

// @f4 0x141309c20
namespace ns_lambda_05bb950d_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_05bb950d_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_05bb950d_operator_call

// @f4 0x141309c90
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler {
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

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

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
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler(const void* form, IVirtualMachine* vm)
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
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler(&object, form, vm->GetObjectHandlePolicy(), vm);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptFragmentEventHandler

// @f4 0x14130a320
namespace ns_BSScript_Internal_CreateVarFromValue_BGSRefAlias {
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

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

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
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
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
void BSScript_Internal_BindCObject_BGSRefAlias(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0xa1: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_BGSRefAlias(const void* form, IVirtualMachine* vm)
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
            if (vm->GetScriptObjectType(0xa1, typeInfo))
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
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0xa1, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject_BGSRefAlias(&object, form, vm->GetObjectHandlePolicy(), vm);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSRefAlias

// @f4 0x14130a570
namespace ns_lambda_44da882c_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_44da882c_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_44da882c_operator_call

// @f4 0x14130a5c0
namespace ns_lambda_44da882c_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_44da882c_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_44da882c_helper_func_cdecl

// @f4 0x14130a640
namespace ns_lambda_f6f22546_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_f6f22546_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_f6f22546_operator_call

// @f4 0x14130a660
namespace ns_lambda_f6f22546_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_f6f22546_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_f6f22546_helper_func_cdecl

// @f4 0x14130a690
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler {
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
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
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptFragmentEventHandler

// @f4 0x14130a760
namespace ns_BSScript_Internal_BindCObject_TESPackage_BGSGameScriptFragmentEventHandler {
struct RefCounted
{
    virtual ~RefCounted();
    long refCount;
    uint32_t pad0C;
    uint64_t key10;
};

struct RefHolder
{
    uint64_t unk00;
    RefCounted* object;
};

struct Owner
{
    RefHolder* holder;
};

class Source
{
public:
    virtual void Unk00();
    virtual bool IsValid(uint32_t id, void* entry);
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void* GetDefault();
    virtual void* Lookup(uint32_t type, void* key);
};

class Context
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
    virtual bool Resolve(uint64_t* key, uint32_t* id);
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
    virtual void* GetTarget();
};

void BSScript_ObjectBindPolicy_BindObject(void* target, Owner* owner, void* entry);

void BSScript_Internal_BindCObject_TESPackage_BGSGameScriptFragmentEventHandler(Owner* owner, void* key, Source* source, Context* context)
{
    uint32_t id = 0;
    RefCounted* object = 0;
    if (owner->holder->object)
    {
        object = owner->holder->object;
        _InterlockedIncrement(&object->refCount);
    }

    if (context->Resolve(&object->key10, &id))
    {
        void* entry = source->Lookup(0x52, key);
        if (source->IsValid(id, entry) || entry == source->GetDefault())
            BSScript_ObjectBindPolicy_BindObject(context->GetTarget(), owner, entry);
    }

    if (object && _InterlockedDecrement(&object->refCount) == 0)
        delete object;
}
}   // namespace ns_BSScript_Internal_BindCObject_TESPackage_BGSGameScriptFragmentEventHandler

// @f4 0x14130a830
namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptFragmentEventHandler {
struct SharedCounted;
struct SharedCountedVTable {
    void (*destroy)(SharedCounted* self, uint32_t flags);
};
struct SharedCounted {
    SharedCountedVTable* vtable;
    uint32_t refCount;
    uint32_t field_0c;
    void* payload;
};

struct Pair {
    void* field_00;
    SharedCounted* shared;
};

struct Holder {
    Pair* pair;
};

struct Sink;
struct SinkVTable {
    void* slot_00;
    bool (*accept)(Sink* self, uint32_t value, void* item);
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* (*current)(Sink* self);
    void* (*open)(Sink* self, uint32_t kind, void* context);
};
struct Sink {
    SinkVTable* vtable;
};

struct Source;
struct SourceVTable {
    void* slot_00;
    void* slot_08;
    void* slot_10;
    void* slot_18;
    void* slot_20;
    void* slot_28;
    void* slot_30;
    void* slot_38;
    void* slot_40;
    void* slot_48;
    void* slot_50;
    void* slot_58;
    bool (*probe)(Source* self, void* payload, uint32_t* result);
    void* slot_0x68;
    void* slot_70;
    void* slot_78;
    void* slot_80;
    void* slot_88;
    void* slot_90;
    void* slot_98;
    void* slot_a0;
    void* slot_a8;
    void* slot_b0;
    void* slot_b8;
    void* slot_c0;
    void* slot_c8;
    void* slot_d0;
    void* slot_d8;
    void* slot_e0;
    void* slot_e8;
    void* slot_f0;
    void* slot_f8;
    void* slot_100;
    void* slot_108;
    void* slot_110;
    void* slot_118;
    void* slot_120;
    void* slot_128;
    void* slot_130;
    void* slot_138;
    void* slot_140;
    void* slot_148;
    void* slot_150;
    void* slot_158;
    void* slot_160;
    void* slot_168;
    void* slot_170;
    void* slot_178;
    void* slot_180;
    void* slot_188;
    void* slot_190;
    void* slot_198;
    void* slot_1a0;
    void* (*target)(Source* self);
};
struct Source {
    SourceVTable* vtable;
};

void BSScript_ObjectBindPolicy_BindObject(void* object, Holder* holder, void* item);

// Generic: forwards a shared item through a sink when the probe accepts it.
void BSScript_Internal_BindCObject_Actor_BGSGameScriptFragmentEventHandler(Holder* holder, void* context, Sink* sink, Source* source)
{
    SharedCounted* held = 0;
    uint32_t value = 0;
    if (holder->pair->shared) {
        held = holder->pair->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&held->refCount));
    }
    if (source->vtable->probe(source, &held->payload, &value)) {
        void* item = sink->vtable->open(sink, 0x41, context);
        if (sink->vtable->accept(sink, value, item) || item == sink->vtable->current(sink)) {
            BSScript_ObjectBindPolicy_BindObject(source->vtable->target(source), holder, item);
        }
    }
    if (held) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&held->refCount)) == 0) {
            held->vtable->destroy(held, 1);
        }
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_Actor_BGSGameScriptFragmentEventHandler

// @f4 0x14130a900
namespace ns_BSScript_Internal_BindCObject_BGSRefAlias {
// src: reasoned from the code. Reference-counted payload: the vtable pointer sits at +0,
// the atomic reference count at +0x08 and the value the source validates at +0x10.
struct Payload {
    virtual ~Payload();
    volatile long references;   // +0x08
    int pad0c;
    void* value;                // +0x10
};

// src: reasoned from the code. The owner's link keeps the payload pointer at +0x08.
struct PayloadLink {
    void* unk00;
    Payload* payload;           // +0x08
};

// src: reasoned from the code. Resolver: slot 1 accepts an id plus a payload handle,
// slot 6 returns the default handle, slot 7 resolves a payload id (0x2B here).
struct PayloadResolver {
    virtual void vm00();
    virtual bool vm01(int id, void* payload);   // +0x08
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void* vm06();                        // +0x30
    virtual void* vm07(int kind, void* key);     // +0x38
};

// src: reasoned from the code. Source: slot 12 reads the payload value into an id,
// slot 53 returns the service the dispatch is forwarded to.
struct PayloadSource {
    virtual void vm00();
    virtual void vm01();
    virtual void vm02();
    virtual void vm03();
    virtual void vm04();
    virtual void vm05();
    virtual void vm06();
    virtual void vm07();
    virtual void vm08();
    virtual void vm09();
    virtual void vm10();
    virtual void vm11();
    virtual bool vm12(void* value, int* id);     // +0x60
    virtual void vm13();
    virtual void vm14();
    virtual void vm15();
    virtual void vm16();
    virtual void vm17();
    virtual void vm18();
    virtual void vm19();
    virtual void vm20();
    virtual void vm21();
    virtual void vm22();
    virtual void vm23();
    virtual void vm24();
    virtual void vm25();
    virtual void vm26();
    virtual void vm27();
    virtual void vm28();
    virtual void vm29();
    virtual void vm30();
    virtual void vm31();
    virtual void vm32();
    virtual void vm33();
    virtual void vm34();
    virtual void vm35();
    virtual void vm36();
    virtual void vm37();
    virtual void vm38();
    virtual void vm39();
    virtual void vm40();
    virtual void vm41();
    virtual void vm42();
    virtual void vm43();
    virtual void vm44();
    virtual void vm45();
    virtual void vm46();
    virtual void vm47();
    virtual void vm48();
    virtual void vm49();
    virtual void vm50();
    virtual void vm51();
    virtual void vm52();
    virtual void* vm53();                        // +0x1a8
};

extern void BSScript_ObjectBindPolicy_BindObject(void* service, PayloadLink** owner, void* handle);

// src: reasoned name. Resolves the payload held by the owner's link, validates it against
// the owning object, and forwards the resolved handle to the service when it is accepted.
void BSScript_Internal_BindCObject_BGSRefAlias(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0xa1, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSRefAlias

// @f4 0x14130ab90
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler {
extern void* std_Func_impl_vftable_68[];
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler(void** apThis)
{
	*apThis = std_Func_impl_vftable_68;
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130abc0
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_2 {
extern void* std_Func_impl_vftable_79[];
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_2(void** apThis)
{
	*apThis = std_Func_impl_vftable_79;
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130b100
namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void* std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130b120
namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_GameScript_SingleActorArgument {
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void* std_Callable_obj_GameScript_SingleActorArgument_0_ctor_GameScript_SingleActorArgument(void* apThis)
{
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_GameScript_SingleActorArgument

// @f4 0x14130b140
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_3 {
extern void* std_Func_impl_vftable_68[];
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_3(void** apThis)
{
	*apThis = std_Func_impl_vftable_68;
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_3

// @f4 0x14130b170
namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130b190
namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_GameScript_SingleObjectRefrHandleArgument {
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void* std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_GameScript_SingleObjectRefrHandleArgument

// @f4 0x14130b1b0
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_4 {
extern void* std_Func_impl_vftable_79[];
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_4(void** apThis)
{
	*apThis = std_Func_impl_vftable_79;
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_4

// @f4 0x14130b5d0
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_5 {
extern void* std_Func_impl_vftable_68[];
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_5(void** apThis)
{
	*apThis = std_Func_impl_vftable_68;
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_5

// @f4 0x14130b600
namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_6 {
extern void* std_Func_impl_vftable_79[];
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void** std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_6(void** apThis)
{
	*apThis = std_Func_impl_vftable_79;
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis + 1);
	return apThis;
}
}   // namespace ns_std_Func_impl_ctor_BGSGameScriptFragmentEventHandler_6

// @f4 0x14130c090
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_77[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_77), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130c1f0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_SingleActorArgument {
void BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_SingleActorArgument(void* apThis)
{
	BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_SingleActorArgument

// @f4 0x14130c210
namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2 {
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void* std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2(void* apThis)
{
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130c230
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_10 {
class ScrapHeap;

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void*, void*) throw();
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap*, uint32_t, uint32_t) throw();
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void*, const void*) throw();

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
        return (T*)ScrapHeap_Allocate_u_int64_u_int64(heap, (uint32_t)(n * sizeof(T)), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new ((void*)p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleActorArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleActorArgument(const SingleActorArgument& other) throw() {
            GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(this, &other);
        }
        ~SingleActorArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

typedef std::_Func_impl<
    std::_Callable_obj<GameScript::SingleActorArgument, false>,
    BSTThreadScrapSTLAllocator<void>,
    bool,
    BSScrapArray<BSScript::Variable>&,
    std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil, std::_Nil
> ImplType;

FuncLayout* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_10(FuncLayout* dst, std::allocator_arg_t, const BSTThreadScrapSTLAllocator<void>& alloc, GameScript::SingleActorArgument arg)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<ImplType> al(alloc);
    ImplType* mem = al.allocate(1);
    dst->impl = new ((void*)mem) ImplType(arg, alloc);
    return dst;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_10

// @f4 0x14130c2f0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_SingleObjectRefrHandleArgument {
void BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis)
{
	BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_GameScript_SingleObjectRefrHandleArgument

// @f4 0x14130c310
namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2 {
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130c330
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_11 {
class ScrapHeap {
public:
    void* Allocate(size_t, size_t) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void MemoryManager_UpdateInitState(void*, void*) throw();
extern MemoryManager MemoryManager_Instance_cbuffer;
// The vtable of the callable block this constructor allocates.  src: reasoned (.rdata)
extern void* std_Func_impl_vftable_79[];

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
        return (T*)heap->Allocate(n * sizeof(T), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new ((void*)p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    struct Inner {
        void** vtbl;
        long refCount;
    };

    struct RefObj {
        uint8_t pad[0x20];
        Inner inner;
    };

    class SingleObjectRefrHandleArgument {
    public:
        RefObj* obj;
        uint64_t unk08;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        ~SingleObjectRefrHandleArgument() throw() {
            if (obj) {
                Inner* inner = &obj->inner;
                if (((_InterlockedExchangeAdd(&inner->refCount, -1) - 1) & 0x3ff) == 0) {
                    ((void(*)(Inner*))inner->vtbl[1])(inner);
                }
            }
        }
        bool operator()(BSScrapArray<BSScript::Variable>&) const {
            return false;
        }
    };
}

// The callable block a std::function allocates for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(std_Func_impl_vftable_79), arg(a) {}
};

struct FuncLayout {
    uint8_t pad0[0x18];
    void* impl;
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130c330
FuncLayout* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_11(FuncLayout* dst, void* apArgTag, const BSTThreadScrapSTLAllocator<void>& alloc, GameScript::SingleObjectRefrHandleArgument arg)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl> al(alloc);
    FuncImpl* mem = al.allocate(1);
    dst->impl = new ((void*)mem) FuncImpl(arg);
    return dst;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_11

// @f4 0x14130c3f0
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_TopicInfoEventArguments {
void BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_TopicInfoEventArguments(void* apThis)
{
	BSCore_CreateThreadScrapFunction_TopicInfoEventArguments(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_TopicInfoEventArguments

// @f4 0x14130c440
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_12 {
// Allocates the callable stored in a std::function.  // src: PDB 1.10.155 — std::_Func_class::_Do_alloc
extern "C" void std_Func_class_Do_alloc_TopicInfoEventArguments_BSTThreadScrapSTLAllocator_void(void* self, void* functor, char* scratch);

// Reference-counted handle base embedded in script objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Script speaker reference with its handle base at offset 0x20.  // src: PDB 1.10.155
struct SpeakerObject
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// Functor passed to the std::function constructor.  // src: PDB 1.10.155 — TopicInfoEventArguments
struct TopicInfoEventArguments
{
    SpeakerObject* spSpeaker;
};

struct FunctionBase
{
};

// std::function constructor for topic-info event arguments.  // src: PDB 1.10.155
FunctionBase* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_12(FunctionBase* self, int allocatorTag, void* allocator, TopicInfoEventArguments* args)
{
    char scratch;
    std_Func_class_Do_alloc_TopicInfoEventArguments_BSTThreadScrapSTLAllocator_void(self, args, &scratch);
    SpeakerObject* speaker = args->spSpeaker;
    if (speaker != nullptr)
        speaker->handleRef.DecRefHandle();
    return self;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptFragmentEventHandler_12

// @f4 0x14130c590
namespace ns_BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd {
struct Variable;

extern __declspec(thread) int32_t etMemContextS_2;
extern uint32_t tls_index;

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

struct Variable_14130c930
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool lambda_17fdcae3_operator_call(const void* source, Object* destination);
bool lambda_44d85ecd_operator_call(const void* source, Object* destination);
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Object* array, uint32_t count);
void BSScript_Variable_Assign(Variable_14130c930* destination, const Variable_14130c930& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c590
bool BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd(const void* infoSource, const void* argSource, Object* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    Object infoArgs;
    infoArgs.Construct();

    bool succeeded = lambda_17fdcae3_operator_call(infoSource, &infoArgs);
    if (succeeded)
    {
        Object fragmentArgs;
        fragmentArgs.Construct();

        succeeded = lambda_44d85ecd_operator_call(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace ns_BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd

// @f4 0x14130c760
namespace ns_BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f {
struct Variable;

extern __declspec(thread) int32_t etMemContextS_2;
extern uint32_t tls_index;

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

struct Variable_14130c930
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool lambda_2389b5b4_operator_call(const void* source, Object* destination);
bool lambda_53c4cd4f_operator_call(const void* source, Object* destination);
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Object* array, uint32_t count);
void BSScript_Variable_Assign(Variable_14130c930* destination, const Variable_14130c930& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c760
bool BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f(const void* infoSource, const void* argSource, Object* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    Object infoArgs;
    infoArgs.Construct();

    bool succeeded = lambda_2389b5b4_operator_call(infoSource, &infoArgs);
    if (succeeded)
    {
        Object fragmentArgs;
        fragmentArgs.Construct();

        succeeded = lambda_53c4cd4f_operator_call(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace ns_BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f

// @f4 0x14130c930
namespace ns_BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d {
struct Variable;

extern __declspec(thread) int32_t etMemContextS_2;
extern uint32_t tls_index;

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

struct Variable_14130c930
{
    uint64_t unk00;
    uint64_t unk08;
};

struct Object;
void* BSTArrayBase_ctor(BSTArrayBase*);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSScrapArrayAllocator_Deallocate(void* allocator);
bool lambda_cd67d977_operator_call(const void* source, Object* destination);
bool lambda_74a5677d_operator_call(const void* source, Object* destination);
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Object* array, uint32_t count);
void BSScript_Variable_Assign(Variable_14130c930* destination, const Variable_14130c930& source);
void BSScript_Variable_Cleanup(Variable*);

struct Object
{
    void* allocator;
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    void Construct()
    {
        allocator = 0;
        heap.data = 0;
        heap.capacity = 0;
        BSTArrayBase_ctor(&base);
    }

    void Destroy()
    {
        if (heap.data)
        {
            Variable_14130c930* variable = static_cast<Variable_14130c930*>(heap.data);
            uint32_t count = base.size;
            for (uint32_t index = 0; index < count; ++index)
            {
                BSScript_Variable_Cleanup(reinterpret_cast<Variable*>(variable));
                ++variable;
            }
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};


// src: PC_PDB_2019 0x14130c930
bool BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d(const void* infoSource, const void* argSource, Object* arArgs)
{
    AllocationContextScope scope;
    scope.Enter(0x12);

    Object infoArgs;
    infoArgs.Construct();

    bool succeeded = lambda_cd67d977_operator_call(infoSource, &infoArgs);
    if (succeeded)
    {
        Object fragmentArgs;
        fragmentArgs.Construct();

        succeeded = lambda_74a5677d_operator_call(argSource, &fragmentArgs);
        if (succeeded)
        {
            uint32_t infoCount = (&infoArgs.base.size)[0];
            uint32_t fragmentCount = fragmentArgs.base.size;
            BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, fragmentCount + infoCount);

            for (uint32_t index = 0; index < infoArgs.base.size; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[index], static_cast<Variable_14130c930*>(infoArgs.heap.data)[index]);

            for (uint32_t index = 0; index < fragmentCount; ++index)
                BSScript_Variable_Assign(&static_cast<Variable_14130c930*>(arArgs->heap.data)[infoCount + index], (const Variable_14130c930&)static_cast<Variable_14130c930*>(fragmentArgs.heap.data)[index]);
        }
        fragmentArgs.Destroy();
    }
    infoArgs.Destroy();

    scope.Leave();
    return succeeded;
}
}   // namespace ns_BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d

// @f4 0x14130d050
namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptFragmentEventHandler {
// src: RTTI vtable std::_Func_impl<_Callable_obj<SingleSimpleArgument<...>>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_77[];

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

// GameScript SingleSimpleArgument<...>: the fields its copy takes.  src: RTTI (type), reasoned (fields)
struct SingleSimpleArgumentCallable {
    uint32_t field00;
    uint8_t unknown04[0x4];
    uint64_t field08;
    SingleSimpleArgumentCallable(const SingleSimpleArgumentCallable& other)
        : field00(other.field00), field08(other.field08) {}
};

// The stored function object for this callable.
struct SingleSimpleArgumentFunctionImpl {
    const void* vtable;
    SingleSimpleArgumentCallable callable;
    ThreadScrapAllocatorCopy allocator;
    explicit SingleSimpleArgumentFunctionImpl(const SingleSimpleArgumentCallable& source) : vtable(std_Func_impl_vftable_77), callable(source) {}
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (std::function constructor from the callable whose _Func_impl vtable it stores)
ScriptArrayCallbackFunction* ThreadScrapFunction_SingleSimpleArgument_Construct(ScriptArrayCallbackFunction* function, const SingleSimpleArgumentCallable& source)
{
    ThreadScrapSTLAllocator allocator;
    SingleSimpleArgumentCallable callable(source);
    void* block = allocator.allocate(sizeof(SingleSimpleArgumentFunctionImpl));
    function->impl = block ? new (block) SingleSimpleArgumentFunctionImpl(callable) : 0;
    return function;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_BGSGameScriptFragmentEventHandler

// @f4 0x14130d100
namespace ns_BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char std_Func_impl_vftable_68[];

__int64 GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(__int64, __int64);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate_u_int64_u_int64(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument((__int64)&tmp, (__int64)&arFunctor);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)ScrapHeap_Allocate_u_int64_u_int64(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)std_Func_impl_vftable_68;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_GameScript_SingleActorArgument

// @f4 0x14130d210
namespace ns_BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned char std_Func_impl_vftable_79[];

__int64 GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(__int64, __int64);
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate_u_int64_u_int64(void*, int, int);

struct ZeroSlot {
    volatile int value;
};

struct FunctorTemp {
    __int64 q[2];
};

struct FunctionStorage {
    __int64 q[4];
};

struct ReturnedFunction {
    __int64 p0;
    __int64 p8;
    __int64 p10;
    __int64 p18;
};

ReturnedFunction BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument(FunctorTemp&& arFunctor)
{
    ReturnedFunction result;
    ZeroSlot zero;
    FunctorTemp tmp;
    FunctionStorage storage;

    zero.value = 0;

    __int64 tempAddr = GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument((__int64)&tmp, (__int64)&arFunctor);

    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    unsigned int size = 0x20;
    unsigned int alignment = size - 0x18;
    __int64 impl = (__int64)ScrapHeap_Allocate_u_int64_u_int64(heap, (int)size, (int)alignment);

    if (impl != 0) {
        __int64 vtable = (__int64)std_Func_impl_vftable_79;
        __int64 dest = impl + 8;
        __int64 source = tempAddr;
        *(__int64*)impl = vtable;
        GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(dest, source);
    } else {
        impl = 0;
    }

    __int64 held = *(__int64*)tempAddr;
    if (held != 0) {
        __int64 ref = held + 0x20;
        long count = _InterlockedDecrement((long*)(ref + 8));
        if ((count & 0x3ff) == 0) {
            __int64 vt = *(__int64*)ref;
            ((void (*)(__int64))(*(__int64*)(vt + 8)))(ref);
        }
    }

    if (impl == 0) {
        result.p18 = 0;
        return result;
    }

    if (impl == (__int64)&storage) {
        __int64 vt = *(__int64*)impl;
        __int64 dst = (__int64)&result;
        __int64 src = impl;
        __int64 moved = ((__int64 (*)(__int64, __int64))(*(__int64*)(vt + 8)))(src, dst);
        unsigned int arg2 = 0;
        __int64 arg1 = impl;
        result.p18 = moved;
        __int64 vt2 = *(__int64*)impl;
        ((void (*)(__int64, int))(*(__int64*)(vt2 + 0x20)))(arg1, (int)arg2);
        return result;
    }

    result.p18 = impl;
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_GameScript_SingleObjectRefrHandleArgument

// @f4 0x14130d550
namespace ns_std_Func_class_Do_alloc_lambda_099db766_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_67;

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
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_67), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_099db766_BSTThreadScrapSTLAllocator_void

// @f4 0x14130d6c0
namespace ns_std_Func_class_Do_alloc_lambda_44d85ecd_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_66;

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
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_66), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_44d85ecd_BSTThreadScrapSTLAllocator_void

// @f4 0x14130d760
namespace ns_std_Func_class_Do_alloc_lambda_53c4cd4f_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_73;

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
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_73), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_53c4cd4f_BSTThreadScrapSTLAllocator_void

// @f4 0x14130d830
namespace ns_std_Func_class_Do_alloc_lambda_672a9e28_BSTThreadScrapSTLAllocator_void {
// src: RTTI. std::function<bool (BSScrapArray<BSScript::Variable>&)> taking a lambda (lambda_672a9e28...) with
// BSTThreadScrapSTLAllocator: VS2012 <functional> _Func_class::_Do_alloc, which allocates the
// _Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<Variable>&> from the
// thread scrap heap, constructs it from the lambda and stores it as the function's implementation.

extern const void* std_Func_impl_vftable_74;   // the _Func_impl vtable
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t size, uint32_t alignment);

template <class T>
struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) : state(0) {}
    ~BSTThreadScrapSTLAllocator() {}
    T* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return static_cast<T*>(ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * sizeof(T), 8));
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda672a9e28
{
    void* capture00;
    void* capture08;
};

struct Lambda672a9e28FuncImpl
{
    Lambda672a9e28FuncImpl(const Lambda672a9e28& func,
        const BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>& al = BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl>())
        : vftable(&std_Func_impl_vftable_74), callee(func), allocator(al)
    {
    }

    const void* vftable;
    Lambda672a9e28 callee;
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> allocator;
};

struct ScrapVariableArrayFunction
{
    void _Do_alloc(const Lambda672a9e28& val, BSTThreadScrapSTLAllocator<void> ax);

    void* space[3];                  // small-object storage
    Lambda672a9e28FuncImpl* impl;    // 18
};

void ScrapVariableArrayFunction::_Do_alloc(const Lambda672a9e28& val, BSTThreadScrapSTLAllocator<void> ax)
{
    BSTThreadScrapSTLAllocator<Lambda672a9e28FuncImpl> al = ax;
    Lambda672a9e28FuncImpl* ptr = al.allocate(1);
    impl = ::new (ptr) Lambda672a9e28FuncImpl(val);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_672a9e28_BSTThreadScrapSTLAllocator_void

// @f4 0x14130d8d0
namespace ns_std_Func_class_Do_alloc_lambda_74a5677d_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_70;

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
struct ScriptArrayCallbackImpl_74a5677d {
    explicit ScriptArrayCallbackImpl_74a5677d(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_70), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_74a5677d_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_74a5677d_BSTThreadScrapSTLAllocator_void

// @f4 0x14130d970
namespace ns_std_Func_class_Do_alloc_lambda_79fdf6b8_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_69;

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
struct ScriptArrayCallbackImpl_79fdf6b8 {
    explicit ScriptArrayCallbackImpl_79fdf6b8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_69), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_79fdf6b8_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_79fdf6b8_BSTThreadScrapSTLAllocator_void

// @f4 0x14130da70
namespace ns_std_Func_class_Do_alloc_lambda_eaa26a7c_BSTThreadScrapSTLAllocator_void {
extern const unsigned char std_Func_impl_vftable_72[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, size_t bytes, size_t alignment);

// Callable layout allocated inside the function implementation.  // src: PDB 1.10.155
struct FuncImpl
{
    const void* vftable;
    void* event;
    void* owner;
    unsigned char reserved[8];
};

// Function object holding the implementation pointer at offset 0x18.  // src: PDB 1.10.155
struct FuncClass
{
    unsigned char reserved[0x18];
    FuncImpl* impl;
};

// Two captured pointers of the event-handler lambda.  // src: PDB 1.10.155
struct Callable
{
    void* event;
    void* owner;
};

// Stateless scrap allocator forwarded to the allocation hook.  // src: PDB 1.10.155
struct ThreadScrapAllocator
{
};

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// Allocates the callable in a scrap block and installs it in the function object.  // src: PDB 1.10.155
void std_Func_class_Do_alloc_lambda_eaa26a7c_BSTThreadScrapSTLAllocator_void(FuncClass* self, Callable* value, ThreadScrapAllocator allocator)
{
    FuncClass* p = self;
    Guard guard;
    guard.state = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    FuncImpl* impl = (FuncImpl*)ScrapHeap_Allocate_u_int64_u_int64(heap, sizeof(FuncImpl), __alignof(FuncImpl));
    if (impl != nullptr)
    {
        impl->vftable = std_Func_impl_vftable_72;
        impl->event = value->event;
        impl->owner = value->owner;
        p->impl = impl;
    }
    else
        p->impl = nullptr;
}
}   // namespace ns_std_Func_class_Do_alloc_lambda_eaa26a7c_BSTThreadScrapSTLAllocator_void

// @f4 0x14130dba0
namespace ns_std_Func_class_Do_alloc_BGSGameScriptFragmentEventHandler_2 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_68;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* obj, const void* src);

namespace BSScript {
struct Variable;
}

template <class T>
struct BSScrapArray;

namespace std {
template <class T>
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
}

namespace GameScript {
struct SingleActorArgument {
    void* pArg;
    void* rVM;
};
}

struct FuncStorage {
    void* pad[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dba0
void std_Func_class_Do_alloc_BGSGameScriptFragmentEventHandler_2(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
{
    std::BSTThreadScrapSTLAllocator<void> allocator;
    void* block = allocator.allocate(0x20);
    void* result;
    if (block) {
        result = block;
        *reinterpret_cast<const void**>(block) = &std_Func_impl_vftable_68;
        GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(reinterpret_cast<uint8_t*>(block) + 8, &_Val);
    } else {
        result = 0;
    }
    function->impl = result;
}
}   // namespace ns_std_Func_class_Do_alloc_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130dce0
namespace ns_std_Func_class_Do_alloc_TopicInfoEventArguments_BSTThreadScrapSTLAllocator_void {
// src: RTTI vtable std::_Func_impl<_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_80[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

struct ThreadScrapSTLAllocator_30dce0 {
    ThreadScrapSTLAllocator_30dce0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct ThreadScrapAllocatorCopy_30dce0 {
};

struct RefCountedObject {
    uint8_t pad00[0x28];
    volatile long refCount;
};

struct EventArgumentPointer {
    RefCountedObject* object;
    EventArgumentPointer(const EventArgumentPointer& rhs)
    {
        object = rhs.object;
        RefCountedObject* ref = rhs.object;
        if (ref) {
            _InterlockedIncrement(&ref->refCount);
        }
        object = ref;
    }
};

struct TopicInfoEventArguments {
    EventArgumentPointer argument;
    uint8_t flag08;
    uint8_t pad09[7];
    void* field10;
    TopicInfoEventArguments(const TopicInfoEventArguments& other)
        : argument(other.argument), flag08(other.flag08), field10(other.field10) {}
};

struct TopicInfoEventArgumentsFunctionImpl {
    const void* vtable;
    TopicInfoEventArguments callable;
    ThreadScrapAllocatorCopy_30dce0 allocator;
    explicit TopicInfoEventArgumentsFunctionImpl(const TopicInfoEventArguments& source)
        : vtable(std_Func_impl_vftable_80), callable(source) {}
};

struct ScriptArrayCallbackFunction_30dce0 {
    void* storage[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dce0
void std_Func_class_Do_alloc_TopicInfoEventArguments_BSTThreadScrapSTLAllocator_void(ScriptArrayCallbackFunction_30dce0* function, const TopicInfoEventArguments& source)
{
    ThreadScrapSTLAllocator_30dce0 allocator;
    void* block = allocator.allocate(sizeof(TopicInfoEventArgumentsFunctionImpl));
    function->impl = block ? new (block) TopicInfoEventArgumentsFunctionImpl(source) : 0;
}
}   // namespace ns_std_Func_class_Do_alloc_TopicInfoEventArguments_BSTThreadScrapSTLAllocator_void

// @f4 0x14130dd90
namespace ns_std_Func_class_Reset_alloc_lambda_099db766_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_67;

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
struct ScriptArrayCallbackImpl_099db766 {
    explicit ScriptArrayCallbackImpl_099db766(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_67), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_099db766_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_099db766));
    function->impl = new (block) ScriptArrayCallbackImpl_099db766(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_099db766_BSTThreadScrapSTLAllocator_void

// @f4 0x14130de60
namespace ns_std_Func_class_Reset_alloc_lambda_443487bc_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_71;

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
struct ScriptArrayCallbackImpl_443487bc {
    explicit ScriptArrayCallbackImpl_443487bc(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_71), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_443487bc_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_443487bc));
    function->impl = new (block) ScriptArrayCallbackImpl_443487bc(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_443487bc_BSTThreadScrapSTLAllocator_void

// @f4 0x14130df00
namespace ns_std_Func_class_Reset_alloc_lambda_44d85ecd_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_66;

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
struct ScriptArrayCallbackImpl_44d85ecd {
    explicit ScriptArrayCallbackImpl_44d85ecd(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_66), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_44d85ecd_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_44d85ecd));
    function->impl = new (block) ScriptArrayCallbackImpl_44d85ecd(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_44d85ecd_BSTThreadScrapSTLAllocator_void

// @f4 0x14130dfa0
namespace ns_std_Func_class_Reset_alloc_lambda_53c4cd4f_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_73;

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
struct ScriptArrayCallbackImpl_53c4cd4f {
    explicit ScriptArrayCallbackImpl_53c4cd4f(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_73), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_53c4cd4f_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_53c4cd4f));
    function->impl = new (block) ScriptArrayCallbackImpl_53c4cd4f(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_53c4cd4f_BSTThreadScrapSTLAllocator_void

// @f4 0x14130e070
namespace ns_std_Func_class_Reset_alloc_lambda_672a9e28_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_74;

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
struct ScriptArrayCallbackImpl_672a9e28 {
    explicit ScriptArrayCallbackImpl_672a9e28(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_74), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_672a9e28_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_672a9e28));
    function->impl = new (block) ScriptArrayCallbackImpl_672a9e28(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_672a9e28_BSTThreadScrapSTLAllocator_void

// @f4 0x14130e110
namespace ns_std_Func_class_Reset_alloc_lambda_74a5677d_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_70;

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
struct ScriptArrayCallbackImpl_74a5677d {
    explicit ScriptArrayCallbackImpl_74a5677d(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_70), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_74a5677d_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_74a5677d));
    function->impl = new (block) ScriptArrayCallbackImpl_74a5677d(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_74a5677d_BSTThreadScrapSTLAllocator_void

// @f4 0x14130e1b0
namespace ns_std_Func_class_Reset_alloc_lambda_79fdf6b8_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_69;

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
struct ScriptArrayCallbackImpl_79fdf6b8 {
    explicit ScriptArrayCallbackImpl_79fdf6b8(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_69), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_79fdf6b8_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_79fdf6b8));
    function->impl = new (block) ScriptArrayCallbackImpl_79fdf6b8(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_79fdf6b8_BSTThreadScrapSTLAllocator_void

// @f4 0x14130e2b0
namespace ns_std_Func_class_Reset_alloc_lambda_eaa26a7c_BSTThreadScrapSTLAllocator_void {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_72;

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
struct ScriptArrayCallbackImpl_eaa26a7c {
    explicit ScriptArrayCallbackImpl_eaa26a7c(const ScriptArrayCallbackLambda2& lambda)
        : vtable(&std_Func_impl_vftable_72), capture0(lambda.capture0), capture1(lambda.capture1) {}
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

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_eaa26a7c_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda2* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_eaa26a7c));
    function->impl = new (block) ScriptArrayCallbackImpl_eaa26a7c(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_eaa26a7c_BSTThreadScrapSTLAllocator_void

// @f4 0x14130e3e0
namespace ns_std_Func_class_Reset_alloc_BGSGameScriptFragmentEventHandler_2 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_68;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* obj, const void* src);

namespace BSScript {
struct Variable;
}

template <class T>
struct BSScrapArray;

namespace std {
template <class T>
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
}

namespace GameScript {
struct SingleActorArgument {
    void* pArg;
    void* rVM;
};
}

struct FuncStorage {
    void* pad[3];
    void* impl;
};

// src: PC_PDB_2019 0x14130dba0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<GameScript::SingleAc in the 2019 PC symbols; placeholder name kept (template: std::_Func_class<bool,BSScrapArray<BSScript::Variable> & __ptr64,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::)
void std_Func_class_Reset_alloc_BGSGameScriptFragmentEventHandler_2(FuncStorage* function, GameScript::SingleActorArgument& _Val, std::BSTThreadScrapSTLAllocator<void> _Ax)
{
    std::BSTThreadScrapSTLAllocator<void> allocator;
    void* block = allocator.allocate(0x20);
    void* result;
    if (block) {
        result = block;
        *reinterpret_cast<const void**>(block) = &std_Func_impl_vftable_68;
        GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(reinterpret_cast<uint8_t*>(block) + 8, &_Val);
    } else {
        result = 0;
    }
    function->impl = result;
}
}   // namespace ns_std_Func_class_Reset_alloc_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130e480
namespace ns_std_Func_class_Reset_alloc_BGSGameScriptFragmentEventHandler_3 {
class ScrapHeap {
public:
    void* Allocate(size_t, size_t) throw();
};

class MemoryManager {
public:
    ScrapHeap* GetThreadScrapHeap() throw();
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
// MemoryManager::UpdateInitState  // src: PC_PDB_2019 (name)
void MemoryManager_UpdateInitState(void*, void*) throw();
// The vtable of the callable block this reset allocates.  src: reasoned (.rdata)
extern void* std_Func_impl_vftable_79[];

namespace BSScript {
    class Variable {};
}

template <typename T>
class BSScrapArray {};

template <typename T>
class BSTThreadScrapSTLAllocator {
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef size_t size_type;
    typedef ptrdiff_t difference_type;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    T* allocate(size_t n) throw() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        ScrapHeap* heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
        return (T*)heap->Allocate(n * sizeof(T), 8);
    }
    void deallocate(T* p, size_t) throw() {}

    void construct(T* p, const T& val) throw() {
        new ((void*)p) T(val);
    }
    void destroy(T* p) throw() {
        p->~T();
    }

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
    bool operator==(const BSTThreadScrapSTLAllocator&) const throw() { return true; }
    bool operator!=(const BSTThreadScrapSTLAllocator&) const throw() { return false; }
};

template <>
class BSTThreadScrapSTLAllocator<void> {
public:
    typedef void value_type;
    typedef void* pointer;
    typedef const void* const_pointer;

    BSTThreadScrapSTLAllocator() throw() {}
    template <typename U>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<U>&) throw() {}

    template <typename U>
    struct rebind {
        typedef BSTThreadScrapSTLAllocator<U> other;
    };
};

namespace GameScript {
    class SingleObjectRefrHandleArgument {
    public:
        void* pArg;
        void* rVM;
        SingleObjectRefrHandleArgument(const SingleObjectRefrHandleArgument& other) throw();
        bool operator()(BSScrapArray<BSScript::Variable>&) {
            return false;
        }
    };
}

// The callable block a std::function stores for this functor: its vtable and the copied argument.
// src: PC_PDB_2019 (layout from the constructor)
struct FuncImpl {
    void** vptr;
    GameScript::SingleObjectRefrHandleArgument arg;
    uint8_t pad18[8];

    FuncImpl(const GameScript::SingleObjectRefrHandleArgument& a) : vptr(std_Func_impl_vftable_79), arg(a) {}
};

struct Scratch {
    volatile int value;
};

// src: PC_PDB_2019 0x14130e480
void std_Func_class_Reset_alloc_BGSGameScriptFragmentEventHandler_3(void* self, GameScript::SingleObjectRefrHandleArgument& val, BSTThreadScrapSTLAllocator<void> alloc)
{
    Scratch scratch;
    scratch.value = 0;
    BSTThreadScrapSTLAllocator<FuncImpl> al(alloc);
    FuncImpl* mem = al.allocate(1);
    FuncImpl** pSlot = reinterpret_cast<FuncImpl**>(static_cast<char*>(self) + 0x18);
    if (mem) {
        new (reinterpret_cast<void*>(mem)) FuncImpl(val);
        *pSlot = mem;
    } else {
        *pSlot = 0;
    }
}
}   // namespace ns_std_Func_class_Reset_alloc_BGSGameScriptFragmentEventHandler_3

// @f4 0x14130ea60
namespace ns_BSScrapArray_BSScript_Variable_ctor_void {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSScript_Variable_ctor_void(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSScript_Variable_ctor_void

// @f4 0x14130ea90
namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_void {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_void(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_BSScript_Variable_BSScrapArrayAllocator_ctor_void

// @f4 0x14130f070
namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void* std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130f090
namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2 {
void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* apThis);

void* std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2(void* apThis)
{
	GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleActorArgument_0_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130f0b0
namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler {
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void* std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler

// @f4 0x14130f0d0
namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2 {
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void* apThis);

void* std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2(void* apThis)
{
	GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(apThis);
	return apThis;
}
}   // namespace ns_std_Callable_obj_GameScript_SingleObjectRefrHandleArgument_0_ctor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130f200
namespace ns_BSTThreadScrapFunction_dtor_BGSGameScriptFragmentEventHandler {
void BSTThreadScrapFunction_dtor_BGSGameScriptFragmentEventHandler(std::function<void()>* callback)
{
    callback->~function();
}
}   // namespace ns_BSTThreadScrapFunction_dtor_BGSGameScriptFragmentEventHandler

// @f4 0x14130f470
namespace ns_std_Func_class_dtor_BGSGameScriptFragmentEventHandler {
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
void std_Func_class_dtor_BGSGameScriptFragmentEventHandler(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_BGSGameScriptFragmentEventHandler

// @f4 0x14130f570
namespace ns_std_Func_impl_dtor_BGSGameScriptFragmentEventHandler {
extern const unsigned char std_Func_base_vftable_9[];
extern const unsigned char std_Func_impl_vftable_68[];

// Reference-counted handle base embedded in script argument objects.  // src: PDB 1.10.155
struct BSHandleRefObject
{
    virtual void slot0();
    virtual void DeleteThis();
    unsigned int m_uiRefCount;

    void DecRefHandle()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// Object carrying the handle base at offset 0x20.  // src: PDB 1.10.155 — TESObjectREFR layout
struct ActorObject
{
    unsigned char pad0[0x20];
    BSHandleRefObject handleRef;
};

// std::function implementation holding a single actor argument; the callable
// stores the actor pointer at offset 8.  // src: PDB 1.10.155
struct FuncImplActor
{
    const void* vftable;
    ActorObject* pObject;
};

// Destructor of the std::function wrapper for GameScript::SingleActorArgument.  // src: PDB 1.10.155
void std_Func_impl_dtor_BGSGameScriptFragmentEventHandler(FuncImplActor* self)
{
    self->vftable = std_Func_impl_vftable_68;
    ActorObject* object = self->pObject;
    if (object != nullptr)
        object->handleRef.DecRefHandle();
    self->vftable = std_Func_base_vftable_9;
}
}   // namespace ns_std_Func_impl_dtor_BGSGameScriptFragmentEventHandler

// @f4 0x14130f5c0
namespace ns_std_Func_impl_dtor_BGSGameScriptFragmentEventHandler_2 {
extern "C" void* std_Func_impl_vftable_79;
extern "C" void* std_Func_base_vftable_9;

struct RefCounted {
    void* vtable;
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint8_t* ptr;
};

extern "C" void std_Func_impl_dtor_BGSGameScriptFragmentEventHandler_2(Cls* self)
{
    self->vtable = &std_Func_impl_vftable_79;
    uint8_t* p = self->ptr;
    if (p != nullptr) {
        RefCounted* rc = reinterpret_cast<RefCounted*>(p + 0x20);
        long prev = _InterlockedExchangeAdd(&rc->refCount, -1);
        if ((prev - 1) & 0x3FF) {
        } else {
            void** vt = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(RefCounted*)>(vt[1])(rc);
        }
    }
    self->vtable = &std_Func_base_vftable_9;
}
}   // namespace ns_std_Func_impl_dtor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130f610
namespace ns_std_Func_impl_dtor_BGSGameScriptFragmentEventHandler_3 {
extern void* std_Func_impl_vftable_80[];
extern void* std_Func_base_vftable_9[];

// Shared control block that the holder points into; the reference count sits at offset 8.
struct ControlBlock {
    void* vtable;
    long refCount;
};

// Holds a pointer to a shared control block; the vtable slot is switched to the base table on exit.
struct FunctorHandle {
    void* vtable;
    char* block;
};

// Drops one reference on the control block embedded at block + 0x20. When the new count has its low 10 bits clear,
// the block's slot 1 (destroy) is called.
void std_Func_impl_dtor_BGSGameScriptFragmentEventHandler_3(FunctorHandle* self) {
    self->vtable = std_Func_impl_vftable_80;
    char* block = self->block;
    if (block != nullptr) {
        ControlBlock* control = (ControlBlock*)(block + 0x20);
        if ((_InterlockedDecrement(&control->refCount) & 0x3ff) == 0) {
            ((void (*)(void*))((void**)control->vtable)[1])(control);
        }
    }
    self->vtable = std_Func_base_vftable_9;
}
}   // namespace ns_std_Func_impl_dtor_BGSGameScriptFragmentEventHandler_3

// @f4 0x14130f660
namespace ns_std_function_dtor_BGSGameScriptFragmentEventHandler {
struct RefStub
{
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Release(bool fromOther);
};

struct ObjectStub
{
    void *unk00;
    void *unk08;
    void *unk10;
    RefStub *ref;

    // src: reasoned name - releases the stored reference twice, clearing it after each release.
    void std_function_dtor_BGSGameScriptFragmentEventHandler();
};

void ObjectStub::std_function_dtor_BGSGameScriptFragmentEventHandler()
{
    RefStub *held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }

    held = this->ref;
    if (held != 0) {
        held->Release(held != (RefStub *)this);
        this->ref = 0;
    }
}
}   // namespace ns_std_function_dtor_BGSGameScriptFragmentEventHandler

// @f4 0x14130f740
namespace ns_GameScript_SingleSimpleArgument_unsigned_int_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS_2;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
uint32_t __fastcall BSScript_TypeInfo_GetRawType(const void* var);
void __fastcall BSScript_Variable_Cleanup(void* var);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS_2) { etMemContextS_2 = ctx; }
    ~MemCtx() { etMemContextS_2 = saved; }
};

struct TypeInfo {
    uint64_t raw;
    TypeInfo() {}
    TypeInfo(uint32_t ty) : raw(0) { *reinterpret_cast<uint32_t*>(&raw) = ty; }
};

struct Variable {
    TypeInfo type;
    uint64_t value;
    Variable() {}
    Variable(TypeInfo ty) : type(ty), value(0) {}
    ~Variable() { BSScript_Variable_Cleanup(this); }
    void Swap(Variable& other) {
        TypeInfo ty = type;
        type = other.type;
        other.type = ty;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
};

struct VarArray {
    uint64_t pad;
    Variable* data;
};

struct Src {
    uint32_t f0;
};

// Packs a single native integer field into a Papyrus variable array.
// src: PC_PDB_2019 0x14130f740
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 1);
    {
        uint32_t v0 = src.f0;
        Variable tmp(TypeInfo(3));
        if (BSScript_TypeInfo_GetRawType(&tmp) == 3) {
            tmp.value = v0;
        }
        tmp.Swap(outArr.data[0]);
    }
    return true;
}
}   // namespace ns_GameScript_SingleSimpleArgument_unsigned_int_operator_call

// @f4 0x14130f860
namespace ns_BSTEventSink_TESPackageEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPackageEvent;

// src: RTTI (BSTEventSink<TESPackageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESPackageEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESPackageEvent>::BSTEventSink_TESPackageEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESPackageEvent_scalar_deleting_dtor

// @f4 0x14130f8b0
namespace ns_BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESPerkEntryRunEvent;

// src: RTTI (BSTEventSink<TESPerkEntryRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESPerkEntryRunEvent>::BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESPerkEntryRunEvent_scalar_deleting_dtor

// @f4 0x14130f900
namespace ns_BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESQuestStageEvent;

// src: RTTI (BSTEventSink<TESQuestStageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESQuestStageEvent>::BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESQuestStageEvent_scalar_deleting_dtor

// @f4 0x14130f950
namespace ns_BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESSceneActionEvent;

// src: RTTI (BSTEventSink<TESSceneActionEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESSceneActionEvent>::BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESSceneActionEvent_scalar_deleting_dtor

// @f4 0x14130f9a0
namespace ns_BSTEventSink_TESSceneEvent_scalar_deleting_dtor {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int*);
void MemoryManager_Deallocate(MemoryManager*, void*, int);
struct TESSceneEvent;
template <class T> struct BSTEventSink { virtual ~BSTEventSink(); };
extern void* BSTEventSink_TESSceneEvent_vftable[];
struct SceneSink { void* vtable; };
SceneSink* BSTEventSink_TESSceneEvent_scalar_deleting_dtor(SceneSink* sink, unsigned char flags) {
    sink->vtable = BSTEventSink_TESSceneEvent_vftable;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, sink, 0);
    }
    return sink;
}
}   // namespace ns_BSTEventSink_TESSceneEvent_scalar_deleting_dtor

// @f4 0x14130f9f0
namespace ns_BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESScenePhaseEvent;

// src: RTTI (BSTEventSink<TESScenePhaseEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESScenePhaseEvent>::BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESScenePhaseEvent_scalar_deleting_dtor

// @f4 0x14130fa40
namespace ns_BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESTopicInfoEvent;

// src: RTTI (BSTEventSink<TESTopicInfoEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESTopicInfoEvent>::BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESTopicInfoEvent_scalar_deleting_dtor

// @f4 0x14130fa90
namespace ns_BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TerminalMenuItemRunEvent;

// src: RTTI (BSTEventSink<TerminalMenuItemRunEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TerminalMenuItemRunEvent>::BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TerminalMenuItemRunEvent_scalar_deleting_dtor

// @f4 0x14130fae0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler {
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

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler(uint32_t flags)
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler

// @f4 0x14130fb30
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_5[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_2(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_5;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_2

// @f4 0x14130fb80
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_3 {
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

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_3(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_3

// @f4 0x14130fbd0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_4 {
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

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_4(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_4

// @f4 0x14130fc20
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_5 {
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

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_5(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_5

// @f4 0x14130fc70
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_6 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const std_Func_base_vftable_5[];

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

    EventSink* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_6(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink* EventSink::std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_6(uint32_t flags)
{
    vftable = std_Func_base_vftable_5;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_6

// @f4 0x14130fcc0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_7 {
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

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_7(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_7

// @f4 0x14130fd10
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_8 {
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

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_8(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_8

// @f4 0x14130fd60
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_9 {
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

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_9(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_9

// @f4 0x14130fdb0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_10 {
struct StringCallback
{
    const void* vtable;
};

struct MemoryManager;
extern const char std_Func_base_vftable_5;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

StringCallback* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_10(StringCallback* callback, uint32_t flags)
{
    callback->vtable = &std_Func_base_vftable_5;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, callback, false);
    }
    return callback;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_10

// @f4 0x14130fe00
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_11 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_5[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_11(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_5;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_11

// @f4 0x14130fe50
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_12 {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern const void* const std_Func_base_vftable_9[];

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct ScriptArgumentCallable
{
    const void* dispatch;

    ScriptArgumentCallable* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_12(uint8_t deleteFlags);
};

ScriptArgumentCallable* ScriptArgumentCallable::std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_12(uint8_t deleteFlags)
{
    dispatch = std_Func_base_vftable_9;
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_12

// @f4 0x14130fea0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_13 {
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

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_13(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_13

// @f4 0x14130fef0
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_14 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_9[];
extern unsigned char std_Func_impl_vftable_68[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_14(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_68;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = std_Func_base_vftable_9;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_14

// @f4 0x14130ff80
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_15 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_9[];
extern unsigned char std_Func_impl_vftable_79[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_15(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_79;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = std_Func_base_vftable_9;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_15

// @f4 0x141310010
namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_16 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char std_Func_base_vftable_9[];
extern unsigned char std_Func_impl_vftable_80[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_16(Object* apArg1, int apArg2)
{
    apArg1->m0 = std_Func_impl_vftable_80;
    if (apArg1->m8 != 0)
    {
        Object3* sub = (Object3*)&apArg1->m8->m20;
        long result = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result - 1) & 0x3ff) == 0)
        {
            sub->vf1(apArg2);
        }
    }
    apArg1->m0 = std_Func_base_vftable_9;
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
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BGSGameScriptFragmentEventHandler_16

// @f4 0x1413100a0
namespace ns_GameScript_FragmentEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_FragmentEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_FragmentEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_FragmentEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_FragmentEventHandler_scalar_deleting_dtor

// @f4 0x141310100
namespace ns_BSScript_TypeTraits_unsigned_int_CreateVarFromValue {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

int BSScript_TypeInfo_GetRawType(void*, int);

void* BSScript_TypeTraits_unsigned_int_CreateVarFromValue(Object* apArg1, int apArg2)
{
    void* tmp;
    tmp = 0;
    (*(int*)&tmp) = 3;
    apArg1->m0 = tmp;
    (&apArg1->m8)[0] = 0;
    if (BSScript_TypeInfo_GetRawType(apArg1, apArg2) == 3)
    {
        apArg1->m8 = (void*)(unsigned __int64)(unsigned int)apArg2;
    }
    return apArg1;
}
}   // namespace ns_BSScript_TypeTraits_unsigned_int_CreateVarFromValue

// @f4 0x141310150
namespace ns_BSScript_TypeTraits_BGSRefAlias_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSRefAlias(void* apThis);

void* BSScript_TypeTraits_BGSRefAlias_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSRefAlias(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSRefAlias_CreateVarFromValue

// @f4 0x141310170
namespace ns_BSScript_TypeTraits_TESPackage_CreateVarFromValue_BGSGameScriptFragmentEventHandler {
void BSScript_Internal_CreateVarFromValue_TESPackage_BGSGameScriptFragmentEventHandler(void* apThis);

void* BSScript_TypeTraits_TESPackage_CreateVarFromValue_BGSGameScriptFragmentEventHandler(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_TESPackage_BGSGameScriptFragmentEventHandler(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_TESPackage_CreateVarFromValue_BGSGameScriptFragmentEventHandler

// @f4 0x1413101d0
namespace ns_BSScript_TypeTraits_BGSRefAlias_QTypeInfo {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_BGSRefAlias_QTypeInfo(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 161, &p)) {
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
}   // namespace ns_BSScript_TypeTraits_BGSRefAlias_QTypeInfo

// @f4 0x141310250
namespace ns_BSScript_TypeTraits_TESPackage_QTypeInfo_BGSGameScriptFragmentEventHandler {
extern "C" uint64_t* BSScript_TypeInfo_ctor_BSScriptTypeInfo(uint64_t* out, void** smartptr, uint32_t zero);

uint64_t* BSScript_TypeTraits_TESPackage_QTypeInfo_BGSGameScriptFragmentEventHandler(uint64_t* out, void* obj)
{
    typedef uint8_t (*VFn)(void*, uint32_t, void**);
    void* p = nullptr;
    uint64_t tmp1;
    uint64_t tmp2;
    uint64_t* src;
    if ((*reinterpret_cast<VFn**>(obj))[72 / 8](obj, 82, &p)) {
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
}   // namespace ns_BSScript_TypeTraits_TESPackage_QTypeInfo_BGSGameScriptFragmentEventHandler

// @f4 0x1413102d0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler {
// vtable of std::_Func_impl<_Callable_obj<lambda_099db766...>, BSTThreadScrapSTLAllocator<void>, bool,
// BSScrapArray<BSScript::Variable>&>
extern const void* const std_Func_impl_vftable_67;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_099db766_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_67;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler

// @f4 0x141310350
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_78;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_10a9a02b0a42abae558918086ec73866>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_10a9a02b_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_78;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_2

// @f4 0x1413103d0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_71;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_443487bc_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_71;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_3

// @f4 0x141310450
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_66;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_44d85ecd_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_66;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_4

// @f4 0x1413104d0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_73;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_53c4cd4f_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_73;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_5

// @f4 0x141310550
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_6 {
class HeapManager;
class ScrapHeap;

extern HeapManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern const void* std_Func_impl_vftable_76[];

void MemoryManager_UpdateInitState(HeapManager* manager, int* state);
ScrapHeap* MemoryManager_GetThreadScrapHeap(HeapManager* manager);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, size_t alignment);

// std::_Func_impl<_Callable_obj<lambda>, BSTThreadScrapSTLAllocator<void>, void, BSFixedString&>, written out
// as a stand-in. src: RTTI

// _Func_base: only the vtable pointer.
struct FuncBase {
    const void* const* vtable;
    FuncBase(const void* const* table) : vtable(table) {}
};

// _Callable_obj of a lambda with one 8-byte capture.
struct LambdaCallable {
    const void* capture;
    LambdaCallable(const LambdaCallable& other) : capture(other.capture) {}
};

// BSTThreadScrapSTLAllocator rebound to the 0x18-byte _Func_impl: stateless, allocates from the thread's scrap heap.
// Its user-declared destructor gives the default-argument temporary in the copy an unwind state.
struct ScrapAllocator {
    ScrapAllocator() {}
    ScrapAllocator(const ScrapAllocator&) {}
    ~ScrapAllocator() {}

    void* allocate(size_t count)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), count * 0x18, 8);
    }
};

struct LambdaFuncImpl : FuncBase {
    LambdaCallable callee;
    ScrapAllocator allocator;

    LambdaFuncImpl(const LambdaCallable& value, const ScrapAllocator& alloc = ScrapAllocator())
        : FuncBase(std_Func_impl_vftable_76), callee(value), allocator(alloc)
    {
    }

    LambdaFuncImpl* std_Func_impl_Copy_BGSGameScriptFragmentEventHandler(void* where);
};

// _Copy: clones the callable into where, or into a new scrap-heap block when where is null.
LambdaFuncImpl* LambdaFuncImpl::std_Func_impl_Copy_BGSGameScriptFragmentEventHandler(void* where)
{
    if (where == 0)
        where = allocator.allocate(1);
    ::new (where) LambdaFuncImpl(callee);
    return static_cast<LambdaFuncImpl*>(where);
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_6

// @f4 0x1413105d0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_74;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_672a9e28_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_74;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_7

// @f4 0x141310650
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_70;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_74a5677d_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_70;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_8

// @f4 0x1413106d0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_9 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_69;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_79fdf6b8_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_69;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_9

// @f4 0x141310750
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_10 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_81;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_81;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_10

// @f4 0x1413107d0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_11 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_75;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c72710460c20a20e886a07d860aed384>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_c7271046_Copy(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_75;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_11

// @f4 0x141310850
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_12 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_72;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eaa26a7c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_72;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_12

// @f4 0x1413108d0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_13 {
class ScrapHeap;
class MemoryManager { public: ScrapHeap* GetThreadScrapHeap(); };
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* apHeap, unsigned int auiSize, unsigned int auiAlign);
extern void* std_Func_impl_vftable_77[];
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
	void* f8;
	Lambda(const Lambda& o) : f0(o.f0), f8(o.f8) {}
};
struct FuncImpl
{
	void** vptr;
	Lambda kCallable;
	Allocator kAlloc;
	FuncImpl(const Lambda& a, const Allocator&) : vptr(std_Func_impl_vftable_77), kCallable(a) {}
};

void* std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_2(FuncImpl* apThis, void* apWhere)
{
	if (!apWhere)
		apWhere = ScrapHeap_Allocate_u_int64_u_int64(Heap(), sizeof(FuncImpl), 8);
	new (apWhere) FuncImpl(apThis->kCallable, Allocator());
	return apWhere;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_13

// @f4 0x141310950
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_14 {
// The function-object implementation being copied: a vtable followed by the
// captured argument.  src: RTTI
struct FuncImpl {
    void* vtable;     // 0x00
    uint8_t pad08[0x18];
};

// The vtable of the copied implementation.  src: RTTI
extern "C" char std_Func_impl_vftable_68[];

// The memory manager's one-time construction flag.  src: reasoned name
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

// The engine memory manager singleton.  src: reasoned name
extern "C" char MemoryManager_Instance_cbuffer[];

// Builds the memory manager on first use.  src: traced callee
extern "C" void MemoryManager_UpdateInitState(void* manager, void* once);

// Returns the per-thread scrap heap of the memory manager.  src: traced callee
extern "C" void* MemoryManager_GetThreadScrapHeap(void* manager);

// Allocates a block from the scrap heap.  src: traced callee
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* heap, uint32_t size, uint32_t align);

// Copies the captured argument into the destination.  src: traced callee
extern "C" void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* dest, void* source);

// A marker slot reserved on the stack for the copy.  src: reasoned name
struct ScrapMarker {
    volatile long value;  // 0x00
};

// Copies the function object into the given storage, allocating it first when
// no storage is supplied.  src: RTTI
FuncImpl* std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_3(FuncImpl* source, FuncImpl* where)
{
    ScrapMarker marker;
    marker.value = 0;
    FuncImpl* dest = where;
    if (dest == NULL) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

        void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
        dest = (FuncImpl*)ScrapHeap_Allocate_u_int64_u_int64(heap, 0x20, 8);
    }

    if (dest != NULL) {
        dest->vtable = std_Func_impl_vftable_68;
        GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(&dest->pad08, &source->pad08);
    }

    return dest;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_14

// @f4 0x1413109e0
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_15 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_79[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate_u_int64_u_int64(void*, int, int);
void GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument(void*, void*);

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_4(void* src, void* mem)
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
        mem = ScrapHeap_Allocate_u_int64_u_int64(heap, 0x20, 8);
    }
    if (mem != nullptr)
    {
        ((void**)mem)[0] = (void*)std_Func_impl_vftable_79;
        GameScript_SingleObjectRefrHandleArgument_ctor_GameScript_SingleObjectRefrHandleArgument((uint8_t*)mem + 8, (uint8_t*)src + 8);
    }
    return mem;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_15

// @f4 0x141310a70
namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_16 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern char std_Func_impl_vftable_80[];
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate_u_int64_u_int64(void*, int, int);

struct Ref {
    uint8_t pad0[0x28];
    uint32_t count;
};

struct Entry {
    void* vtable;
    Ref* ref;
    uint8_t flag;
    uint8_t pad11[0x7];
    uint64_t extra;
};

struct Scratch {
    volatile int value;
};

void* std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_5(Entry* src, void* mem)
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
        mem = ScrapHeap_Allocate_u_int64_u_int64(heap, 0x28, 8);
    }
    Entry* dst = (Entry*)mem;
    if (dst != nullptr)
    {
        dst->vtable = (void*)std_Func_impl_vftable_80;
        dst->ref = src->ref;
        Ref* r = src->ref;
        if (r != nullptr)
        {
            _InterlockedIncrement((long*)&r->count);
        }
        dst->ref = r;
        dst->flag = src->flag;
        dst->extra = src->extra;
    }
    return dst;
}
}   // namespace ns_std_Func_impl_Copy_BGSGameScriptFragmentEventHandler_16

// @f4 0x141310b10
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_099db766...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda099db766FuncImpl
{
    virtual Lambda099db766FuncImpl* _Copy(void* where) = 0;
    virtual Lambda099db766FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda099db766FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda099db766FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler

// @f4 0x141310b70
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_2 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_10a9a02b...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda10a9a02bFuncImpl
{
    virtual Lambda10a9a02bFuncImpl* _Copy(void* where) = 0;
    virtual Lambda10a9a02bFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda10a9a02bFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda10a9a02bFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_2

// @f4 0x141310bd0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_3 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_443487bc...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda443487bcFuncImpl
{
    virtual Lambda443487bcFuncImpl* _Copy(void* where) = 0;
    virtual Lambda443487bcFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda443487bcFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda443487bcFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_3

// @f4 0x141310c30
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_4 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_44d85ecd...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda44d85ecdFuncImpl
{
    virtual Lambda44d85ecdFuncImpl* _Copy(void* where) = 0;
    virtual Lambda44d85ecdFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda44d85ecdFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda44d85ecdFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_4

// @f4 0x141310c90
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_5 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_53c4cd4f...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda53c4cd4fFuncImpl
{
    virtual Lambda53c4cd4fFuncImpl* _Copy(void* where) = 0;
    virtual Lambda53c4cd4fFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda53c4cd4fFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda53c4cd4fFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_5

// @f4 0x141310cf0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_6 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_5b7ab3e5...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda5b7ab3e5FuncImpl
{
    virtual Lambda5b7ab3e5FuncImpl* _Copy(void* where) = 0;
    virtual Lambda5b7ab3e5FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda5b7ab3e5FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda5b7ab3e5FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_6

// @f4 0x141310d50
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_7 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_672a9e28...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda672a9e28FuncImpl
{
    virtual Lambda672a9e28FuncImpl* _Copy(void* where) = 0;
    virtual Lambda672a9e28FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda672a9e28FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda672a9e28FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_7

// @f4 0x141310db0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_8 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_74a5677d...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda74a5677dFuncImpl
{
    virtual Lambda74a5677dFuncImpl* _Copy(void* where) = 0;
    virtual Lambda74a5677dFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda74a5677dFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda74a5677dFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_8

// @f4 0x141310e10
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_9 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_79fdf6b8...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda79fdf6b8FuncImpl
{
    virtual Lambda79fdf6b8FuncImpl* _Copy(void* where) = 0;
    virtual Lambda79fdf6b8FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda79fdf6b8FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda79fdf6b8FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_9

// @f4 0x141310e70
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_10 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_837b3483...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda837b3483FuncImpl
{
    virtual Lambda837b3483FuncImpl* _Copy(void* where) = 0;
    virtual Lambda837b3483FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda837b3483FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda837b3483FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_10

// @f4 0x141310ed0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_11 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_c7271046...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdac7271046FuncImpl
{
    virtual Lambdac7271046FuncImpl* _Copy(void* where) = 0;
    virtual Lambdac7271046FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdac7271046FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdac7271046FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_11

// @f4 0x141310f30
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_12 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_eaa26a7c...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaeaa26a7cFuncImpl
{
    virtual Lambdaeaa26a7cFuncImpl* _Copy(void* where) = 0;
    virtual Lambdaeaa26a7cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaeaa26a7cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaeaa26a7cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_12

// @f4 0x141310f90
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_13 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<GameScript::SingleSimpleArgument<unsigned int>, 0>,
// BSTThreadScrapSTLAllocator<void>, bool, BSScrapArray<BSScript::Variable>&>, virtual slot 4: _Delete_this
// (VS2012 <functional>: destroy through the virtual destructor, then hand the block back to the thread scrap heap).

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

struct SingleSimpleArgumentFuncImpl
{
    virtual SingleSimpleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleSimpleArgumentFuncImpl* _Move(void* where) = 0;
    virtual bool _Do_call(void* array) = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleSimpleArgumentFuncImpl() {}

    unsigned int argument;   // the wrapped SingleSimpleArgument<unsigned int>
    BSTThreadScrapSTLAllocator allocator;
};

void SingleSimpleArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_13

// @f4 0x141310ff0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_14 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SingleActorArgument>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SingleActorArgumentFuncImpl
{
    virtual SingleActorArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleActorArgumentFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleActorArgumentFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SingleActorArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_14

// @f4 0x141311050
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_15 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<SingleObjectRefrHandleArgument>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct SingleObjectRefrHandleArgumentFuncImpl
{
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Copy(void* where) = 0;
    virtual SingleObjectRefrHandleArgumentFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~SingleObjectRefrHandleArgumentFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void SingleObjectRefrHandleArgumentFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_15

// @f4 0x1413110b0
namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_16 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<TopicInfoEventArguments>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct TopicInfoEventArgumentsFuncImpl
{
    virtual TopicInfoEventArgumentsFuncImpl* _Copy(void* where) = 0;
    virtual TopicInfoEventArgumentsFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~TopicInfoEventArgumentsFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void TopicInfoEventArgumentsFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BGSGameScriptFragmentEventHandler_16

// @f4 0x141311110
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler {
extern "C" void BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd(void* rcx, void* rdx, void* r8);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler(void* rcx, void* rdx, void* r8) {
    void* r8_val = rdx;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    BuildFragmentEventArgs_lambda_17fdcae3_lambda_44d85ecd(rcx_val, rdx_val, r8_val);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler

// @f4 0x141311120
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_2 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_10a9a02b_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_2(Object* apArg1)
{
    lambda_10a9a02b_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311130
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_3 {
// src: PDB 1.10.155
// std::_Func_impl<std::_Callable_obj<<lambda_443487bcb1670fdeccb22dd4dfbf70cd>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Do_call

bool BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d(void *arg0, void *arg1, void *arg2);

struct FuncImplStorage {
	void *unk0;
	void *infoArgs;
	void *fragmentArgs;
};

bool std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_3(FuncImplStorage *func, void *args) {
	return BuildFragmentEventArgs_lambda_cd67d977_lambda_74a5677d(func->infoArgs, func->fragmentArgs, args);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_3

// @f4 0x141311140
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_4 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_44d85ecd_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_4(Object* apArg1)
{
    lambda_44d85ecd_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_4

// @f4 0x141311150
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_5 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_53c4cd4f_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_5(Object* apArg1)
{
    lambda_53c4cd4f_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_5

// @f4 0x141311160
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_6 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_5b7ab3e5_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_6(Object* apArg1)
{
    lambda_5b7ab3e5_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_6

// @f4 0x141311170
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_7 {
extern "C" void BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f(void* rcx, void* rdx, void* r8);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_7(void* rcx, void* rdx, void* r8) {
    void* r8_val = rdx;
    void* rdx_val = *(void**)((uint8_t*)rcx + 0x10);
    void* rcx_val = *(void**)((uint8_t*)rcx + 0x8);

    BuildFragmentEventArgs_lambda_2389b5b4_lambda_53c4cd4f(rcx_val, rdx_val, r8_val);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_7

// @f4 0x141311180
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_8 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_74a5677d_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_8(Object* apArg1)
{
    lambda_74a5677d_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_8

// @f4 0x141311190
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_9 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_79fdf6b8_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_9(Object* apArg1)
{
    lambda_79fdf6b8_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_9

// @f4 0x1413111a0
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_10 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_837b3483_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_10(Object* apArg1)
{
    lambda_837b3483_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_10

// @f4 0x1413111b0
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_11 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_c7271046_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_11(Object* apArg1)
{
    lambda_c7271046_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_11

// @f4 0x1413111c0
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_12 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_eaa26a7c_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_12(Object* apArg1)
{
    lambda_eaa26a7c_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_12

// @f4 0x1413111d0
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_13 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleSimpleArgument_unsigned_int_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_13(Object* apArg1)
{
    GameScript_SingleSimpleArgument_unsigned_int_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_13

// @f4 0x1413111e0
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_14 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleActorArgument_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_14(Object* apArg1)
{
    GameScript_SingleActorArgument_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_14

// @f4 0x1413111f0
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_15 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void GameScript_SingleObjectRefrHandleArgument_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_15(Object* apArg1)
{
    GameScript_SingleObjectRefrHandleArgument_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_15

// @f4 0x141311200
namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_16 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void TopicInfoEventArguments_operator_call(void*);

void std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_16(Object* apArg1)
{
    TopicInfoEventArguments_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BGSGameScriptFragmentEventHandler_16

// @f4 0x141311210
namespace ns_std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311220
namespace ns_std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_099db766_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311230
namespace ns_std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311240
namespace ns_std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_10a9a02b_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311250
namespace ns_std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311260
namespace ns_std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_443487bc_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311270
namespace ns_std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311280
namespace ns_std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_44d85ecd_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311290
namespace ns_std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x1413112a0
namespace ns_std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_53c4cd4f_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x1413112b0
namespace ns_std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x1413112c0
namespace ns_std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_5b7ab3e5_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x1413112d0
namespace ns_std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x1413112e0
namespace ns_std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_672a9e28_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x1413112f0
namespace ns_std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311300
namespace ns_std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_74a5677d_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311310
namespace ns_std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311320
namespace ns_std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_79fdf6b8_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311330
namespace ns_std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311340
namespace ns_std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_837b3483_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311350
namespace ns_std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311360
namespace ns_std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_c7271046_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311370
namespace ns_std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311380
namespace ns_std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_lambda_eaa26a7c_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311390
namespace ns_std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x1413113a0
namespace ns_std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_GameScript_SingleSimpleArgument_unsigned_int_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x1413113b0
namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x1413113c0
namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_GameScript_SingleActorArgument_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x1413113d0
namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x1413113e0
namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_GameScript_SingleObjectRefrHandleArgument_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x1413113f0
namespace ns_std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler {
void* std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311400
namespace ns_std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler_2 {
void* std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler_2(void* value)
{
    return value;
}
}   // namespace ns_std_Callable_base_TopicInfoEventArguments_0_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311410
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler

// @f4 0x141311420
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_2 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311430
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_3 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_3

// @f4 0x141311440
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_4 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_4(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_4

// @f4 0x141311450
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_5 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_5(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_5

// @f4 0x141311460
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_6 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_6

// @f4 0x141311470
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_7 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_7

// @f4 0x141311480
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_8 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_8(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_8

// @f4 0x141311490
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_9 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_9(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_9

// @f4 0x1413114a0
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_10 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_10(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_10

// @f4 0x1413114b0
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_11 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_11(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_11

// @f4 0x1413114c0
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_12 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_12(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_12

// @f4 0x1413114d0
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_13 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_13(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_13

// @f4 0x1413114e0
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_14 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_14(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_14

// @f4 0x1413114f0
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_15 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_15(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_15

// @f4 0x141311500
namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_16 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BGSGameScriptFragmentEventHandler_16(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BGSGameScriptFragmentEventHandler_16

// @f4 0x141311510
namespace ns_std_Func_class_Local_BGSGameScriptFragmentEventHandler {
class NiPointer {
public:
    bool std_Func_class_Local_BGSGameScriptFragmentEventHandler();

    void* vtable;
    uint8_t pad8[0x10];
    void* pointer;
};

bool NiPointer::std_Func_class_Local_BGSGameScriptFragmentEventHandler()
{
    return pointer == this;
}
}   // namespace ns_std_Func_class_Local_BGSGameScriptFragmentEventHandler

// @f4 0x141311520
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_67;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_099db76688b3e7d9a1ba0689b7c86b3f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_099db766_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_67;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler

// @f4 0x1413115a0
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_2 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_78;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_10a9a02b0a42abae558918086ec73866>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_10a9a02b_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_78;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311620
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_3 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_71;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_443487bcb1670fdeccb22dd4dfbf70cd>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_443487bc_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_71;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_3

// @f4 0x1413116a0
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_4 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_66;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_44d85ecd6175de7e9a3f9e6d25689f33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_44d85ecd_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_66;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_4

// @f4 0x141311720
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_5 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_73;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_53c4cd4f81ad9e0ce88b1946a0041bb4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_53c4cd4f_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_73;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_5

// @f4 0x1413117a0
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_6 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_76;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_5b7ab3e59f7cb440b252086626e4a60d>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_5b7ab3e5_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_76;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_6

// @f4 0x141311820
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_7 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_74;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_672a9e28d3924c6c989b92853963f20f>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_672a9e28_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_74;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_7

// @f4 0x1413118a0
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_8 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_70;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_74a5677d8445429941d2931>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_74a5677d_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_70;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_8

// @f4 0x141311920
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_9 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_69;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_79fdf6b8350d099fe950940aa51b4afc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_79fdf6b8_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_69;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_9

// @f4 0x1413119a0
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_10 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_81;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_837b3483dbbb15d73d817d68e2c44104>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_837b3483_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_81;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_10

// @f4 0x141311a20
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_11 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_75;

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

// The stored function object: the vtable followed by the lambda's one capture.
struct ScriptArrayCallbackImpl1 {
    const void* vtable;
    void* capture0;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_c72710460c20a20e886a07d860aed384>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl1* ThreadScrapFunction_c7271046_Move(const ScriptArrayCallbackImpl1* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl1* copy = static_cast<ScriptArrayCallbackImpl1*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl1*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl1)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_75;
        copy->capture0 = impl->capture0;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_11

// @f4 0x141311aa0
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_12 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_72;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_eaa26a7cf0e1aafa2e7090d8055fcbbc>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_eaa26a7c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_72;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_12

// @f4 0x141311ba0
namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_14 {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern const void* const std_Func_impl_vftable_68;

extern "C" void MemoryManager_UpdateInitState(void* pool, int* initState);
extern "C" void* MemoryManager_GetThreadScrapHeap(void* pool);
extern "C" void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);
extern "C" void GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(void* destination, const void* source);

struct ThreadScrapSTLAllocator_311ba0 {
    ThreadScrapSTLAllocator_311ba0() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

struct SingleActorArgument {
    uint64_t actorHandle;
};

struct SingleActorArgumentFuncImpl {
    const void* vtable;
    SingleActorArgument callable;
    ThreadScrapSTLAllocator_311ba0 allocator;
    uint64_t pad28;
};

// src: PC_PDB_2019 0x141311ba0
SingleActorArgumentFuncImpl* std_Func_impl_Move_BGSGameScriptFragmentEventHandler_2(SingleActorArgumentFuncImpl* self, void* _Where)
{
    ThreadScrapSTLAllocator_311ba0 allocator;
    SingleActorArgumentFuncImpl* result = static_cast<SingleActorArgumentFuncImpl*>(_Where);
    if (!result) {
        result = static_cast<SingleActorArgumentFuncImpl*>(allocator.allocate(sizeof(SingleActorArgumentFuncImpl)));
    }
    if (result) {
        result->vtable = &std_Func_impl_vftable_68;
        GameScript_SingleActorArgument_ctor_GameScript_SingleActorArgument(&result->callable, &self->callable);
    }
    return result;
}
}   // namespace ns_std_Func_impl_Move_BGSGameScriptFragmentEventHandler_14

// @f4 0x141311d90
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler {
// src: reasoned name

extern unsigned char lambda_099db766_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler()
{
    return lambda_099db766_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler

// @f4 0x141311da0
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_2 {
// src: reasoned name

extern unsigned char lambda_10a9a02b_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_2()
{
    return lambda_10a9a02b_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311db0
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_3 {
// src: reasoned name

extern unsigned char lambda_443487bc_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_3()
{
    return lambda_443487bc_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_3

// @f4 0x141311dc0
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_4 {
// src: reasoned name

extern unsigned char lambda_44d85ecd_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_4()
{
    return lambda_44d85ecd_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_4

// @f4 0x141311dd0
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_5 {
// src: reasoned name

extern unsigned char lambda_53c4cd4f_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_5()
{
    return lambda_53c4cd4f_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_5

// @f4 0x141311de0
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_6 {
// src: reasoned name

extern unsigned char lambda_5b7ab3e5_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_6()
{
    return lambda_5b7ab3e5_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_6

// @f4 0x141311df0
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_7 {
// src: reasoned name

extern unsigned char lambda_672a9e28_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_7()
{
    return lambda_672a9e28_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_7

// @f4 0x141311e00
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_8 {
// src: reasoned name

extern unsigned char lambda_74a5677d_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_8()
{
    return lambda_74a5677d_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_8

// @f4 0x141311e10
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_9 {
// src: reasoned name

extern unsigned char lambda_79fdf6b8_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_9()
{
    return lambda_79fdf6b8_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_9

// @f4 0x141311e20
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_10 {
// src: reasoned name

extern unsigned char lambda_837b3483_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_10()
{
    return lambda_837b3483_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_10

// @f4 0x141311e30
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_11 {
// src: reasoned name

extern unsigned char lambda_c7271046_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_11()
{
    return lambda_c7271046_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_11

// @f4 0x141311e40
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_12 {
// src: reasoned name

extern unsigned char lambda_eaa26a7c_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_12()
{
    return lambda_eaa26a7c_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_12

// @f4 0x141311e50
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_13 {
// src: reasoned name

extern unsigned char GameScript_SingleSimpleArgument_unsigned_int_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_13()
{
    return GameScript_SingleSimpleArgument_unsigned_int_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_13

// @f4 0x141311e60
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_14 {
// src: reasoned name

extern unsigned char GameScript_SingleActorArgument_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_14()
{
    return GameScript_SingleActorArgument_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_14

// @f4 0x141311e70
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_15 {
// src: reasoned name

extern unsigned char GameScript_SingleObjectRefrHandleArgument_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_15()
{
    return GameScript_SingleObjectRefrHandleArgument_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_15

// @f4 0x141311e80
namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_16 {
// src: reasoned name

extern unsigned char TopicInfoEventArguments_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_16()
{
    return TopicInfoEventArguments_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BGSGameScriptFragmentEventHandler_16

// @f4 0x141311e90
namespace ns_std_Func_class_Tidy_BGSGameScriptFragmentEventHandler {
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
void std_Func_class_Tidy_BGSGameScriptFragmentEventHandler(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_Tidy_BGSGameScriptFragmentEventHandler

// @f4 0x141311ec0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler

// @f4 0x141311f10
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_2

// @f4 0x141311f60
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_3(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_3

// @f4 0x141311fb0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_4(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_4

// @f4 0x141312000
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_5(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_5

// @f4 0x141312050
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_6(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_6

// @f4 0x1413120a0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_7(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_7

// @f4 0x1413120f0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_8(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_8

// @f4 0x141312140
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_9(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_9

// @f4 0x141312190
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_10(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_10

// @f4 0x1413121e0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_11(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 24;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_11

// @f4 0x141312230
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_12 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_12(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_12

// @f4 0x141312280
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_13 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_13(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_13

// @f4 0x1413122d0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_14 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_14(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_14

// @f4 0x141312320
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_15 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_15(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_15

// @f4 0x141312370
namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_16 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_16(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 40;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BGSGameScriptFragmentEventHandler_16

// @f4 0x1413123c0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler

// @f4 0x141312410
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_2 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_2(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_2

// @f4 0x141312460
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_3 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_3(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_3

// @f4 0x1413124b0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_4 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_4(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_4

// @f4 0x141312500
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_5 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_5(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_5

// @f4 0x141312550
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_6 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_6(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_6

// @f4 0x1413125a0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_7 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_7(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_7

// @f4 0x1413125f0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_8 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_8(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_8

// @f4 0x141312640
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_9 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_9(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_9

// @f4 0x141312690
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_10 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_10(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_10

// @f4 0x1413126e0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_11 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_11(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_11

// @f4 0x141312730
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_12 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_12(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_12

// @f4 0x141312780
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_13 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_13(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_13

// @f4 0x1413127d0
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_14 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_14(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_14

// @f4 0x141312820
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_15 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_15(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_15

// @f4 0x141312870
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_16 {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_16(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BGSGameScriptFragmentEventHandler_16

// @f4 0x142ad2df0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e20
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptFragmentEventHandler {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptFragmentEventHandler()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e30
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e40
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2

// @f4 0x142ad2e50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3

// @f4 0x142ad2e60
namespace ns_init_DEG_15_BGSGameScriptFragmentEventHandler {
extern float DEG_1_BGSGameScriptFragmentEventHandler;
extern float DEG_15_BGSGameScriptFragmentEventHandler;

// Derives one global setting from another at startup.
void init_DEG_15_BGSGameScriptFragmentEventHandler()
{
    DEG_15_BGSGameScriptFragmentEventHandler = DEG_1_BGSGameScriptFragmentEventHandler * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2e80
namespace ns_init_DEG_1_BGSGameScriptFragmentEventHandler {
extern float DEG_TO_RAD_BGSGameScriptFragmentEventHandler;
extern float DEG_1_BGSGameScriptFragmentEventHandler;

void init_DEG_1_BGSGameScriptFragmentEventHandler()
{
    DEG_1_BGSGameScriptFragmentEventHandler = DEG_TO_RAD_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_DEG_1_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2ea0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptFragmentEventHandler {
extern unsigned char EmptyIdentifierSC_BGSGameScriptFragmentEventHandler[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptFragmentEventHandler()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSGameScriptFragmentEventHandler, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad2eb0
namespace ns_init_OnActionEventC {
class BSFixedString;

extern BSFixedString OnActionEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnActionEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnActionEventC()
{
    BSFixedString_ctor_char(&OnActionEventC, "OnAction");
    atexit_atonexit(atexit_OnActionEventC);
}
}   // namespace ns_init_OnActionEventC

// @f4 0x142ad2ee0
namespace ns_init_OnBeginEventC {
class BSFixedString;

extern BSFixedString OnBeginEventC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnBeginEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnBeginEventC()
{
    BSFixedString_ctor_char(&OnBeginEventC_BGSGameScriptFragmentEventHandler, "OnBegin");
    atexit_atonexit(atexit_OnBeginEventC);
}
}   // namespace ns_init_OnBeginEventC

// @f4 0x142ad2f10
namespace ns_init_OnChangeEventC {
class BSFixedString;

extern BSFixedString OnChangeEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnChangeEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnChangeEventC()
{
    BSFixedString_ctor_char(&OnChangeEventC, "OnChange");
    atexit_atonexit(atexit_OnChangeEventC);
}
}   // namespace ns_init_OnChangeEventC

// @f4 0x142ad2f40
namespace ns_init_OnEndEventC {
class BSFixedString;

extern BSFixedString OnEndEventC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnEndEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnEndEventC()
{
    BSFixedString_ctor_char(&OnEndEventC_BGSGameScriptFragmentEventHandler, "OnEnd");
    atexit_atonexit(atexit_OnEndEventC);
}
}   // namespace ns_init_OnEndEventC

// @f4 0x142ad2f70
namespace ns_init_OnEntryRunEventC {
class BSFixedString;

extern BSFixedString OnEntryRunEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnEntryRunEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnEntryRunEventC()
{
    BSFixedString_ctor_char(&OnEntryRunEventC, "OnEntryRun");
    atexit_atonexit(atexit_OnEntryRunEventC);
}
}   // namespace ns_init_OnEntryRunEventC

// @f4 0x142ad2fa0
namespace ns_init_OnMenuItemRunEventC {
class BSFixedString;

extern BSFixedString OnMenuItemRunEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnMenuItemRunEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnMenuItemRunEventC()
{
    BSFixedString_ctor_char(&OnMenuItemRunEventC, "OnMenuItemRun");
    atexit_atonexit(atexit_OnMenuItemRunEventC);
}
}   // namespace ns_init_OnMenuItemRunEventC

// @f4 0x142ad2fd0
namespace ns_init_OnPhaseBeginEventC {
class BSFixedString;

extern BSFixedString OnPhaseBeginEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnPhaseBeginEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnPhaseBeginEventC()
{
    BSFixedString_ctor_char(&OnPhaseBeginEventC, "OnPhaseBegin");
    atexit_atonexit(atexit_OnPhaseBeginEventC);
}
}   // namespace ns_init_OnPhaseBeginEventC

// @f4 0x142ad3000
namespace ns_init_OnPhaseEndEventC {
class BSFixedString;

extern BSFixedString OnPhaseEndEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnPhaseEndEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnPhaseEndEventC()
{
    BSFixedString_ctor_char(&OnPhaseEndEventC, "OnPhaseEnd");
    atexit_atonexit(atexit_OnPhaseEndEventC);
}
}   // namespace ns_init_OnPhaseEndEventC

// @f4 0x142ad3030
namespace ns_init_OnStageSetEventC {
class BSFixedString;

extern BSFixedString OnStageSetEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnStageSetEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnStageSetEventC()
{
    BSFixedString_ctor_char(&OnStageSetEventC, "OnStageSet");
    atexit_atonexit(atexit_OnStageSetEventC);
}
}   // namespace ns_init_OnStageSetEventC

// @f4 0x142ad3060
namespace ns_init_OnStartEventC {
class BSFixedString;

extern BSFixedString OnStartEventC;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_OnStartEventC();
extern int atexit_atonexit(void (*cleanup)());

void init_OnStartEventC()
{
    BSFixedString_ctor_char(&OnStartEventC, "OnStart");
    atexit_atonexit(atexit_OnStartEventC);
}
}   // namespace ns_init_OnStartEventC

// @f4 0x142ad3090
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptFragmentEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
extern float fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSGameScriptFragmentEventHandler()
{
    fBS2HkScaleSC_BGSGameScriptFragmentEventHandler = 1.0f / fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad30b0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler {
extern float DEG_15_BGSGameScriptFragmentEventHandler;
extern float fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler()
{
    fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler = DEG_15_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad30d0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptFragmentEventHandler {
extern float DEG_1_BGSGameScriptFragmentEventHandler;
extern float fSmallAngleS_BGSGameScriptFragmentEventHandler;

void init_Movement_Constants_fSmallAngleS_BGSGameScriptFragmentEventHandler()
{
    fSmallAngleS_BGSGameScriptFragmentEventHandler = DEG_1_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSGameScriptFragmentEventHandler

// @f4 0x142ad30f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler {
extern float DEG_1_BGSGameScriptFragmentEventHandler;
extern float fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler;

void init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler()
{
    fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler = DEG_1_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3110
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptFragmentEventHandler, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3140
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BGSGameScriptFragmentEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler();

void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BGSGameScriptFragmentEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3170
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptFragmentEventHandler, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad31a0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler {
class BSFixedString;

extern BSFixedString sStateVarNameC_BGSGameScriptFragmentEventHandler;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptFragmentEventHandler, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad31d0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3200
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptFragmentEventHandler {
extern float fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
extern float vBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
extern float vBS2HkScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler;
extern float vBS2HkScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler;

void init_bhkConvert_vBS2HkScaleSC_BGSGameScriptFragmentEventHandler()
{
	vBS2HkScaleSC_BGSGameScriptFragmentEventHandler = fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
	vBS2HkScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler = fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
	vBS2HkScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler = fBS2HkScaleSC_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSGameScriptFragmentEventHandler

// @f4 0x142ad3230
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptFragmentEventHandler {
extern float fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
extern float vHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
extern float vHk2BSScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler;
extern float vHk2BSScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler;

void init_bhkConvert_vHk2BSScaleSC_BGSGameScriptFragmentEventHandler()
{
	vHk2BSScaleSC_BGSGameScriptFragmentEventHandler = fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
	vHk2BSScaleSC_m128_f32_1_BGSGameScriptFragmentEventHandler = fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
	vHk2BSScaleSC_m128_f32_2_BGSGameScriptFragmentEventHandler = fHk2BSScaleSC_BGSGameScriptFragmentEventHandler;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf7250
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_3[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_3;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSGameScriptFragmentEventHandler

// @f4 0x142bf72b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler

// @f4 0x142bf72c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_2

// @f4 0x142bf72d0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSGameScriptFragmentEventHandler_3

// @f4 0x142bf72e0
namespace ns_atexit_OnActionEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnActionEventC;
void BSFixedString_dtor(void *object);

void atexit_OnActionEventC() { BSFixedString_dtor(&OnActionEventC); }
}   // namespace ns_atexit_OnActionEventC

// @f4 0x142bf72f0
namespace ns_atexit_OnBeginEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnBeginEventC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_OnBeginEventC() { BSFixedString_dtor(&OnBeginEventC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_OnBeginEventC

// @f4 0x142bf7300
namespace ns_atexit_OnChangeEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnChangeEventC;
void BSFixedString_dtor(void *object);

void atexit_OnChangeEventC() { BSFixedString_dtor(&OnChangeEventC); }
}   // namespace ns_atexit_OnChangeEventC

// @f4 0x142bf7310
namespace ns_atexit_OnEndEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnEndEventC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_OnEndEventC() { BSFixedString_dtor(&OnEndEventC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_OnEndEventC

// @f4 0x142bf7320
namespace ns_atexit_OnEntryRunEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnEntryRunEventC;
void BSFixedString_dtor(void *object);

void atexit_OnEntryRunEventC() { BSFixedString_dtor(&OnEntryRunEventC); }
}   // namespace ns_atexit_OnEntryRunEventC

// @f4 0x142bf7330
namespace ns_atexit_OnMenuItemRunEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnMenuItemRunEventC;
void BSFixedString_dtor(void *object);

void atexit_OnMenuItemRunEventC() { BSFixedString_dtor(&OnMenuItemRunEventC); }
}   // namespace ns_atexit_OnMenuItemRunEventC

// @f4 0x142bf7340
namespace ns_atexit_OnPhaseBeginEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPhaseBeginEventC;
void BSFixedString_dtor(void *object);

void atexit_OnPhaseBeginEventC() { BSFixedString_dtor(&OnPhaseBeginEventC); }
}   // namespace ns_atexit_OnPhaseBeginEventC

// @f4 0x142bf7350
namespace ns_atexit_OnPhaseEndEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnPhaseEndEventC;
void BSFixedString_dtor(void *object);

void atexit_OnPhaseEndEventC() { BSFixedString_dtor(&OnPhaseEndEventC); }
}   // namespace ns_atexit_OnPhaseEndEventC

// @f4 0x142bf7360
namespace ns_atexit_OnStageSetEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnStageSetEventC;
void BSFixedString_dtor(void *object);

void atexit_OnStageSetEventC() { BSFixedString_dtor(&OnStageSetEventC); }
}   // namespace ns_atexit_OnStageSetEventC

// @f4 0x142bf7370
namespace ns_atexit_OnStartEventC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char OnStartEventC;
void BSFixedString_dtor(void *object);

void atexit_OnStartEventC() { BSFixedString_dtor(&OnStartEventC); }
}   // namespace ns_atexit_OnStartEventC

// @f4 0x142bf7380
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf7390
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf73a0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf73b0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sStateVarNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptFragmentEventHandler

// @f4 0x142bf73c0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptFragmentEventHandler
