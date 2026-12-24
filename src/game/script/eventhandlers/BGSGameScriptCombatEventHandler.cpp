// Functions of game/script/eventhandlers/BGSGameScriptCombatEventHandler in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include <string.h>
#include <new>
#include <memory>
#include <utility>
#include "BSFixedString.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSIntrusiveRefCounted.h"
#include "BSTArray_inst.h"
#include <cstdint>

// @f4 0x1412ea370
namespace ns_BGSGameScriptCombatEventHandler_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptCombatEventHandler_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_3917b636_operator_call

// @f4 0x1412ea3c0
namespace ns_BGSGameScriptCombatEventHandler_lambda_4b841932_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool BGSGameScriptCombatEventHandler_lambda_4b841932_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_4b841932_operator_call

// @f4 0x1412ea410
namespace ns_BGSGameScriptCombatEventHandler_lambda_17cbab7f_operator_call {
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
int BGSGameScriptCombatEventHandler_lambda_17cbab7f_operator_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_17cbab7f_operator_call

// @f4 0x1412ea440
namespace ns_BGSGameScriptCombatEventHandler_lambda_17cbab7f_helper_func_cdecl {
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
int BGSGameScriptCombatEventHandler_lambda_17cbab7f_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_17cbab7f_helper_func_cdecl

// @f4 0x1412ea470
namespace ns_GameScript_CombatEventHandler_ctor {
extern "C"
{
    extern void* BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
    extern void* BSTSingletonSDMBase_pinstanceS_GameVM;
    extern char BSTScatterTableKernel_deadbeef_HitRegistrationList[];
    extern char BSTScatterTableKernel_deadbeef_MagicEffectApplyRegistrationList[];
    extern char BSTScatterTableKernel_deadbeef_RadiationDamageRegistrationList[];
}

class TESHitEvent;
struct TESMagicEffectApplyEvent;
struct BGSRadiationDamageEvent;

template <class T>
struct BSTEventSink
{
    BSTEventSink() {}
    virtual void HandleEvent(T* event) = 0;
};

struct HitRegistrationList;
struct MagicEffectApplyRegistrationList;
struct RadiationDamageRegistrationList;

template <class T>
struct BSTSmartPointer
{
    T* ptr;
    BSTSmartPointer() : ptr(0) {}
};

union SpinLockValue
{
    volatile unsigned long long whole;
    struct
    {
        unsigned int owningThread;
        volatile unsigned int lockCount;
    } fields;
};

#pragma pack(push, 1)
struct EventGroup
{
    SpinLockValue lock;
    char padding0[0xc];
    unsigned long long zeroC;
    unsigned int zero14;
    void* table;
    char padding1[8];
    unsigned long long zero28;

    EventGroup(void* sentinel)
    {
        lock.fields.owningThread = 0;
        lock.fields.lockCount = 0;
        (void)lock.whole;
        zeroC = 0;
        zero14 = 0;
        zero28 = 0;
        table = sentinel;
    }
};
#pragma pack(pop)

struct BSTSingletonSDMOpStaticBuffer
{
};

template <class T, class Policy>
struct BSTSingletonSDM
{
    char buffer[8];
    BSTSingletonSDM()
    {
        void* base = this;
        if (base)
        {
            BSTSingletonSDMBase_pinstanceS_CombatEventHandler = static_cast<T*>(this);
        }
        else
        {
            BSTSingletonSDMBase_pinstanceS_CombatEventHandler = 0;
        }
    }
};

namespace GameScript
{

class CombatEventHandler : public BSTSingletonSDM<CombatEventHandler, BSTSingletonSDMOpStaticBuffer>,
                           public BSTEventSink<TESHitEvent>,
                           public BSTEventSink<TESMagicEffectApplyEvent>,
                           public BSTEventSink<BGSRadiationDamageEvent>
{
public:
    CombatEventHandler();
    void HandleEvent(TESHitEvent*) override {}
    void HandleEvent(TESMagicEffectApplyEvent*) override {}
    void HandleEvent(BGSRadiationDamageEvent*) override {}

    BSTSmartPointer<void> pVM;
    EventGroup hit;
    EventGroup magic;
    EventGroup radiation;
};

CombatEventHandler::CombatEventHandler()
    : hit(BSTScatterTableKernel_deadbeef_HitRegistrationList), magic(BSTScatterTableKernel_deadbeef_MagicEffectApplyRegistrationList), radiation(BSTScatterTableKernel_deadbeef_RadiationDamageRegistrationList)
// src: PC_PDB_2019 0x1412ea470
{
    void* oldVm = pVM.ptr;
    void* vm = BSTSingletonSDMBase_pinstanceS_GameVM;
    void* newVm = *reinterpret_cast<void**>(static_cast<char*>(vm) + 0xb0);
    if (newVm != oldVm)
    {
        if (newVm)
        {
            _InterlockedIncrement(reinterpret_cast<long*>(static_cast<char*>(newVm) + 8));
        }
        pVM.ptr = static_cast<void*>(newVm);
        if (oldVm)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(static_cast<char*>(oldVm) + 8)) == 0)
            {
                void* vtable = *reinterpret_cast<void**>(oldVm);
                reinterpret_cast<void(__fastcall*)(void*, int)>(*reinterpret_cast<void**>(vtable))(oldVm, 1);
            }
        }
    }
}

}
}   // namespace ns_GameScript_CombatEventHandler_ctor

// @f4 0x1412ea580
namespace ns_GameScript_CombatEventHandler_dtor {
uint64_t BSTScatterTableBase_KillTable_RadiationDamageRegistrationList(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_MagicEffectApplyRegistrationList(uint64_t, uint64_t, uint8_t);
uint64_t BSTScatterTableBase_KillTable_HitRegistrationList(uint64_t, uint64_t, uint8_t);
class DispatchInterface_82 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char GameScript_CombatEventHandler_vftable_TESHitEvent[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_RadiationDamageRegistrationList[];
extern unsigned char GameScript_CombatEventHandler_vftable_TESMagicEffectApplyEvent[];
extern unsigned char GameScript_CombatEventHandler_vftable_BGSRadiationDamageEvent[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyRegistrationList[];
extern unsigned char BSTScatterTableKernel_NoOpFunctor_HitRegistrationList[];
extern unsigned char BSTEventSink_BGSRadiationDamageEvent_vftable[];
extern unsigned char BSTEventSink_TESMagicEffectApplyEvent_vftable[];
extern unsigned char BSTEventSink_TESHitEvent_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_CombatEventHandler;

uint64_t GameScript_CombatEventHandler_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(GameScript_CombatEventHandler_vftable_TESHitEvent);
    *reinterpret_cast<uint64_t*>((arg1 + 0xa8) - 0xa0) = reinterpret_cast<uintptr_t>(GameScript_CombatEventHandler_vftable_TESMagicEffectApplyEvent);
    *reinterpret_cast<uint64_t*>((arg1 + 0xa8) - 0x98) = reinterpret_cast<uintptr_t>(GameScript_CombatEventHandler_vftable_BGSRadiationDamageEvent);
    BSTScatterTableBase_KillTable_RadiationDamageRegistrationList((arg1 + 0xa8), reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_RadiationDamageRegistrationList), 1);
    BSTScatterTableBase_KillTable_MagicEffectApplyRegistrationList(arg1 + 0x70, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyRegistrationList), 1);
    BSTScatterTableBase_KillTable_HitRegistrationList(arg1 + 0x38, reinterpret_cast<uintptr_t>(BSTScatterTableKernel_NoOpFunctor_HitRegistrationList), 1);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (value7 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSRadiationDamageEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESMagicEffectApplyEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSTEventSink_TESHitEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_TESHitEvent_vftable);
    }
    const uint32_t atomicValue8 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value7 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue8 != 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSRadiationDamageEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESMagicEffectApplyEvent_vftable);
        *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSTEventSink_TESHitEvent_vftable);
        BSTSingletonSDMBase_pinstanceS_CombatEventHandler = 0;
        return reinterpret_cast<uintptr_t>(BSTEventSink_TESHitEvent_vftable);
    }
    reinterpret_cast<DispatchInterface_82*>(value7)->Invoke(1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = reinterpret_cast<uintptr_t>(BSTEventSink_BGSRadiationDamageEvent_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = reinterpret_cast<uintptr_t>(BSTEventSink_TESMagicEffectApplyEvent_vftable);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSTEventSink_TESHitEvent_vftable);
    BSTSingletonSDMBase_pinstanceS_CombatEventHandler = 0;
    return reinterpret_cast<uintptr_t>(BSTEventSink_TESHitEvent_vftable);
}
}   // namespace ns_GameScript_CombatEventHandler_dtor

// @f4 0x1412ea640
namespace ns_GameScript_CombatEventHandler_RegisterForAllGameEvents {
extern "C" void TESObjectREFR_Events_RegisterForHit(void* self);
extern "C" void TESObjectREFR_Events_RegisterForMagicEffectApply(void* self);
extern "C" void TESObjectREFR_Events_RegisterForRadiationDamage(void* self);

extern "C" void GameScript_CombatEventHandler_RegisterForAllGameEvents(void* self)
{
    TESObjectREFR_Events_RegisterForHit(self);
    void* arg = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 8 : nullptr;
    TESObjectREFR_Events_RegisterForMagicEffectApply(arg);
    void* result = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 0x10 : nullptr;
    TESObjectREFR_Events_RegisterForRadiationDamage(result);
}
}   // namespace ns_GameScript_CombatEventHandler_RegisterForAllGameEvents

// @f4 0x1412ea690
namespace ns_GameScript_CombatEventHandler_UnregisterForAllGameEvents {
extern "C" void TESObjectREFR_Events_UnregisterForHit(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForMagicEffectApply(void* self);
extern "C" void TESObjectREFR_Events_UnregisterForRadiationDamage(void* self);

extern "C" void GameScript_CombatEventHandler_UnregisterForAllGameEvents(void* self)
{
    TESObjectREFR_Events_UnregisterForHit(self);
    void* arg = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 8 : nullptr;
    TESObjectREFR_Events_UnregisterForMagicEffectApply(arg);
    void* result = (self != nullptr) ? reinterpret_cast<uint8_t*>(self) + 0x10 : nullptr;
    TESObjectREFR_Events_UnregisterForRadiationDamage(result);
}
}   // namespace ns_GameScript_CombatEventHandler_UnregisterForAllGameEvents

// @f4 0x1412eae70
namespace ns_GameScript_CombatEventHandler_ValidHitTarget {
class HandleChecker
{
public:
    virtual void V0();
    virtual bool Check(uint32_t aType, uint64_t ahHandle);
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual uint64_t GetHandle();
};

class IVirtualMachine
{
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual void V4();
    virtual void V5();
    virtual void V6();
    virtual void V7();
    virtual void V8();
    virtual void V9();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void V18();
    virtual void V19();
    virtual void V20();
    virtual void V21();
    virtual void V22();
    virtual void V23();
    virtual void V24();
    virtual void V25();
    virtual void V26();
    virtual void V27();
    virtual void V28();
    virtual void V29();
    virtual void V30();
    virtual void V31();
    virtual void V32();
    virtual void V33();
    virtual void V34();
    virtual void V35();
    virtual void V36();
    virtual void V37();
    virtual void V38();
    virtual void V39();
    virtual void V40();
    virtual void V41();
    virtual void V42();
    virtual void V43();
    virtual void V44();
    virtual void V45();
    virtual void V46();
    virtual void V47();
    virtual void V48();
    virtual void V49();
    virtual void V50();
    virtual HandleChecker* GetHandlePolicy();
};

class CombatEventHandler
{
public:
    bool ValidHitTarget(uint64_t ahTarget);

    void* pad[4];
    IVirtualMachine* pVM;
};

// src: PC_PDB_2019 0x1412eae70
bool CombatEventHandler::ValidHitTarget(uint64_t ahTarget)
{
    HandleChecker* policy = pVM->GetHandlePolicy();
    bool bValid = ahTarget != policy->GetHandle();
    if (bValid)
        bValid = policy->Check(0x40, ahTarget) || policy->Check(0xa1, ahTarget) || policy->Check(0xa5, ahTarget);
    return bValid;
}
}   // namespace ns_GameScript_CombatEventHandler_ValidHitTarget

// @f4 0x1412eaf00
namespace ns_GameScript_CombatEventHandler_ValidHitCauseFilter {
// src: PC_PDB_2019 0x1412eaf00
// GameScript::CombatEventHandler::ValidHitCauseFilter (Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp):
// whether a hit-event filter handle names something that can cause a hit (no filter, a bound object, a reference,
// a keyword, faction or form list, or a script of one of the two accepted handle types).

class TESObjectREFR;

namespace BSScript
{
    // src: PC_PDB_2019 (BSScript::IObjectHandlePolicy; slot names from GameScript::HandlePolicy's vtable)
    struct IObjectHandlePolicy
    {
        virtual ~IObjectHandlePolicy();                                                         // 00
        virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const;        // 01
        virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& arType) const;       // 02
        virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const;                           // 03
        virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const;                  // 04
        virtual bool Unk_05(unsigned __int64 ahHandle);                                          // 05
        virtual unsigned __int64 EmptyHandle() const;                                            // 06
        virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;   // 07
        virtual void Unk_08();                                                                   // 08
        virtual unsigned __int64 GetParentHandle(unsigned __int64 ahHandle) const;              // 09
        virtual void Unk_0A();                                                                   // 0a
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 ahHandle) const;        // 0b
        virtual void* GetObjectForHandle(unsigned int auiType, unsigned __int64 ahHandle) const; // 0c
    };

    // src: PC_PDB_2019 (BSScript::IVirtualMachine, reduced)
    class IVirtualMachine
    {
    public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual BSScript::IObjectHandlePolicy& GetObjectHandlePolicy();   // 33
    };
}

// src: PC_PDB_2019 (TESForm, reduced; slots 46-51 = IsBoundObject, IsObject, IsMagicItem, IsWater, IsReference x2)
class TESForm
{
public:
    enum FormType
    {
        kKYWD = 0x04,
        kFACT = 0x0e,
        kFLST = 0x5e
    };

    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual bool IsBoundObject() const;   // 2e
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual TESObjectREFR* IsReference();   // 32

    char pad08[0x1a - 0x8];
    unsigned char formType;   // 1a
};

// src: PC_PDB_2019 (BSTSmartPointer<T>, reduced)
template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

namespace GameScript
{
    // src: PC_PDB_2019 (GameScript::CombatEventHandler, reduced)
    class CombatEventHandler
    {
    public:
        bool ValidHitCauseFilter(unsigned __int64 ahFilter);

        void* sinks[3];                                         // 00 (three BSTEventSink bases)
        char singleton[0x8];                                    // 18 (BSTSingletonSDM base)
        BSTSmartPointer<BSScript::IVirtualMachine> pVM;         // 20
    };
}

bool GameScript::CombatEventHandler::ValidHitCauseFilter(unsigned __int64 ahFilter)
{
    BSScript::IObjectHandlePolicy& handlePolicy = pVM->GetObjectHandlePolicy();
    bool bValid = ahFilter == handlePolicy.EmptyHandle();
    if (!bValid) {
        TESForm* pForm = (TESForm*)handlePolicy.GetObjectForHandle(0, ahFilter);
        if (pForm) {
            int type = pForm->formType;
            bValid = type == TESForm::kFLST || type == TESForm::kKYWD || type == TESForm::kFACT || pForm->IsBoundObject() ||
                pForm->IsReference() != 0;
        } else {
            unsigned int ehandleType = 0;
            if (handlePolicy.GetHandleType(ahFilter, ehandleType))
                bValid = ehandleType == 0xa1 || ehandleType == 0xa5;
        }
    }
    return bValid;
}
}   // namespace ns_GameScript_CombatEventHandler_ValidHitCauseFilter

// @f4 0x1412eb000
namespace ns_GameScript_CombatEventHandler_ValidHitSourceFilter {
class TESFile;
template <class T> class BSSimpleList;
enum ENUM_FORM_ID {
    kKYWD = 4, kENCH = 24, kSPEL = 25, kINGR = 33,
    kWEAP = 43, kALCH = 48, kEXPL = 90, kFLST = 94
};
namespace GameScript
{
class CombatEventHandler
{
public:
    bool ValidHitSourceFilter(const TESForm* source);
};

// src: PC_PDB_2019 0x1412eb000
bool CombatEventHandler::ValidHitSourceFilter(const TESForm* source)
{
    bool valid = source == 0;
    if (!valid) {
        const unsigned int type = source->cFormType;
        valid = type == kFLST || type == kKYWD || type == kENCH || type == kSPEL ||
                type == kINGR || type == kWEAP || type == kALCH || type == kEXPL;
    }
    return valid;
}
}
}   // namespace ns_GameScript_CombatEventHandler_ValidHitSourceFilter

// @f4 0x1412eb040
namespace ns_GameScript_CombatEventHandler_ValidHitProjectileFilter {
// A form: form type at +0x1A.
struct Form
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A
};

// The owner, unused here.
struct Owner
{
	bool GameScript_CombatEventHandler_ValidHitProjectileFilter(const Form* a_form) const;
};
// True for no form, or a form of type 0x5E, 4 or 0x33.

bool Owner::GameScript_CombatEventHandler_ValidHitProjectileFilter(const Form* a_form) const
{
	bool result = !a_form;
	if (!result)
	{
		int type = a_form->m_formType;
		result = type == 0x5E || type == 4 || type == 0x33;
	}
	return result;
}
}   // namespace ns_GameScript_CombatEventHandler_ValidHitProjectileFilter

// @f4 0x1412eb150
namespace ns_GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Key
{
    void* first;
};

struct Closure
{
    Key* key;
    uint64_t* b;
    uint64_t* c;
    uint64_t* d;
};

struct Table
{
    void GameScript_GetFromMapCallAndClear_lambda_72d6bda3(uint64_t* a, Closure* closure) throw();
};

struct Owner
{
    char pad00[0x60];
    BSSpinLock lock;            // 0x60
    Table table;      // 0x68

    void GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(Key* key, uint64_t a, uint64_t b, uint64_t c, uint64_t d);
};

void Owner::GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(Key* key, uint64_t a, uint64_t b, uint64_t c, uint64_t d)
{
    if (key->first) {
        ScopedMemoryContext memoryContext(0x12);
        BSAutoLock guard(&lock);
        Closure closure = { key, &b, &c, &d };
        table.GameScript_GetFromMapCallAndClear_lambda_72d6bda3(&a, &closure);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent

// @f4 0x1412eb2f0
namespace ns_GameScript_CombatEventHandler_ValidMagicEffectApplyTarget {
template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }

    T* pObject;
};

struct BSTSmartPointerIntrusiveRefCount {};

namespace BSScript {
class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int auiType, unsigned __int64 ahHandle) const = 0;
    virtual bool GetHandleType(unsigned __int64 ahHandle, unsigned int& auiType) const = 0;
    virtual bool IsHandleLoaded(unsigned __int64 ahHandle) const = 0;
    virtual bool IsHandleObjectAvailable(unsigned __int64 ahHandle) const = 0;
    virtual bool VirtualSlot05(unsigned __int64 ahHandle) const = 0;
    virtual unsigned __int64 EmptyHandle() const = 0;
};

class IVirtualMachine {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;
};
}  // namespace BSScript

namespace GameScript {
class CombatEventHandler {
public:
    bool ValidMagicEffectApplyTarget(unsigned __int64 ahTarget);

    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> pVM;
};

// src: PC_PDB_2019 0x1412eb2f0
bool CombatEventHandler::ValidMagicEffectApplyTarget(unsigned __int64 ahTarget) {
    BSScript::IObjectHandlePolicy& kPolicy = pVM->GetObjectHandlePolicy();
    bool bValid = ahTarget != kPolicy.EmptyHandle();
    if (bValid) {
        bValid = kPolicy.HandleIsType(0x40, ahTarget) || kPolicy.HandleIsType(0xA1, ahTarget) ||
                 kPolicy.HandleIsType(0xA5, ahTarget);
    }
    return bValid;
}
}  // namespace GameScript
}   // namespace ns_GameScript_CombatEventHandler_ValidMagicEffectApplyTarget

// @f4 0x1412eb380
namespace ns_GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter {
class TESForm
{
public:
    virtual ~TESForm();

    // slots 1-45 are not used here
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual bool Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void* Slot50();

    uint64_t unk08;
    uint32_t flags;
    uint32_t formID;
    uint16_t unk18;
    uint8_t formType;
};

namespace BSScript
{
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(uint32_t type, uint64_t handle);
        virtual bool GetHandleType(uint64_t handle, uint32_t& type);
        virtual bool Slot03();
        virtual bool Slot04();
        virtual bool Slot05();
        virtual uint64_t EmptyHandle();
        virtual void Slot07();
        virtual void Slot08();
        virtual void Slot09();
        virtual void Slot10();
        virtual void Slot11();
        virtual TESForm* GetObjectForHandle(uint32_t type, uint64_t handle);
    };
}

class VirtualMachine
{
public:
    virtual ~VirtualMachine();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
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
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual BSScript::IObjectHandlePolicy* GetObjectHandlePolicy();
};

struct ScriptOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    VirtualMachine* vm;

    bool GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(uint64_t handle);
};

// True when the handle is empty, refers to a form of type 0x5e, 4 or 0xe or one
// the form's own checks accept, or (with no loaded object) to handle type 0xa1 or 0xa5.
bool ScriptOwner::GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter(uint64_t handle)
{
    BSScript::IObjectHandlePolicy* policy = vm->GetObjectHandlePolicy();
    bool result = handle == policy->EmptyHandle();
    if (!result)
    {
        TESForm* form = policy->GetObjectForHandle(0, handle);
        if (form)
        {
            uint32_t type = form->formType;
            result = type == 0x5e || type == 4 || type == 0xe || form->Slot46() || form->Slot50() != 0;
        }
        else
        {
            uint32_t handleType = 0;
            if (policy->GetHandleType(handle, handleType))
                result = handleType == 0xa1 || handleType == 0xa5;
        }
    }
    return result;
}
}   // namespace ns_GameScript_CombatEventHandler_ValidMagicEffectApplyCasterFilter

// @f4 0x1412eb480
namespace ns_GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter {
// A form: form type at +0x1A.
struct Form
{
	void* m_vtable;              // 00
	void* m_08;                  // 08
	unsigned int m_flags;        // 10
	unsigned int m_14;           // 14
	unsigned short m_18;         // 18
	unsigned char m_formType;    // 1A
};

// The owner, unused here.
struct Owner
{
	bool GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(const Form* a_form) const;
};
// True for no form, or a form of type 0x5E, 4 or 0x15.

bool Owner::GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter(const Form* a_form) const
{
	bool result = !a_form;
	if (!result)
	{
		int type = a_form->m_formType;
		result = type == 0x5E || type == 4 || type == 0x15;
	}
	return result;
}
}   // namespace ns_GameScript_CombatEventHandler_ValidMagicEffectApplyEffectFilter

// @f4 0x1412eb4b0
namespace ns_GameScript_CombatEventHandler_RegisterForRadiationDamageEvent {
// A recursive spin lock; the release is inlined.  src: reasoned name
struct RecursiveLock {
    uint32_t owningThread;  // +0x00
    uint32_t lockCount;     // +0x04

    void Unlock();
};

// Drops one reference; the last one clears the owner and the count atomically.
// src: reasoned name
inline void RecursiveLock::Unlock()
{
    uint32_t count = lockCount;
    uint32_t next = count - 1;
    if (next == 0) {
        owningThread = next;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lockCount, next, count);
    } else {
        _InterlockedDecrement((long*)&lockCount);
    }
}

extern "C" void BSSpinLock_Lock(RecursiveLock* lock, uint32_t spin);

// Holds the lock for the length of the enclosing scope.  src: reasoned name
class LockGuard {
public:
    explicit LockGuard(RecursiveLock& lock) : m_lock(&lock) { BSSpinLock_Lock(m_lock, 0); }
    ~LockGuard()
    {
        if (m_lock != NULL)
            m_lock->Unlock();
    }

private:
    RecursiveLock* m_lock;
};

// The object whose sub-object is updated under the lock.  src: reasoned name
struct UpdateTarget {
    char pad000[0x98];
    RecursiveLock lock;  // +0x98
    char field0a0[1];    // +0xa0
};

// The per-thread flag that is briefly changed; it lives at offset 0x9c0 of the
// module's thread-local block.  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS;

extern "C" void GameScript_AddToMapAndCall_RadiationDamageRegistrationList(void* field, void* out, void* argument);

// Restores the per-thread flag when it goes out of scope.  src: reasoned name
class ThreadFlagGuard {
public:
    explicit ThreadFlagGuard(uint32_t value) : m_saved(etMemContextS) { etMemContextS = value; }
    ~ThreadFlagGuard() { etMemContextS = m_saved; }

private:
    uint32_t m_saved;
};

// Updates the target's sub-object under its lock, marking the thread busy.
// src: reasoned name
void UpdateUnderLock(UpdateTarget* self, void** item, void** result)
{
    if (*item == NULL)
        return;

    ThreadFlagGuard flag(0x12);

    {
        LockGuard guard(self->lock);
        void** value = item;
        GameScript_AddToMapAndCall_RadiationDamageRegistrationList(self->field0a0, &result, &value);
    }
}
}   // namespace ns_GameScript_CombatEventHandler_RegisterForRadiationDamageEvent

// @f4 0x1412eb570
namespace ns_GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

struct Entry
{
    void* object;
};

struct Table
{
    void GameScript_GetFromMapCallAndClear_lambda_dea6f23c(void* const& key, const Entry* const& value) throw();
};

struct Owner
{
    void GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(const Entry& entry, void* key);

    char pad00[0x98];
    BSSpinLock lock;                // 0x98
    Table table;          // 0xa0
};

// Under the lock and memory context 0x12, records the entry in the table under its key.
void Owner::GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(const Entry& entry, void* key)
{
    if (entry.object == 0)
        return;
    ScopedMemoryContext memoryContext(0x12);
    BSAutoLock guard(&lock);
    const Entry* value = &entry;
    table.GameScript_GetFromMapCallAndClear_lambda_dea6f23c(key, value);
}
}   // namespace ns_GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent

// @f4 0x1412eb710
namespace ns_GameScript_CombatEventHandler_ValidRadiationDamageTarget {
class TESHitEvent;
struct TESMagicEffectApplyEvent;
struct BGSRadiationDamageEvent;
enum class BSEventNotifyControl : int;
template <class Event> class BSTEventSource;
template <class Event>
class BSTEventSink
{
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const Event&, BSTEventSource<Event>*) = 0;
};

template <class T> struct BSTSingletonSDMOpStaticBuffer {};
template <class T, class Policy> struct BSTSDMTraits { typedef Policy Storage; };
template <class Traits> struct BSTSingletonSDMBase : Traits, Traits::Storage {};
template <class T, template <class> class Policy = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Policy<T> > > {};

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return ptr; }
private:
    T* ptr;
};

namespace BSScript
{
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int typeID, uint64_t handle) const = 0;
    virtual bool GetHandleType(uint64_t handle, unsigned int& typeID) const = 0;
    virtual bool IsHandleLoaded(uint64_t handle) const = 0;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const = 0;
    virtual bool ShouldAttemptToCleanHandle(uint64_t handle) const = 0;
    virtual uint64_t EmptyHandle() const = 0;
};

class IVirtualMachine
{
public:
    IObjectHandlePolicy& GetObjectHandlePolicy() { return vtable->getObjectHandlePolicy(this); }
private:
    struct VTable {
        // The getter follows 51 virtual methods on the primary VM interface.
        void (*precedingMethods[51])();
        IObjectHandlePolicy& (*getObjectHandlePolicy)(IVirtualMachine*);
    };
    const VTable* vtable;
};
}

namespace GameScript
{
class CombatEventHandler :
    public BSTSingletonSDM<CombatEventHandler>,
    public BSTEventSink<TESHitEvent>,
    public BSTEventSink<TESMagicEffectApplyEvent>,
    public BSTEventSink<BGSRadiationDamageEvent>
{
public:
    bool ValidRadiationDamageTarget(uint64_t handle);
private:
    BSTSmartPointer<BSScript::IVirtualMachine> pVM;
};

// src: PC_PDB_2019 0x1412eb710
bool CombatEventHandler::ValidRadiationDamageTarget(uint64_t handle)
{
    enum { kActor = 0x41, kReferenceAlias = 0xA1, kRefCollectionAlias = 0xA5 };
    BSScript::IObjectHandlePolicy& policy = pVM->GetObjectHandlePolicy();
    bool valid = handle != policy.EmptyHandle();
    if (valid) {
        valid = policy.HandleIsType(kActor, handle) ||
                policy.HandleIsType(kReferenceAlias, handle) ||
                policy.HandleIsType(kRefCollectionAlias, handle);
    }
    return valid;
}
}
}   // namespace ns_GameScript_CombatEventHandler_ValidRadiationDamageTarget

// @f4 0x1412ec210
namespace ns_GameScript_CombatEventHandler_DumpEventInformationToLog {
typedef __int64 (*Callback)(__int64);
extern unsigned char str_s_7[];
extern unsigned char BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_vftable[];
void BSSpinLock_Lock(__int64, int);
void BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(__int64, __int64, __int64);
void BSTScatterTableBase_ForEachImpl_lambda_3647a27c(__int64, __int64);
void BSTScatterTableBase_ForEachImpl_lambda_37f4ed17(__int64, __int64);
void BSTScatterTableBase_ForEachImpl_lambda_4c76fae2(__int64, __int64);
void BSFixedString_ctor(__int64);
void BSFixedString_dtor(__int64);
void BSScript_ICachedErrorMessage_ctor(__int64);
void BSScript_ICachedErrorMessage_dtor(__int64);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(__int64, __int64, int);

void GameScript_CombatEventHandler_DumpEventInformationToLog(__int64 obj, __int64 value, __int64 value2, __int64 value3, __int64 obj2)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
        __int64 seventh;
        __int64 eighth;
        __int64 ninth;
        __int64 tenth;
        __int64 eleventh;
        __int64 twelfth;
        __int64 item13;
        __int64 item14;
        __int64 item15;
        __int64 item16;
        __int64 item17;
        __int64 item18;
        __int64 item19;
        __int64 item20;
        __int64 item21;
        __int64 item22;
        __int64 item23;
        __int64 item24;
        __int64 item25;
        int item26;
        int item27;
    } locals;
    __int64 value4;
    __int64 ptr;
    __int64 value5;
    __int64 value6;
    __int64 value7;
    __int64 value8;
    __int64 value9;
    __int64 value10;
    __int64 ptr2;
    __int64 value11;
    __int64 value12;
    __int64 value13;
    unsigned int value14;
    __int64 ptr3;
    __int64 value15;
    __int64 value16;
    __int64 value17;
    unsigned int value18;
    __int64 ptr4;
    __int64 value19;
    __int64 value20;
    __int64 value21;
    unsigned int value22;
    value4 = (__int64)&locals.item17;
    locals.item25 = 0;
    locals.item26 = (unsigned int)0;
    BSStringT_char_64_FixedLengthMemoryManagementPol_SPrintF(value4, (__int64)str_s_7, value);
    ptr = *(__int64*)obj2;
    value5 = value;
    value6 = ((Callback)*(__int64*)((char*)ptr + 0x190))(obj2);
    value7 = (__int64)&locals;
    value8 = value6;
    BSScript_ICachedErrorMessage_ctor(value7);
    locals.first = (__int64)BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_vftable;
    value9 = (__int64)&value5;
    value10 = (__int64)&locals.third;
    locals.second = value9;
    BSFixedString_ctor(value10);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(value8, (__int64)&locals, 0);
    BSFixedString_dtor((__int64)&locals.third);
    BSScript_ICachedErrorMessage_dtor((__int64)&locals);
    ptr2 = obj + 40;
    BSSpinLock_Lock(ptr2, 0);
    value11 = (__int64)&locals.item17;
    value12 = obj + 56;
    value13 = (__int64)&locals.twelfth;
    locals.twelfth = value11;
    locals.item13 = value2;
    locals.item14 = value3;
    locals.item15 = obj2;
    BSTScatterTableBase_ForEachImpl_lambda_3647a27c(value12, value13);
    if (ptr2 != 0) {
        value14 = *(int*)((char*)ptr2 + 4);
        if (value14 + -1 == 0) {
            *(int*)ptr2 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr2 + 4), (long)0, (long)(int)value14);
            goto done;
        }
        _InterlockedDecrement((long*)((char*)ptr2 + 4));
    }
    done:
    ptr3 = obj + 96;
    BSSpinLock_Lock(ptr3, 0);
    value15 = (__int64)&locals.item17;
    value16 = obj + 112;
    value17 = (__int64)&locals.fourth;
    locals.fourth = value15;
    locals.fifth = value2;
    locals.sixth = value3;
    locals.seventh = obj2;
    BSTScatterTableBase_ForEachImpl_lambda_4c76fae2(value16, value17);
    if (ptr3 != 0) {
        value18 = *(int*)((char*)ptr3 + 4);
        if (value18 + -1 == 0) {
            *(int*)ptr3 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr3 + 4), (long)0, (long)(int)value18);
            goto done2;
        }
        _InterlockedDecrement((long*)((char*)ptr3 + 4));
    }
    done2:
    ptr4 = obj + 152;
    BSSpinLock_Lock(ptr4, 0);
    value19 = (__int64)&locals.item17;
    value20 = obj + 168;
    value21 = (__int64)&locals.eighth;
    locals.eighth = value19;
    locals.ninth = value2;
    locals.tenth = value3;
    locals.eleventh = obj2;
    BSTScatterTableBase_ForEachImpl_lambda_37f4ed17(value20, value21);
    if (ptr4 != 0) {
        value22 = *(int*)((char*)ptr4 + 4);
        if (value22 + -1 == 0) {
            *(int*)ptr4 = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)((char*)ptr4 + 4), (long)0, (long)(int)value22);
            goto done3;
        }
        _InterlockedDecrement((long*)((char*)ptr4 + 4));
    }
    done3:
    return;
}
}   // namespace ns_GameScript_CombatEventHandler_DumpEventInformationToLog

// @f4 0x1412ec3e0
namespace ns_GameScript_SimpleFormPassesFilter {
struct Form;

// An interface whose second slot tests whether a form belongs to it.
struct Matcher;
struct Matcher_Vtbl {
    void* unk00;
    bool (*Matches)(Matcher* self, Form* form, void* context);
};
struct Matcher {
    Matcher_Vtbl* vtbl;
};

struct MatcherOwner {
    uint8_t unk00[0x50];
    Matcher matcher;
};

struct ListOwner {
    uint8_t unk00[0x8];
    Matcher matcher;
};

struct Entry {
    uint8_t unk00[0x14];
    uint32_t formID;
};

struct Process {
    uint8_t unk000[0xe0];
    Entry* current;
    uint8_t unk0e8[0x18];
    void* lookup;
};

struct Form_Vtbl {
    void* unk000[0x190 / 8];
    void* (*GetData190)(Form* self);
    void* unk198[(0x850 - 0x198) / 8];
    bool (*Contains850)(Form* self, Form* form);
};

struct Form {
    Form_Vtbl* vtbl;
    uint8_t unk08[0xc];
    uint32_t formID;
    uint8_t unk18[2];
    uint8_t formType;
};

Entry* ExtraDataList_GetLevCreaOriginalBase(void* lookup);
ListOwner* BGSKeywordForm_GetFormAsKeywordFormConst(Form* form);

// Tells whether the form is the given one or, depending on the given form's type, holds or uses it.
bool GameScript_SimpleFormPassesFilter(Form* form, Form* other)
{
    bool result = other != 0;
    if (result) {
        uint32_t id = other->formID;
        result = form->formID == id;
        if (!result) {
            int type = other->formType;
            switch (type) {
            case 4: {
                MatcherOwner* owner = (MatcherOwner*)form->vtbl->GetData190(form);
                if (owner) {
                    result = owner->matcher.vtbl->Matches(&owner->matcher, other, 0);
                    if (result)
                        break;
                }
                ListOwner* list = BGSKeywordForm_GetFormAsKeywordFormConst(form);
                if (list)
                    result = list->matcher.vtbl->Matches(&list->matcher, other, 0);
                break;
            }
            case 0xe: {
                Form* typed = form->formType == 0x41 ? form : 0;
                if (typed)
                    result = typed->vtbl->Contains850(typed, other);
                break;
            }
            default: {
                Process* process = (Process*)form->vtbl->GetData190(form);
                if (process) {
                    Entry* found = ExtraDataList_GetLevCreaOriginalBase(process->lookup);
                    if ((found && found->formID == id) || (process->current && process->current->formID == id))
                        result = true;
                    else
                        result = false;
                }
                break;
            }
            }
        }
    }
    return result;
}
}   // namespace ns_GameScript_SimpleFormPassesFilter

// @f4 0x1412ec4f0
namespace ns_GameScript_FormPassesFilter_BGSGameScriptCombatEventHandler {
// The form fields the check reads: the form id and the form type.  src: reasoned name
struct Form {
    char pad14[0x14];
    uint32_t formID;  // +0x14
    char pad18[2];
    uint8_t type;     // +0x1A
};

// The visitor state the list walk fills in.  src: reasoned name
struct VisitContext {
    bool* flag;     // +0x00
    Form** source;  // +0x08

    VisitContext(bool* result, Form** form) : flag(result), source(form) {}
    VisitContext(const VisitContext& other) : flag(other.flag), source(other.source) {}
};

// Compares a form against one list entry.  src: reasoned name
extern "C" bool GameScript_SimpleFormPassesFilter(Form* source, Form* entry);

// Walks a form list with the visitor.  src: reasoned name
extern "C" void BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a(Form* list, VisitContext context);

// Reports whether the source form matches the target form, following target
// lists when there are any.  src: reasoned name
bool GameScript_FormPassesFilter_BGSGameScriptCombatEventHandler(Form* source, Form* target)
{
    bool ok = (target == NULL);

    if (!ok && source != NULL)
    {
        if (target->type == 0x5E)
            BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a(target, VisitContext(&ok, &source));
        else
            return GameScript_SimpleFormPassesFilter(source, target);
    }

    return ok;
}
}   // namespace ns_GameScript_FormPassesFilter_BGSGameScriptCombatEventHandler

// @f4 0x1412ec570
namespace ns_BGSGameScriptCombatEventHandler_lambda_cbdd186a_operator_call {
// Applies the update and reports whether it took.  src: reasoned name
extern "C" unsigned char GameScript_SimpleFormPassesFilter(void* a1, void* a2);

// The object being updated.  src: reasoned name
struct Self
{
    unsigned char* m_pOut;  // 0x00
    void* m_p8;             // 0x08
};

// Applies the update, stores the result and reports whether it was cleared.
// src: reasoned name
int BGSGameScriptCombatEventHandler_lambda_cbdd186a_operator_call(Self* self, void* a2, void* a3)
{
    self->m_pOut[0] = GameScript_SimpleFormPassesFilter(*(void**)self->m_p8, a3);
    return self->m_pOut[0] == 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_cbdd186a_operator_call

// @f4 0x1412ec760
namespace ns_GameScript_HitFilter_ctor {
class GameScript_HitFilter_ctor_Thing {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void* Get();
};

class GameScript_HitFilter_ctor_Object {
public:
    virtual void* Destroy(uint32_t flags);
    volatile long refCount;
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void Unknown13();
    virtual void Unknown14();
    virtual void Unknown15();
    virtual void Unknown16();
    virtual void Unknown17();
    virtual void Unknown18();
    virtual void Unknown19();
    virtual void Unknown20();
    virtual void Unknown21();
    virtual void Unknown22();
    virtual void Unknown23();
    virtual void Unknown24();
    virtual void Unknown25();
    virtual void Unknown26();
    virtual void Unknown27();
    virtual void Unknown28();
    virtual void Unknown29();
    virtual void Unknown30();
    virtual void Unknown31();
    virtual void Unknown32();
    virtual void Unknown33();
    virtual void Unknown34();
    virtual void Unknown35();
    virtual void Unknown36();
    virtual void Unknown37();
    virtual void Unknown38();
    virtual void Unknown39();
    virtual void Unknown40();
    virtual void Unknown41();
    virtual void Unknown42();
    virtual void Unknown43();
    virtual void Unknown44();
    virtual void Unknown45();
    virtual void Unknown46();
    virtual void Unknown47();
    virtual void Unknown48();
    virtual void Unknown49();
    virtual GameScript_HitFilter_ctor_Thing* GetThing();
};

struct GameScript_HitFilter_ctor_Global {
    uint8_t base[0xb0];
    GameScript_HitFilter_ctor_Object* object;
};

struct GameScript_HitFilter_ctor_Result {
    void* value;
    void* second;
    void* third;
    void* fourth;
    uint8_t flag;
};

extern GameScript_HitFilter_ctor_Global* BSTSingletonSDMBase_pinstanceS_GameVM;

// Constructor: clears the result and fills it from the global object's thing while holding a reference to the object.
GameScript_HitFilter_ctor_Result* GameScript_HitFilter_ctor(GameScript_HitFilter_ctor_Result* result)
{
    result->flag = 1;
    result->second = 0;
    result->third = 0;
    result->fourth = 0;
    GameScript_HitFilter_ctor_Object* object = 0;
    GameScript_HitFilter_ctor_Object* source = BSTSingletonSDMBase_pinstanceS_GameVM->object;
    if (source) {
        object = source;
        _InterlockedIncrement(&object->refCount);
    }
    result->value = object->GetThing()->Get();
    if (_InterlockedDecrement(&object->refCount) == 0) {
        object->Destroy(1);
    }
    return result;
}
}   // namespace ns_GameScript_HitFilter_ctor

// @f4 0x1412ec830
namespace ns_GameScript_HitFilter_PassesFilter {
struct Filter
{
    void* source;
    uint32_t primaryId;
    uint32_t secondaryId;
    uint32_t firstMode;
    uint32_t secondMode;
    uint32_t thirdMode;
    uint32_t fourthMode;
    uint8_t invertResult;
};

struct FormObject
{
    uint8_t unk00[0x1a];
    uint8_t formType;
};

struct FilterLambda
{
    bool* matched;
    void** target;
};

bool GameScript_FormPassesFilter_uint64(void* context, void* source, void* extra);
FormObject* TESForm_GetFormByNumericID(uint32_t formId);
bool GameScript_SimpleFormPassesFilter(void* target, void* form);
void BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a(void* form, const FilterLambda& lambda);

static __forceinline bool ModeMatches(uint32_t mode, bool flag)
{
    if (mode == 0)
        return true;
    if (flag)
    {
        if (mode == 1)
            return true;
        return false;
    }
    if (mode == 2)
        return true;
    return false;
}

static __forceinline bool TargetMatches(uint32_t formId, void* target)
{
    FormObject* form = TESForm_GetFormByNumericID(formId);
    void* targetSlot = target;
    bool matched = (form == 0);
    if (matched)
        return true;
    if (target == 0)
        return false;
    if (form->formType == 0x5e)
    {
        FilterLambda lambda;
        lambda.matched = &matched;
        lambda.target = &targetSlot;
        BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a(form, lambda);
        return matched;
    }
    return GameScript_SimpleFormPassesFilter(target, form);
}

bool GameScript_HitFilter_PassesFilter(Filter* filter, void* context, void* firstTarget, void* secondTarget,
                   bool firstFlag, bool secondFlag, bool thirdFlag, bool fourthFlag, void* extra)
{
    bool matched = ModeMatches(filter->firstMode, firstFlag)
        && ModeMatches(filter->secondMode, secondFlag)
        && ModeMatches(filter->thirdMode, thirdFlag)
        && ModeMatches(filter->fourthMode, fourthFlag)
        && GameScript_FormPassesFilter_uint64(context, filter->source, extra)
        && TargetMatches(filter->primaryId, firstTarget)
        && TargetMatches(filter->secondaryId, secondTarget);
    return filter->invertResult ? matched : !matched;
}
}   // namespace ns_GameScript_HitFilter_PassesFilter

// @f4 0x1412ec9e0
namespace ns_GameScript_HitFilter_Save {
struct StreamBuffer {
    char* begin;
    char* end;
    char* cursor;
};

struct BinaryOutput;
extern int BSStorage_PrepareStreamBuffer(BinaryOutput*, unsigned);

struct OutputMethods {
    void (*operations[5])();
    int (*write)(BinaryOutput*, unsigned, const void*);
};

struct BinaryOutput {
    OutputMethods* methods;
    void* source;
    StreamBuffer* buffer;
    bool buffered;

    template <class T>
    int put(T& value) {
        int error;
        if (buffered && buffer) {
            error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
            if (!error) {
                StreamBuffer* active = buffer;
                *reinterpret_cast<T*>(active->cursor) = value;
                active->cursor += sizeof(T);
            }
        } else {
            error = methods->write(this, sizeof(T), &value);
        }
        return error;
    }
};

struct SaveContext {
    void (*reserved[2])();
    bool (*writeReference)(void*, BinaryOutput*, const void*);
};
struct SavedAction {
    void *reference;
    unsigned firstID, secondID;
    unsigned mode, direction, kind, state;
    bool enabled;
};
extern bool GameScript_WriteFormIDToSave(BinaryOutput*, unsigned);
bool GameScript_HitFilter_Save(const SavedAction* action, SaveContext** context, BinaryOutput* stream) {
    if (!(*context)->writeReference(context, stream, action->reference) ||
        !GameScript_WriteFormIDToSave(stream, action->firstID) || !GameScript_WriteFormIDToSave(stream, action->secondID))
        return false;
    unsigned char value = static_cast<unsigned char>(action->mode);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->direction);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->kind);
    if (stream->put(value)) return false;
    value = static_cast<unsigned char>(action->state);
    if (stream->put(value)) return false;
    value = action->enabled != 0;
    if (stream->put(value)) return false;
    return true;
}
}   // namespace ns_GameScript_HitFilter_Save

// @f4 0x1412ecc20
namespace ns_GameScript_HitFilter_Load {

namespace BSStorageDefs
{
enum ErrorCode : int;
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void UnknownVirtual08();
    virtual void UnknownVirtual10();
    virtual void UnknownVirtual18();
    virtual BSStorageDefs::ErrorCode Read(uint64_t aSize, uint8_t* const apBuffer) const;
};

namespace BSScript
{
struct IHandleReaderWriter
{
    virtual ~IHandleReaderWriter();
    virtual void UnknownVirtual08();
    virtual bool WriteHandle(BSStorage& aStorage, uint64_t aHandle) const;
    virtual bool ReadHandle(const BSStorage& aStorage, uint64_t& aHandle) const;
};
}

namespace GameScript
{
bool ReadFormIDFromSave(const BSStorage& aStorage, uint32_t& aFormID);

namespace
{
class HitFilter
{
public:
    bool Load(const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage);

private:
    uint64_t targetHandle;
    uint32_t firstFormID;
    uint32_t secondFormID;
    uint32_t firstFilter;
    uint32_t secondFilter;
    uint32_t thirdFilter;
    uint32_t fourthFilter;
    bool flag;
};
}
}


// src: PC_PDB_2019 0x1412ecc20
bool GameScript::HitFilter::Load(const BSScript::IHandleReaderWriter& aHandleReaderWriter, const BSStorage& aStorage)
{
    bool bSuccess = aHandleReaderWriter.ReadHandle(aStorage, targetHandle)
        && ReadFormIDFromSave(aStorage, firstFormID)
        && ReadFormIDFromSave(aStorage, secondFormID);
    uint8_t ucRaw;
    uint8_t ucOK = bSuccess;
    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        firstFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        secondFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        thirdFilter = uiValue;
    }

    {
        uint32_t uiValue = 0;
        if (ucOK)
        {
            uint8_t ucValue = 0;
            const BSStorageDefs::ErrorCode eReadError = aStorage.Read(1, &ucRaw);
            if (eReadError == 0)
                ucValue = ucRaw;
            const int iValid = eReadError == 0 && ucValue < 3;
            if ((iValid & 0xFF) != 0)
                uiValue = ucValue;
            ucOK = static_cast<uint8_t>(iValid);
        }
        fourthFilter = uiValue;
    }

    uint8_t ucFlag = 0;
    const bool bLoaded = ucOK && aStorage.Read(1, &ucRaw) == 0;
    if (bLoaded)
        ucFlag = ucRaw;
    flag = ucFlag != 0;
    return bLoaded;
}
}   // namespace ns_GameScript_HitFilter_Load

// @f4 0x1412ecde0
namespace ns_BGSGameScriptCombatEventHandler_lambda_88ddc075_operator_call {
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual int Unk_04(int, __int64);
};

int BGSGameScriptCombatEventHandler_lambda_88ddc075_operator_call(__int64 obj)
{
    __int64 ptr;
    unsigned int value;
    __int64 value2;
    unsigned int value3;
    unsigned char flag;
    unsigned char flag2;
    if (*(unsigned char*)*(__int64*)obj != 0) {
        ptr = *(__int64*)((char*)obj + 8);
        value = 1;
        *(__int64*)ptr;
        value2 = (__int64)&flag2;
        value3 = value;
        flag = 0;
        if ((unsigned int)((VObject*)ptr)->Unk_04((int)value3, value2) == 0) {
            flag = (unsigned int)flag2;
            if (flag < 3) goto done;
        }
        value = 0;
        done:
        *(unsigned char*)*(__int64*)obj = (unsigned char)value;
        if (*(unsigned char*)*(__int64*)obj != 0) {
            return (unsigned char)(unsigned int)flag;
        }
        return 0;
    }
    return 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_88ddc075_operator_call

// @f4 0x1412ece70
namespace ns_GameScript_HitFilterSet_AddFilter {
class TESForm
{
public:
    uint8_t formData[0x14];
    uint32_t formID;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return static_cast<T*>(Allocator::data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(Allocator::data)[i]; }

    uint32_t Find(const T& val) const
    {
        uint32_t found = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && found == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == val)
                found = i;
        }
        return found;
    }

    uint32_t Add(const T& val)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t idx = AddUninitialized(functor, Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
            new (&(*this)[idx]) T(val);
        return idx;
    }
};

namespace GameScript
{
    namespace CombatEventHandler
    {
        enum BoolFilter
        {
            kFalse,
            kTrue,
            kAny
        };
    }

    // One registered hit filter: the cause handle, the source and projectile form IDs and the hit-kind filters.
    struct HitFilter
    {
        HitFilter(uint64_t ahCause, const TESForm* apSource, const TESForm* apProjectile,
                  CombatEventHandler::BoolFilter aePowerHit, CombatEventHandler::BoolFilter aeSneakHit,
                  CombatEventHandler::BoolFilter aeBashHit, CombatEventHandler::BoolFilter aeBlockHit,
                  bool abMatch)
        {
            hCause = ahCause;
            const uint32_t sourceID = apSource ? apSource->formID : 0;
            uiSourceID = sourceID;
            const uint32_t projectileID = apProjectile ? apProjectile->formID : 0;
            uiProjectileID = projectileID;
            ePowerHit = aePowerHit;
            eSneakHit = aeSneakHit;
            eBashHit = aeBashHit;
            eBlockHit = aeBlockHit;
            bMatch = abMatch;
        }

        bool operator==(const HitFilter& other) const
        {
            return hCause == other.hCause && uiSourceID == other.uiSourceID &&
                   uiProjectileID == other.uiProjectileID && ePowerHit == other.ePowerHit &&
                   eSneakHit == other.eSneakHit && eBashHit == other.eBashHit && eBlockHit == other.eBlockHit &&
                   bMatch == other.bMatch;
        }

        uint64_t hCause;
        uint32_t uiSourceID;
        uint32_t uiProjectileID;
        CombatEventHandler::BoolFilter ePowerHit;
        CombatEventHandler::BoolFilter eSneakHit;
        CombatEventHandler::BoolFilter eBashHit;
        CombatEventHandler::BoolFilter eBlockHit;
        bool bMatch;
    };

    class HitFilterSet
    {
    public:
        void AddFilter(uint64_t ahCauseFilter, const TESForm* apSourceFilter, const TESForm* apProjectileFilter,
                       CombatEventHandler::BoolFilter aePowerHitFilter, CombatEventHandler::BoolFilter aeSneakHitFilter,
                       CombatEventHandler::BoolFilter aeBashHitFilter, CombatEventHandler::BoolFilter aeBlockHitFilter,
                       bool abMatchFilter);

        void* vtable;
        BSTArray<HitFilter> filters;
    };

    // src: PC_PDB_2019 0x1412ece70
    // Registers a hit filter unless an identical one is already registered.
    void HitFilterSet::AddFilter(uint64_t ahCauseFilter, const TESForm* apSourceFilter,
                                 const TESForm* apProjectileFilter, CombatEventHandler::BoolFilter aePowerHitFilter,
                                 CombatEventHandler::BoolFilter aeSneakHitFilter,
                                 CombatEventHandler::BoolFilter aeBashHitFilter,
                                 CombatEventHandler::BoolFilter aeBlockHitFilter, bool abMatchFilter)
    {
        HitFilter newFilter(ahCauseFilter, apSourceFilter, apProjectileFilter, aePowerHitFilter, aeSneakHitFilter,
                            aeBashHitFilter, aeBlockHitFilter, abMatchFilter);
        if (filters.Find(newFilter) == 0xFFFFFFFFu)
            filters.Add(newFilter);
    }
}
}   // namespace ns_GameScript_HitFilterSet_AddFilter

// @f4 0x1412ecff0
namespace ns_GameScript_HitFilterSet_RemoveFilter {
// Builds an event from its arguments (the two forms become their form IDs, 0 when absent) and hands a pointer to
// it to the dispatcher at +8 (BSTArray_ConditionalRemove_lambda_20562221, flag true). Real names unknown.

struct Form
{
    char unk00[0x14];
    uint32_t formID;   // 14
};

// A form remembered by its form ID (0 for none).
struct FormID
{
    FormID() {}
    FormID(const Form* form) : id(form ? form->formID : 0) {}

    uint32_t id;
};

struct Event
{
    void* source;              // 00
    FormID firstID;   // 08
    FormID secondID;  // 0c
    int32_t value1;     // 10
    int32_t value2;     // 14
    int32_t value3;     // 18
    int32_t value4;     // 1c
    bool flag;          // 20
};

struct Dispatcher
{
    void BSTArray_ConditionalRemove_lambda_20562221(const Event** event, bool immediate);
};

struct Sender
{
    void Send(void* source, Form* first, Form* second, int32_t value1, int32_t value2,
              int32_t value3, int32_t value4, bool flag);

    void* vtable;                    // 00
    Dispatcher dispatcher;  // 08
};

void Sender::Send(void* source, Form* first, Form* second, int32_t value1,
                           int32_t value2, int32_t value3, int32_t value4, bool flag)
{
    Event event;
    event.source = source;
    event.firstID = first;
    event.secondID = second;
    event.value1 = value1;
    event.value2 = value2;
    event.value3 = value3;
    event.value4 = value4;
    event.flag = flag;
    const Event* eventPtr = &event;
    dispatcher.BSTArray_ConditionalRemove_lambda_20562221(&eventPtr, true);
}
}   // namespace ns_GameScript_HitFilterSet_RemoveFilter

// @f4 0x1412ed080
namespace ns_GameScript_HitFilterSet_CheckFilterAndRemove {
struct NativeThunk
{
    void* unk00;
    void* target;
};

void BSTArray_ConditionalRemove_lambda_d99059b8(void* target, void** args, bool flag);

bool GameScript_HitFilterSet_CheckFilterAndRemove(NativeThunk* thunk, void* a2, void* a3, void* a4,
                   void* a5, void* a6, void* a7, void* a8, void* a9)
{
    bool result = false;
    void* args[9];
    args[0] = &result;
    args[1] = &a2;
    args[2] = &a3;
    args[3] = &a4;
    args[4] = &a5;
    args[5] = &a6;
    args[6] = &a7;
    args[7] = &a8;
    args[8] = a9;
    BSTArray_ConditionalRemove_lambda_d99059b8(&thunk->target, args, true);
    return result;
}
}   // namespace ns_GameScript_HitFilterSet_CheckFilterAndRemove

// @f4 0x1412ed110
namespace ns_GameScript_HitFilterSet_Save {
namespace BSScript
{
    struct IVMSaveLoadInterface { virtual void Slot00(); };
    struct IHandleReaderWriter { virtual void Slot00(); };
}

struct StreamBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* writePtr;
};

struct BSStorage
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual int WriteBytes(uint64_t size, void* data);
    uint64_t unk08;
    StreamBuffer* upStreamBuffer;
    bool UseStreamBuffer;
};

struct BSStorage;
struct HitFilter
{
    uint64_t unk00, unk08, unk10, unk18, unk20;
};

int BSStorage_PrepareStreamBuffer(BSStorage* st, uint64_t size);
bool GameScript_HitFilter_Save(const HitFilter* f, const BSScript::IHandleReaderWriter& rw, BSStorage& st);

struct HitFilterSet
{
    uint64_t unk00;
    HitFilter* filters;
    uint64_t unk10;
    uint32_t count;
    uint32_t unk1C;

    HitFilter* begin() const { HitFilter* r = 0; if (count) r = filters; return r; }
    HitFilter* end() const { HitFilter* r = 0; if (count) r = filters + count; return r; }
    bool GameScript_HitFilterSet_Save(const BSScript::IVMSaveLoadInterface& f, const BSScript::IHandleReaderWriter& rw, BSStorage& st) const;
};

bool HitFilterSet::GameScript_HitFilterSet_Save(const BSScript::IVMSaveLoadInterface& f, const BSScript::IHandleReaderWriter& rw, BSStorage& st) const
{
    uint32_t n = count;
    int err;
    if (st.UseStreamBuffer && st.upStreamBuffer) {
        err = BSStorage_PrepareStreamBuffer(&st, 4);
        if (err == 0) {
            StreamBuffer* b = st.upStreamBuffer;
            *b->writePtr = n;
            ++b->writePtr;
        }
    } else {
        err = st.WriteBytes(4, &n);
    }
    bool ok = (err == 0);
    if (ok) {
        HitFilter* it = begin();
        HitFilter* last = end();
        for (; it != last; ++it) {
            ok = GameScript_HitFilter_Save(it, rw, st);
            if (!ok) break;
        }
    }
    return ok;
}
}   // namespace ns_GameScript_HitFilterSet_Save

// @f4 0x1412ed1f0
namespace ns_GameScript_HitFilterSet_SaveEmpty {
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

bool GameScript_HitFilterSet_SaveEmpty(Object* object)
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
}   // namespace ns_GameScript_HitFilterSet_SaveEmpty

// @f4 0x1412ed650
namespace ns_BGSGameScriptCombatEventHandler_lambda_d99059b8_operator_call {
struct Item;

bool GameScript_HitFilter_PassesFilter(Item* item, void* first, void* second, void* third, bool flagA, bool flagB, bool flagC,
                   bool flagD, void* context);

// Tests each visited item with the captured settings; stops at the first one that passes.
struct ItemTest
{
    int BGSGameScriptCombatEventHandler_lambda_d99059b8_operator_call(Item* item, bool& passed);

    bool& anyPassed;
    void*& first;           // 0x08
    void*& second;          // 0x10
    void*& third;           // 0x18
    bool& flagA;            // 0x20
    bool& flagB;            // 0x28
    bool& flagC;            // 0x30
    bool& flagD;            // 0x38
    void* context;          // 0x40
};

// Returns 1 to keep visiting, 0 once an item passes.
int ItemTest::BGSGameScriptCombatEventHandler_lambda_d99059b8_operator_call(Item* item, bool& passed)
{
    bool result = GameScript_HitFilter_PassesFilter(item, first, second, third, flagA, flagB, flagC, flagD, context);
    anyPassed = result;
    passed = result;
    return !result;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_d99059b8_operator_call

// @f4 0x1412ed720
namespace ns_BGSGameScriptCombatEventHandler_lambda_0d057ddc_operator_call {
extern "C" bool GameScript_HitFilter_Save(void* self, void* a, void* b);

struct BGSGameScriptCombatEventHandler_lambda_0d057ddc_operator_call_Struct {
    uint8_t* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool BGSGameScriptCombatEventHandler_lambda_0d057ddc_operator_call(BGSGameScriptCombatEventHandler_lambda_0d057ddc_operator_call_Struct* self, void* param)
{
    uint8_t result = (uint8_t)GameScript_HitFilter_Save(param, self->unk08, self->unk10);
    *self->unk00 = result;
    return *self->unk00 != 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_0d057ddc_operator_call

// @f4 0x1412ed7d0
namespace ns_GameScript_MagicEffectApplyFilter_ctor {
class Resource
{
public:
    virtual ~Resource();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void* GetHandle();
};

class Source
{
public:
    virtual void* Destroy(uint32_t flags);

    long unk08;
};

class SourceObject : public Source
{
public:
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual Resource* GetResource();
};

struct SourcePointer
{
    SourceObject* object;

    void Release()
    {
        if (_InterlockedDecrement(&object->unk08) == 0)
            object->Destroy(1);
    }
};

struct Manager
{
    uint8_t unk00;
};

extern Manager* BSTSingletonSDMBase_pinstanceS_GameVM;

inline SourceObject* GetSource(Manager* manager)
{
    return *reinterpret_cast<SourceObject**>(reinterpret_cast<char*>(manager) + 0xb0);
}

struct HandleHolder
{
    void* handle;
    uint32_t unk08;
    bool unk0C;

    HandleHolder* GameScript_MagicEffectApplyFilter_ctor();
};

HandleHolder* HandleHolder::GameScript_MagicEffectApplyFilter_ctor()
{
    unk0C = true;
    unk08 = 0;
    SourcePointer source;
    source.object = 0;
    SourceObject* current = GetSource(BSTSingletonSDMBase_pinstanceS_GameVM);
    if (current)
    {
        source.object = current;
        _InterlockedIncrement(&current->unk08);
    }
    handle = source.object->GetResource()->GetHandle();
    source.Release();
    return this;
}
}   // namespace ns_GameScript_MagicEffectApplyFilter_ctor

// @f4 0x1412ed870
namespace ns_GameScript_MagicEffectApplyFilter_PassesFilter {
// GameScript::`anonymous namespace'::MagicEffectApplyFilter::PassesFilter
// src: PC_PDB_2019 0x1412ed870
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad[0x1a];
    unsigned char cFormType; // +0x1a
};

class TESObjectREFR;
class EffectSetting;
namespace BSScript { struct IObjectHandlePolicy { virtual ~IObjectHandlePolicy(); }; }

struct ListLambda
{
    bool* pbFound;
    const EffectSetting** ppEffect;
};

bool GameScript_FormPassesFilter_uint64(const TESObjectREFR& aCaster, unsigned __int64 auiHandle, const BSScript::IObjectHandlePolicy& aHandlePolicy); // FormPassesFilter
bool GameScript_SimpleFormPassesFilter(const EffectSetting* apEffect, TESForm* apForm);                                                                  // SimpleFormPassesFilter
void BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a(TESForm* apList, ListLambda& arFunctor);                                                                // BGSListForm::ForEachIDAndItemInList<...>

namespace GameScript { namespace {

class MagicEffectApplyFilter
{
public:
    unsigned __int64 uiHandle;  // +0x00
    unsigned int uiFormID;      // +0x08
    bool bMatch;                // +0x0c
    bool PassesFilter(const TESObjectREFR& aCaster, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& aHandlePolicy) const;
};

static inline bool CheckList(TESForm* apForm, bool& arbFound, const EffectSetting*& arpEffect)
{
    ListLambda f = { &arbFound, &arpEffect };
    BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a(apForm, f);
    return arbFound;
}

bool MagicEffectApplyFilter::PassesFilter(const TESObjectREFR& aCaster, const EffectSetting* apEffect, const BSScript::IObjectHandlePolicy& aHandlePolicy) const
{
    bool bPasses;
    if (GameScript_FormPassesFilter_uint64(aCaster, uiHandle, aHandlePolicy))
    {
        TESForm* pForm = TESForm::GetFormByNumericID(uiFormID);
        const EffectSetting* pEffect = apEffect;
        bool bFound = pForm == NULL;
        if (bFound || (pEffect && (pForm->cFormType == 0x5e ? CheckList(pForm, bFound, pEffect) : GameScript_SimpleFormPassesFilter(pEffect, pForm))))
            bPasses = true;
        else
            bPasses = false;
    }
    else
        bPasses = false;
    return bMatch ? bPasses : !bPasses;
}

}}
}   // namespace ns_GameScript_MagicEffectApplyFilter_PassesFilter

// @f4 0x1412ed930
namespace ns_GameScript_MagicEffectApplyFilter_Save {
namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone
};
}

// The buffer a storage writes through when it is buffered.
struct BSStorageStreamBuffer {
    uint64_t unk00;
    uint64_t unk08;
    char* pCursor;
};

// Something data can be read from and written to.
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual BSStorageDefs::ErrorCode WriteImpl(unsigned __int64 auiSize, const void* apData);

    template <class T>
    BSStorageDefs::ErrorCode Write(const T& arValue)
    {
        if (m_bBuffered && m_pBuffer) {
            const BSStorageDefs::ErrorCode eError = PrepareStreamBuffer(sizeof(T));
            if (eError != BSStorageDefs::kErrorNone) {
                return eError;
            }
            BSStorageStreamBuffer* pBuffer = m_pBuffer;
            *reinterpret_cast<T*>(pBuffer->pCursor) = arValue;
            pBuffer->pCursor += sizeof(T);
            return BSStorageDefs::kErrorNone;
        }
        return WriteImpl(sizeof(T), &arValue);
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
    uint64_t unk08;
    BSStorageStreamBuffer* m_pBuffer;
    bool m_bBuffered;
};

namespace BSScript {
class IHandleReaderWriter {
public:
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual bool WriteHandle(BSStorage& arStorage, unsigned __int64 aHandle) const;
};
}

namespace GameScript {

bool WriteFormIDToSave(BSStorage& arStorage, unsigned int auiFormID);

namespace {

// Chooses which magic effect applications a script hears about.
class MagicEffectApplyFilter {
public:
    bool Save(const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const;

    unsigned __int64 m_hCaster;
    unsigned int m_uiEffectID;
    unsigned char m_ucMatch;
};

// src: PC_PDB_2019 0x1412ed930
bool MagicEffectApplyFilter::Save(const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage) const
{
    if (aHandleReaderWriter.WriteHandle(arStorage, m_hCaster) && WriteFormIDToSave(arStorage, m_uiEffectID)) {
        const bool bMatch = m_ucMatch != 0;
        if (arStorage.Write(bMatch) == BSStorageDefs::kErrorNone) {
            return true;
        }
    }
    return false;
}

}
}
}   // namespace ns_GameScript_MagicEffectApplyFilter_Save

// @f4 0x1412ed9f0
namespace ns_GameScript_MagicEffectApplyFilter_Load {
struct SavedBinding;
struct BindingReader;
struct BindingFormat;

struct ReaderDispatch
{
    const void* bufferMethods[4];
    int32_t (*read)(BindingReader* reader, uint32_t size, void* destination);
};

struct FormatDispatch
{
    const void* formatMethods[3];
    bool (*readHeader)(BindingFormat* format, BindingReader* reader, SavedBinding* binding);
};

struct BindingReader
{
    const ReaderDispatch* dispatch;
};

struct BindingFormat
{
    const FormatDispatch* dispatch;
};

struct SavedBinding
{
    const void* dispatch;
    uint32_t formId;
    bool active;

    bool GameScript_MagicEffectApplyFilter_Load(BindingFormat* format, BindingReader* reader);
};

bool GameScript_ReadFormIDFromSave(BindingReader* reader, uint32_t* formId);

bool SavedBinding::GameScript_MagicEffectApplyFilter_Load(BindingFormat* format, BindingReader* reader)
{
    const bool headerRead = format->dispatch->readHeader(format, reader, this) &&
                            GameScript_ReadFormIDFromSave(reader, &formId);
    uint8_t activeByte = 0;
    uint8_t storedByte;
    bool success;
    if (headerRead && reader->dispatch->read(reader, sizeof(storedByte), &storedByte) == 0)
    {
        activeByte = storedByte;
        success = true;
    }
    else
    {
        success = false;
    }
    active = activeByte != 0;
    return success;
}
}   // namespace ns_GameScript_MagicEffectApplyFilter_Load

// @f4 0x1412eda80
namespace ns_GameScript_MagicEffectApplyFilterSet_AddFilter {
struct Source
{
    uint8_t unk00[0x14];
    uint32_t unk14;
};

struct Info
{
    uint32_t id;
    uint8_t flag;
};

struct Entry
{
    void* key;
    Info info;

    bool Matches(const Entry& other) const
    {
        return key == other.key && info.id == other.info.id && info.flag == other.info.flag;
    }
};

struct EntryArray
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* Items() { return static_cast<Entry*>(allocator.data); }

    uint32_t Find(const Entry& value)
    {
        uint32_t found = UINT32_MAX;
        for (uint32_t index = 0; index < base.size && found == UINT32_MAX; ++index)
        {
            if (Items()[index].Matches(value))
                found = index;
        }
        return found;
    }

    uint32_t Push(const Entry& value)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = base.AddUninitialized(functor, allocator.capacity, sizeof(Entry));
        if (index != UINT32_MAX)
        {
            Entry* slot = Items() + index;
            if (slot)
                *slot = value;
        }
        return index;
    }
};

struct Registry
{
    uint8_t unk00[8];
    EntryArray entries;
};

void GameScript_MagicEffectApplyFilterSet_AddFilter(Registry* registry, void* key, Source* source, bool flag)
{
    uint32_t id = source ? source->unk14 : 0;
    Entry value;
    value.key = key;
    value.info.id = id;
    value.info.flag = flag;
    if (registry->entries.Find(value) == UINT32_MAX)
        registry->entries.Push(value);
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_AddFilter

// @f4 0x1412eddb0
namespace ns_GameScript_MagicEffectApplyFilterSet_Save {
namespace BSScript
{
	class IVMSaveLoadInterface;
	class IHandleReaderWriter;
}

namespace MemoryManager
{
	// A block handed out by the memory manager.  src: PDB 1.10.155
	struct AutoScrapBuffer
	{
		void* pPtr;
	};
}

namespace BSStorageDefs
{
	enum ErrorCode
	{
		kOK = 0
	};

	enum SeekMode
	{
		kAbsolute = 0, // src: reasoned
		kCurrent,
		kEnd
	};

	// A scratch stream the game writes through directly.  src: PDB 1.10.155
	struct StreamBuffer
	{
		uint64_t Capacity;
		MemoryManager::AutoScrapBuffer Buffer;
		unsigned char* pHead;
	};
}

// The engine's intrusively refcounted base.  src: PDB 1.10.155
struct BSIntrusiveRefCounted
{
	unsigned int uiRefCount;
};

// A VM byte stream; save data is written through it.  src: PDB 1.10.155
class BSStorage : public BSIntrusiveRefCounted
{
public:
	virtual ~BSStorage() {}
	virtual uint64_t GetSize() = 0;
	virtual uint64_t GetPosition() = 0;
	virtual BSStorageDefs::ErrorCode Seek(int64_t offset, BSStorageDefs::SeekMode eMode) = 0;
	virtual BSStorageDefs::ErrorCode Read(uint64_t auiSize, unsigned char* apData) = 0;
	virtual BSStorageDefs::ErrorCode Write(uint64_t auiSize, const unsigned char* apData) = 0;

	std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
	bool UseStreamBuffer;
};

BSStorageDefs::ErrorCode BSStorage_PrepareStreamBuffer(BSStorage* apStorage, unsigned int auiSize);

namespace GameScript
{
	// One pending "magic effect applied" script event filter.  src: PDB 1.10.155
	struct MagicEffectApplyFilter
	{
		uint64_t hCasterHandle;
		unsigned int uiEffectFormID;
		bool bMatchFilter;
	};

	bool GameScript_MagicEffectApplyFilter_Save(MagicEffectApplyFilter* apFilter, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage);

	// Refcounted set of those filters, held by the VM's registration map.  src: PDB 1.10.155
	class MagicEffectApplyFilterSet : public BSIntrusiveRefCounted
	{
	public:
		// BSTArray<MagicEffectApplyFilter, BSTArrayHeapAllocator> Filters;  src: PDB 1.10.155
		struct FilterArray : BSTArrayHeapAllocator, BSTArrayBase
		{
			GameScript::MagicEffectApplyFilter* begin() const {
				GameScript::MagicEffectApplyFilter* p = nullptr;
				if (size != 0) {
					p = static_cast<GameScript::MagicEffectApplyFilter*>(data);
				}
				return p;
			}

			GameScript::MagicEffectApplyFilter* end() const {
				GameScript::MagicEffectApplyFilter* p = nullptr;
				if (size != 0) {
					p = static_cast<GameScript::MagicEffectApplyFilter*>(data) + size;
				}
				return p;
			}
		} Filters;

		bool Save(const BSScript::IVMSaveLoadInterface* __formal, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage);
	};
}

bool GameScript::MagicEffectApplyFilterSet::Save(const BSScript::IVMSaveLoadInterface* __formal, const BSScript::IHandleReaderWriter* aHandleReaderWriter, BSStorage* arStorage)
{
	BSStorageDefs::ErrorCode errorCode;
	unsigned int uiSize = Filters.size;

	if (!arStorage->UseStreamBuffer || arStorage->upStreamBuffer.get() == nullptr) {
		errorCode = arStorage->Write(4, reinterpret_cast<const unsigned char*>(&uiSize));
	} else {
		errorCode = BSStorage_PrepareStreamBuffer(arStorage, 4);
		if (errorCode == BSStorageDefs::kOK) {
			BSStorageDefs::StreamBuffer* pStreamBuffer = arStorage->upStreamBuffer.get();
			*reinterpret_cast<uint32_t*>(pStreamBuffer->pHead) = uiSize;
			pStreamBuffer->pHead += 4;
		}
	}

	bool bResult = errorCode == BSStorageDefs::kOK;
	if (bResult) {
		for (GameScript::MagicEffectApplyFilter* pFilter = Filters.begin(), *pFilterEnd = Filters.end(); pFilter != pFilterEnd; ++pFilter) {
			bResult = GameScript_MagicEffectApplyFilter_Save(pFilter, aHandleReaderWriter, arStorage);
			if (!bResult) {
				break;
			}
		}
	}

	return bResult;
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_Save

// @f4 0x1412ede80
namespace ns_GameScript_MagicEffectApplyFilterSet_SaveEmpty {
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

bool GameScript_MagicEffectApplyFilterSet_SaveEmpty(Object* object)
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
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_SaveEmpty

// @f4 0x1412ee0c0
namespace ns_GameScript_MagicEffectApplyFilterSet_ForceReleaseObject {
void BSTArrayBase_MoveItems(void* arr, void* data, int at, int from, int n, int elemSize);

struct Entry { __int64 key; __int64 value; };
struct EntryArray {
    char pad0[8];
    Entry* data;                // +0x08
    char pad10[8];
    unsigned int count;         // +0x18
};
struct Kept_int { volatile int v; };

int GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(EntryArray* self, __int64 key)
{
    unsigned int count = self->count;
    unsigned int flags = 0;
    Kept_int keep;
    keep.v = 0;
    Entry* it = 0;
    if (count)
        it = self->data;
    for (;;) {
        flags |= 1;
        Entry* end;
        if (count == 0)
            end = 0;
        else
            end = self->data + count;
        bool more = it != end;
        if (flags & 1)
            flags &= ~1u;
        if (!more)
            return count;
        if (it->key == key) {
            Entry* data = self->data;
            __int64 index = it - data;
            if (count == 1) {
                if (data) {
                    self->count = 0;
                    count = 0;
                    it = 0;
                    continue;
                }
            } else {
                BSTArrayBase_MoveItems(&self->count, data, (int)index, (int)index + 1, count - (int)index - 1, 16);
                --self->count;
            }
            count = self->count;
            if (count == 0) {
                it = 0;
                continue;
            }
            it = self->data + (unsigned int)index;
            continue;
        }
        ++it;
    }
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_ForceReleaseObject

// @f4 0x1412ee260
namespace ns_BGSGameScriptCombatEventHandler_lambda_1fd12bb6_operator_call {
struct Object;
struct Type1_10;
struct Type2_0;
struct Arg2;

struct Object
{
	Type2_0* p0;
	unsigned __int64 u8;
	Type1_10* p10;
	unsigned __int64 u18;
};

struct Type1_10
{
	unsigned __int64 u0;
};

struct Type2_0
{
	unsigned char u0;
};

struct Arg2
{
	unsigned char u0;
};

unsigned char GameScript_MagicEffectApplyFilter_PassesFilter(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

unsigned int BGSGameScriptCombatEventHandler_lambda_1fd12bb6_operator_call(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	unsigned char r0 = GameScript_MagicEffectApplyFilter_PassesFilter(auiArg1, apThis->u8, apThis->p10->u0, apThis->u18);
	apThis->p0->u0 = (unsigned char)r0;
	unsigned int v0 = (unsigned char)r0;
	apArg2->u0 = (unsigned char)r0;
	return !(unsigned char)v0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_1fd12bb6_operator_call

// @f4 0x1412ee2d0
namespace ns_BGSGameScriptCombatEventHandler_lambda_816a1772_operator_call {
extern "C" bool GameScript_MagicEffectApplyFilter_Save(void* self, void* a, void* b);

struct BGSGameScriptCombatEventHandler_lambda_0d057ddc_operator_call_Struct {
    uint8_t* unk00;
    void* unk08;
    void* unk10;
};

extern "C" bool BGSGameScriptCombatEventHandler_lambda_816a1772_operator_call(BGSGameScriptCombatEventHandler_lambda_0d057ddc_operator_call_Struct* self, void* param)
{
    uint8_t result = (uint8_t)GameScript_MagicEffectApplyFilter_Save(param, self->unk08, self->unk10);
    *self->unk00 = result;
    return *self->unk00 != 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_816a1772_operator_call

// @f4 0x1412ee380
namespace ns_GameScript_OutputEventRegistrationToLog {
struct CachedErrorMessage {
    const void* const* vtable;
    const void* capture;
    void* message;
};

struct RegistrationLogContext {
    const char* linePrefix;
    const char* eventType;
    unsigned __int64 eventTarget;
    const void* registeredObj;
    const void* vm;
};

struct BSScriptIVirtualMachine {
    void** vtable;
};

struct BSScriptErrorLogger;
typedef BSScriptErrorLogger* (*GetErrorLoggerFn)(const BSScriptIVirtualMachine* vm);

extern const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable[];
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* error);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* error);
void BSFixedString_ctor(void** str);
void BSFixedString_dtor(void** str);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScriptErrorLogger* logger, CachedErrorMessage* error, uint32_t severity);

namespace BSScript {
class Object;
class IVirtualMachine;
}

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* pPtr;
};

class BSTSmartPointerIntrusiveRefCount;

namespace GameScript {
namespace {

// src: PC_PDB_2019 0x1412ee380
void OutputEventRegistrationToLog(char const* apLinePrefix, char const* apEventType, unsigned __int64 aEventTarget,
                                  BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> const& aspRegisteredObj,
                                  BSScript::IVirtualMachine const& aVM)
{
    RegistrationLogContext context;
    context.linePrefix = apLinePrefix;
    context.eventType = apEventType;
    context.eventTarget = aEventTarget;
    context.registeredObj = &aspRegisteredObj;
    context.vm = &aVM;

    const BSScriptIVirtualMachine* vm = reinterpret_cast<const BSScriptIVirtualMachine*>(&aVM);
    BSScriptErrorLogger* logger = reinterpret_cast<GetErrorLoggerFn>(vm->vtable[0x190 / 8])(vm);

    CachedErrorMessage error;
    BSScript_ICachedErrorMessage_ctor(&error);
    error.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;
    error.capture = &context;
    BSFixedString_ctor(&error.message);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &error, 0);
    BSFixedString_dtor(&error.message);
    BSScript_ICachedErrorMessage_dtor(&error);
}

}
}
}   // namespace ns_GameScript_OutputEventRegistrationToLog

// @f4 0x1412ee540
namespace ns_GameScript_Internal_HitRegistrationList_AddRegistration {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    void* unknown018;
    void* unknown020;
    void* unknown028;
    void* unknown030;
    void* unknown038;
};

void GameScript_AddToMapAndCall_HitFilterSet(void* object, void* context, ArgList* args);

void GameScript_Internal_HitRegistrationList_AddRegistration(Object* object, void* context, void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    args.unknown018 = &fourth;
    args.unknown020 = &fifth;
    args.unknown028 = &sixth;
    args.unknown030 = &seventh;
    args.unknown038 = &eighth;
    GameScript_AddToMapAndCall_HitFilterSet(&object->unknown008, context, &args);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_AddRegistration

// @f4 0x1412ee5b0
namespace ns_GameScript_Internal_HitRegistrationList_RemoveRegistration {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    void* unknown018;
    void* unknown020;
    void* unknown028;
    void* unknown030;
    void* unknown038;
};

void GameScript_GetFromMapCallAndClear_HitFilterSet(void* object, void* context, ArgList* args);

void GameScript_Internal_HitRegistrationList_RemoveRegistration(Object* object, void* context, void* first, void* second, void* third, void* fourth, void* fifth, void* sixth, void* seventh, void* eighth)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    args.unknown018 = &fourth;
    args.unknown020 = &fifth;
    args.unknown028 = &sixth;
    args.unknown030 = &seventh;
    args.unknown038 = &eighth;
    GameScript_GetFromMapCallAndClear_HitFilterSet(&object->unknown008, context, &args);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_RemoveRegistration

// @f4 0x1412ee620
namespace ns_GameScript_Internal_HitRegistrationList_HandleEvent {
// src: PC_PDB_2019 0x1412ee620
// void GameScript::Internal::HitRegistrationList::HandleEvent(...) (Game/Script/EventHandlers/
// BGSGameScriptCombatEventHandler.cpp): under the script memory context (0x12), walks the registration map and
// removes the registrations whose hit filters the event satisfies (they get the event sent to them).

// The thread's current memory context id.
extern __declspec(thread) uint32_t etMemContextS;

// Sets the thread's memory context for a scope.
struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = saved; }
    uint32_t saved;
};

class TESForm;
class TESObjectREFR;
class BGSProjectile;
class BSFixedString;

namespace BSScript
{
    class IVirtualMachine;
}

// src: symbol map (HitFilterVisitor, the ConditionalRemoveImpl functor): every hit detail, by reference.
struct HitFilterVisitor
{
    HitFilterVisitor(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR* const& apCause,
                     const TESForm* const& apSource, const BGSProjectile* const& apProjectile, const bool& abPowerHit,
                     const bool& abSneakHit, const bool& abBashHit, const bool& abBlockHit, const BSFixedString& arMaterial) :
        rCause(apCause),
        rSource(apSource),
        rProjectile(apProjectile),
        rPowerHit(abPowerHit),
        rSneakHit(abSneakHit),
        rBashHit(abBashHit),
        rBlockHit(abBlockHit),
        rVM(aVM),
        rTarget(aTarget),
        rMaterial(arMaterial)
    {
    }

    const TESObjectREFR* const& rCause;         // 00
    const TESForm* const& rSource;              // 08
    const BGSProjectile* const& rProjectile;    // 10
    const bool& rPowerHit;                      // 18
    const bool& rSneakHit;                      // 20
    const bool& rBashHit;                       // 28
    const bool& rBlockHit;                      // 30
    BSScript::IVirtualMachine& rVM;             // 38
    const TESObjectREFR& rTarget;               // 40
    const BSFixedString& rMaterial;             // 48

private:
    HitFilterVisitor& operator=(const HitFilterVisitor&);
};

// src: PC_PDB_2019 (BSTScatterTableBase<...HitFilterSet...>::ConditionalRemoveImpl<HitFilterVisitor>)
struct HitRegistrationTable;
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4(HitRegistrationTable* apTable, const HitFilterVisitor& arVisitor) throw();

// src: PC_PDB_2019 (BSTScatterTableBase<...>, reduced)
struct HitRegistrationTable
{
    uint32_t uiPad00;           // 00
    uint32_t uiSize;            // 04
};

// src: PC_PDB_2019 (BSTHashMap<BSTSmartPointer<BSScript::Object>, BSTSmartPointer<HitFilterSet>>, reduced: its
// scatter table base sits at +8)
struct HitRegistrationMap
{
    void* pUnk00;               // 00
    HitRegistrationTable kTable;    // 08
};

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 (GameScript::Internal::HitRegistrationList)
        class HitRegistrationList
        {
        public:
            void HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget, const TESObjectREFR* apCause,
                             const TESForm* apSource, const BGSProjectile* apProjectile, bool abPowerHit, bool abSneakHit,
                             bool abBashHit, bool abBlockHit, const BSFixedString& arMaterial);

            uint32_t uiRefCount;            // 00 (BSIntrusiveRefCounted)
            HitRegistrationMap RegistrationMap;     // 08
        };

        void HitRegistrationList::HandleEvent(BSScript::IVirtualMachine& aVM, const TESObjectREFR& aTarget,
                                              const TESObjectREFR* apCause, const TESForm* apSource,
                                              const BGSProjectile* apProjectile, bool abPowerHit, bool abSneakHit,
                                              bool abBashHit, bool abBlockHit, const BSFixedString& arMaterial)
        {
            MemoryContextScope scope(0x12);
            BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4(&RegistrationMap.kTable, HitFilterVisitor(aVM, aTarget, apCause, apSource, apProjectile, abPowerHit,
                                                                abSneakHit, abBashHit, abBlockHit, arMaterial));
        }
    }
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_HandleEvent

// @f4 0x1412ee6d0
namespace ns_GameScript_Internal_HitRegistrationList_Save {
void GameScript_SaveMap_HitFilterSet(char*, uint64_t*, void*, char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_Internal_HitRegistrationList_Save(char* arg0, char* arg1, char* arg2, char* arg3)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    uint64_t out2;
    out1.f0 = arg3;
    out1.f8 = arg1;
    GameScript_SaveMap_HitFilterSet((arg0 + 0x8), &out2, &out1, arg1, arg2, arg3);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_Save

// @f4 0x1412ee720
namespace ns_GameScript_Internal_HitRegistrationList_Load {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

// Sets the thread's memory context for its scope.
struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Pair
{
    void* second;
    void* first;
};

struct Inner
{
    char data[8];
};

void GameScript_LoadMap_HitFilterSet(Inner* self, Pair* pair, void* a, void* b, void* c, void* d) throw();

struct Object
{
    char pad[8];
    Inner inner;      // 0x08

    void GameScript_Internal_HitRegistrationList_Load(void* a, void* b, void* c, void* d);
};

void Object::GameScript_Internal_HitRegistrationList_Load(void* a, void* b, void* c, void* d)
{
    ScopedMemoryContext memoryContext(0x12);
    Pair pair;
    pair.second = c;
    pair.first = a;
    GameScript_LoadMap_HitFilterSet(&inner, &pair, a, b, c, d);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_Load

// @f4 0x1412ee790
namespace ns_GameScript_Internal_HitRegistrationList_ForceReleaseObject {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void GameScript_Internal_HitRegistrationList_ForceReleaseObject(Arg* arg);
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::GameScript_Internal_HitRegistrationList_ForceReleaseObject(Arg* arg)
{
    Arg* copy = arg;
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(&member, &copy);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_ForceReleaseObject

// @f4 0x1412ee7c0
namespace ns_GameScript_Internal_HitRegistrationList_HandleChanged {
void BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_Internal_HitRegistrationList_HandleChanged(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d((arg0 + 0x10), &out1);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_HandleChanged

// @f4 0x1412ee7f0
namespace ns_GameScript_Internal_HitRegistrationList_DumpEventInformationToLog {
// The captures handed to the per-entry visit: five pointer-sized values.
struct EntryVisitor {
    const void* unk00;
    const void* unk08;
    const void* unk10;
    const void* unk18;
    const void* unk20;
};

// The table walked at +0x10 of the owner.
struct EntryTable {
    void BSTScatterTableBase_ForEachImpl_lambda_e7abf569(const EntryVisitor& visitor);
};

struct EntryOwner {
    void* unk00;
    void* unk08;
    EntryTable table;

    void GameScript_Internal_HitRegistrationList_DumpEventInformationToLog(const void* a, const void* b, const void* c, const void* d, const void* e);
};

// Visits every entry of the table with the given captures.
void EntryOwner::GameScript_Internal_HitRegistrationList_DumpEventInformationToLog(const void* a, const void* b, const void* c, const void* d, const void* e)
{
    EntryVisitor visitor = { a, b, c, d, e };
    table.BSTScatterTableBase_ForEachImpl_lambda_e7abf569(visitor);
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_DumpEventInformationToLog

// @f4 0x1412ee890
namespace ns_BGSGameScriptCombatEventHandler_lambda_e99a2455_operator_call {
struct ScriptObject;
struct HandleTarget;

void* GameScript_HitFilterSet_AddFilter(HandleTarget* target, void* handle, ScriptObject* first, ScriptObject* second, uint32_t a,
                    uint32_t b, uint32_t c, uint32_t d, uint8_t flag);

// Lambda-style forwarder: every capture is held by reference and dereferenced into the call.
struct ForwardCapture {
    void** handle;
    ScriptObject** first;
    ScriptObject** second;
    uint32_t* a;
    uint32_t* b;
    uint32_t* c;
    uint32_t* d;
    uint8_t* flag;

    void* BGSGameScriptCombatEventHandler_lambda_e99a2455_operator_call(HandleTarget** target);
};

void* ForwardCapture::BGSGameScriptCombatEventHandler_lambda_e99a2455_operator_call(HandleTarget** target)
{
    return GameScript_HitFilterSet_AddFilter(*target, *handle, *first, *second, *a, *b, *c, *d, *flag);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_e99a2455_operator_call

// @f4 0x1412ee960
namespace ns_BGSGameScriptCombatEventHandler_lambda_cdd873e4_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;
struct Object8;
struct Object9;
struct Object10;
struct Object11;
struct Object12;
struct Object13;

struct Object
{
    Object10* m0; // +0x0
    Object9* m8; // +0x8
    Object8* m10; // +0x10
    Object7* m18; // +0x18
    Object6* m20; // +0x20
    Object5* m28; // +0x28
    Object4* m30; // +0x30
    Object3* m38; // +0x38
};

struct Object2
{
    Object13* m0; // +0x0
};

struct Object3
{
    unsigned char m0; // +0x0
};

struct Object4
{
    int m0; // +0x0
};

struct Object5
{
    int m0; // +0x0
};

struct Object6
{
    int m0; // +0x0
};

struct Object7
{
    int m0; // +0x0
};

struct Object8
{
    Object12* m0; // +0x0
};

struct Object9
{
    Object11* m0; // +0x0
};

struct Object10
{
    void* m0; // +0x0
};

struct Object11
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object12
{
    uint8_t pad0[0x14];
    int m14; // +0x14
};

struct Object13
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct StackObj20
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    int m1c; // +0x1c
    unsigned char m20; // +0x20
};

void BSTArray_ConditionalRemove_lambda_20562221(void*, void*, unsigned char, void*);

void BGSGameScriptCombatEventHandler_lambda_cdd873e4_operator_call(Object* apArg1, Object2* apArg2)
{
    StackObj20 tmp;
    void* tmp2;
    Object13* value = apArg2->m0;
    int value2 = apArg1->m38->m0;
    int value3 = apArg1->m30->m0;
    int value4 = apArg1->m28->m0;
    int value5 = apArg1->m20->m0;
    int value6 = apArg1->m18->m0;
    Object12* value7 = apArg1->m10->m0;
    Object11* value8 = apArg1->m8->m0;
    tmp.m0 = apArg1->m0->m0;
    int value9;
    if (value8 != 0)
    {
        value9 = value8->m14;
    }
    else
    {
        value9 = 0;
    }
    tmp.m8 = value9;
    int value10 = 0;
    if (value7 != 0)
    {
        value10 = value7->m14;
    }
    tmp.mc = value10;
    tmp.m10 = value6;
    tmp2 = &tmp;
    tmp.m14 = value5;
    tmp.m18 = value4;
    tmp.m1c = value3;
    tmp.m20 = value2;
    BSTArray_ConditionalRemove_lambda_20562221(&value->m8, &tmp2, 1, value);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_cdd873e4_operator_call

// @f4 0x1412eed60
namespace ns_BGSGameScriptCombatEventHandler_lambda_c09462a9_operator_call {
extern __declspec(thread) unsigned etMemContextS;

struct ScriptType {
  union {
    uintptr_t bits;
    unsigned raw;
  };
  ScriptType(unsigned kind) {
    bits = 0;
    raw = kind;
  }
};
struct Variable {
  ScriptType type;
  uintptr_t value;
  Variable(const ScriptType &kind) : type(kind), value(0) {}
  void swap(Variable &other) {
    std::swap(type, other.type);
    std::swap(value, other.value);
  }
};
struct Arguments {
  void *heap;
  Variable *data;
};
struct Object;
struct VM;
struct FixedString {
  const char *entry;
};
extern void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(Arguments *, unsigned);
extern Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(Object *, VM *);
extern Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptCombatEventHandler(Object *, VM *);
extern Variable BSScript_Internal_CreateVarFromValue_BGSProjectile(Object *, VM *);
extern void BSScript_Variable_Cleanup(Variable *);
extern void BSScript_Variable_FromString(Variable *, FixedString *);
extern unsigned BSScript_TypeInfo_GetRawType(const Variable *);
struct EventArguments {
  Object *sender;
  VM *vm;
  Object **source;
  Object **target;
  Object **extra;
  bool *firstFlag, *secondFlag, *thirdFlag, *fourthFlag;
  FixedString *name;
};
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 18; }
  void restore() const { etMemContextS = previous; }
};
bool BGSGameScriptCombatEventHandler_lambda_c09462a9_operator_call(const EventArguments &event, Arguments &arguments) {
  MemoryContext context;
  BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&arguments, 9);
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(event.sender, event.vm);
    temporary.swap(arguments.data[0]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(*event.source, event.vm);
    temporary.swap(arguments.data[1]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptCombatEventHandler(*event.target, event.vm);
    temporary.swap(arguments.data[2]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable temporary = BSScript_Internal_CreateVarFromValue_BGSProjectile(*event.extra, event.vm);
    temporary.swap(arguments.data[3]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.firstFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[4]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.secondFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[5]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.thirdFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[6]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    bool value = *event.fourthFlag;
    Variable temporary(5);
    if (BSScript_TypeInfo_GetRawType(&temporary) == 5)
      temporary.value = value ? 1 : 0;
    temporary.swap(arguments.data[7]);
    BSScript_Variable_Cleanup(&temporary);
  }
  {
    Variable name(2);
    BSScript_Variable_FromString(&name, event.name);
    name.swap(arguments.data[8]);
    BSScript_Variable_Cleanup(&name);
  }
  context.restore();
  return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_c09462a9_operator_call

// @f4 0x1412ef0f0
namespace ns_BGSGameScriptCombatEventHandler_lambda_d3ac9203_operator_call {
// A block of storage that appends 8-byte values at a moving cursor.
struct WriteBlock {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t* writePtr;   // +0x10
};

// The buffer an item is appended to; it has a direct path when a block is
// available and a virtual slow path otherwise.
struct Buffer {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int AppendSlow(uint32_t itemSize, const void* item);   // +0x28
    virtual void v06();
    virtual void v07();
    virtual uint64_t Lookup(uint64_t key);                         // +0x40

    uint64_t state;       // +0x08
    WriteBlock* block;    // +0x10
    bool direct;          // +0x18
};

struct Owner {
    Buffer* buffer;       // +0x00
    Buffer* source;       // +0x08
};

int BSStorage_PrepareStreamBuffer(Buffer* buffer, uint32_t itemSize);

bool BGSGameScriptCombatEventHandler_lambda_d3ac9203_operator_call(Owner* owner, uint64_t* value)
{
    uint64_t item = owner->source->Lookup(*value);
    Buffer* buffer = owner->buffer;
    int status;
    if (buffer->direct && buffer->block) {
        status = BSStorage_PrepareStreamBuffer(buffer, 8);
        if (status == 0) {
            WriteBlock* block = buffer->block;
            *block->writePtr = item;
            block->writePtr++;
        }
    } else {
        status = buffer->AppendSlow(8, &item);
    }
    return status == 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_d3ac9203_operator_call

// @f4 0x1412ef1a0
namespace ns_BGSGameScriptCombatEventHandler_lambda_83f71752_operator_call {
struct Provider {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context {
    Provider* provider;
    Validator* validator;
};

struct ErrorCapture {
    void* vtable;
    void** capturedPtr;
};

struct Message {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString {
    void* data;
};

struct ErrorHandler {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture* capture, uint32_t flags);
    long refCount;
};

struct Global {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler* handler;
};

extern Global* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_vftable[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture* capture);
void BSFixedString_ctor(ErrorString* message);
void BSFixedString_dtor(ErrorString* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture* capture);

bool BGSGameScriptCombatEventHandler_lambda_83f71752_operator_call(Context* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler* handler = 0;
        ErrorHandler* candidate = BSTSingletonSDMBase_pinstanceS_GameVM->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture*)&msg.m_vtable);
        msg.m_vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_vftable;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor((ErrorString*)&msg.m_msg);

        handler->report((ErrorCapture*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_83f71752_operator_call

// @f4 0x1412ef2d0
namespace ns_BGSGameScriptCombatEventHandler_lambda_12ff1bd3_operator_call {
// src: modding community (shared symbol map)
class BSFixedString
{
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

struct LocalString
{
    char buffer[0x400];
    char* text;
    uint32_t length;

    LocalString() : text(0), length(0) {}
    const char* c_str() const { return text ? text : ""; }
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(LocalString* string, const char* format, ...);

void BGSGameScriptCombatEventHandler_lambda_12ff1bd3_operator_call(uint64_t** id, BSFixedString* result)
{
    LocalString text;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, "Object with save ID 0x%016I64X is missing, discarding hit registrations", **id);
    *result = text.c_str();
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_12ff1bd3_operator_call

// @f4 0x1412ef360
namespace ns_BGSGameScriptCombatEventHandler_lambda_e7abf569_operator_call {
extern "C" uint64_t BSScript_Object_GetHandle(uint64_t handle);
extern "C" int BSFixedString_QLength(void* obj);
extern "C" bool BSScript_IsTypeOrParentType(void* obj, uint64_t handle);
extern "C" void GameScript_OutputEventRegistrationToLog(void* self, const char* name, void* r8, void* r9, uint64_t stackArg);
extern "C" const char str_hit[];

struct BGSGameScriptCombatEventHandler_lambda_e7abf569_operator_call_Struct {
    void* unk00;
    void* unk08;
    uint64_t unk10;
    void* unk18;
    uint64_t unk20;
};

extern "C" int BGSGameScriptCombatEventHandler_lambda_e7abf569_operator_call(BGSGameScriptCombatEventHandler_lambda_e7abf569_operator_call_Struct* self, uint64_t* handlePtr)
{
    uint64_t handle = *handlePtr;
    if (handle != 0) {
        if (BSScript_Object_GetHandle(handle) == self->unk10) {
            if (BSFixedString_QLength(self->unk18) == 0 || BSScript_IsTypeOrParentType(self->unk18, *handlePtr)) {
                GameScript_OutputEventRegistrationToLog(self->unk00, str_hit, self->unk08, handlePtr, self->unk20);
            }
        }
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_e7abf569_operator_call

// @f4 0x1412ef3e0
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_AddRegistration {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void GameScript_AddToMapAndCall_MagicEffectApplyFilterSet(void* object, void* context, ArgList* args);

void GameScript_Internal_MagicEffectApplyRegistrationList_AddRegistration(Object* object, void* context, void* first, void* second, void* third)
{
    ArgList args;
    args.unknown000 = &first;
    args.unknown008 = &second;
    args.unknown010 = &third;
    GameScript_AddToMapAndCall_MagicEffectApplyFilterSet(&object->unknown008, context, &args);
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_AddRegistration

// @f4 0x1412ef420
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_RemoveRegistration {
struct EventRegistry;
struct EventListener;
struct EventContext;
struct FixedString
{
    const char* text;
};

struct EventOwner
{
    const void* dispatch;

    EventRegistry* Registry()
    {
        return reinterpret_cast<EventRegistry*>(this + 1);
    }
};

struct ListenerRemoval
{
    EventListener* const* listener;
    EventContext* const* context;
    const bool* removeAll;
};

void GameScript_GetFromMapCallAndClear_MagicEffectApplyFilterSet(EventRegistry* registry, const FixedString& name, const ListenerRemoval& removal);

void GameScript_Internal_MagicEffectApplyRegistrationList_RemoveRegistration(EventOwner* owner, const FixedString& name, EventListener* listener,
                    EventContext* context, bool removeAll)
{
    const ListenerRemoval removal = {&listener, &context, &removeAll};
    GameScript_GetFromMapCallAndClear_MagicEffectApplyFilterSet(owner->Registry(), name, removal);
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_RemoveRegistration

// @f4 0x1412ef460
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent {
struct GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent_Arguments {
    void* fourth;
    void** fifth;
    void* second;
    void* third;
};

struct GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent_Owner {
    char unknown0[0x10];
    char member[8];

    void GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent(void* second, void* third, void* fourth, void* fifth);
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03(void* member, GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent_Arguments* arguments);

extern __declspec(thread) int etMemContextS;

// Runs the member action with the per-thread mode set to 0x12 and the arguments bundled for it.
void GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent_Owner::GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent(void* second, void* third, void* fourth, void* fifth)
{
    int saved = etMemContextS;
    etMemContextS = 0x12;
    GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent_Arguments arguments = { fourth, &fifth, second, third };
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03(member, &arguments);
    etMemContextS = saved;
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_HandleEvent

// @f4 0x1412ef4d0
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_Save {
struct EntryTable;

// Value stored under a key.
struct TableEntry
{
    uint64_t value;
    uint64_t key;
};

// Position returned by an insertion.
struct TablePosition
{
    void* node;
};

void GameScript_SaveMap_MagicEffectApplyFilterSet(EntryTable* table, TablePosition* position, const TableEntry* entry, uint64_t key, uint64_t hint, uint64_t value);

// Owner of a table that sits after its header.
struct TableOwner
{
    uint64_t header;
    uint8_t table[8];  // 0x08

    void GameScript_Internal_MagicEffectApplyRegistrationList_Save(uint64_t key, uint64_t hint, uint64_t value);
};

// Inserts the value under the key, ignoring where it landed.
void TableOwner::GameScript_Internal_MagicEffectApplyRegistrationList_Save(uint64_t key, uint64_t hint, uint64_t value)
{
    TableEntry entry = { value, key };
    TablePosition position;
    GameScript_SaveMap_MagicEffectApplyFilterSet((EntryTable*)table, &position, &entry, key, hint, value);
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_Save

// @f4 0x1412ef520
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_Load {
struct Localm18;
struct Object;

struct Localm18
{
	unsigned __int64 u0;
	unsigned __int64 u8;
};

struct Member8_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	Member8_Object k8;
};

extern __declspec(thread) unsigned int etMemContextS;
void GameScript_LoadMap_MagicEffectApplyFilterSet(void*, void*, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void GameScript_Internal_MagicEffectApplyRegistrationList_Load(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, unsigned __int64 auiArg4)
{
	Localm18 kLocalm18;
	kLocalm18.u0 = auiArg3;
	unsigned int v0 = etMemContextS;
	kLocalm18.u8 = auiArg1;
	etMemContextS = 0x12;
	GameScript_LoadMap_MagicEffectApplyFilterSet(&apThis->k8, &kLocalm18, auiArg1, auiArg2, auiArg3, auiArg4);
	etMemContextS = v0;
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_Load

// @f4 0x1412ef590
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_ForceReleaseObject {
struct Arg;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// An object with a member at +0x10.  src: reasoned name
struct Owner {
    char unknown000[0x10];
    Member member;

    void GameScript_Internal_MagicEffectApplyRegistrationList_ForceReleaseObject(Arg* arg);
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(Member* member, Arg** arg);

// Hands the member a copy of the argument by address.
void Owner::GameScript_Internal_MagicEffectApplyRegistrationList_ForceReleaseObject(Arg* arg)
{
    Arg* copy = arg;
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(&member, &copy);
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_ForceReleaseObject

// @f4 0x1412ef5c0
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_HandleChanged {
void BSTScatterTableBase_ForEachImpl_lambda_34c6faf9(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_Internal_MagicEffectApplyRegistrationList_HandleChanged(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg1;
    out1.f8 = arg2;
    BSTScatterTableBase_ForEachImpl_lambda_34c6faf9((arg0 + 0x10), &out1);
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_HandleChanged

// @f4 0x1412ef5f0
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_DumpEventInformationToLog {
void BSTScatterTableBase_ForEachImpl_lambda_0468405c(void* table, const void* args);

struct UnkOwner {
    uint64_t unk00;
    uint64_t unk08;
    void** table;
};

void GameScript_Internal_MagicEffectApplyRegistrationList_DumpEventInformationToLog(UnkOwner* owner, void* arg0, void* arg1, void* arg2, void* arg3, void* arg4)
{
    void* args[5] = { arg0, arg1, arg2, arg3, arg4 };
    BSTScatterTableBase_ForEachImpl_lambda_0468405c(&owner->table, args);
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_DumpEventInformationToLog

// @f4 0x1412ef8b0
namespace ns_BGSGameScriptCombatEventHandler_lambda_b3fc61b5_operator_call {
extern "C" {
extern __declspec(thread) uint32_t etMemContextS;
void __fastcall BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(void* arr, uint32_t newSize);
void __fastcall BSScript_Variable_Cleanup(void* var);
void __fastcall BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(void* var, const void* a1, const void* a2);
void __fastcall BSScript_Internal_CreateVarFromValue_EffectSetting_BGSGameScriptCombatEventHandler(void* var, const void* a1, const void* a2);
}

struct MemCtx {
    uint32_t saved;
    MemCtx(uint32_t ctx) : saved(etMemContextS) { etMemContextS = ctx; }
    ~MemCtx() { etMemContextS = saved; }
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
    const void* p8;
    const void* p10;
    const void* const* p18;
};

// Packs native struct fields into a Papyrus variable array under script memory context.
// src: PC_PDB_2019 0x1412ef8b0
bool PackStruct(const Src& src, VarArray& outArr) {
    MemCtx ctx(0x12);
    BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(&outArr, 3);
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(&tmp, src.p0, src.p8);
        tmp.Swap(outArr.data[0]);
    }
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(&tmp, src.p10, src.p8);
        tmp.Swap(outArr.data[1]);
    }
    {
        Variable tmp;
        BSScript_Internal_CreateVarFromValue_EffectSetting_BGSGameScriptCombatEventHandler(&tmp, *src.p18, src.p8);
        tmp.Swap(outArr.data[2]);
    }
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_b3fc61b5_operator_call

// @f4 0x1412efa10
namespace ns_BGSGameScriptCombatEventHandler_lambda_a93e9d24_operator_call {
// A block of storage that appends 8-byte values at a moving cursor.
struct WriteBlock {
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t* writePtr;   // +0x10
};

// The buffer an item is appended to; it has a direct path when a block is
// available and a virtual slow path otherwise.
struct Buffer {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual int AppendSlow(uint32_t itemSize, const void* item);   // +0x28
    virtual void v06();
    virtual void v07();
    virtual uint64_t Lookup(uint64_t key);                         // +0x40

    uint64_t state;       // +0x08
    WriteBlock* block;    // +0x10
    bool direct;          // +0x18
};

struct Owner {
    Buffer* buffer;       // +0x00
    Buffer* source;       // +0x08
};

int BSStorage_PrepareStreamBuffer(Buffer* buffer, uint32_t itemSize);

bool BGSGameScriptCombatEventHandler_lambda_a93e9d24_operator_call(Owner* owner, uint64_t* value)
{
    uint64_t item = owner->source->Lookup(*value);
    Buffer* buffer = owner->buffer;
    int status;
    if (buffer->direct && buffer->block) {
        status = BSStorage_PrepareStreamBuffer(buffer, 8);
        if (status == 0) {
            WriteBlock* block = buffer->block;
            *block->writePtr = item;
            block->writePtr++;
        }
    } else {
        status = buffer->AppendSlow(8, &item);
    }
    return status == 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_a93e9d24_operator_call

// @f4 0x1412efac0
namespace ns_BGSGameScriptCombatEventHandler_lambda_f271e37b_operator_call {
struct Provider {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context {
    Provider* provider;
    Validator* validator;
};

struct ErrorCapture {
    void* vtable;
    void** capturedPtr;
};

struct Message {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString {
    void* data;
};

struct ErrorHandler {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture* capture, uint32_t flags);
    long refCount;
};

struct Global {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler* handler;
};

extern Global* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_vftable[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture* capture);
void BSFixedString_ctor(ErrorString* message);
void BSFixedString_dtor(ErrorString* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture* capture);

bool BGSGameScriptCombatEventHandler_lambda_f271e37b_operator_call(Context* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler* handler = 0;
        ErrorHandler* candidate = BSTSingletonSDMBase_pinstanceS_GameVM->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture*)&msg.m_vtable);
        msg.m_vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_vftable;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor((ErrorString*)&msg.m_msg);

        handler->report((ErrorCapture*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_f271e37b_operator_call

// @f4 0x1412efbf0
namespace ns_BGSGameScriptCombatEventHandler_lambda_06ae5809_operator_call {
struct RefObject {
    void* vtable;
    void* field_08;
};

struct RefHandle {
    RefObject* object;
};

// A formatted-name scratch buffer: 0x400 bytes of text, then the result pointer and its length.
struct NameBuffer {
    char text[0x400];
    const char* name;
    int length;
};

void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* out, const char* name, void* arg);
BSFixedString& BSFixedString_operator_shl(BSFixedString* self, const char* rhs);
extern char str_Object_with_save_ID_0x_016I64X_is_missin_4;
extern char str_empty;

BSFixedString& BGSGameScriptCombatEventHandler_lambda_06ae5809_operator_call(RefHandle* handle, BSFixedString* result)
{
    NameBuffer buffer;
    buffer.name = nullptr;
    buffer.length = 0;

    RefObject* object = handle->object;
    void* inner = object->vtable;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, &str_Object_with_save_ID_0x_016I64X_is_missin_4, inner);

    const char* str = &str_empty;
    if (buffer.name != 0)
        str = buffer.name;
    return BSFixedString_operator_shl(result, str);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_06ae5809_operator_call

// @f4 0x1412efc80
namespace ns_BGSGameScriptCombatEventHandler_lambda_0468405c_operator_call {
extern "C" void* BSScript_Object_GetHandle(void* self);
extern "C" int BSFixedString_QLength(void* self);
extern "C" bool BSScript_IsTypeOrParentType(void* self, void* arg);
extern "C" void GameScript_OutputEventRegistrationToLog(void* a, const char* name, void* c, void* d, void* e);
extern "C" char str_magic_effect_apply[];

struct Cls {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

extern "C" int BGSGameScriptCombatEventHandler_lambda_0468405c_operator_call(Cls* self, void** arg)
{
    void* p = *arg;
    if (p != nullptr) {
        void* r = BSScript_Object_GetHandle(p);
        if (r == self->unk10) {
            if (!BSFixedString_QLength(self->unk18) || BSScript_IsTypeOrParentType(self->unk18, *arg)) {
                GameScript_OutputEventRegistrationToLog(self->unk00, str_magic_effect_apply, self->unk08, arg, self->unk20);
            }
        }
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_0468405c_operator_call

// @f4 0x1412efd20
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_RemoveRegistration {
struct TableEntry;

// A hash table keyed by 64-bit values.
struct Table
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    uint64_t unk10;                  // 0x10
    uint64_t unk18;                  // 0x18
    TableEntry* entries;   // 0x20
};

// Owns the table at 0x10.
struct TableOwner
{
    uint64_t unk00;                  // 0x00
    uint64_t unk08;                  // 0x08
    Table table;           // 0x10
};

// Hashes a 64-bit key.
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
// Removes the entry for key; removed receives a one-byte result.
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(Table* table, TableEntry* entries, uint32_t hash, const uint64_t* key,
                   uint8_t* removed);

// Removes key from the owner's table.
bool GameScript_Internal_RadiationDamageRegistrationList_RemoveRegistration(TableOwner* owner, const uint64_t* key)
{
    Table* table = &owner->table;
    uint8_t removed;
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(table, table->entries, hash, key, &removed);
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_RemoveRegistration

// @f4 0x1412efd70
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_HandleEvent {
// src: PC_PDB_2019 0x1412efd70

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// Thread-local allocation tag at .tls + 0x9c0.
extern __declspec(thread) int etMemContextS;

int BGSGameScriptCombatEventHandler_lambda_3667a701_operator_call(void* aClosure, void* aEntry);
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* aFirst, void* aSecond);
void MemoryManager_Deallocate(void* aPool, void* aObject, int aClear);
void MemoryManager_UpdateInitState(void* aBuffer, void* aFence);
void BSScript_Object_dtor(void* aObject);
int BSScript_Object_DecRef(void* aObject);

struct BSScriptObject;
struct TESObjectREFR;

struct RegistrationEntry
{
    BSScriptObject* pObject;
    RegistrationEntry* pNext;
};

struct RegistrationCallback
{
    BSScriptObject* apRegisteredObj;
    const TESObjectREFR* aTarget;
    bool* pAbIngested;
};

struct TagScope
{
    int saved;
    TagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
};

static inline bool IsEmptySlot(const RegistrationEntry* cur, const RegistrationEntry* end)
{
    return cur < end && cur->pNext == nullptr;
}

struct RadiationDamageRegistrationList
{
    uint8_t pad_00[0x14];
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    uint8_t pad_20[0x10];
    RegistrationEntry* pTable;
};

// GameScript::Internal::RadiationDamageRegistrationList::HandleEvent  // src: PDB 1.10.155
void GameScript_Internal_RadiationDamageRegistrationList_HandleEvent(RadiationDamageRegistrationList* aList, BSScriptObject* aVM,
                   const TESObjectREFR* aTarget, bool abIngested)
{
    TagScope tagScope(18);

    RegistrationCallback callback;
    callback.pAbIngested = &abIngested;
    callback.apRegisteredObj = aVM;
    callback.aTarget = aTarget;

    RegistrationEntry* cursor = nullptr;

    RegistrationEntry* pTable = aList->pTable;
    RegistrationEntry* scanEnd = nullptr;
    if (pTable != nullptr)
    {
        cursor = pTable;
        scanEnd = pTable + aList->uiSize;
        while (IsEmptySlot(cursor, scanEnd))
            ++cursor;
    }

    RegistrationEntry* cursorEnd = nullptr;
    if (aList->pTable != nullptr)
        cursorEnd = aList->pTable + aList->uiSize;
    else
        cursorEnd = nullptr;

    int visitResult = 1;
    while (cursor != cursorEnd)
    {
        if (visitResult != 1)
            break;
        visitResult = BGSGameScriptCombatEventHandler_lambda_3667a701_operator_call(&callback, cursor);
        do
        {
            ++cursor;
        } while (cursor < scanEnd && cursor->pNext == nullptr);
    }

    RegistrationEntry* entry = aList->pTable;
    if (entry != nullptr)
    {
        for (unsigned int i = aList->uiSize; i != 0; ++entry)
        {
            --i;
            if (entry->pNext != nullptr)
            {
                BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(&entry->pObject, &entry->pObject);
                BSScriptObject* pObject = entry->pObject;
                entry->pNext = nullptr;
                if (pObject != nullptr && BSScript_Object_DecRef(pObject) == 0)
                {
                    BSScript_Object_dtor(pObject);
                    if (MemoryManager_Instance_uiinitFence != 2)
                        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pObject, 0);
                }
            }
        }
    }
    else
    {
        aList->uiSize = 0;
    }

    unsigned int uiSize = aList->uiSize;
    aList->uiFree = uiSize;
    aList->uiLastFree = uiSize;
    etMemContextS = tagScope.saved;
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_HandleEvent

// @f4 0x1412efef0
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_Save {
extern "C" int BSStorage_PrepareStreamBuffer(void* self, int a);
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_60f920ac(void* self, void** a);

struct Cls {
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

struct Arg {
    uint8_t unk00[0x10];
    void* unk10;
    uint8_t unk18;
};

struct Local {
    void* unk00;
    void* unk08;
};

extern "C" bool GameScript_Internal_RadiationDamageRegistrationList_Save(Cls* self, void* a2, void* a3, Arg* a4)
{
    uint32_t* pbase = &self->unk10;
    uint32_t diff = self->unk14 - pbase[2];
    Local local;
    local.unk00 = a4;
    local.unk08 = a2;
    int result;
    if (a4->unk18 != 0 && a4->unk10 != nullptr) {
        result = BSStorage_PrepareStreamBuffer(a4, 4);
        if (result == 0) {
            void* p = a4->unk10;
            *reinterpret_cast<uint32_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10)) = diff;
            *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10) =
                reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x10)) + 4;
        }
    } else {
        void** vtbl = *reinterpret_cast<void***>(a4);
        result = reinterpret_cast<int(*)(Arg*, int, uint32_t*)>(vtbl[5])(a4, 4, &diff);
    }
    bool ok = (result == 0);
    if (ok) {
        void* p = &local;
        BSTScatterTableBase_ForEachImpl_lambda_60f920ac(pbase, &p);
    }
    return ok;
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_Save

// @f4 0x1412effa0
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_Load {
namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

class BSStorage;
class BSTSmartPointerIntrusiveRefCount;
class BSTScatterTableDefaultHashPolicy;
template <class T, class Counter> class BSTSmartPointer;
template <class Element, class HashPolicy> class BSTSet {};

class __declspec(align(8)) BSIntrusiveRefCounted {
public:
    int32_t refCount;
};

namespace GameScript {
namespace Internal {

class RadiationDamageRegistrationList {
public:
    BSIntrusiveRefCounted refCounted;
    BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>, BSTScatterTableDefaultHashPolicy>
        RegistrationSet;

    bool Load(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&,
              const BSStorage& aStorage, bool& arDataValid);
};

}  // namespace Internal
}  // namespace GameScript

struct RegistrationLoadClosure {
    RegistrationLoadClosure(const BSStorage* aStorage, const BSScript::IVMSaveLoadInterface* aSaveLoadInterface)
        : storage(aStorage), saveLoadInterface(aSaveLoadInterface) {}

    const BSStorage* storage;
    const BSScript::IVMSaveLoadInterface* saveLoadInterface;
};

extern __declspec(thread) int etMemContextS;

bool GameScript_LoadSet_lambda_85f69012(BSTSet<BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>,
                          BSTScatterTableDefaultHashPolicy>* set,
                   const RegistrationLoadClosure& closure, const BSStorage& storage, bool& dataValid);

// src: PC_PDB_2019 0x1412effa0
bool GameScript::Internal::RadiationDamageRegistrationList::Load(
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter&,
    const BSStorage& aStorage, bool& arDataValid) {
    int previousState = etMemContextS;
    etMemContextS = 0x12;
    bool loaded = GameScript_LoadSet_lambda_85f69012(&RegistrationSet, RegistrationLoadClosure(&aStorage, &aSaveLoadInterface), aStorage,
                                arDataValid);
    etMemContextS = previousState;
    return loaded;
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_Load

// @f4 0x1412f0010
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_DumpEventInformationToLog {
// Applies the arguments.  src: reasoned name
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_469a9070(void* a1, void* a2);

// The argument block.  src: reasoned name
struct Args
{
    void* m_p0;
    void* m_p1;
    void* m_p2;
    void* m_p3;
    void* m_p4;
};

// The object.  src: reasoned name
struct Self
{
    char pad000[0x10];
};

// Applies the six arguments.
// src: reasoned name
void GameScript_Internal_RadiationDamageRegistrationList_DumpEventInformationToLog(Self* self, void* a2, void* a3, void* a4, void* a5, void* a6)
{
    Args args;
    args.m_p0 = a2;
    args.m_p1 = a3;
    args.m_p2 = a4;
    args.m_p3 = a5;
    args.m_p4 = a6;

    Args* p = &args;
    BSTScatterTableBase_ForEachImpl_lambda_469a9070((char*)self + 0x10, &p);
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_DumpEventInformationToLog

// @f4 0x1412f01c0
namespace ns_BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call {
// src: PC_PDB_2019 0x1412f01c0
// <lambda_39ffcfa6da85b565c1035d777af94bf4>::operator()
// Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp

class TESObjectREFR;
class BSScrapArrayAllocator;

namespace BSScript {
class Variable;
class TypeInfo;
}

struct LambdaContext {
    TESObjectREFR* ref;
    void* type;
    bool* flag;
};

template <class T, class A>
struct BSTArray {
    uint64_t reserved;
    T* data;
    bool SetSize(unsigned int count);
    T& operator[](unsigned int i) { return data[i]; }
};

bool BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call(LambdaContext* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs);

extern "C" void BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(BSScript::Variable* result, TESObjectREFR* ref, void* type);
extern "C" __declspec(thread) int etMemContextS;

namespace BSScript {

class TypeInfo {
public:
    enum RawType { Bool = 5 };
    RawType GetRawType() const;
    union {
        uint64_t bits;
        struct { uint32_t rawType; uint32_t padding; };
    };
};

class Variable {
public:
    void Swap(Variable& other) {
        TypeInfo t = type;
        type = other.type;
        other.type = t;
        uint64_t v = value;
        value = other.value;
        other.value = v;
    }
private:
    void Cleanup();
    friend bool ns_BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call::BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call(LambdaContext*, BSTArray<Variable, BSScrapArrayAllocator>*);
    TypeInfo type;
    uint64_t value;
};

} // namespace BSScript

// src: PC_PDB_2019 0x1412f01c0
bool BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call(LambdaContext* self, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* arArgs)
{
    struct SavedValue { int value; };
    SavedValue saved = { etMemContextS };
    etMemContextS = 18;
    struct ArgsHolder { BSTArray<BSScript::Variable, BSScrapArrayAllocator>* ptr; };
    ArgsHolder args = { arArgs };
    args.ptr->SetSize(2);

    BSScript::Variable v;
    BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(&v, self->ref, self->type);
    v.Swap((*args.ptr)[0]);
    v.Cleanup();
    const bool flag = *self->flag;

    const uint64_t zero = 0;
    BSScript::TypeInfo boolType;
    boolType.bits = zero;
    boolType.rawType = BSScript::TypeInfo::Bool;
    v.value = zero;
    v.type = boolType;
    if (v.type.GetRawType() == BSScript::TypeInfo::Bool)
        v.value = flag ? 1 : 0;
    v.Swap((*args.ptr)[1]);
    v.Cleanup();

    etMemContextS = saved.value;
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_39ffcfa6_operator_call

// @f4 0x1412f0300
namespace ns_BGSGameScriptCombatEventHandler_lambda_60f920ac_operator_call {
struct StreamBuffer
{
    uint64_t base;              // 0x00
    uint64_t start;             // 0x08
    uint64_t* cursor;           // 0x10
};

class BSStorage
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual int Write(uint64_t size, const void* data);     // slot 5
    uint32_t PrepareStreamBuffer(uint64_t size);

    bool Put(uint64_t& value)
    {
        int error;
        if (buffered && buffer)
        {
            error = PrepareStreamBuffer(8);
            if (!error)
            {
                StreamBuffer* b = buffer;
                *b->cursor = value;
                b->cursor += 1;
            }
        }
        else
        {
            error = Write(8, &value);
        }
        return error == 0;
    }

    uint64_t pad08;
    StreamBuffer* buffer;     // 0x10
    bool buffered;                      // 0x18
};

class Source
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual uint64_t Convert(void* object);     // slot 8
};

struct Writer
{
    BSStorage* stream;          // 0x00
    Source* source;   // 0x08

    int BGSGameScriptCombatEventHandler_lambda_60f920ac_operator_call(void** object);
};

int Writer::BGSGameScriptCombatEventHandler_lambda_60f920ac_operator_call(void** object)
{
    uint64_t value = source->Convert(*object);
    return stream->Put(value);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_60f920ac_operator_call

// @f4 0x1412f03b0
namespace ns_BGSGameScriptCombatEventHandler_lambda_85f69012_operator_call {
// src: PC_PDB_2019 0x1412f03b0

struct Provider {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual int find(uint32_t kind, void** out);
};

struct Validator {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual bool check(void* captured, void* arg);
};

struct Context {
    Provider* provider;
    Validator* validator;
};

struct ErrorCapture {
    void* vtable;
    void** capturedPtr;
};

struct Message {
    void* m_captured;
    void* m_vtable;
    void* m_functor;
    void* m_msg;
};

struct ErrorString {
    void* data;
};

struct ErrorHandler {
    virtual void release(int flags);
    virtual void unk08() ;
    virtual void unk10() ;
    virtual void unk18() ;
    virtual void unk20() ;
    virtual void unk28() ;
    virtual void unk30() ;
    virtual void unk38() ;
    virtual void unk40() ;
    virtual void unk48() ;
    virtual void unk50() ;
    virtual void unk58() ;
    virtual void unk60() ;
    virtual void unk68() ;
    virtual void unk70() ;
    virtual void unk78() ;
    virtual void unk80() ;
    virtual void unk88() ;
    virtual void unk90() ;
    virtual void unk98() ;
    virtual void unka0() ;
    virtual void unka8() ;
    virtual void unkb0() ;
    virtual void unkb8() ;
    virtual void unkc0() ;
    virtual void unkc8() ;
    virtual void unkd0() ;
    virtual void unkd8() ;
    virtual void unke0() ;
    virtual void unke8() ;
    virtual void unkf0() ;
    virtual void unkf8() ;
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void report(ErrorCapture* capture, uint32_t flags);
    long refCount;
};

struct Global {
    uint64_t unk00; uint64_t unk08; uint64_t unk10; uint64_t unk18;
    uint64_t unk20; uint64_t unk28; uint64_t unk30; uint64_t unk38;
    uint64_t unk40; uint64_t unk48; uint64_t unk50; uint64_t unk58;
    uint64_t unk60; uint64_t unk68; uint64_t unk70; uint64_t unk78;
    uint64_t unk80; uint64_t unk88; uint64_t unk90; uint64_t unk98;
    uint64_t unka0; uint64_t unka8;
    ErrorHandler* handler;
};

extern Global* BSTSingletonSDMBase_pinstanceS_GameVM;
extern "C" char BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_vftable[];

void BSScript_ICachedErrorMessage_ctor(ErrorCapture* capture);
void BSFixedString_ctor(ErrorString* message);
void BSFixedString_dtor(ErrorString* message);
void BSScript_ICachedErrorMessage_dtor(ErrorCapture* capture);

bool BGSGameScriptCombatEventHandler_lambda_85f69012_operator_call(Context* self, void* arg, bool* output)
{
    void* found;
    void* captured = 0;
    int rc = self->provider->find(8, &found);
    captured = (rc == 0) ? found : captured;
    bool failed = (rc == 0);

    if (failed && !self->validator->check(captured, arg))
    {
        *output = false;

        ErrorHandler* handler = 0;
        ErrorHandler* candidate = BSTSingletonSDMBase_pinstanceS_GameVM->handler;
        if (candidate) {
            handler = candidate;
            _InterlockedIncrement(&candidate->refCount);
        }

        Message msg;
        msg.m_captured = &captured;
        BSScript_ICachedErrorMessage_ctor((ErrorCapture*)&msg.m_vtable);
        msg.m_vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_vftable;
        msg.m_functor = &msg.m_captured;
        BSFixedString_ctor((ErrorString*)&msg.m_msg);

        handler->report((ErrorCapture*)&msg.m_vtable, 2);

        BSFixedString_dtor((ErrorString*)&msg.m_msg);
        BSScript_ICachedErrorMessage_dtor((ErrorCapture*)&msg.m_vtable);

        if (_InterlockedDecrement(&handler->refCount) == 0)
            handler->release(1);
    }

    return failed;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_85f69012_operator_call

// @f4 0x1412f04e0
namespace ns_BGSGameScriptCombatEventHandler_lambda_5f801f6d_operator_call {
extern "C" {
    extern const char str_Object_with_save_ID_0x_016I64X_is_missin_5[];
    extern const char str_empty[];
    void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(void* buf, const char* fmt, void* arg);
    void BSFixedString_operator_shl(void* dst, const char* s);
}

struct FmtBuf {
    char buf[0x400];
    const char* ptr;
    uint32_t f408;
    FmtBuf() : ptr(0), f408(0) {}
    const char* CStr() const { return ptr ? ptr : str_empty; }
};

// Formats the object tag string into a stack buffer and assigns the destination string.
// src: reasoned name
void FormatLabel(void*** a, void* dst) {
    FmtBuf b;
    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&b, str_Object_with_save_ID_0x_016I64X_is_missin_5, **a);
    BSFixedString_operator_shl(dst, b.CStr());
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_5f801f6d_operator_call

// @f4 0x1412f0570
namespace ns_BGSGameScriptCombatEventHandler_lambda_469a9070_operator_call {
uint64_t BSScript_Object_GetHandle(uint64_t);
uint64_t BSFixedString_QLength(uint64_t);
uint64_t GameScript_OutputEventRegistrationToLog(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t BSScript_IsTypeOrParentType(uint64_t, uint64_t);

extern unsigned char str_radiation[];

uint32_t BGSGameScriptCombatEventHandler_lambda_469a9070_operator_call(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return 1;
    }
    const uint64_t callResult1 = BSScript_Object_GetHandle(value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x10);
    if (callResult1 != value3) {
        return 1;
    }
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult2 = BSFixedString_QLength(value4);
    if (static_cast<uint32_t>(callResult2) == 0) {
        const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1);
        const uint64_t callResult3 = GameScript_OutputEventRegistrationToLog(value8, reinterpret_cast<uintptr_t>(str_radiation), value7, arg2, value6);
        return 1;
    }
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x18);
    const uint64_t callResult3 = BSScript_IsTypeOrParentType(value7, value6);
    if (static_cast<uint8_t>(callResult3) == 0) {
        return 1;
    }
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1);
    GameScript_OutputEventRegistrationToLog(value11, reinterpret_cast<uintptr_t>(str_radiation), value10, arg2, value9);
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_469a9070_operator_call

// @f4 0x1412f06f0
namespace ns_BGSGameScriptCombatEventHandler_lambda_83aafc93_operator_call {
struct Args {
    void* fn;
    uint64_t* a1;
    uint64_t* a2;
    uint64_t* a3;
    uint32_t* a4;
    uint32_t* a5;
    uint32_t* a6;
    uint32_t* a7;
    uint8_t* a8;
};

struct Target {
};

extern "C" void GameScript_AddToMapAndCall_HitFilterSet(void* target, void* fn, void** args);

static inline void Dispatch(void* target, void* fn, uint64_t a1, uint64_t a2, uint64_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint8_t a8)
{
    void* ptrs[8];
    ptrs[0] = &a1;
    ptrs[1] = &a2;
    ptrs[2] = &a3;
    ptrs[3] = &a4;
    ptrs[4] = &a5;
    ptrs[5] = &a6;
    ptrs[6] = &a7;
    ptrs[7] = &a8;
    GameScript_AddToMapAndCall_HitFilterSet(target, fn, ptrs);
}

void BGSGameScriptCombatEventHandler_lambda_83aafc93_operator_call(Args* args, void** obj)
{
    Dispatch((uint8_t*)(*obj) + 8, args->fn, *args->a1, *args->a2, *args->a3, *args->a4, *args->a5, *args->a6, *args->a7, *args->a8);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_83aafc93_operator_call

// @f4 0x1412f0810
namespace ns_BGSGameScriptCombatEventHandler_lambda_4bdb1f7d_operator_call {
struct Target {
    char pad[8];
    void* object;
};

struct Closure {
    void* target;                     // 0x00
    uint64_t* a0;                   // 0x08
    uint64_t* a1;                   // 0x10
    uint64_t* a2;                   // 0x18
    uint32_t* a3;                   // 0x20
    uint32_t* a4;                   // 0x28
    uint32_t* a5;                   // 0x30
    uint32_t* a6;                   // 0x38
    uint8_t* a7;                    // 0x40
};

void GameScript_GetFromMapCallAndClear_HitFilterSet(void* object, void* context, void** args) throw();

void BGSGameScriptCombatEventHandler_lambda_4bdb1f7d_operator_call(Closure* closure, Target** self)
{
    uint8_t v7 = *closure->a7;
    uint32_t v6 = *closure->a6;
    uint32_t v5 = *closure->a5;
    uint32_t v4 = *closure->a4;
    uint32_t v3 = *closure->a3;
    uint64_t v2 = *closure->a2;
    uint64_t v1 = *closure->a1;
    uint64_t v0 = *closure->a0;
    void* args[8] = { &v0, &v1, &v2, &v3, &v4, &v5, &v6, &v7 };
    GameScript_GetFromMapCallAndClear_HitFilterSet(&(*self)->object, closure->target, args);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_4bdb1f7d_operator_call

// @f4 0x1412f0900
namespace ns_BGSGameScriptCombatEventHandler_lambda_ea9a7807_operator_call {
struct Object
{
    void* unknown000;
    void** unknown008;
    void** unknown010;
    uint8_t* unknown018;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void GameScript_AddToMapAndCall_MagicEffectApplyFilterSet(uint64_t value, void* objectValue, ArgList* args);

void BGSGameScriptCombatEventHandler_lambda_ea9a7807_operator_call(Object* object, const uint64_t& context)
{
    uint8_t flag = *object->unknown018;
    void* value8;
    void* value10;
    value10 = *object->unknown010;
    value8 = *object->unknown008;
    uint64_t target = context + 8;
    void* base = object->unknown000;
    ArgList args;
    args.unknown000 = &value8;
    args.unknown008 = &value10;
    args.unknown010 = &flag;
    GameScript_AddToMapAndCall_MagicEffectApplyFilterSet(target, base, &args);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_ea9a7807_operator_call

// @f4 0x1412f0990
namespace ns_BGSGameScriptCombatEventHandler_lambda_72d6bda3_operator_call {
struct Object
{
    void* unknown000;
    void** unknown008;
    void** unknown010;
    uint8_t* unknown018;
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

extern "C" void GameScript_GetFromMapCallAndClear_MagicEffectApplyFilterSet(uint64_t value, void* objectValue, ArgList* args);

void BGSGameScriptCombatEventHandler_lambda_72d6bda3_operator_call(Object* object, const uint64_t& context)
{
    uint8_t flag = *object->unknown018;
    void* value8;
    void* value10;
    value10 = *object->unknown010;
    value8 = *object->unknown008;
    uint64_t target = context + 8;
    void* base = object->unknown000;
    ArgList args;
    args.unknown000 = &value8;
    args.unknown008 = &value10;
    args.unknown010 = &flag;
    GameScript_GetFromMapCallAndClear_MagicEffectApplyFilterSet(target, base, &args);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_72d6bda3_operator_call

// @f4 0x1412f0a40
namespace ns_BGSGameScriptCombatEventHandler_lambda_dea6f23c_operator_call {
// The hash source referenced by the first argument.  src: reasoned name
struct HashSource {
    void* data;  // +0x00
};

// The object holding the hash table.  src: reasoned name
struct HashTableOwner {
    void* table;  // +0x00
};

// The table object itself.  src: reasoned name
struct HashTable {
    char pad00[0x10];
    char base;        // +0x10
    char pad11[0x1F];
    void* buckets;    // +0x30
};

// Computes the hash of the source value.  src: reasoned name
extern "C" void BSCRC32_GenerateCRC_uint64(uint32_t* hash, void* value, uint32_t seed);

// Looks the hash up in the table.  src: reasoned name
extern "C" void BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(void* table, void* buckets, uint32_t hash,
                              void* source, bool* result);

// Looks up the first argument's value in the second argument's table.
// src: reasoned name
void BGSGameScriptCombatEventHandler_lambda_dea6f23c_operator_call(void** sourceRef, void** tableRef)
{
    HashSource* source = static_cast<HashSource*>(*sourceRef);
    HashTable* table = static_cast<HashTable*>(*tableRef);

    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, source->data, 0);

    bool result;
    BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(&table->base, table->buckets, hash, source, &result);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_dea6f23c_operator_call

// @f4 0x1412f0af0
namespace ns_BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call {
extern __declspec(thread) uint32_t etMemContextS;

struct Context {
    uint8_t unk00[0x20];
    void* owner;  // 20
};

void* TESHitEvent_GetMaterial(void* source) throw();

struct Target {
    uint8_t unk00[0x10];
    struct Queue {
        void BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4(const void* job) throw();

        // Queues a job given as a callable.
        template <class Fn> void Push(const Fn& job) { BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4(&job); }
    } queue;  // 10
};

// The values this callback was given: the context, a pointer passed on as is, then values by address.
struct Callback {
    Context* context;   // 00
    void* extra;                 // 08
    uint64_t* first;             // 10
    uint64_t* second;            // 18
    uint64_t* third;             // 20
    uint8_t* flagA;              // 28
    uint8_t* flagB;              // 30
    uint8_t* flagC;              // 38
    uint8_t* flagD;              // 40
    void* source;                // 48

    void BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call(Target*& target);
};

// Copies the captured values and queues a job holding them (copies by address, the rest by value) on the target,
// with the thread's allocation context set to 0x12 meanwhile.
void Callback::BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call(Target*& target)
{
    void* owner = context->owner;
    Target* destination = target;
    void* result = TESHitEvent_GetMaterial(source);
    uint8_t d = *flagD;
    uint8_t c = *flagC;
    uint8_t b = *flagB;
    uint8_t a = *flagA;
    uint64_t t = *third;
    uint64_t s = *second;
    uint64_t f = *first;
    void* forwarded = extra;
    uint32_t previous = etMemContextS;
    etMemContextS = 0x12;
    destination->queue.Push([&f, &s, &t, &a, &b, &c, &d, owner, forwarded, result]() {
        // The job's work runs in its own function; this body only names the captures.
        (void)f, (void)s, (void)t, (void)a, (void)b, (void)c, (void)d, (void)owner, (void)forwarded, (void)result;
    });
    etMemContextS = previous;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_7afa60fa_operator_call

// @f4 0x1412f0c20
namespace ns_BGSGameScriptCombatEventHandler_lambda_6ceeec5b_operator_call {
struct CombatOwner { void* head[4]; void* field20; };
struct EffectList { void* header[2]; char items[1]; };

struct EffectClosure {
    void* first;
    void** third;
    void* ownerField;
    void* second;
    EffectClosure(void* a, void** b, void* c, void* d) : first(a), third(b), ownerField(c), second(d) {}
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03(void* items, const EffectClosure& fn);

// src: PC_PDB_2019 0x1412f0c20
struct CombatLambda {
    CombatOwner* owner;
    void* second;
    void* first;
    void** third;
    void operator()(EffectList** apEffectList) const;
};

void CombatLambda::operator()(EffectList** apEffectList) const
{
    EffectList* list = *apEffectList;
    void* ownerField = owner->field20;
    void* thirdValue = *third;
    void* secondCopy = second;
    void* firstCopy = first;
    const uint32_t previousContext = etMemContextS;
    etMemContextS = 0x12;
    const EffectClosure inner(firstCopy, &thirdValue, ownerField, secondCopy);
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03(list->items, inner);
    etMemContextS = previousContext;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_6ceeec5b_operator_call

// @f4 0x1412f0d40
namespace ns_BGSGameScriptCombatEventHandler_lambda_58947988_operator_call {
// A string backed by a fixed 0x400-byte buffer.  src: reasoned name
struct FixedString
{
    char m_buffer[0x400];   // +0x000
    const char* m_pData;    // +0x400
    uint16_t m_uiSize;      // +0x408
    uint16_t m_uiCapacity;  // +0x40a
};

// The object whose name is formatted into the text.  src: reasoned name
struct NamedObject
{
    const char* m_pName;  // +0x00
};

struct BSFixedString
{
    void* m_pData;  // +0x00
};

extern "C" void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FixedString* apString, const char* apFormat, ...);
extern "C" BSFixedString* BSFixedString_operator_shl(BSFixedString* apDest, const char* apString);
extern "C" char str_empty[];

// Formats "<name>Combat Events:" into the fixed buffer and assigns it to the
// destination string.  src: reasoned name
BSFixedString* GetCombatEvents(NamedObject* self, BSFixedString* apDest)
{
    FixedString text;
    text.m_pData = 0;
    text.m_uiSize = 0;
    text.m_uiCapacity = 0;

    BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&text, "%sCombat Events:", self->m_pName);

    const char* pText = text.m_pData;
    if (!pText)
        pText = str_empty;

    return BSFixedString_operator_shl(apDest, pText);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_58947988_operator_call

// @f4 0x1412f0dd0
namespace ns_BGSGameScriptCombatEventHandler_lambda_3647a27c_operator_call {
void BSTScatterTableBase_ForEachImpl_lambda_e7abf569(char*, void*, char*, char*);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptCombatEventHandler_lambda_3647a27c_operator_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
        char* f20;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f8 = arg1;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : str_empty;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f10 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f18 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f20 = value7;
        BSTScatterTableBase_ForEachImpl_lambda_e7abf569((value1 + 0x10), &out1, value3, value1);
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_3647a27c_operator_call

// @f4 0x1412f0e70
namespace ns_BGSGameScriptCombatEventHandler_lambda_4c76fae2_operator_call {
void BSTScatterTableBase_ForEachImpl_lambda_0468405c(char*, void*, char*, char*);
extern char str_empty[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptCombatEventHandler_lambda_4c76fae2_operator_call(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
        char* f10;
        char* f18;
        char* f20;
    };
    Local20 out1;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        out1.f8 = arg1;
        char* value3 = *reinterpret_cast<char**>((value2 + 0x40));
        char* value4 = value3 != 0 ? value3 : str_empty;
        out1.f0 = value4;
        char* value5 = *reinterpret_cast<char**>((arg0 + 0x8));
        out1.f10 = value5;
        char* value6 = *reinterpret_cast<char**>((arg0 + 0x10));
        out1.f18 = value6;
        char* value7 = *reinterpret_cast<char**>((arg0 + 0x18));
        out1.f20 = value7;
        BSTScatterTableBase_ForEachImpl_lambda_0468405c((value1 + 0x10), &out1, value3, value1);
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_4c76fae2_operator_call

// @f4 0x1412f0f10
namespace ns_BGSGameScriptCombatEventHandler_lambda_37f4ed17_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object4* m0; // +0x0
};

struct Object2
{
    Object3* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
};

struct Object3
{
    uint8_t pad0[0x40];
    void* m40; // +0x40
};

struct Object4
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

extern unsigned char str_empty[];
void BSTScatterTableBase_ForEachImpl_lambda_469a9070(void*, void*, void*, void*);

int BGSGameScriptCombatEventHandler_lambda_37f4ed17_operator_call(Object2* apArg1, void* apArg2, Object* apArg3)
{
    StackObj20 tmp;
    void* tmp2;
    if (apArg3->m0 != 0)
    {
        Object4* value = apArg3->m0;
        Object3* value2 = apArg1->m0;
        tmp.m8 = apArg2;
        void* value3 = value2->m40;
        tmp.m0 = (value2->m40 != 0 ? (void*)(value2->m40) : (void*)(str_empty));
        tmp.m10 = apArg1->m8;
        tmp.m18 = apArg1->m10;
        tmp.m20 = apArg1->m18;
        tmp2 = &tmp;
        BSTScatterTableBase_ForEachImpl_lambda_469a9070(&value->m10, &tmp2, value3, value);
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_37f4ed17_operator_call

// @f4 0x1412f0f90
namespace ns_BGSGameScriptCombatEventHandler_lambda_3da14e36_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BGSGameScriptCombatEventHandler_lambda_3da14e36_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB((char*)BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_3da14e36_operator_call

// @f4 0x1412f1010
namespace ns_BGSGameScriptCombatEventHandler_lambda_8673ede6_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptCombatEventHandler_lambda_8673ede6_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_8673ede6_operator_call

// @f4 0x1412f1090
namespace ns_BGSGameScriptCombatEventHandler_lambda_e0c003c7_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BGSGameScriptCombatEventHandler_lambda_e0c003c7_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_e0c003c7_operator_call

// @f4 0x1412f1100
namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler {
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

TypeInfo* BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_ObjectTypeInfo(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptCombatEventHandler(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler(const void* form, IVirtualMachine* vm)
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
                source = BSScript_TypeInfo_ctor_BSTSmartPointer_ObjectTypeInfo(&found, &typeInfo, false);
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
            BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptCombatEventHandler(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_ObjectTypeInfo(&objectType, typeInfo, false);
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
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptCombatEventHandler

// @f4 0x1412f19e0
namespace ns_BGSGameScriptCombatEventHandler_lambda_5778f0f9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BGSGameScriptCombatEventHandler_lambda_5778f0f9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_5778f0f9_operator_call

// @f4 0x1412f1a00
namespace ns_BGSGameScriptCombatEventHandler_lambda_5778f0f9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BGSGameScriptCombatEventHandler_lambda_5778f0f9_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_5778f0f9_helper_func_cdecl

// @f4 0x1412f1a30
namespace ns_BGSGameScriptCombatEventHandler_lambda_c9fd2939_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptCombatEventHandler_lambda_c9fd2939_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_c9fd2939_operator_call

// @f4 0x1412f1a80
namespace ns_BGSGameScriptCombatEventHandler_lambda_c9fd2939_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptCombatEventHandler_lambda_c9fd2939_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_c9fd2939_helper_func_cdecl

// @f4 0x1412f1b00
namespace ns_BGSGameScriptCombatEventHandler_lambda_ed4239ce_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptCombatEventHandler_lambda_ed4239ce_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_ed4239ce_operator_call

// @f4 0x1412f1b50
namespace ns_BGSGameScriptCombatEventHandler_lambda_ed4239ce_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BGSGameScriptCombatEventHandler_lambda_ed4239ce_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_ed4239ce_helper_func_cdecl

// @f4 0x1412f1be0
namespace ns_BGSGameScriptCombatEventHandler_lambda_3cfc4638_operator_call {
struct Source;

bool BGSGameScriptCombatEventHandler_lambda_d3ac9203_operator_call(Source* source, void** value) throw();
bool GameScript_HitFilterSet_Save(void* target, void* a, void* b, void* c) throw();
bool GameScript_HitFilterSet_SaveEmpty(void* c) throw();

// Closure body: captures the success flag and the values it serializes.
struct LocalClosure
{
    int operator()(void** value, void** target);
    int BGSGameScriptCombatEventHandler_lambda_3cfc4638_operator_call(void** value, void** target);

    char* ok;                    // 0x00
    Source* source;   // 0x08
    void* capture10;            // 0x10
    void* capture18;            // 0x18
    void* capture20;            // 0x20
};

int LocalClosure::BGSGameScriptCombatEventHandler_lambda_3cfc4638_operator_call(void** value, void** target)
{
    *ok = (*ok && BGSGameScriptCombatEventHandler_lambda_d3ac9203_operator_call(source, value)) ? 1 : 0;
    void* object = *target;
    if (object)
        *ok = (*ok && GameScript_HitFilterSet_Save(object, capture10, capture18, capture20)) ? 1 : 0;
    else
        *ok = (*ok && GameScript_HitFilterSet_SaveEmpty(capture20)) ? 1 : 0;
    return *ok != 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_3cfc4638_operator_call

// @f4 0x1412f1ca0
namespace ns_BGSGameScriptCombatEventHandler_lambda_9be39663_operator_call {
void GameScript_HitFilterSet_ForceReleaseObject(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptCombatEventHandler_lambda_9be39663_operator_call(char* arg0, char* arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<uint8_t*>(arg3) = 0;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        GameScript_HitFilterSet_ForceReleaseObject(value1, value2);
        char* value4 = *reinterpret_cast<char**>(arg2);
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value4 + 0x18));
        bool value6 = value5 == 0;
        *reinterpret_cast<uint8_t*>(arg3) = value6;
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_9be39663_operator_call

// @f4 0x1412f1d90
namespace ns_BGSGameScriptCombatEventHandler_lambda_1d3288ab_operator_call {
bool BGSGameScriptCombatEventHandler_lambda_a93e9d24_operator_call(void* a);
bool GameScript_MagicEffectApplyFilterSet_Save(void* a, void* b, void* c, void* d);
bool GameScript_MagicEffectApplyFilterSet_SaveEmpty(void* a);

struct ValidationVisitor
{
    uint8_t* result;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

uint32_t BGSGameScriptCombatEventHandler_lambda_1d3288ab_operator_call(ValidationVisitor* visitor, void* unused, void** item)
{
    *visitor->result = (*visitor->result != 0 && BGSGameScriptCombatEventHandler_lambda_a93e9d24_operator_call(visitor->unk08)) ? 1 : 0;
    if (*item) {
        *visitor->result = (*visitor->result != 0 && GameScript_MagicEffectApplyFilterSet_Save(*item, visitor->unk10, visitor->unk18, visitor->unk20)) ? 1 : 0;
    } else {
        *visitor->result = (*visitor->result != 0 && GameScript_MagicEffectApplyFilterSet_SaveEmpty(visitor->unk20)) ? 1 : 0;
    }
    return *visitor->result != 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_1d3288ab_operator_call

// @f4 0x1412f1e50
namespace ns_BGSGameScriptCombatEventHandler_lambda_75e24f64_operator_call {
void GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSGameScriptCombatEventHandler_lambda_75e24f64_operator_call(char* arg0, char* arg1, char* arg2, char* arg3)
{
    *reinterpret_cast<uint8_t*>(arg3) = 0;
    char* value1 = *reinterpret_cast<char**>(arg2);
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arg0);
        GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(value1, value2);
        char* value4 = *reinterpret_cast<char**>(arg2);
        uint32_t value5 = *reinterpret_cast<uint32_t*>((value4 + 0x18));
        bool value6 = value5 == 0;
        *reinterpret_cast<uint8_t*>(arg3) = value6;
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_75e24f64_operator_call

// @f4 0x1412f1f40
namespace ns_BGSGameScriptCombatEventHandler_lambda_afa2e970_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object2* m0;
    Object4* m8;
    void* m10;
    void* m18;
    void* m20;
};

struct Object2
{
    unsigned char m0;
};

struct Object3
{
    void* m0;
};

struct Object4
{
    Object5* m0;
    void* m8;
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct StackObj30
{
    void* m0;
    void* m8;
};

unsigned char GameScript_SaveMap_HitFilterSet(void*, void*, void*, void*, void*, void*);
unsigned char GameScript_SaveEmptyMap(void*);

unsigned int BGSGameScriptCombatEventHandler_lambda_afa2e970_operator_call(Object* apArg1, Object3* apArg2, Object6* apArg3)
{
    StackObj30 tmp;
    __int64 tmp2;
    int value;
    int value6;
    void* value2;
    void* value3;
    void* value4;
    void* value5;
    int value7;
    if (apArg1->m0->m0 != 0)
    {
        if ((apArg1->m8->m0->vf2(apArg1->m8->m8, apArg2->m0)) != 0)
        {
            value = 0 + 1;
            goto L_47;
        }
    }
    value = 0;
    L_47: ;
    value2 = apArg1->m0;
    apArg1->m0->m0 = value;
    if (apArg3->m0 != 0)
    {
        if (apArg1->m0->m0 != 0)
        {
            value3 = &apArg3->m0->m8;
            value4 = apArg1->m10;
            value5 = apArg1->m18;
            tmp.m0 = apArg1->m20;
            tmp.m8 = value4;
            if ((GameScript_SaveMap_HitFilterSet(value3, &tmp2, &tmp, value4, value5, apArg1->m20)) != 0)
            {
                value6 = 0 + 1;
                goto L_95;
            }
        }
        value6 = 0;
        L_95: ;
        apArg1->m0->m0 = value6;
    }
    else
    {
        value7 = 0 + 1;
        if (apArg1->m0->m0 == 0 || GameScript_SaveEmptyMap(apArg1->m20) == 0)
        {
            value7 = 0;
        }
        apArg1->m0->m0 = value7;
    }
    return (apArg1->m0->m0 != 0);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_afa2e970_operator_call

// @f4 0x1412f2050
namespace ns_BGSGameScriptCombatEventHandler_lambda_8f48773a_operator_call {
struct SaveStream;
struct SaveTable { void* storage; };
struct Form;
struct SaveContext;
struct SavePolicy;

struct SaveCallback
{
    virtual void Start();
    virtual void Finish();
    virtual bool Visit(void* context, Form* form);
};

struct BoundSaveCallback
{
    SaveCallback* callback;
    void* context;
};

struct SaveRecord
{
    void* owner;
    SaveTable table;
};

struct EntryWriter
{
    SaveStream* stream;
    SaveContext* context;

    EntryWriter(SaveStream* output, SaveContext* save)
        : stream(output), context(save) {}
};

struct EntryTag {};

struct SaveVisitor
{
    uint8_t* success;
    BoundSaveCallback* callback;
    SaveContext* context;
    SavePolicy* policy;
    SaveStream* stream;
};

bool GameScript_SaveMap_MagicEffectApplyFilterSet(SaveTable* table, const EntryTag& tag, const EntryWriter& writer,
                   SaveContext* context, SavePolicy* policy, SaveStream* stream);
bool GameScript_SaveEmptyMap(SaveStream* stream);

inline bool WriteTable(SaveTable* table, SaveContext* context, SavePolicy* policy, SaveStream* stream)
{
    EntryTag tag;
    return GameScript_SaveMap_MagicEffectApplyFilterSet(table, tag, EntryWriter(stream, context), context, policy, stream);
}

uint32_t BGSGameScriptCombatEventHandler_lambda_8f48773a_operator_call(SaveVisitor* visitor, Form* const& form, SaveRecord* const& record)
{
    *visitor->success = *visitor->success && visitor->callback->callback->Visit(visitor->callback->context, form) ? 1 : 0;
    if (record)
    {
        *visitor->success = *visitor->success && WriteTable(&record->table, visitor->context, visitor->policy, visitor->stream) ? 1 : 0;
    }
    else
    {
        *visitor->success = *visitor->success && GameScript_SaveEmptyMap(visitor->stream) ? 1 : 0;
    }
    return *visitor->success ? 1 : 0;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_8f48773a_operator_call

// @f4 0x1412f2160
namespace ns_BGSGameScriptCombatEventHandler_lambda_1de7aca9_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object2* m0; // +0x0
    Object4* m8; // +0x8
    void* m10; // +0x10
    void* m18; // +0x18
    void* m20; // +0x20
};

struct Object2
{
    unsigned char m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    Object5* m0; // +0x0
    void* m8; // +0x8
};

struct Object5
{
    virtual void vf0();
    virtual void vf1();
    virtual unsigned char vf2(void*, void*);
};

struct Object6
{
    void* m0; // +0x0
};

unsigned char GameScript_Internal_RadiationDamageRegistrationList_Save(void*, void*, void*, void*);
unsigned char GameScript_SaveEmptySet(void*);

unsigned int BGSGameScriptCombatEventHandler_lambda_1de7aca9_operator_call(Object* apArg1, Object3* apArg2, Object6* apArg3)
{
    int value;
    void* value2;
    int value3;
    int value4;
    if (apArg1->m0->m0 != 0)
    {
        if ((apArg1->m8->m0->vf2(apArg1->m8->m8, apArg2->m0)) != 0)
        {
            value = 0 + 1;
            goto L_47;
        }
    }
    value = 0;
    L_47: ;
    value2 = apArg1->m0;
    apArg1->m0->m0 = value;
    if (apArg3->m0 != 0)
    {
        value3 = 0 + 1;
        if (apArg1->m0->m0 == 0 || (GameScript_Internal_RadiationDamageRegistrationList_Save(apArg3->m0, apArg1->m10, apArg1->m18, apArg1->m20)) == 0)
        {
            value3 = 0;
        }
        apArg1->m0->m0 = value3;
    }
    else
    {
        value4 = 0 + 1;
        if (apArg1->m0->m0 == 0 || GameScript_SaveEmptySet(apArg1->m20) == 0)
        {
            value4 = 0;
        }
        apArg1->m0->m0 = value4;
    }
    return (apArg1->m0->m0 != 0);
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_1de7aca9_operator_call

// @f4 0x1412f2230
namespace ns_BGSGameScriptCombatEventHandler_lambda_8c136361_operator_call {
struct TableKey
{
    uint64_t value;
};

struct TableEntry;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t value, uint32_t seed);

inline uint32_t HashKey(uint64_t value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, value, 0);
    return hash;
}

struct ScatterTable;
bool BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(ScatterTable* table, TableEntry* entries, uint32_t hash, const TableKey* key, uint8_t* scratch);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;

    bool Remove(const TableKey* key)
    {
        uint8_t scratch;
        return BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(this, entries, HashKey(key->value), key, &scratch);
    }

    uint32_t GetCount() const { return capacity - freeCount; }
    bool IsEmpty() const { return GetCount() == 0; }
};

struct TableOwner
{
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
};

// Removes the key from the owner's table (if there is one) and reports whether the table is now empty.
uint32_t BGSGameScriptCombatEventHandler_lambda_8c136361_operator_call(TableKey** key, void* unused, TableOwner** owner, bool* isEmpty)
{
    *isEmpty = true;
    if (*owner) {
        (*owner)->table.Remove(*key);
        *isEmpty = (*owner)->table.IsEmpty();
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_8c136361_operator_call

// @f4 0x1412f22c0
namespace ns_BGSGameScriptCombatEventHandler_lambda_b609bfa1_operator_call {
struct TableKey
{
    uint64_t value;
};

struct TableEntry;

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t value, uint32_t seed);

inline uint32_t HashKey(uint64_t value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, value, 0);
    return hash;
}

struct ScatterTable;
bool BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(ScatterTable* table, TableEntry* entries, uint32_t hash, const TableKey* key, uint8_t* scratch);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    TableEntry* entries;

    bool Remove(const TableKey* key)
    {
        uint8_t scratch;
        return BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(this, entries, HashKey(key->value), key, &scratch);
    }

    uint32_t GetCount() const { return capacity - freeCount; }
    bool IsEmpty() const { return GetCount() == 0; }
};

struct TableOwner
{
    uint64_t unk00;
    uint64_t unk08;
    ScatterTable table;
};

// Removes the key from the owner's table (if there is one) and reports whether the table is now empty.
uint32_t BGSGameScriptCombatEventHandler_lambda_b609bfa1_operator_call(TableKey** key, void* unused, TableOwner** owner, bool* isEmpty)
{
    *isEmpty = true;
    if (*owner) {
        (*owner)->table.Remove(*key);
        *isEmpty = (*owner)->table.IsEmpty();
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_b609bfa1_operator_call

// @f4 0x1412f2350
namespace ns_BGSGameScriptCombatEventHandler_lambda_9b64f462_operator_call {
struct RegistryKey
{
    uintptr_t id;
};

struct RegistryEntry
{
    uintptr_t id;
    RegistryEntry* next;
};

struct RegistryTable
{
    uint32_t growthPolicy;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    RegistryEntry* chainEnd;
    void* allocator;
    RegistryEntry* entries;
};

struct Registry
{
    void* owner;
    void* lock;
    RegistryTable table;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uintptr_t key, uint32_t seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(RegistryTable* table, RegistryEntry* entries, uint32_t hash,
                  const RegistryKey* key, bool* removed);

uint32_t BGSGameScriptCombatEventHandler_lambda_9b64f462_operator_call(const RegistryKey* const* keyReference, void*, Registry* const* registryReference,
                       bool* empty)
{
    *empty = true;
    Registry* registry = *registryReference;
    if (registry)
    {
        const RegistryKey* key = *keyReference;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key->id, 0);
        bool removed;
        BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(&registry->table, registry->table.entries, hash, key, &removed);
        const RegistryTable& table = (*registryReference)->table;
        const uint32_t usedCount = table.capacity - table.freeCount;
        *empty = usedCount == 0;
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_9b64f462_operator_call

// @f4 0x1412f23e0
namespace ns_BGSGameScriptCombatEventHandler_lambda_0435c71e_operator_call {
// A set of handles with a count of what is left to find.
struct HandleSet
{
	uint32_t m_unk00;
	uint32_t m_capacity;
	uint32_t m_freeCount;

	void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(void** a_handle);
	uint32_t size() const { return m_capacity - m_freeCount; }
	bool empty() const { return size() == 0; }
};

// The object whose set is worked through.
struct HandleOwner
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	HandleSet m_set;
};

// The search: the handle looked for.
struct HandleSearch
{
	void* m_handle;

	uint32_t BGSGameScriptCombatEventHandler_lambda_0435c71e_operator_call(void* a_handle, HandleOwner** a_owner, bool* a_done);
};

// Marks the search done when the handle is the one looked for; otherwise removes the handle looked for from the
// owner's set and is done when the set's two counts meet. Always goes on (1).
uint32_t HandleSearch::BGSGameScriptCombatEventHandler_lambda_0435c71e_operator_call(void* a_handle, HandleOwner** a_owner, bool* a_done)
{
	*a_done = a_handle == m_handle;
	if (!*a_done && *a_owner)
	{
		void* handle = m_handle;
		(*a_owner)->m_set.BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(&handle);
		*a_done = (*a_owner)->m_set.empty();
	}
	return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_0435c71e_operator_call

// @f4 0x1412f2460
namespace ns_BGSGameScriptCombatEventHandler_lambda_f8aa3e0c_operator_call {
// A set of handles with a count of what is left to find.
struct HandleSet
{
	uint32_t m_unk00;
	uint32_t m_capacity;
	uint32_t m_freeCount;

	void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(void** a_handle);
	uint32_t size() const { return m_capacity - m_freeCount; }
	bool empty() const { return size() == 0; }
};

// This search's set: the shared HandleSet with the removal routine it uses here.
struct LocalHandleSet : HandleSet
{
	void BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(void** a_handle);
};

// The object whose set is worked through.
struct HandleOwner
{
	uint64_t m_unk00;
	uint64_t m_unk08;
	LocalHandleSet m_set;
};

// The search: the handle looked for.
struct HandleSearch
{
	void* m_handle;

	uint32_t BGSGameScriptCombatEventHandler_lambda_f8aa3e0c_operator_call(void* a_handle, HandleOwner** a_owner, bool* a_done);
};

// Marks the search done when the handle is the one looked for; otherwise removes the handle looked for from the
// owner's set and is done when the set's two counts meet. Always goes on (1).
uint32_t HandleSearch::BGSGameScriptCombatEventHandler_lambda_f8aa3e0c_operator_call(void* a_handle, HandleOwner** a_owner, bool* a_done)
{
	*a_done = a_handle == m_handle;
	if (!*a_done && *a_owner)
	{
		void* handle = m_handle;
		(*a_owner)->m_set.BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(&handle);
		*a_done = (*a_owner)->m_set.empty();
	}
	return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_f8aa3e0c_operator_call

// @f4 0x1412f24f0
namespace ns_BGSGameScriptCombatEventHandler_lambda_a7731ee0_operator_call {
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d(void* self, void* key);

extern "C" int BGSGameScriptCombatEventHandler_lambda_a7731ee0_operator_call(void* self, void* unused, void** handle)
{
    void* ptr = *handle;
    if (ptr != nullptr) {
        uint64_t key[2];
        key[0] = *reinterpret_cast<uint64_t*>(self);
        key[1] = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d(reinterpret_cast<uint8_t*>(ptr) + 0x10, key);
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_a7731ee0_operator_call

// @f4 0x1412f2550
namespace ns_BGSGameScriptCombatEventHandler_lambda_61b0de2b_operator_call {
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_34c6faf9(void* self, void* key);

extern "C" int BGSGameScriptCombatEventHandler_lambda_61b0de2b_operator_call(void* self, void* unused, void** handle)
{
    void* ptr = *handle;
    if (ptr != nullptr) {
        uint64_t key[2];
        key[0] = *reinterpret_cast<uint64_t*>(self);
        key[1] = *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(self) + 8);
        BSTScatterTableBase_ForEachImpl_lambda_34c6faf9(reinterpret_cast<uint8_t*>(ptr) + 0x10, key);
    }
    return 1;
}
}   // namespace ns_BGSGameScriptCombatEventHandler_lambda_61b0de2b_operator_call

// @f4 0x1412f2590
namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptCombatEventHandler {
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
void BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptCombatEventHandler(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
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
}   // namespace ns_BSScript_Internal_BindCObject_TESObjectREFR_BGSGameScriptCombatEventHandler

// @f4 0x1412f2660
namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptCombatEventHandler {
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

void BSScript_Internal_BindCObject_TESForm_BGSGameScriptCombatEventHandler(Owner* owner, void* key, Container* container, RegistryEx* registry)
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
}   // namespace ns_BSScript_Internal_BindCObject_TESForm_BGSGameScriptCombatEventHandler

// @f4 0x1412f2730
namespace ns_BSScript_Internal_BindCObject_BGSProjectile {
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
void BSScript_Internal_BindCObject_BGSProjectile(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x33, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_BGSProjectile

// @f4 0x1412f2800
namespace ns_BSScript_Internal_BindCObject_EffectSetting_BGSGameScriptCombatEventHandler {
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
void BSScript_Internal_BindCObject_EffectSetting_BGSGameScriptCombatEventHandler(PayloadLink** self, void* key, PayloadResolver* resolver,
                   PayloadSource* source)
{
    int id = 0;
    Payload* held = 0;
    if ((*self)->payload) {
        held = (*self)->payload;
        _InterlockedIncrement(&held->references);
    }

    if (source->vm12(&held->value, &id)) {
        void* handle = resolver->vm07(0x15, key);
        if (resolver->vm01(id, handle) || handle == resolver->vm06()) {
            BSScript_ObjectBindPolicy_BindObject(source->vm53(), self, handle);
        }
    }

    if (held && _InterlockedDecrement(&held->references) == 0) {
        delete held;
    }
}
}   // namespace ns_BSScript_Internal_BindCObject_EffectSetting_BGSGameScriptCombatEventHandler

// @f4 0x1412f2f30
namespace ns_BSTThreadScrapFunction_ctor_HitRegistrationList {
void BSCore_CreateThreadScrapFunction_HitRegistrationList(void* apThis);

void* BSTThreadScrapFunction_ctor_HitRegistrationList(void* apThis)
{
	BSCore_CreateThreadScrapFunction_HitRegistrationList(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_ctor_HitRegistrationList

// @f4 0x1412f32d0
namespace ns_GameScript_DispatchAndClean_ctor_MagicEffectApplyRegistrationList {
void BSTThreadScrapFunction_ctor_MagicEffectApplyRegistrationList(char*, void*);
extern char GameScript_DispatchAndClean_vftable_MagicEffectApplyRegistrationList[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_DispatchAndClean_ctor_MagicEffectApplyRegistrationList(char* p0, char* p1, char* p2, void* p3)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = GameScript_DispatchAndClean_vftable_MagicEffectApplyRegistrationList;
    BSTThreadScrapFunction_ctor_MagicEffectApplyRegistrationList((p0 + 0x18), p3);
    return p0;
}
}   // namespace ns_GameScript_DispatchAndClean_ctor_MagicEffectApplyRegistrationList

// @f4 0x1412f33e0
namespace ns_GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_ctor {
void BSCore_CreateThreadScrapFunction_HitRegistrationList(char*, void*);
extern char GameScript_DispatchAndClean_vftable_HitRegistrationList[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_ctor(char* p0, char* p1, char* p2, void* p3)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = GameScript_DispatchAndClean_vftable_HitRegistrationList;
    BSCore_CreateThreadScrapFunction_HitRegistrationList((p0 + 0x18), p3);
    return p0;
}
}   // namespace ns_GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_ctor

// @f4 0x1412f3470
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_c09462a9 {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_c09462a9(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_lambda_c09462a9(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_c09462a9(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_lambda_c09462a9(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_c09462a9

// @f4 0x1412f3490
namespace ns_GameScript_DispatchAndClean_ctor_RadiationDamageRegistrationList {
void BSTThreadScrapFunction_ctor_RadiationDamageRegistrationList(char*, void*);
extern char GameScript_DispatchAndClean_vftable_RadiationDamageRegistrationList[];

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* GameScript_DispatchAndClean_ctor_RadiationDamageRegistrationList(char* p0, char* p1, char* p2, void* p3)
{
    *reinterpret_cast<char**>((p0 + 0x8)) = p1;
    *reinterpret_cast<char**>((p0 + 0x10)) = p2;
    *reinterpret_cast<char**>(p0) = GameScript_DispatchAndClean_vftable_RadiationDamageRegistrationList;
    BSTThreadScrapFunction_ctor_RadiationDamageRegistrationList((p0 + 0x18), p3);
    return p0;
}
}   // namespace ns_GameScript_DispatchAndClean_ctor_RadiationDamageRegistrationList

// @f4 0x1412f3700
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_c09462a9 {
void BSCore_CreateThreadScrapFunction_lambda_c09462a9(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_c09462a9(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_c09462a9(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_c09462a9

// @f4 0x1412f3780
namespace ns_std_function_ctor_HitRegistrationList {
struct Arg;

// The helper's scratch output.  src: reasoned name
struct Scratch {
    void* value;
};

// src: reasoned name
struct Object {
    char unknown000[1];

    Object* std_function_ctor_HitRegistrationList(Arg* b, Arg* c, Arg* d);
};

void std_Func_class_Do_alloc_HitRegistrationList(Object* object, Arg* source, Scratch* scratch);

// Builds the object from the last argument.
Object* Object::std_function_ctor_HitRegistrationList(Arg* b, Arg* c, Arg* d)
{
    Scratch scratch;
    std_Func_class_Do_alloc_HitRegistrationList(this, d, &scratch);
    return this;
}
}   // namespace ns_std_function_ctor_HitRegistrationList

// @f4 0x1412f4210
namespace ns_AddUnique_GameScript_HitFilter_BSTArrayHeapAllocator {
void BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Add(void*, void*);
uint32_t Find_GameScript_HitFilter_BSTArray();

void AddUnique_GameScript_HitFilter_BSTArrayHeapAllocator(void* object, void* object2)
{
    if (Find_GameScript_HitFilter_BSTArray() == -1) {
        BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Add(object, object2);
    }
}
}   // namespace ns_AddUnique_GameScript_HitFilter_BSTArrayHeapAllocator

// @f4 0x1412f4240
namespace ns_AddUnique_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator {
struct MagicEffectApplyFilter {
    uint64_t unk00;
    uint32_t unk08;
    uint8_t unk0C;

    bool operator==(const MagicEffectApplyFilter& other) const {
        return unk00 == other.unk00 && unk08 == other.unk08 && unk0C == other.unk0C;
    }
};

class MagicEffectApplyFilterArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    const MagicEffectApplyFilter& operator[](uint32_t index) const {
        return static_cast<const MagicEffectApplyFilter*>(data)[index];
    }

    uint32_t BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Add(const MagicEffectApplyFilter& arValue);
};

inline uint32_t FindFilter(const MagicEffectApplyFilterArray& arArray, const MagicEffectApplyFilter& arValue, uint32_t aiStartIndex = 0) {
    uint32_t found = 0xffffffffu;
    uint32_t count = arArray.size;
    for (uint32_t i = aiStartIndex; i < count && found == 0xffffffffu; ++i) {
        if (arArray[i] == arValue) {
            found = i;
        }
    }
    return found;
}

// src: PC_PDB_2019 0x1412f4240
uint32_t AddUnique_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator(MagicEffectApplyFilterArray& arArray, const MagicEffectApplyFilter& arValue) {
    uint32_t found = FindFilter(arArray, arValue);
    if (found == 0xffffffffu) {
        found = arArray.BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Add(arValue);
    }
    return found;
}
}   // namespace ns_AddUnique_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator

// @f4 0x1412f42c0
namespace ns_BSCRC32_CRC_BGSGameScriptCombatEventHandler {
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_BGSGameScriptCombatEventHandler: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_BGSGameScriptCombatEventHandler(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_BGSGameScriptCombatEventHandler

// @f4 0x1412f42e0
namespace ns_BSCRC32_CRC_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_uint_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_uint_BSIntToType(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_uint64(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_BSTSmartPointer_BSScript_Object_BSTSmartPointerIntrusiveRefCount_uint_BSIntToType

// @f4 0x1412f4d80
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy {
struct ScatterTableEntry
{
    uint64_t key;
    ScatterTableEntry* next;
};

extern void BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Object(ScatterTableEntry* entry, int flags);   // entry destructor

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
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
                        BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Object(entry, 0);
                    } else {
                        BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Object(entry, 0);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy

// @f4 0x1412f4e70
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(ScatterTableKey* key);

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
                        BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(&entry->key);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet

// @f4 0x1412f4f70
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(ScatterTableKey* key);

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
                        BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(&entry->key);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet

// @f4 0x1412f5070
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList {
struct ScatterTableEntry
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

extern void BSTScatterTableEntry_dtor_HitRegistrationList(ScatterTableEntry* entry);   // entry destructor

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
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
                        BSTScatterTableEntry_dtor_HitRegistrationList(entry);
                    } else {
                        BSTScatterTableEntry_dtor_HitRegistrationList(entry);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_HitRegistrationList

// @f4 0x1412f5160
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList {
struct ScatterTableEntry
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

extern void BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(ScatterTableEntry* entry);   // entry destructor

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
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
                        BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(entry);
                    } else {
                        BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(entry);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyRegistrationList

// @f4 0x1412f5250
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList {
struct ScatterTableEntry
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

extern void BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(ScatterTableEntry* entry);   // entry destructor

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const uint64_t* key)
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
                        BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(entry);
                    } else {
                        BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(entry);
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
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_RadiationDamageRegistrationList

// @f4 0x1412f5340
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0435c71e {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

struct HitFilterEntry;
struct HitFilterValue;

struct HitFilterTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
};

struct HitFilterFunctor
{
    uint64_t targetHandle;
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(HitFilterTable* table, const HitFilterFunctor& functor);
void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(HitFilterEntry* entry, HitFilterValue* value);
void BSTScatterTableBase_KillTable_HitFilterSet(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x1412ffea0
        class HitRegistrationList
        {
        public:
            long refCount;
            uint32_t flags;
            void* context;
            HitFilterTable filters;

            void Release()
            {
                if (_InterlockedDecrement(&refCount) == 0)
                {
                    BSTScatterTableBase_KillTable_HitFilterSet(&filters, BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
                    MemoryManager::Instance().Deallocate(this, false);
                }
            }
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    T* pObject;

    void Release()
    {
        T* old = pObject;
        if (old)
        {
            old->Release();
        }
    }
};

typedef BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>
    HitRegistrationListPtr;

struct HitRegistrationEntry
{
    uint64_t key;
    HitRegistrationListPtr value;
    HitRegistrationEntry* next;
};

struct HitRegistrationFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const HitRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::HitRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f5340
struct HitRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    HitRegistrationEntry* sentinel;
    uint8_t minCapacity;
    HitRegistrationEntry* pTable;

    struct Iterator
    {
        HitRegistrationEntry* current;
        HitRegistrationEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (pTable)
        {
            it.current = pTable;
            it.end = pTable + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    HitRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f5340
void HitRegistrationTable::ConditionalRemoveImpl(const HitRegistrationFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    HitRegistrationEntry* tableEnd = initial.end;
    HitRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        HitRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            HitRegistrationEntry* entry = curr.current;
            HitRegistrationEntry* next = entry->next;
            if (next)
            {
                HitRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    HitRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    *entry = *next;
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            do
            {
                ++curr.current;
            } while (curr.current < tableEnd ? !curr.current->next : false);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_0435c71e

// @f4 0x1412f5530
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_b609bfa1 {
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::MagicEffectApplyRegistrationList;
struct Entry {
  unsigned __int64 key;
  MagicEffectApplyRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(void *, void *);
extern void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt_MagicEffectApplyFilterSet(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, MagicEffectApplyRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_b609bfa1(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          MagicEffectApplyRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(&old->table, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
              if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
              MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_b609bfa1

// @f4 0x1412f5760
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b64f462 {
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::RadiationDamageRegistrationList;
struct Entry {
  unsigned __int64 key;
  RadiationDamageRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(void *, void *);
extern void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt_Object_BSTSetKeyValuePolicy(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct RadiationDamageRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, RadiationDamageRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct Table {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b64f462(Table *table, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, curr->key, 0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          RadiationDamageRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&old->table, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
              if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
              MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
            }
          }
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_9b64f462

// @f4 0x1412f5990
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct MagicEffectApplyFilterSet {
  long references;
};
} // namespace GameScript
using GameScript::MagicEffectApplyFilterSet;
struct MagicEffectApplyFilterVisitor;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<MagicEffectApplyFilterSet> Entry;
extern unsigned BGSGameScriptCombatEventHandler_lambda_33523c03_operator_call(const MagicEffectApplyFilterVisitor *,
                              BSScript::Object *const &,
                              MagicEffectApplyFilterSet *const &, bool &);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(BSScript::Object **, BSScript::Object *const *);
extern void *GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(MagicEffectApplyFilterSet *, unsigned);
extern void BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(Entry *);
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class MagicEffectFilterTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03(MagicEffectFilterTable *table,
                   const MagicEffectApplyFilterVisitor &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  unsigned result = 1;
  while (curr != end && result == 1) {
    bool bshouldDelete = false;
    result = BGSGameScriptCombatEventHandler_lambda_33523c03_operator_call(&aFunctor, curr->key, curr->value, bshouldDelete);
    if (bshouldDelete) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(&curr->key, &next->key);
            MagicEffectApplyFilterSet *replacement = next->value;
            MagicEffectApplyFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(removed);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_33523c03

// @f4 0x1412f5ba0
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct MagicEffectApplyFilterSet {
  long references;
  char pad[0x14];
  unsigned size;
};
} // namespace GameScript
using GameScript::MagicEffectApplyFilterSet;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<MagicEffectApplyFilterSet> Entry;
extern void GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(MagicEffectApplyFilterSet *, unsigned __int64);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(BSScript::Object **, BSScript::Object *const *);
extern void *GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(MagicEffectApplyFilterSet *, unsigned);
extern void BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(Entry *);
struct ForceReleaseFilter {
  unsigned __int64 aObject;
  bool operator()(BSScript::Object *const &, MagicEffectApplyFilterSet *const &aspFilterSet) const {
    if (aspFilterSet) {
      GameScript_MagicEffectApplyFilterSet_ForceReleaseObject(aspFilterSet, aObject);
      return aspFilterSet->size == 0;
    }
    return false;
  }
};
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
class MagicEffectFilterTable {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x1412f5ba0
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(MagicEffectFilterTable *table,
                   const ForceReleaseFilter &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (table->pTable) {
    bound = table->pTable + table->capacity;
    first = Seek(table->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = table->pTable ? table->pTable + table->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == table->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = table->pTable + (hash & (table->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = table->sentinel;
            }
            removed = curr;
          } else {
            BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(&curr->key, &next->key);
            MagicEffectApplyFilterSet *replacement = next->value;
            MagicEffectApplyFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(removed);
          ++table->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64

// @f4 0x1412f5da0
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_889af603 {
struct BSTSmartPointerIntrusiveRefCount;
struct BSTScatterTableDefaultKVStorage;
template <class T, class Policy> class BSTSmartPointer;
namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::RadiationDamageRegistrationList;
template <> class BSTSmartPointer<RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> {
public:
  const BSTSmartPointer &operator=(const BSTSmartPointer &aRhs);
  RadiationDamageRegistrationList *pPtr;
};
typedef BSTSmartPointer<RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;
struct Entry {
  unsigned __int64 key;
  ListPtr value;
  Entry *next;
};
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void *, void *);
namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList {
public:
  long references;
  long pad[3];
  char table[0x30];
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  unsigned __int64 key;
  bool operator()(const unsigned __int64 &akKey, const ListPtr &) const { return akKey == key; }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct ScatterTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
};
// src: PC_PDB_2019 0x1412f5da0
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_889af603(ScatterTable *self, const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (self->pTable) {
    bound = self->pTable + self->capacity;
    first = Seek(self->pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = self->pTable ? self->pTable + self->capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == self->sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, curr->key, 0);
            Entry *chain = self->pTable + (hash & (self->capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = self->sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            curr->value = next->value;
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          RadiationDamageRegistrationList *old = removed->value.pPtr;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(old->table, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
              MemoryManager::Instance().Deallocate(old, false);
            }
          }
          ++self->freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_889af603

// @f4 0x1412f6150
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4 {
namespace BSScript {
class Object;
}
namespace GameScript {
struct HitFilterSet {
  long references;
};
} // namespace GameScript
using GameScript::HitFilterSet;
struct HitFilterVisitor;
template <class T> struct FilterEntry {
  BSScript::Object *key;
  T *value;
  FilterEntry *next;
};
typedef FilterEntry<HitFilterSet> Entry;
extern unsigned BGSGameScriptCombatEventHandler_lambda_a355b9b4_operator_call(const HitFilterVisitor *,
                              BSScript::Object *const &, HitFilterSet *const &,
                              bool &);
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern void *BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(BSScript::Object **, BSScript::Object *const *);
extern void *GameScript_HitFilterSet_scalar_deleting_dtor(HitFilterSet *, unsigned);
extern void BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(Entry *);
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount>
    ObjectPtr;
typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount>
    FilterPtr;
typedef BSTScatterTableEntry<ObjectPtr, FilterPtr,
                             BSTScatterTableDefaultKVStorage>
    FilterTableEntry;
typedef BSTScatterTableTraits<ObjectPtr, FilterPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<ObjectPtr>,
                              BSTScatterTableHeapAllocator<FilterTableEntry>, 8>
    FilterTableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x1412f6150
void BSTScatterTableBase<FilterTableTraits>::ConditionalRemoveImpl(
    const HitFilterVisitor &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  unsigned result = 1;
  while (curr != end && result == 1) {
    bool bshouldDelete = false;
    result = BGSGameScriptCombatEventHandler_lambda_a355b9b4_operator_call(&aFunctor, curr->key, curr->value, bshouldDelete);
    if (bshouldDelete) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<unsigned __int64>(curr->key),
                          0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(&curr->key, &next->key);
            HitFilterSet *replacement = next->value;
            HitFilterSet *old = curr->value;
            if (replacement != old) {
              if (replacement)
                _InterlockedIncrement(&replacement->references);
              curr->value = replacement;
              if (old && !_InterlockedDecrement(&old->references))
                GameScript_HitFilterSet_scalar_deleting_dtor(old, 1);
            }
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(removed);
          ++freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_a355b9b4

// @f4 0x1412f6360
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_8c136361 {
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList;
}
} // namespace GameScript
using GameScript::Internal::MagicEffectApplyRegistrationList;
struct Entry {
  unsigned __int64 key;
  MagicEffectApplyRegistrationList *value;
  Entry *next;
};
struct MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void BSCRC32_GenerateCRC_uint64(unsigned &, unsigned __int64, unsigned);
extern bool BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(void *, Entry *, unsigned, const unsigned __int64 *,
                          void *);
extern void *BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(void *, void *);
extern void BSTScatterTableBase_KillTable_HitFilterSet(void *, void (*)(void *, void *), bool);
extern void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(void *, void *);
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void MemoryManager_Deallocate(char *, void *, bool);
struct InnerTable {
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  bool Remove(const unsigned __int64 &k) {
    unsigned hash;
    BSCRC32_GenerateCRC_uint64(hash, k, 0);
    char always;
    return BSTScatterTableKernel_ConditionalRemoveAt_HitFilterSet(this, pTable, hash, &k, &always);
  }
  unsigned size() const { return capacity - freeCount; }
  bool empty() const { return size() == 0; }
};
namespace GameScript {
namespace Internal {
struct MagicEffectApplyRegistrationList {
  long references;
  long pad[3];
  InnerTable table;
};
} // namespace Internal
} // namespace GameScript
struct RemoveKey {
  const unsigned __int64 &key;
  bool operator()(const unsigned __int64 &, MagicEffectApplyRegistrationList *const &value) const {
    if (!value)
      return true;
    value->table.Remove(key);
    return value->table.empty();
  }
};
static inline bool IsEmpty(Entry *p, Entry *end) { return p < end && !p->next; }
static inline Entry *Seek(Entry *p, Entry *end) {
  while (IsEmpty(p, end))
    ++p;
  return p;
}
struct Cursor {
  Entry *p, *limit;
  Cursor() : p(0), limit(0) {}
};
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer;
template <class K> struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage> struct BSTScatterTableEntry;
template <class EntryType> struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Alloc,
          unsigned Alignment>
struct BSTScatterTableTraits;
typedef BSTSmartPointer<MagicEffectApplyRegistrationList,
                        BSTSmartPointerIntrusiveRefCount>
    ListPtr;
typedef BSTScatterTableEntry<unsigned __int64, ListPtr,
                             BSTScatterTableDefaultKVStorage>
    ListTableEntry;
typedef BSTScatterTableTraits<unsigned __int64, ListPtr,
                              BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                              BSTScatterTableHeapAllocator<ListTableEntry>, 8>
    ListTableTraits;
template <class Traits> class BSTScatterTableBase {
public:
  unsigned policy, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *pTable;
  template <class Predicate>
  void ConditionalRemoveImpl(const Predicate &aFunctor);
};
template <>
template <>
// src: PC_PDB_2019 0x1412f6360
void BSTScatterTableBase<ListTableTraits>::ConditionalRemoveImpl(
    const RemoveKey &aFunctor) {
  Entry *first = 0, *bound = 0;
  if (pTable) {
    bound = pTable + capacity;
    first = Seek(pTable, bound);
  }
  Cursor iter;
  iter.p = first;
  iter.limit = bound;
  Entry *&curr = iter.p;
  Entry *limit = iter.limit;
  Entry *end = pTable ? pTable + capacity : 0;
  while (curr != end) {
    if (aFunctor(curr->key, curr->value)) {
      Entry *following = curr;
      if (curr) {
        Entry *next = curr->next;
        if (next) {
          Entry *removed;
          if (next == sentinel) {
            unsigned hash;
            BSCRC32_GenerateCRC_uint64(hash, curr->key, 0);
            Entry *chain = pTable + (hash & (capacity - 1));
            if (chain != curr) {
              while (chain->next != curr)
                chain = chain->next;
              chain->next = sentinel;
            }
            removed = curr;
          } else {
            curr->key = next->key;
            BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(&curr->value, &next->value);
            curr->next = next->next;
            removed = next;
            if (next >= curr)
              goto clearEntry;
          }
          ++following;
        clearEntry:
          removed->next = 0;
          MagicEffectApplyRegistrationList *old = removed->value;
          if (old) {
            if (!_InterlockedDecrement(&old->references)) {
              BSTScatterTableBase_KillTable_HitFilterSet(&old->table, BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
              if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
              MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, old, false);
            }
          }
          ++freeCount;
        }
        following = Seek(following, limit);
      }
      curr = following;
    } else {
      do {
        ++curr;
      } while (IsEmpty(curr, limit));
    }
  }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_8c136361

// @f4 0x1412f6590
namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_f8aa3e0c {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, uint64_t key, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

struct HitFilterEntry;
struct HitFilterValue;

struct HitFilterTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
};

struct HitFilterFunctor
{
    uint64_t targetHandle;
};

void BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(HitFilterTable* table, const HitFilterFunctor& functor);
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(HitFilterEntry* entry, HitFilterValue* value);
void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(HitFilterTable* table, void (*destroy)(HitFilterEntry*, HitFilterValue*), bool freeStorage);

namespace GameScript
{
    namespace Internal
    {
        // src: PC_PDB_2019 0x141300020
        class MagicEffectApplyRegistrationList
        {
        public:
            long refCount;
            uint32_t flags;
            void* context;
            HitFilterTable filters;

            void Release()
            {
                if (_InterlockedDecrement(&refCount) == 0)
                {
                    BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(&filters, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
                    MemoryManager::Instance().Deallocate(this, false);
                }
            }
        };
    }
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& other);

    T* pObject;

    void Release()
    {
        T* old = pObject;
        if (old)
        {
            old->Release();
        }
    }
};

typedef BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>
    MagicEffectApplyRegistrationListPtr;

struct EffectRegistrationEntry
{
    uint64_t key;
    MagicEffectApplyRegistrationListPtr value;
    EffectRegistrationEntry* next;
};

struct RemoveTargetFunctor
{
    uint64_t targetHandle;

    uint32_t operator()(const uint64_t& key, const MagicEffectApplyRegistrationListPtr& value, bool& shouldDelete) const
    {
        uint64_t target = targetHandle;
        shouldDelete = (key == target);
        if (!shouldDelete)
        {
            GameScript::Internal::MagicEffectApplyRegistrationList* list = value.pObject;
            if (list)
            {
                HitFilterFunctor filter = { target };
                BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(&list->filters, filter);
                HitFilterTable& filters = value.pObject->filters;
                shouldDelete = (filters.capacity - filters.freeCount == 0);
            }
        }
        return 1;
    }
};

// src: PC_PDB_2019 0x1412f6590
struct EffectRegistrationTable
{
    uint32_t growthSize;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    EffectRegistrationEntry* sentinel;
    uint8_t minCapacity;
    EffectRegistrationEntry* pTable;

    struct Iterator
    {
        EffectRegistrationEntry* current;
        EffectRegistrationEntry* end;

        Iterator() : current(0), end(0) {}

        void SkipEmpty()
        {
            bool occupied = false;
            while (!occupied && current < end)
            {
                if (current->next)
                    occupied = true;
                else
                    ++current;
            }
        }
    };

    Iterator Begin()
    {
        Iterator it;
        if (pTable)
        {
            it.current = pTable;
            it.end = pTable + capacity;
            it.SkipEmpty();
        }
        return it;
    }

    EffectRegistrationEntry* EndPtr() const
    {
        return pTable ? pTable + capacity : 0;
    }

    void ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor);
};

// src: PC_PDB_2019 0x1412f6590
void EffectRegistrationTable::ConditionalRemoveImpl(const RemoveTargetFunctor& aFunctor)
{
    Iterator initial = Begin();
    Iterator curr;
    curr.current = initial.current;
    EffectRegistrationEntry* tableEnd = initial.end;
    EffectRegistrationEntry* endPtr = EndPtr();
    uint32_t result = 1;

    while (curr.current != endPtr && result == 1)
    {
        EffectRegistrationEntry* const& currentEntry = curr.current;
        bool bshouldDelete = false;
        result = aFunctor(currentEntry->key, currentEntry->value, bshouldDelete);
        if (bshouldDelete)
        {
            EffectRegistrationEntry* entry = curr.current;
            EffectRegistrationEntry* next = entry->next;
            if (next)
            {
                EffectRegistrationEntry* toClear;
                if (next == sentinel)
                {
                    uint32_t hash;
                    BSCRC32::GenerateCRC(hash, entry->key, 0);
                    EffectRegistrationEntry* bucket = pTable + (hash & (capacity - 1));
                    if (bucket != entry)
                    {
                        while (bucket->next != entry)
                        {
                            bucket = bucket->next;
                        }
                        bucket->next = sentinel;
                    }
                    toClear = entry;
                    ++entry;
                }
                else
                {
                    *entry = *next;
                    if (next < entry)
                    {
                        ++entry;
                    }
                    toClear = next;
                }
                toClear->next = 0;
                toClear->value.Release();
                ++freeCount;
            }
            bool occupied = false;
            while (!occupied && entry < tableEnd)
            {
                if (entry->next)
                    occupied = true;
                else
                    ++entry;
            }
            curr.current = entry;
        }
        else
        {
            do
            {
                ++curr.current;
            } while (curr.current < tableEnd ? !curr.current->next : false);
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ConditionalRemoveImpl_lambda_f8aa3e0c

// @f4 0x1412f6800
namespace ns_BSCore_CreateThreadScrapFunction_HitRegistrationList {
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&),
//     lambda_5d8681848633998c5ca861884ca1c57f>  // src: PC_PDB_2019 0x1412f6b60

extern "C"
{
    extern const unsigned char std_Func_impl_vftable_HitRegistrationList[];
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern unsigned MemoryManager_Instance_uiinitFence;
}

extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
extern void* ScrapHeap_Allocate(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// The captured functor copied into the scrap function.
struct Lambda_5d8681848633998c5ca861884ca1c57f
{
    unsigned char data[0x50];     // 0x00
};

// Result std::function object; the implementation pointer sits at 0x18.
struct ScrapFunctionResult
{
    unsigned char pad0[0x18];     // 0x00
    void* pImpl;                  // 0x18
};

ScrapFunctionResult* BSCore_CreateThreadScrapFunction_HitRegistrationList(
    ScrapFunctionResult* result,
    const Lambda_5d8681848633998c5ca861884ca1c57f* arFunctor)
{
    Guard guard;
    guard.state = 0;

    // 16-byte aligned local copy of the functor.
    __declspec(align(16)) Lambda_5d8681848633998c5ca861884ca1c57f v10 = *arFunctor;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    void* impl = ScrapHeap_Allocate(heap, 0x60, 8);
    if (impl != nullptr)
    {
        *(const void**)impl = (const void*)std_Func_impl_vftable_HitRegistrationList;
        *(Lambda_5d8681848633998c5ca861884ca1c57f*)((unsigned char*)impl + 8) = v10;
        result->pImpl = impl;
    }
    else
    {
        result->pImpl = nullptr;
    }
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_HitRegistrationList

// @f4 0x1412f6b60
namespace ns_BSCore_CreateThreadScrapFunction_lambda_c09462a9 {
// BSCore::CreateThreadScrapFunction<bool __cdecl(BSScrapArray<BSScript::Variable>&),
//     lambda_5d8681848633998c5ca861884ca1c57f>  // src: PC_PDB_2019 0x1412f6b60

extern "C"
{
    extern const unsigned char std_Func_impl_vftable_lambda_c09462a9[];
    extern unsigned char MemoryManager_Instance_cbuffer[];
    extern unsigned MemoryManager_Instance_uiinitFence;
}

extern void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern void* MemoryManager_GetThreadScrapHeap(void* cbuffer);
extern void* ScrapHeap_Allocate(void* heap, unsigned __int64 size, unsigned alignment);

// Guard whose zeroed state must be published before the init check.
struct Guard
{
    volatile int state;
};

// The captured functor copied into the scrap function.
struct Lambda_5d8681848633998c5ca861884ca1c57f
{
    unsigned char data[0x50];     // 0x00
};

// Result std::function object; the implementation pointer sits at 0x18.
struct ScrapFunctionResult
{
    unsigned char pad0[0x18];     // 0x00
    void* pImpl;                  // 0x18
};

ScrapFunctionResult* BSCore_CreateThreadScrapFunction_lambda_c09462a9(
    ScrapFunctionResult* result,
    const Lambda_5d8681848633998c5ca861884ca1c57f* arFunctor)
{
    Guard guard;
    guard.state = 0;

    // 16-byte aligned local copy of the functor.
    __declspec(align(16)) Lambda_5d8681848633998c5ca861884ca1c57f v10 = *arFunctor;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* heap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    void* impl = ScrapHeap_Allocate(heap, 0x60, 8);
    if (impl != nullptr)
    {
        *(const void**)impl = (const void*)std_Func_impl_vftable_lambda_c09462a9;
        *(Lambda_5d8681848633998c5ca861884ca1c57f*)((unsigned char*)impl + 8) = v10;
        result->pImpl = impl;
    }
    else
    {
        result->pImpl = nullptr;
    }
    return result;
}
}   // namespace ns_BSCore_CreateThreadScrapFunction_lambda_c09462a9

// @f4 0x1412f6c40
namespace ns_Find_GameScript_HitFilter_ArrayEqualFunctor {
// An array entry of 0x28 bytes compared field by field.
struct Entry {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint8_t unk20;

    bool operator==(const Entry& rhs) const {
        return unk00 == rhs.unk00 && unk08 == rhs.unk08 && unk0c == rhs.unk0c && unk10 == rhs.unk10 &&
               unk14 == rhs.unk14 && unk18 == rhs.unk18 && unk1c == rhs.unk1c && unk20 == rhs.unk20;
    }
};

// A BSTArray-shaped container of entries: heap block {data, capacity}, size at +0x10.
struct Array {
    Entry* data;
    uint32_t capacity;
    uint32_t unk0c;
    uint32_t size;
};

// src: reasoned name unknown; kept as the placeholder.
// Returns the index of the first entry at or after start that equals key, or -1.
uint32_t Find_GameScript_HitFilter_ArrayEqualFunctor(Array* array, const Entry& key, uint32_t start)
{
    uint32_t result = 0xffffffff;
    for (uint32_t i = start; i < array->size && result == 0xffffffff; ++i) {
        if (array->data[i] == key)
            result = i;
    }
    return result;
}
}   // namespace ns_Find_GameScript_HitFilter_ArrayEqualFunctor

// @f4 0x1412f6cf0
namespace ns_Find_GameScript_HitFilter_BSTArray {
// One record of the array; two records are the same when every field is.
struct Record {
    bool operator==(const Record& other) const throw()
    {
        return key == other.key && value0 == other.value0 && value1 == other.value1 && value2 == other.value2
            && value3 == other.value3 && value4 == other.value4 && value5 == other.value5 && flag == other.flag;
    }

    uint64_t key;
    uint32_t value0;
    uint32_t value1;
    uint32_t value2;
    uint32_t value3;
    uint32_t value4;
    uint32_t value5;
    uint8_t flag;
};

struct RecordArray : BSTArrayHeapAllocator, BSTArrayBase {
    Record& operator[](uint32_t index) throw() { return static_cast<Record*>(data)[index]; }

    uint32_t Find_GameScript_HitFilter_BSTArray(const Record& record) throw();
};

// Returns the index of the first record equal to the given one, or 0xFFFFFFFF when there is none.
uint32_t RecordArray::Find_GameScript_HitFilter_BSTArray(const Record& record) throw()
{
    uint32_t result = 0xFFFFFFFF;
    uint32_t count = size;
    for (uint32_t i = 0; i < count && result == 0xFFFFFFFF; ++i) {
        if ((*this)[i] == record) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_GameScript_HitFilter_BSTArray

// @f4 0x1412f6d90
namespace ns_Find_GameScript_MagicEffectApplyFilter_ArrayEqualFunctor {
struct Entry
{
    void* unk00;
    uint32_t unk08;
    uint8_t unk0c;
};

struct List
{
    Entry* data;
    uint64_t unk08;
    uint32_t size;
};

uint32_t Find_GameScript_MagicEffectApplyFilter_ArrayEqualFunctor(List* list, const Entry* key, uint32_t start)
{
    uint32_t found = ~0u;
    uint32_t count = list->size;
    for (uint32_t i = start; i < count && found == ~0u; ++i)
    {
        const Entry& entry = list->data[i];
        if (entry.unk00 == key->unk00 && entry.unk08 == key->unk08 && entry.unk0c == key->unk0c)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_GameScript_MagicEffectApplyFilter_ArrayEqualFunctor

// @f4 0x1412f6df0
namespace ns_Find_GameScript_MagicEffectApplyFilter_BSTArray {
// Array element: an object, a count and a flag, compared field by field.
struct KeyedEntry
{
    void* object;
    uint32_t count;  // 0x08
    uint8_t flag;    // 0x0c

    bool operator==(const KeyedEntry& other) const
    {
        return object == other.object && count == other.count && flag == other.flag;
    }
};

// BSTArray<KeyedEntry>.
struct KeyedEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
    static const uint32_t NOT_FOUND = 0xffffffff;

    KeyedEntry* items() const { return (KeyedEntry*)data; }

    uint32_t Find_GameScript_MagicEffectApplyFilter_BSTArray(const KeyedEntry& entry) const;
};

// Returns the index of the first element equal to entry, or NOT_FOUND.
uint32_t KeyedEntryArray::Find_GameScript_MagicEffectApplyFilter_BSTArray(const KeyedEntry& entry) const
{
    uint32_t index = NOT_FOUND;
    for (uint32_t i = 0; i < size && index == NOT_FOUND; ++i)
    {
        if (items()[i] == entry)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_GameScript_MagicEffectApplyFilter_BSTArray

// @f4 0x1412f6e60
namespace ns_BSTArray_ForEach_HitFilter {
struct Elem {
    char pad[0x28];
};

struct List {
    Elem* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;

    Elem* begin() { return size == 0 ? 0 : data; }
    Elem* end() { return size == 0 ? 0 : data + size; }
};

struct Visitor {
    uint8_t* found;
    void* a;
    void* b;
};

uint8_t GameScript_HitFilter_Save(Elem* e, void* a, void* b);

int BSTArray_ForEach_HitFilter(List* list, Visitor* v)
{
    Elem* it = list->begin();
    Elem* last = list->end();
    int result = 1;
    for (; it != last; ++it) {
        *v->found = GameScript_HitFilter_Save(it, v->a, v->b);
        result = *v->found != 0;
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_HitFilter

// @f4 0x1412f6f70
namespace ns_BSTSetBase_ForEach_lambda_3667a701 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int BGSGameScriptCombatEventHandler_lambda_3667a701_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_3667a701(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BGSGameScriptCombatEventHandler_lambda_3667a701_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_3667a701

// @f4 0x1412f7020
namespace ns_BSTSetBase_ForEach_lambda_469a9070 {
void BSTScatterTableBase_ForEachImpl_lambda_469a9070(void* self, void** value);

void BSTSetBase_ForEach_lambda_469a9070(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_469a9070((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_469a9070

// @f4 0x1412f7050
namespace ns_BSTSetBase_ForEach_lambda_60f920ac {
void BSTScatterTableBase_ForEachImpl_lambda_60f920ac(void* self, void** value);

void BSTSetBase_ForEach_lambda_60f920ac(void* self, void* value)
{
    void* saved = value;
    BSTScatterTableBase_ForEachImpl_lambda_60f920ac((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_60f920ac

// @f4 0x1412f70e0
namespace ns_BSTArray_ForEach_MagicEffectApplyFilter {
struct MagicEffectApplyFilter
{
    uint64_t first;
    uint64_t second;
};

bool GameScript_MagicEffectApplyFilter_Save(const MagicEffectApplyFilter* apEntry, void* apArg1, void* apArg2);

enum ForEachResult { kStop, kContinue };

struct MatchesAllFiltersFunctor
{
    bool* allMatch;
    void* arg1;
    void* arg2;

    ForEachResult operator()(const MagicEffectApplyFilter& arEntry) const
    {
        *allMatch = GameScript_MagicEffectApplyFilter_Save(&arEntry, arg1, arg2);
        return *allMatch ? kContinue : kStop;
    }
};

class MagicEffectApplyFilterArray
{
public:
    class iterator
    {
    public:
        iterator(MagicEffectApplyFilter* apEntry) : entry(apEntry) {}
        MagicEffectApplyFilter& operator*() const { return *entry; }
        iterator& operator++() { ++entry; return *this; }
        bool operator!=(const iterator& arOther) const { return entry != arOther.entry; }

    private:
        MagicEffectApplyFilter* entry;
    };

    iterator begin() const
    {
        return iterator(!size ? nullptr : data);
    }

    iterator end() const
    {
        return iterator(!size ? nullptr : data + size);
    }

    ForEachResult BSTArray_ForEach_MagicEffectApplyFilter(const MatchesAllFiltersFunctor& functor) const;

    MagicEffectApplyFilter* data;
    uint32_t capacity;
    uint32_t unknown0C;
    uint32_t size;
};

// src: PC_PDB_2019 0x1412f70e0 (BSTArray<GameScript::MagicEffectApplyFilter>::ForEach<lambda>; placeholder name)
ForEachResult MagicEffectApplyFilterArray::BSTArray_ForEach_MagicEffectApplyFilter(const MatchesAllFiltersFunctor& functor) const
{
    ForEachResult result = kContinue;
    for (iterator it = begin(), last = end(); it != last; ++it) {
        result = functor(*it);
        if (result != kContinue)
            break;
    }
    return result;
}
}   // namespace ns_BSTArray_ForEach_MagicEffectApplyFilter

// @f4 0x1412f71e0
namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a {
// src: PC_PDB_2019 0x1412f71e0
// BGSListForm::ForEachIDAndItemInList<lambda>(const lambda& arFunc) const
// (Game/Script/EventHandlers/BGSGameScriptCombatEventHandler.cpp): hands every form of the list, then every form id
// a script added at run time, to the combat event filter until it reports a match.

// src: PC_PDB_2019 (BSContainer::ForEachResult)
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, the parts used here)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    unsigned int GetSize() const { return size; }
    T& operator[](unsigned int auiIndex) const { return ((T*)data)[auiIndex]; }
};

// src: PC_PDB_2019 (TESForm, reduced)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(unsigned int auiFormID);

    virtual ~TESForm();

    char unk08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BGSListForm)
class BGSListForm : public TESForm
{
public:
    template <class Func>
    void ForEachIDAndItemInList(const Func& arFunc) const;

    BSTArray<TESForm*> ArrayOfForms;                  // 20
    BSTArray<unsigned int>* pScriptAddedTempFormA;    // 38
    unsigned int iScriptAddedFormCount;               // 40
};

// GameScript::`anonymous namespace'::SimpleFormPassesFilter: does the form pass the event filter?
bool GameScript_SimpleFormPassesFilter(const TESForm* apFilter, TESForm* apForm);

// The filter lambda of BGSGameScriptCombatEventHandler.cpp: records whether the form passes the filter and stops at the
// first one that does.
struct FormPassesFilterLambda
{
    BSContainer::ForEachResult operator()(TESForm* apForm) const
    {
        rbPasses = GameScript_SimpleFormPassesFilter(rpFilter, apForm);
        return rbPasses ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbPasses;              // 00
    const TESForm* const& rpFilter;   // 08
};

template <class Func>
void BGSListForm::ForEachIDAndItemInList(const Func& arFunc) const
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (unsigned int i = 0; i < ArrayOfForms.GetSize() && eResult == BSContainer::kContinue; ++i)
        eResult = arFunc(ArrayOfForms[i]);

    if (pScriptAddedTempFormA && eResult == BSContainer::kContinue) {
        for (unsigned int i = 0; i < pScriptAddedTempFormA->GetSize() && eResult == BSContainer::kContinue; ++i)
            eResult = arFunc(TESForm::GetFormByNumericID((*pScriptAddedTempFormA)[i]));
    }
}

template void BGSListForm::ForEachIDAndItemInList<FormPassesFilterLambda>(const FormPassesFilterLambda&) const;
}   // namespace ns_BGSListForm_ForEachIDAndItemInList_lambda_cbdd186a

// @f4 0x1412f7290
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0468405c {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
namespace BSScript { class Object; }
typedef struct {} BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
typedef struct { long refCount; } BSIntrusiveRefCounted;
namespace GameScript { namespace {
struct MagicEffectApplyFilterSet : public BSIntrusiveRefCounted { void* filters; };
}}
typedef struct {} BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S>
struct BSTScatterTableEntry { K key; V value; BSTScatterTableEntry* next; };

extern "C" {
    extern char str_magic_effect_apply[];
    extern void* const BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable[];
    uint64_t BSScript_Object_GetHandle(void* obj);
    uint32_t BSFixedString_QLength(void* str);
    bool BSScript_IsTypeOrParentType(void* name, void* obj);
    void BSScript_ICachedErrorMessage_ctor(void* msg);
    void BSScript_ICachedErrorMessage_dtor(void* msg);
    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* reporter, void* msg, uint32_t severity);
    void BSFixedString_ctor(void* str);
    void BSFixedString_dtor(void* str);
}

struct BSFixedStringLocal { void* data; };
struct ErrorLoggerLocal { uint8_t pad[0x190]; void* reporter; };
struct MessageLocal { void* vtable; void* captures; };
struct __declspec(align(16)) CombineLocal {
    void* strData;
    void* f00;
    void* global;
    void* f08;
    void* entry;
    void* logger;
};
typedef void* (FnGetReporter)(void*);

struct FunctorLocal {
    void* f00;
    void* f08;
    uint64_t handle;
    BSFixedStringLocal* name;
    ErrorLoggerLocal* logger;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,S> EntryType; };

typedef BSTScatterTableTraits<
    BSTSmartPointer<BSScript::Object>,
    BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> TableTraits;

// src: PC_PDB_2019 0x1412f7290
struct TableLocal {
    unsigned char _pad0[4];
    unsigned int uiSize;
    unsigned char _pad1[0x18];
    BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
        BSTScatterTableDefaultKVStorage>* pTable;
};

void BSTScatterTableBase_ForEachImpl_lambda_0468405c(TableLocal const* tbl, FunctorLocal const& aFunctor)
{
        typedef BSTScatterTableEntry<
            BSTSmartPointer<BSScript::Object>,
            BSTSmartPointer<GameScript::MagicEffectApplyFilterSet>,
            BSTScatterTableDefaultKVStorage> Entry;
        Entry* p = 0;
        Entry* end1 = 0;
        if (tbl->pTable) {
            end1 = tbl->pTable + tbl->uiSize;
            p = tbl->pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = tbl->pTable ? tbl->pTable + tbl->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (p != end2) {
            do {
                if (result != BSContainer::kContinue) break;
                if (p->key.ptr != 0 && BSScript_Object_GetHandle(p->key.ptr) == aFunctor.handle) {
                    if (BSFixedString_QLength(aFunctor.name) == 0 || BSScript_IsTypeOrParentType(aFunctor.name, p->key.ptr)) {
                        CombineLocal blk;
                        blk.global = str_magic_effect_apply;
                        blk.f00 = aFunctor.f00;
                        blk.entry = p;
                        blk.f08 = aFunctor.f08;
                        void* loggerObj = aFunctor.logger;
                        FnGetReporter** vt = *(FnGetReporter***)loggerObj;
                        void** pLogger = &blk.logger;
                        *pLogger = loggerObj;
                        void* reporter = vt[0x190 / 8](loggerObj);
                        MessageLocal msg;
                        BSScript_ICachedErrorMessage_ctor(&msg);
                        msg.vtable = (void*)BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;
                        msg.captures = &blk.f00;
                        BSFixedString_ctor((BSFixedStringLocal*)&blk.strData);
                        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(reporter, &msg, 0);
                        BSFixedString_dtor((BSFixedStringLocal*)&blk.strData);
                        BSScript_ICachedErrorMessage_dtor(&msg);
                    }
                }
                result = BSContainer::kContinue;
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_0468405c

// @f4 0x1412f7410
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1de7aca9 {
int BGSGameScriptCombatEventHandler_lambda_1de7aca9_operator_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_lambda_1de7aca9(Table* table, void* context)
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
        result = BGSGameScriptCombatEventHandler_lambda_1de7aca9_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1de7aca9

// @f4 0x1412f74b0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3647a27c {
extern "C" {
extern const unsigned char str_empty[];
}

struct AnimCallbackEntry;
struct OuterFunctor;

struct AnimationCallbacks {
    char pad[0x10];
    void* kCallbackList;
};

struct AnimCallbackEntry {
    unsigned __int64 key;
    AnimationCallbacks* value;
    AnimCallbackEntry* next;
};

struct ScatterTable {
    char pad0[4];
    unsigned int uiSize;
    char pad8[0x18];
    AnimCallbackEntry* pTable;

    void BSTScatterTableBase_ForEachImpl_lambda_3647a27c(const OuterFunctor& aFunctor) const;
};

struct IndentPrefix {
    char pad[0x40];
    const char* pString;
};

struct InnerFunctor {
    const char* apLinePrefix;
    unsigned __int64 uiHandle;
    void* aObject;
    void* aScriptName;
    void* arLogger;

    InnerFunctor(const char* p, unsigned __int64 h, void* o, void* s, void* l)
        : apLinePrefix(p), uiHandle(h), aObject(o), aScriptName(s), arLogger(l) {}
};

extern "C" {
void BSTScatterTableBase_ForEachImpl_lambda_e7abf569(void* aTable, const InnerFunctor& aFunctor);
}

__forceinline const char* DefaultPrefix() {
    return "";
}

struct OuterFunctor {
    IndentPrefix* indentedPrefix;
    void* aObject;
    void* aScriptName;
    void* arLogger;

    __forceinline void operator()(const AnimCallbackEntry& entry) const {
        AnimationCallbacks* callbacks = entry.value;
        unsigned __int64 handle = entry.key;
        if (callbacks != nullptr) {
            const char* prefix = DefaultPrefix();
            const char* customPrefix = indentedPrefix->pString;
            if (customPrefix != nullptr)
                prefix = customPrefix;

            BSTScatterTableBase_ForEachImpl_lambda_e7abf569(&callbacks->kCallbackList, InnerFunctor(prefix, handle, aObject, aScriptName, arLogger));
        }
    }
};

static unsigned int GetSize(const volatile ScatterTable* table) {
    return table->uiSize;
}

static AnimCallbackEntry* TableEnd(const volatile ScatterTable* table, AnimCallbackEntry* pTable) {
    return &pTable[GetSize(table)];
}

static bool IsEmpty(const AnimCallbackEntry* entry, const AnimCallbackEntry* stop) {
    return entry < stop && entry->next == nullptr;
}

// src: PC_PDB_2019 0x1412f74b0
void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_3647a27c(const OuterFunctor& aFunctor) const
{
    AnimCallbackEntry* pTableLocal = pTable;
    AnimCallbackEntry* end = nullptr;
    AnimCallbackEntry* entry = end;
    AnimCallbackEntry* stop = end;

    if (pTable != nullptr) {
        entry = pTableLocal;
        unsigned int count = uiSize;
        stop = &pTableLocal[count];
        while (IsEmpty(entry, stop))
            ++entry;
    }
    if (pTableLocal != nullptr) {
        unsigned int count = uiSize;
        end = &pTableLocal[count];
    }

    while (entry != end) {
        aFunctor(*entry);
        do {
            ++entry;
        } while (entry < stop && entry->next == nullptr);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3647a27c

// @f4 0x1412f7590
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_37f4ed17 {
extern "C" const char str_empty[];   // ""

namespace GameScript
{
	namespace Internal
	{
		class RadiationRegistrationList;
	}
}

// One slot of the radiation damage event handler's registration scatter table: the event's hash key, the list of
// registrations for that event, and the chain link that continues the slot's hash bucket.   // src: PDB 1.10.155
struct RadiationRegistrationEntry
{
	unsigned __int64 Key;                               // +0x00
	GameScript::Internal::RadiationRegistrationList* pValue;  // +0x08
	RadiationRegistrationEntry* pNext;                        // +0x10
};

// The scatter table itself; only the size and the slot array are read here.   // src: PDB 1.10.155
struct RadiationRegistrationTable
{
	char gap00[4];                 // +0x00
	unsigned int uiSize;           // +0x04
	char gap08[0x18];              // +0x08
	RadiationRegistrationEntry* pTable;  // +0x20
};

// The indentation string the radiation damage log dump passes down (BSStaticStringT<64>); only its character
// pointer is read.   // src: PDB 1.10.155
struct IndentedPrefix
{
	char acBuffer[0x40];   // +0x00
	const char* pString;   // +0x40
};

// What the log dump hands to the registration scan.   // src: PDB 1.10.155
struct RadiationRegistrationFilter
{
	const IndentedPrefix* pIndentedPrefix;  // +0x00
	void* aObject;                          // +0x08
	void* aScriptName;                      // +0x10
	void* aVM;                              // +0x18
};

// What one registration list is dumped with.   // src: PDB 1.10.155
struct RadiationRegistrationLogEntry
{
	RadiationRegistrationLogEntry(const char* p, unsigned __int64 t, void* o, void* n, void* v)
		: apLinePrefix(p), aEventTarget(t), aObjToFind(o), aScriptName(n), aVM(v) {}

	const char* apLinePrefix;       // +0x00
	unsigned __int64 aEventTarget;  // +0x08
	void* aObjToFind;               // +0x10
	void* aScriptName;              // +0x18
	void* aVM;                      // +0x20
};

namespace GameScript
{
	namespace Internal
	{
		// The registrations one radiation damage event carries; the scan hands the map inside to its own scan.
		// src: PDB 1.10.155
		class RadiationRegistrationList
		{
		public:
			char gap0000[0x10];                    // +0x00
			RadiationRegistrationTable RegistrationMap;  // +0x10
		};
	}
}

// Visits the key and value of one registration with the log entry.
struct RadiationRegistrationVisitor
{
	explicit RadiationRegistrationVisitor(const RadiationRegistrationLogEntry& arEntry) : pLogEntry(&arEntry) {}

	const RadiationRegistrationLogEntry* pLogEntry;  // +0x00
};

void BSTScatterTableBase_ForEachImpl_lambda_469a9070(const void* pRegistrationMap, const RadiationRegistrationVisitor& arVisitor);

__forceinline void ForEachRegistration(const void* pRegistrationMap, const RadiationRegistrationLogEntry& arEntry)
{
	BSTScatterTableBase_ForEachImpl_lambda_469a9070(pRegistrationMap, RadiationRegistrationVisitor(arEntry));
}

// A slot still holds a registration while the chain link of its hash bucket is unused.
static bool IsEmpty(const RadiationRegistrationEntry* pCur, const RadiationRegistrationEntry* pEnd)
{
	return pCur < pEnd && pCur->pNext == 0;
}

// Dumps one slot's registrations with the caller's line prefix.
__forceinline void LogRegistrations(const RadiationRegistrationFilter& aFilter, const RadiationRegistrationEntry& arEntry)
{
	GameScript::Internal::RadiationRegistrationList* pList = arEntry.pValue;
	unsigned __int64 uiTarget = arEntry.Key;
	if (pList != 0) {
		const char* pPrefix = "";
		const char* pCustom = aFilter.pIndentedPrefix->pString;
		if (pCustom != 0)
			pPrefix = pCustom;
		ForEachRegistration(&pList->RegistrationMap, RadiationRegistrationLogEntry(pPrefix, uiTarget, aFilter.aObject, aFilter.aScriptName, aFilter.aVM));
	}
}

// Walks every used slot of the table and dumps each registration list with the log line prefix and the
// objects the caller is looking for.
// src: PC_PDB_2019 0x1412f7590
void BSTScatterTableBase_ForEachImpl_lambda_37f4ed17(const RadiationRegistrationTable* pThis, const RadiationRegistrationFilter& aFilter)
{
	RadiationRegistrationEntry* pTable = pThis->pTable;
	RadiationRegistrationEntry* pEnd = 0;
	RadiationRegistrationEntry* pIt = 0;
	RadiationRegistrationEntry* pScanEnd = 0;

	if (pTable != 0) {
		pIt = pThis->pTable;
		pScanEnd = &pThis->pTable[pThis->uiSize];
		while (IsEmpty(pIt, pScanEnd))
			++pIt;
	}
	if (pThis->pTable != 0)
		pEnd = &pThis->pTable[pThis->uiSize];

	while (pIt != pEnd) {
		LogRegistrations(aFilter, *pIt);
		do {
			++pIt;
		} while (pIt < pScanEnd && pIt->pNext == 0);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_37f4ed17

// @f4 0x1412f7680
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4c76fae2 {
extern "C" const char str_empty[];   // ""

namespace GameScript
{
	namespace Internal
	{
		class HitRegistrationList;
	}
}

// One slot of the combat event handler's registration scatter table: the event's hash key, the list of
// registrations for that event, and the chain link that continues the slot's hash bucket.   // src: PDB 1.10.155
struct HitRegistrationEntry
{
	unsigned __int64 Key;                               // +0x00
	GameScript::Internal::HitRegistrationList* pValue;  // +0x08
	HitRegistrationEntry* pNext;                        // +0x10
};

// The scatter table itself; only the size and the slot array are read here.   // src: PDB 1.10.155
struct HitRegistrationTable
{
	char gap00[4];                 // +0x00
	unsigned int uiSize;           // +0x04
	char gap08[0x18];              // +0x08
	HitRegistrationEntry* pTable;  // +0x20
};

// The indentation string the combat log dump passes down (BSStaticStringT<64>); only its character
// pointer is read.   // src: PDB 1.10.155
struct IndentedPrefix
{
	char acBuffer[0x40];   // +0x00
	const char* pString;   // +0x40
};

// What the log dump hands to the registration scan.   // src: PDB 1.10.155
struct HitRegistrationFilter
{
	const IndentedPrefix* pIndentedPrefix;  // +0x00
	void* aObject;                          // +0x08
	void* aScriptName;                      // +0x10
	void* aVM;                              // +0x18
};

// What one registration list is dumped with.   // src: PDB 1.10.155
struct HitRegistrationLogEntry
{
	HitRegistrationLogEntry(const char* p, unsigned __int64 t, void* o, void* n, void* v)
		: apLinePrefix(p), aEventTarget(t), aObjToFind(o), aScriptName(n), aVM(v) {}

	const char* apLinePrefix;       // +0x00
	unsigned __int64 aEventTarget;  // +0x08
	void* aObjToFind;               // +0x10
	void* aScriptName;              // +0x18
	void* aVM;                      // +0x20
};

namespace GameScript
{
	namespace Internal
	{
		// The registrations one combat event carries; the scan hands the map inside to its own scan.
		// src: PDB 1.10.155
		class HitRegistrationList
		{
		public:
			char gap0000[0x10];                    // +0x00
			HitRegistrationTable RegistrationMap;  // +0x10
		};
	}
}

void BSTScatterTableBase_ForEachImpl_lambda_0468405c(const void* pRegistrationMap, const HitRegistrationLogEntry& aLogEntry);

// A slot still holds a registration while the chain link of its hash bucket is unused.
static bool IsEmpty(const HitRegistrationEntry* pCur, const HitRegistrationEntry* pEnd)
{
	return pCur < pEnd && pCur->pNext == 0;
}

// Dumps one slot's registrations with the caller's line prefix.
__forceinline void LogRegistrations(const HitRegistrationFilter& aFilter, const HitRegistrationEntry& arEntry)
{
	GameScript::Internal::HitRegistrationList* pList = arEntry.pValue;
	unsigned __int64 uiTarget = arEntry.Key;
	if (pList != 0) {
		const char* pPrefix = "";
		const char* pCustom = aFilter.pIndentedPrefix->pString;
		if (pCustom != 0)
			pPrefix = pCustom;
		BSTScatterTableBase_ForEachImpl_lambda_0468405c(&pList->RegistrationMap, HitRegistrationLogEntry(pPrefix, uiTarget, aFilter.aObject, aFilter.aScriptName, aFilter.aVM));
	}
}

// Walks every used slot of the table and dumps each registration list with the log line prefix and the
// objects the caller is looking for.
// src: PC_PDB_2019 0x1412f7680
void BSTScatterTableBase_ForEachImpl_lambda_4c76fae2(const HitRegistrationTable* pThis, const HitRegistrationFilter& aFilter)
{
	HitRegistrationEntry* pTable = pThis->pTable;
	HitRegistrationEntry* pEnd = 0;
	HitRegistrationEntry* pIt = 0;
	HitRegistrationEntry* pScanEnd = 0;

	if (pTable != 0) {
		pIt = pThis->pTable;
		pScanEnd = &pThis->pTable[pThis->uiSize];
		while (IsEmpty(pIt, pScanEnd))
			++pIt;
	}
	if (pThis->pTable != 0)
		pEnd = &pThis->pTable[pThis->uiSize];

	while (pIt != pEnd) {
		LogRegistrations(aFilter, *pIt);
		do {
			++pIt;
		} while (pIt < pScanEnd && pIt->pNext == 0);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_4c76fae2

// @f4 0x1412f7760
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_61b0de2b {
struct BSTScatterTableDefaultKVStorage;
struct BSTSmartPointerIntrusiveRefCount;
template <class T> struct BSTScatterTableDefaultHashPolicy;
template <class E> struct BSTScatterTableHeapAllocator;
template <class K, class V, class S> struct BSTScatterTableEntry;
template <class K, class V, class S, class H, class A, unsigned int N> struct BSTScatterTableTraits;

template <class T, class RefCount>
class BSTSmartPointer
{
public:
    T* pObject;
};

template <class K, class V>
struct BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage>
{
    K key;                          // 00
    V value;                        // 08
    BSTScatterTableEntry* pNext;    // 10
};

template <class E>
inline bool IsEmptySlot(E* apCur, E* apEnd)
{
    return apCur < apEnd && !apCur->pNext;
}

template <class Traits> class BSTScatterTableBase;

template <class K, class V, class H, class A, unsigned int N>
class BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, H, A, N> >
{
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;

    class const_iterator
    {
    public:
        const_iterator() {}
        const_iterator(Entry* apCur, Entry* apEnd) : pCur(apCur), pEnd(apEnd)
        {
            while (pCur < pEnd && !pCur->pNext)
                ++pCur;
        }
        const_iterator& operator++()
        {
            do
                ++pCur;
            while (pCur < pEnd && !pCur->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& aRhs) const { return pCur != aRhs.pCur; }
        Entry& operator*() const { return *pCur; }
        Entry* operator->() const { return pCur; }

        Entry* pCur;
        Entry* pEnd;
    };

    const_iterator begin() const
    {
        const_iterator kIt;
        kIt.pCur = 0;
        kIt.pEnd = 0;
        if (pTable)
        {
            kIt.pEnd = pTable + uiCapacity;
            kIt.pCur = pTable;
            while (IsEmptySlot(kIt.pCur, kIt.pEnd))
                ++kIt.pCur;
        }
        return kIt;
    }
    const_iterator end() const
    {
        const_iterator kEnd;
        kEnd.pCur = pTable ? pTable + uiCapacity : 0;
        kEnd.pEnd = kEnd.pCur;
        return kEnd;
    }

    template <class F> void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        for (; it != itEnd; ++it)
            aFunctor(*it);
    }

    unsigned int uiPad00;           // 00
    unsigned int uiCapacity;        // 04
    unsigned int uiFree;            // 08
    unsigned int uiLastFree;        // 0c
    Entry* pSentinel;               // 10
    void* pAllocatorPad;            // 18
    Entry* pTable;                  // 20
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T* begin() { return !size ? 0 : static_cast<T*>(data); }
    T* end() { return !size ? 0 : static_cast<T*>(data) + size; }
};

namespace GameScript
{
    namespace Internal
    {
        struct HandleRegistration
        {
            unsigned __int64 uiHandle;  // 00
            void* pObject;              // 08
        };

        class MagicEffectApplyRegistration
        {
        public:
            unsigned int uiRefCount;                    // 00
            BSTArray<HandleRegistration> kRegistrations;  // 08
        };

        class MagicEffectApplyRegistrationList
        {
        public:
            typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,
                BSTSmartPointer<MagicEffectApplyRegistration, BSTSmartPointerIntrusiveRefCount>,
                BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>,
                BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,
                    BSTSmartPointer<MagicEffectApplyRegistration, BSTSmartPointerIntrusiveRefCount>,
                    BSTScatterTableDefaultKVStorage> >, 8> > Table;

            unsigned int uiRefCount;    // 00
            unsigned int uiPad04;       // 04
            void* pOwner;               // 08
            Table kTable;               // 10
        };
    }
}

typedef BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,
    BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>,
    BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned __int64>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,
        BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultKVStorage> >, 8> > ListTable;

struct ReplaceInRegistrationFunctor
{
    void operator()(const GameScript::Internal::MagicEffectApplyRegistrationList::Table::Entry& arEntry) const
    {
        GameScript::Internal::MagicEffectApplyRegistration* pReg = arEntry.value.pObject;
        if (pReg)
        {
            struct { GameScript::Internal::HandleRegistration* p; } c;
            c.p = pReg->kRegistrations.begin();
            auto* pEndReg = pReg->kRegistrations.end();
            for (; c.p != pEndReg; ++c.p)
            {
                if (c.p->uiHandle == uiOldHandle)
                    c.p->uiHandle = uiNewHandle;
            }
        }
    }

    unsigned __int64 uiOldHandle;
    unsigned __int64 uiNewHandle;
};

struct ReplaceHandleFunctor
{
    __forceinline void operator()(const ListTable::Entry& arEntry) const
    {
        GameScript::Internal::MagicEffectApplyRegistrationList* pList = arEntry.value.pObject;
        if (pList)
        {
            ReplaceInRegistrationFunctor kInner = { uiOldHandle, uiNewHandle };
            pList->kTable.ForEachImpl(kInner);
        }
    }

    unsigned __int64 uiOldHandle;
    unsigned __int64 uiNewHandle;
};

// src: PC_PDB_2019 0x1412f7760
// BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<<lambda_61b0de2b82dc69ace322b5b102a9a3a1> >
// void BSTScatterTableBase<BSTScatterTableTraits<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned __int64>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned __int64,BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>,BSTScatterTableDefaultKVStorage> >,8> >::ForEachImpl<<lambda_61b0de2b82dc69ace322b5b102a9a3a1> >(<lambda_61b0de2b82dc69ace322b5b102a9a3a1> const& aFunctor) const
void BSTScatterTableBase_ForEachImpl_lambda_61b0de2b(const ListTable& arTable, const ReplaceHandleFunctor& aFunctor)
{
    ListTable::const_iterator it = arTable.begin();
    ListTable::const_iterator itEnd = arTable.end();
    for (; it != itEnd; ++it)
        aFunctor(*it);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_61b0de2b

// @f4 0x1412f78c0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f48773a {
int BGSGameScriptCombatEventHandler_lambda_8f48773a_operator_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_lambda_8f48773a(Table* table, void* context)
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
        result = BGSGameScriptCombatEventHandler_lambda_8f48773a_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_8f48773a

// @f4 0x1412f7960
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a7731ee0 {
namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

namespace BSScript
{
    class Object;
}

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class TKey, class TValue>
struct BSTScatterTableDefaultKVStorage;

template <class TKey>
struct BSTScatterTableDefaultHashPolicy;

template <class TKey, class TValue, template <class, class> class TStorage>
struct BSTScatterTableEntry
{
    TKey first;
    TValue second;
    BSTScatterTableEntry* pNext;
};

template <class TEntry>
struct BSTScatterTableHeapAllocator;

template <
    class TKey,
    class TValue,
    template <class, class> class TStorage,
    class THashPolicy,
    class TAllocator,
    unsigned int uiMinSize>
struct BSTScatterTableTraits;

template <class TTraits>
class BSTScatterTableBase;

template <
    class TKey,
    class TValue,
    template <class, class> class TStorage,
    class THashPolicy,
    class TAllocator,
    unsigned int uiMinSize>
class BSTScatterTableBase<BSTScatterTableTraits<TKey, TValue, TStorage, THashPolicy, TAllocator, uiMinSize> >
{
public:
    typedef BSTScatterTableEntry<TKey, TValue, TStorage> Entry;

    struct ConstIterator
    {
        const Entry* pEntry;
        const Entry* pEnd;

        ConstIterator() : pEntry(nullptr), pEnd(nullptr) {}
        ConstIterator(const Entry* apEntry, const Entry* apEnd) : pEntry(apEntry), pEnd(apEnd) {}

        bool Done() const
        {
            return pEntry >= pEnd || pEntry->pNext != nullptr;
        }

        void Seek()
        {
            while (!Done())
                ++pEntry;
        }

        ConstIterator& operator++()
        {
            do
                ++pEntry;
            while (pEntry < pEnd && pEntry->pNext == nullptr);
            return *this;
        }

        bool operator!=(const ConstIterator& arRhs) const { return pEntry != arRhs.pEntry; }
        const Entry& operator*() const { return *pEntry; }
        const Entry* operator->() const { return pEntry; }
    };

    ConstIterator begin() const
    {
        ConstIterator it;
        const Entry* pEntries = pTable;
        if (pEntries != nullptr)
        {
            it.pEnd = pEntries + uiSize;
            it.pEntry = pEntries;
            it.Seek();
        }
        return it;
    }

    ConstIterator end() const
    {
        const Entry* pEntries = pTable;
        if (pEntries != nullptr)
        {
            const Entry* pStop = pEntries + uiSize;
            return ConstIterator(pStop, pStop);
        }
        return ConstIterator();
    }

    // Q14: __forceinline ensures nested inner-table traversal inlines into the outer instantiation.
    template <class TFunctor>
    __forceinline void ForEachImpl(const TFunctor& aFunctor) const
    {
        ConstIterator it = begin();
        ConstIterator itEnd = end();
        BSContainer::ForEachResult eRes = BSContainer::kContinue;
        for (; it != itEnd && eRes == BSContainer::kContinue; ++it)
        {
            eRes = aFunctor(it->first, it->second);
        }
    }

    unsigned int uiPad00;       // 00
    unsigned int uiSize;        // 04
    unsigned int uiFreeCount;   // 08
    unsigned int uiFreeOffset;  // 0C
    Entry* pSentinel;           // 10
    unsigned __int64 unk18;     // 18
    Entry* pTable;              // 20
};

template <class T>
class BSTArrayIterator
{
public:
    explicit BSTArrayIterator(T* apCur) : pCur(apCur) {}
    T& operator*() const { return *pCur; }
    T* operator->() const { return pCur; }
    BSTArrayIterator& operator++() { ++pCur; return *this; }
    bool operator!=(const BSTArrayIterator& arOther) const { return pCur != arOther.pCur; }
    T* pCur;
};

namespace GameScript
{
    // A single hit-event filter entry whose cause handle is updated on handle remap.
    struct HitFilter
    {
        unsigned __int64 hCauseHandle;    // 00
        unsigned int uiSourceFormID;      // 08
        unsigned int uiProjectileFormID;  // 0C
        unsigned int ePowerHit;           // 10
        unsigned int eSneakHit;           // 14
        unsigned int eBashHit;            // 18
        unsigned int eBlockHit;           // 1C
        bool bMatchFilter;                // 20
    };

    template <class T>
    static BSTArrayIterator<T> ArrayBegin(BSTArray<T, BSTArrayHeapAllocator>& arArray)
    {
        return BSTArrayIterator<T>(arArray.size == 0 ? nullptr : static_cast<T*>(arArray.data));
    }

    template <class T>
    static BSTArrayIterator<T> ArrayEnd(BSTArray<T, BSTArrayHeapAllocator>& arArray)
    {
        return BSTArrayIterator<T>(arArray.size == 0 ? nullptr : static_cast<T*>(arArray.data) + arArray.size);
    }

    template <class T, class TFunc>
    static BSContainer::ForEachResult ForEachArray(BSTArray<T, BSTArrayHeapAllocator>& arArray, const TFunc& arFunc)
    {
        BSContainer::ForEachResult eRes = BSContainer::kContinue;
        BSTArrayIterator<T> it = ArrayBegin(arArray);
        BSTArrayIterator<T> itEnd = ArrayEnd(arArray);
        for (; it != itEnd && eRes == BSContainer::kContinue; ++it)
        {
            eRes = arFunc(*it);
        }
        return eRes;
    }

    // Ref-counted collection of hit filters registered for one script object.
    struct HitFilterSet : public BSIntrusiveRefCounted
    {
        unsigned int uiPad04;                                 // 04
        BSTArray<HitFilter, BSTArrayHeapAllocator> Filters;   // 08
    };

    typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
    typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

    typedef BSTScatterTableBase<
        BSTScatterTableTraits<
            ObjectPtr,
            HitFilterSetPtr,
            BSTScatterTableDefaultKVStorage,
            BSTScatterTableDefaultHashPolicy<ObjectPtr>,
            BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, HitFilterSetPtr, BSTScatterTableDefaultKVStorage> >,
            8> > HitFilterTable;

    namespace Internal
    {
        // Per-target hit-event registrations mapped by script object.
        class HitRegistrationList : public BSIntrusiveRefCounted
        {
        public:
            unsigned int uiPad04;           // 04
            unsigned __int64 unk08;         // 08
            HitFilterTable RegistrationMap; // 10
        };
    }
}

// Functor passed by GameScript::HandleChangedMap to remap cause handles in every HitRegistrationList.
struct lambda_a7731ee06a55f93feffb04055243a4af
{
    unsigned __int64 aOldHandle;
    unsigned __int64 aNewHandle;

    // Q14: __forceinline ensures the functor body inlines into the outer ForEachImpl.
    __forceinline BSContainer::ForEachResult operator()(
        const unsigned __int64&,
        const BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>& arList) const
    {
        GameScript::Internal::HitRegistrationList* pList = arList.pPtr;
        if (pList != nullptr)
        {
            unsigned __int64 oldHandle = aOldHandle;
            unsigned __int64 newHandle = aNewHandle;
            pList->RegistrationMap.ForEachImpl([oldHandle, newHandle](
                const GameScript::ObjectPtr&,
                const GameScript::HitFilterSetPtr& arSet) -> BSContainer::ForEachResult
            {
                GameScript::HitFilterSet* pSet = arSet.pPtr;
                if (pSet != nullptr)
                {
                    GameScript::ForEachArray(pSet->Filters, [oldHandle, newHandle](GameScript::HitFilter& arFilter) -> BSContainer::ForEachResult
                    {
                        if (arFilter.hCauseHandle == oldHandle)
                            arFilter.hCauseHandle = newHandle;
                        return BSContainer::kContinue;
                    });
                }
                return BSContainer::kContinue;
            });
        }
        return BSContainer::kContinue;
    }
};

typedef BSTScatterTableBase<
    BSTScatterTableTraits<
        unsigned __int64,
        BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>,
        BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<unsigned __int64>,
        BSTScatterTableHeapAllocator<
            BSTScatterTableEntry<
                unsigned __int64,
                BSTSmartPointer<GameScript::Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount>,
                BSTScatterTableDefaultKVStorage> >,
        8> > HitRegistrationTableBase;

// src: PC_PDB_2019 0x1412f7960
template void HitRegistrationTableBase::ForEachImpl<lambda_a7731ee06a55f93feffb04055243a4af>(
    const lambda_a7731ee06a55f93feffb04055243a4af& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a7731ee0

// @f4 0x1412f7ad0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_afa2e970 {
int BGSGameScriptCombatEventHandler_lambda_afa2e970_operator_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_lambda_afa2e970(Table* table, void* context)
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
        result = BGSGameScriptCombatEventHandler_lambda_afa2e970_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_afa2e970

// @f4 0x1412f7b70
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}

namespace BSScript {
class Object;
}

typedef struct {
} BSTSmartPointerIntrusiveRefCount;

template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};

typedef struct {
    long refCount;
} BSIntrusiveRefCounted;

typedef struct {
    void* target;
    unsigned char _pad[0x20];
} HitFilter;

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T* ptr;
        iterator(T* p) : ptr(p) {}
        bool operator!=(const iterator& rhs) const { return ptr != rhs.ptr; }
        iterator& operator++() { ++ptr; return *this; }
        T* operator->() const { return ptr; }
        T& operator*() const { return *ptr; }
    };

    bool empty() const { return size == 0; }
    iterator begin() { return iterator(empty() ? 0 : (T*)data); }
    iterator end() { return iterator(empty() ? 0 : (T*)data + size); }
};

namespace GameScript {
namespace {
struct HitFilterSet : public BSIntrusiveRefCounted {
    BSTArray<HitFilter> filters;
};
}
}

typedef struct {
} BSTScatterTableDefaultKVStorage;

template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};

template <class K, class V, class S>
struct BSTScatterTableEntry {
    K key;
    V value;
    BSTScatterTableEntry* next;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits {
    typedef BSTScatterTableEntry<K, V, S> EntryType;
};

typedef struct {
    void* oldPtr;
    void* newPtr;

    BSContainer::ForEachResult operator()(
        const BSTSmartPointer<BSScript::Object>&,
        const BSTSmartPointer<GameScript::HitFilterSet>& val) const
    {
        if (val.ptr) {
            void* o = oldPtr;
            void* n = newPtr;
            BSTArray<HitFilter>& arr = val.ptr->filters;
            BSTArray<HitFilter>::iterator it = arr.begin();
            BSTArray<HitFilter>::iterator itEnd = arr.end();
            for (; it != itEnd; ++it) {
                if (it->target == o) {
                    it->target = n;
                }
            }
        }
        return BSContainer::kContinue;
    }
} HitFilterReplaceFunctor;

template <class Traits>
class BSTScatterTableBase {
public:
    typedef typename Traits::EntryType Entry;
    unsigned char _pad0[4];
    unsigned int uiSize;
    unsigned char _pad1[0x18];
    Entry* pTable;

    template <class F>
    void ForEachImpl(const F& aFunctor) const {
        Entry* p = 0;
        Entry* end1 = 0;
        if (pTable) {
            end1 = pTable + uiSize;
            p = pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = pTable ? pTable + uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (p != end2) {
            do {
                if (result != BSContainer::kContinue) break;
                result = aFunctor(p->key, p->value);
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
    }
};

typedef BSTScatterTableTraits<
    BSTSmartPointer<BSScript::Object>,
    BSTSmartPointer<GameScript::HitFilterSet>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> HitFilterTableTraits;

// src: PC_PDB_2019 0x1412f7b70
template void BSTScatterTableBase<HitFilterTableTraits>::ForEachImpl<HitFilterReplaceFunctor>(
    const HitFilterReplaceFunctor& aFunctor) const;
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d

// @f4 0x1412f7c40
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1d3288ab {
int BGSGameScriptCombatEventHandler_lambda_3cfc4638_operator_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_lambda_1d3288ab(Table* table, void* context)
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
        result = BGSGameScriptCombatEventHandler_lambda_3cfc4638_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_1d3288ab

// @f4 0x1412f7ce0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_34c6faf9 {
// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        explicit iterator(T* apItem) : pItem(apItem) {}
        bool operator!=(const iterator& arRhs) const { return pItem != arRhs.pItem; }
        iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        T& operator*() const { return *pItem; }

        T* pItem;
    };

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

namespace GameScript
{
    // A handle swap in a filter set: the old object and its replacement.
    struct FilterEntry
    {
        void* pObject;
        void* pData;
    };

    // A shared set of filters (intrusive count first).
    struct FilterSet
    {
        uint32_t uiRefCount;
        BSTArray<FilterEntry> Filters;   // 0x08
    };

    // src: reasoned (a scatter table entry: key, value, next)
    struct FilterTableEntry
    {
        void* pKey;                 // 0x00
        FilterSet* pValue;          // 0x08
        FilterTableEntry* pNext;    // 0x10
    };

    // Replaces an object in every filter of a set.
    struct FilterReplaceFunctor
    {
        void operator()(FilterTableEntry& arEntry) const
        {
            if (FilterSet* pSet = arEntry.pValue)
            {
                void* const pOld = pOldObject;
                void* const pNew = pNewObject;
                for (BSTArray<FilterEntry>::iterator it = pSet->Filters.begin(), itEnd = pSet->Filters.end(); it != itEnd; ++it)
                {
                    if ((*it).pObject == pOld)
                        (*it).pObject = pNew;
                }
            }
        }

        void* pOldObject;
        void* pNewObject;
    };

    // src: reasoned (a scatter table: capacity at 0x04, entries at 0x20)
    class FilterTable
    {
    public:
        class iterator
        {
        public:
            iterator() : pEntry(0), pEnd(0) {}
            void SkipEmpty()
            {
                while (!IsValid())
                    ++pEntry;
            }
            bool IsValid() const { return pEntry >= pEnd || pEntry->pNext; }
            bool operator!=(const iterator& arRhs) const { return pEntry != arRhs.pEntry; }
            iterator& operator++()
            {
                ++pEntry;
                while (!IsValid())
                    ++pEntry;
                return *this;
            }
            FilterTableEntry& operator*() const { return *pEntry; }

            FilterTableEntry* pEntry;
            FilterTableEntry* pEnd;
        };

        iterator begin() const
        {
            iterator it;
            if (pEntries)
            {
                it.pEnd = pEntries + uiCapacity;
                it.pEntry = pEntries;
                it.SkipEmpty();
            }
            return it;
        }
        iterator end() const
        {
            iterator it;
            it.pEntry = pEntries ? pEntries + uiCapacity : 0;
            return it;
        }

        void BSTScatterTableBase_ForEachImpl_lambda_34c6faf9(const FilterReplaceFunctor& arFunctor) const;

        uint32_t uiPad00;
        uint32_t uiCapacity;               // 0x04
        char cTableData[0x18];
        FilterTableEntry* pEntries;        // 0x20
    };

    // src: reasoned
    void FilterTable::BSTScatterTableBase_ForEachImpl_lambda_34c6faf9(const FilterReplaceFunctor& arFunctor) const
    {
        for (iterator it = begin(), itEnd = end(); it != itEnd; ++it)
            arFunctor(*it);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_34c6faf9

// @f4 0x1412f7db0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3cfc4638 {
int BGSGameScriptCombatEventHandler_lambda_1d3288ab_operator_call(void* context, void* key, void* value);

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
void BSTScatterTableBase_ForEachImpl_lambda_3cfc4638(Table* table, void* context)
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
        result = BGSGameScriptCombatEventHandler_lambda_1d3288ab_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3cfc4638

// @f4 0x1412f7e50
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e7abf569 {
namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
namespace BSScript { class Object; }
typedef struct {} BSTSmartPointerIntrusiveRefCount;
template <class T, class R = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* ptr;
    T* get() const { return ptr; }
    T* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
typedef struct { long refCount; } BSIntrusiveRefCounted;
namespace GameScript { namespace {
struct HitFilterSet : public BSIntrusiveRefCounted { void* filters; };
}}
typedef struct {} BSTScatterTableDefaultKVStorage;
template <class T> struct BSTScatterTableDefaultHashPolicy {};
template <class T> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S>
struct BSTScatterTableEntry { K key; V value; BSTScatterTableEntry* next; };

extern "C" {
    extern char str_hit[];
    extern void* const BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable[];
    uint64_t BSScript_Object_GetHandle(void* obj);
    uint32_t BSFixedString_QLength(void* str);
    bool BSScript_IsTypeOrParentType(void* name, void* obj);
    void BSScript_ICachedErrorMessage_ctor(void* msg);
    void BSScript_ICachedErrorMessage_dtor(void* msg);
    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* reporter, void* msg, uint32_t severity);
    void BSFixedString_ctor(void* str);
    void BSFixedString_dtor(void* str);
}

struct BSFixedStringLocal { void* data; };
struct ErrorLoggerLocal { uint8_t pad[0x190]; void* reporter; };
struct MessageLocal { void* vtable; void* captures; };
struct __declspec(align(16)) CombineLocal {
    void* strData;
    void* f00;
    void* global;
    void* f08;
    void* entry;
    void* logger;
};
typedef void* (FnGetReporter)(void*);

struct FunctorLocal {
    void* f00;
    void* f08;
    uint64_t handle;
    BSFixedStringLocal* name;
    ErrorLoggerLocal* logger;
};

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,S> EntryType; };

typedef BSTScatterTableTraits<
    BSTSmartPointer<BSScript::Object>,
    BSTSmartPointer<GameScript::HitFilterSet>,
    BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<BSTSmartPointer<BSScript::Object> >,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage> >,
    8> TableTraits;

// src: PC_PDB_2019 0x1412f7e50
struct TableLocal {
    unsigned char _pad0[4];
    unsigned int uiSize;
    unsigned char _pad1[0x18];
    BSTScatterTableEntry<
        BSTSmartPointer<BSScript::Object>,
        BSTSmartPointer<GameScript::HitFilterSet>,
        BSTScatterTableDefaultKVStorage>* pTable;
};

void BSTScatterTableBase_ForEachImpl_lambda_e7abf569(TableLocal const* tbl, FunctorLocal const& aFunctor)
{
        typedef BSTScatterTableEntry<
            BSTSmartPointer<BSScript::Object>,
            BSTSmartPointer<GameScript::HitFilterSet>,
            BSTScatterTableDefaultKVStorage> Entry;
        Entry* p = 0;
        Entry* end1 = 0;
        if (tbl->pTable) {
            end1 = tbl->pTable + tbl->uiSize;
            p = tbl->pTable;
            bool done = false;
            do {
                if (p >= end1) { done = true; break; }
                if (p->next != 0) { done = true; break; }
                p += 1;
            } while (!done);
        }
        Entry* end2 = tbl->pTable ? tbl->pTable + tbl->uiSize : 0;
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (p != end2) {
            do {
                if (result != BSContainer::kContinue) break;
                if (p->key.ptr != 0 && BSScript_Object_GetHandle(p->key.ptr) == aFunctor.handle) {
                    if (BSFixedString_QLength(aFunctor.name) == 0 || BSScript_IsTypeOrParentType(aFunctor.name, p->key.ptr)) {
                        CombineLocal blk;
                        blk.global = str_hit;
                        blk.f00 = aFunctor.f00;
                        blk.entry = p;
                        blk.f08 = aFunctor.f08;
                        void* loggerObj = aFunctor.logger;
                        FnGetReporter** vt = *(FnGetReporter***)loggerObj;
                        void** pLogger = &blk.logger;
                        *pLogger = loggerObj;
                        void* reporter = vt[0x190 / 8](loggerObj);
                        MessageLocal msg;
                        BSScript_ICachedErrorMessage_ctor(&msg);
                        msg.vtable = (void*)BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;
                        msg.captures = &blk.f00;
                        BSFixedString_ctor((BSFixedStringLocal*)&blk.strData);
                        BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(reporter, &msg, 0);
                        BSFixedString_dtor((BSFixedStringLocal*)&blk.strData);
                        BSScript_ICachedErrorMessage_dtor(&msg);
                    }
                }
                result = BSContainer::kContinue;
                do { p += 1; } while (p < end1 && p->next == 0);
            } while (p != end2);
        }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_e7abf569

// @f4 0x1412f7fd0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3667a701 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BGSGameScriptCombatEventHandler_lambda_3667a701_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_lambda_3667a701(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BGSGameScriptCombatEventHandler_lambda_3667a701_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_3667a701

// @f4 0x1412f8070
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_469a9070 {
namespace BSScript {
    class Object {
    public:
        uint64_t GetHandle() const;
    };

    class ErrorLogger;
}

extern "C" {
    uint32_t BSFixedString_QLength(const BSFixedString* str);
    bool BSScript_IsTypeOrParentType(const BSFixedString* typeName, BSScript::Object* object);
    void BSScript_ICachedErrorMessage_ctor(void* message);
    void BSScript_ICachedErrorMessage_dtor(void* message);
    void BSFixedString_ctor(BSFixedString* str);
    void BSFixedString_dtor(BSFixedString* str);
    void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(BSScript::ErrorLogger* logger, const void* message, uint32_t severity);
}

extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable[];
extern const char str_radiation[];

namespace BSScript {
    class ErrorLogger {
    public:
        template <class T>
        void LogCachedError(const T& aFunctor)
        {
            struct CachedMessage {
                void** pVtable;
                const T* pFunctor;
                BSFixedString sCachedText;

                CachedMessage(const T* apFunctor)
                {
                    BSScript_ICachedErrorMessage_ctor(this);
                    pVtable = BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;
                    pFunctor = apFunctor;
                    BSFixedString_ctor(&sCachedText);
                }

                ~CachedMessage()
                {
                    BSFixedString_dtor(&sCachedText);
                    BSScript_ICachedErrorMessage_dtor(this);
                }
            } message(&aFunctor);

            BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(this, &message, 0);
        }
    };
}

struct LoggerHolder {
    virtual void vf00() = 0; virtual void vf01() = 0; virtual void vf02() = 0; virtual void vf03() = 0;
    virtual void vf04() = 0; virtual void vf05() = 0; virtual void vf06() = 0; virtual void vf07() = 0;
    virtual void vf08() = 0; virtual void vf09() = 0; virtual void vf0a() = 0; virtual void vf0b() = 0;
    virtual void vf0c() = 0; virtual void vf0d() = 0; virtual void vf0e() = 0; virtual void vf0f() = 0;
    virtual void vf10() = 0; virtual void vf11() = 0; virtual void vf12() = 0; virtual void vf13() = 0;
    virtual void vf14() = 0; virtual void vf15() = 0; virtual void vf16() = 0; virtual void vf17() = 0;
    virtual void vf18() = 0; virtual void vf19() = 0; virtual void vf1a() = 0; virtual void vf1b() = 0;
    virtual void vf1c() = 0; virtual void vf1d() = 0; virtual void vf1e() = 0; virtual void vf1f() = 0;
    virtual void vf20() = 0; virtual void vf21() = 0; virtual void vf22() = 0; virtual void vf23() = 0;
    virtual void vf24() = 0; virtual void vf25() = 0; virtual void vf26() = 0; virtual void vf27() = 0;
    virtual void vf28() = 0; virtual void vf29() = 0; virtual void vf2a() = 0; virtual void vf2b() = 0;
    virtual void vf2c() = 0; virtual void vf2d() = 0; virtual void vf2e() = 0; virtual void vf2f() = 0;
    virtual void vf30() = 0; virtual void vf31() = 0;
    virtual BSScript::ErrorLogger* GetErrorLogger() = 0;
};

struct ScatterEntry {
    BSScript::Object* pObject;
    ScatterEntry* pNext;
};

struct LambdaContext {
    void* pArg00;
    void* pArg08;
    uint64_t hHandle;
    const BSFixedString* pTypeName;
    LoggerHolder* pLoggerHolder;
};

struct ConstShimFunctor {
    const LambdaContext* pContext;
};

struct ScatterIterator {
    ScatterEntry* pCur;
    ScatterEntry* pEnd;

    ScatterIterator() : pCur(0), pEnd(0) {}

    void Start(ScatterEntry* first, ScatterEntry* last)
    {
        pCur = first;
        pEnd = last;
        while (pCur < pEnd ? pCur->pNext == 0 : false)
            ++pCur;
    }

    void Advance()
    {
        do {
            ++pCur;
        } while (pCur < pEnd && !pCur->pNext);
    }
};

struct ScatterTable {
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    ScatterEntry* pTable;

    void BSTScatterTableBase_ForEachImpl_lambda_469a9070(const ConstShimFunctor& aFunctor) const;
};

void ScatterTable::BSTScatterTableBase_ForEachImpl_lambda_469a9070(const ConstShimFunctor& aFunctor) const
{
    ScatterIterator it;
    if (pTable)
        it.Start(pTable, pTable + uiCapacity);

    ScatterEntry* endPtr = pTable ? pTable + uiCapacity : 0;
    for (; it.pCur != endPtr; it.Advance())
    {
        BSScript::Object* pObject = it.pCur->pObject;
        const LambdaContext* pCtx = aFunctor.pContext;
        if (pObject && pObject->GetHandle() == pCtx->hHandle)
        {
            if (BSFixedString_QLength(pCtx->pTypeName) == 0 || BSScript_IsTypeOrParentType(pCtx->pTypeName, it.pCur->pObject))
            {
                void* pArg00 = pCtx->pArg00;
                const char* pEventName = str_radiation;
                void* pArg08 = pCtx->pArg08;
                const ScatterEntry* pEntry = it.pCur;
                LoggerHolder* pHolder = pCtx->pLoggerHolder;
                pHolder->GetErrorLogger()->LogCachedError(
                    [pArg00, pEventName, pArg08, pEntry, pHolder]() {});
            }
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_469a9070

// @f4 0x1412f81f0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_60f920ac {
namespace BSScript {
class Object;
class IVMSaveLoadInterface {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual uint64_t GetObjectID(const Object*);
};
}

namespace BSStorageDefs {
enum ErrorCode { Success, InsufficientSpace };
}

struct WriteBuffer {
    size_t capacity;
    unsigned char* start;
    unsigned char* cursor;

    size_t Used() const { return cursor - start; }
    size_t Available() const { return capacity - Used(); }
};

class BSStorage {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual BSStorageDefs::ErrorCode Write(size_t size, const unsigned char* data);
    uintptr_t unknown08;
    WriteBuffer* buffer;
    bool buffered;

    BSStorageDefs::ErrorCode Flush() {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Used()) {
            buffered = false;
            error = Write(buffer->Used(), buffer->start);
            buffered = true;
            buffer->cursor = buffer->start;
        }
        return error;
    }

    BSStorageDefs::ErrorCode Reserve(size_t size) {
        BSStorageDefs::ErrorCode error = BSStorageDefs::Success;
        if (buffer->Available() < size) {
            error = Flush();
            if (error == BSStorageDefs::Success && buffer->Available() < size)
                error = BSStorageDefs::InsufficientSpace;
        }
        return error;
    }

    BSStorageDefs::ErrorCode WriteID(const uint64_t& id) {
        BSStorageDefs::ErrorCode error;
        if (buffered && buffer) {
            error = Reserve(sizeof(id));
            if (error == BSStorageDefs::Success) {
                WriteBuffer& destination = *buffer;
                memcpy(destination.cursor, &id, sizeof(id));
                destination.cursor += sizeof(id);
            }
        } else {
            error = Write(sizeof(id), reinterpret_cast<const unsigned char*>(&id));
        }
        return error;
    }
};

struct SaveObject {
    BSStorage& storage;
    BSScript::IVMSaveLoadInterface& ids;
};

template<class T> class BSTSmartPointerIntrusiveRefCount;
template<class T, template<class> class Policy> struct BSTSmartPointer { T* ptr; };
template<class T> class BSTScatterTableDefaultHashPolicy;
template<class T> class BSTScatterTableHeapAllocator;
template<class K, class V> class BSTSetKeyValuePolicy;
template<class K, class V, template<class,class> class Policy>
struct BSTScatterTableEntry {
    V value;
    BSTScatterTableEntry* next;
};
template<class K, class V, template<class,class> class Policy, class Hash, class Alloc, unsigned MinSize>
struct BSTScatterTableTraits { typedef BSTScatterTableEntry<K,V,Policy> Entry; };

template<class K, template<class> class Hash, template<class> class Alloc> class BSTSetTraits;
template<class Traits> struct BSTSetBase {
    template<class F> struct SetForEachConstShimFunctor { const F& callback; };
};

template<class Traits> class BSTScatterTableBase {
    typedef typename Traits::Entry Entry;
    uint32_t unknown00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    const Entry* sentinel;
    uintptr_t unknown18;
    Entry* pTable;
public:
    template<class F> void ForEachImpl(const F& aFunctor) const;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy> ObjectEntry;
typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTSetKeyValuePolicy,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>, BSTScatterTableHeapAllocator<ObjectEntry>, 8> TableTraits;
typedef BSTSetTraits<ObjectPtr, BSTScatterTableDefaultHashPolicy, BSTScatterTableHeapAllocator> SetTraits;
typedef BSTSetBase<SetTraits>::SetForEachConstShimFunctor<SaveObject> SaveFunctor;

// src: PC_PDB_2019 0x1412f81f0
template<> template<>
void BSTScatterTableBase<TableTraits>::ForEachImpl(const SaveFunctor& aFunctor) const
{
    Entry* current = 0;
    Entry* limit = 0;
    if (pTable) {
        current = pTable;
        limit = pTable + capacity;
        while (current < limit ? !current->next : false)
            ++current;
    }
    Entry* end = pTable ? pTable + capacity : 0;
    enum Visit { Stop, Continue };
    Visit visit = Continue;
    while (current != end && visit == Continue) {
        const SaveObject& save = aFunctor.callback;
        BSStorageDefs::ErrorCode error = save.storage.WriteID(save.ids.GetObjectID(current->value.ptr));
        visit = error == BSStorageDefs::Success ? Continue : Stop;
        do {
            ++current;
        } while (current < limit && !current->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_60f920ac

// @f4 0x1412f8370
namespace ns_GameScript_ForceReleaseObjectMap_HitRegistrationList {
void BSTScatterTableBase_ConditionalRemoveImpl_lambda_0435c71e(char*, uint64_t*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void GameScript_ForceReleaseObjectMap_HitRegistrationList(uint64_t p0, char* p1)
{
    uint64_t l30;
    l30 = p0;
    BSTScatterTableBase_ConditionalRemoveImpl_lambda_0435c71e((p1 + 0x8), &l30);
}
}   // namespace ns_GameScript_ForceReleaseObjectMap_HitRegistrationList

// @f4 0x1412f8390
namespace ns_GameScript_ForceReleaseObjectMap_MagicEffectApplyRegistrationList {
extern "C" {
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_f8aa3e0c(void* param_rcx, void* param_rdx);
}

void GameScript_ForceReleaseObjectMap_MagicEffectApplyRegistrationList(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    BSTScatterTableBase_ConditionalRemoveImpl_lambda_f8aa3e0c(param_rdx_ptr, &param_rcx_local);
}
}   // namespace ns_GameScript_ForceReleaseObjectMap_MagicEffectApplyRegistrationList

// @f4 0x1412f83b0
namespace ns_GameScript_ForceReleaseObjectMap_HitFilterSet {
extern "C" {
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(void* param_rcx, void* param_rdx);
}

void GameScript_ForceReleaseObjectMap_HitFilterSet(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    BSTScatterTableBase_ConditionalRemoveImpl_lambda_9be39663(param_rdx_ptr, &param_rcx_local);
}
}   // namespace ns_GameScript_ForceReleaseObjectMap_HitFilterSet

// @f4 0x1412f83d0
namespace ns_GameScript_ForceReleaseObjectMap_MagicEffectApplyFilterSet {
extern "C" {
    void BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(void* param_rcx, void* param_rdx);
}

void GameScript_ForceReleaseObjectMap_MagicEffectApplyFilterSet(void* param_rcx, void* param_rdx)
{
    void* param_rcx_local = param_rcx;
    void* param_rdx_ptr = (uint8_t*)param_rdx + 8;

    BSTScatterTableBase_ConditionalRemoveImpl_lambda_75e24f64(param_rdx_ptr, &param_rcx_local);
}
}   // namespace ns_GameScript_ForceReleaseObjectMap_MagicEffectApplyFilterSet

// @f4 0x1412f83f0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler {
struct RegistryValue
{
    long references;
};

void GameScript_HitFilterSet_scalar_deleting_dtor(RegistryValue* value, uint32_t destroyFlags);

struct RegistryValuePtr
{
    RegistryValue* value;

    void Assign(RegistryValue* replacement)
    {
        RegistryValue* previous = value;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            value = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                GameScript_HitFilterSet_scalar_deleting_dtor(previous, true);
        }
    }
};

struct RegistryEntry
{
    const void* key;
    RegistryValuePtr value;
    RegistryEntry* next;
};

struct Registry
{
    uint32_t freeCount;
    uint32_t capacity;
    RegistryEntry* entries;
    RegistryEntry* chainEnd;

    RegistryEntry* Find(RegistryEntry* buckets, uint32_t hash, const void* const& key)
    {
        RegistryEntry* result = 0;
        if (buckets)
        {
            const size_t index = static_cast<size_t>(capacity - 1) & hash;
            RegistryEntry* entry = buckets + index;
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != chainEnd);
            }
        }
        return result;
    }

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(RegistryEntry* buckets, uint32_t hash, const void* const& key, RegistryValuePtr& output);
};

bool Registry::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(RegistryEntry* buckets, uint32_t hash, const void* const& key, RegistryValuePtr& output)
{
    RegistryEntry* entry = Find(buckets, hash, key);
    const bool found = entry != 0;
    if (found)
        output.Assign(entry->value.value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler

// @f4 0x1412f8490
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler {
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

void BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler

// @f4 0x1412f8500
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2 {
struct RefCounted
{
    long refCount;
};

void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(RefCounted* object, int flags);

struct HashEntry
{
    uint64_t key;
    RefCounted* value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    HashEntry* sentinel;

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result);
};

bool HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(HashEntry* entries, uint32_t hash, const uint64_t* key, RefCounted** result)
{
    HashEntry* found = 0;
    if (entries) {
        HashEntry* entry = &entries[hash & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }

    bool ok = found != 0;
    if (ok) {
        RefCounted* newValue = found->value;
        RefCounted* oldValue = *result;
        if (newValue != oldValue) {
            if (newValue)
                _InterlockedIncrement(&newValue->refCount);
            *result = newValue;
            if (oldValue && _InterlockedDecrement(&oldValue->refCount) == 0)
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(oldValue, 1);
        }
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2

// @f4 0x1412f85a0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2 {
struct MapValue;

// Hash map bucket: key, value, then the chain link.
struct MapEntry
{
    uint64_t key;
    MapValue* value;  // 0x08
    MapEntry* next;   // 0x10
};

// Hash map header: bucket count and the end-of-chain sentinel.
struct MapHeader
{
    uint32_t unk00;
    uint32_t capacity;   // 0x04
    uint8_t pad[8];
    MapEntry* sentinel;  // 0x10
};

void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(MapValue** destination, MapValue** source);

// Walks the chain for hash looking for key; returns the entry or null.
inline MapEntry* FindEntry(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key)
{
    MapEntry* result = 0;
    if (entries)
    {
        MapEntry* entry = &entries[hash & (map->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    return result;
}

// Looks key up and assigns its value to the out pointer when present.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(const MapHeader* map, MapEntry* entries, uint32_t hash, const uint64_t* key, MapValue** value)
{
    MapEntry* entry = FindEntry(map, entries, hash, key);
    bool found = entry != 0;
    if (found)
        BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(value, &entry->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2

// @f4 0x1412f8610
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3 {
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

void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(void* context, void* value);

// Looks up a key in a chained hash table; when the key is found, passes its stored value on.
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(ChainTable* table, ChainNode* buckets, uint32_t hash, const uint64_t* key, void* context) {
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
        BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(context, &found->value);
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3

// @f4 0x1412f9a00
namespace ns_GameScript_HandleChangedMap_HitFilterSet {
void BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_HandleChangedMap_HitFilterSet(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    BSTScatterTableBase_ForEachImpl_lambda_a7fcc10d((arg2 + 0x8), &out1);
}
}   // namespace ns_GameScript_HandleChangedMap_HitFilterSet

// @f4 0x1412f9a30
namespace ns_GameScript_HandleChangedMap_MagicEffectApplyFilterSet {
void BSTScatterTableBase_ForEachImpl_lambda_34c6faf9(char*, void*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_HandleChangedMap_MagicEffectApplyFilterSet(char* arg0, char* arg1, char* arg2)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    out1.f0 = arg0;
    out1.f8 = arg1;
    BSTScatterTableBase_ForEachImpl_lambda_34c6faf9((arg2 + 0x8), &out1);
}
}   // namespace ns_GameScript_HandleChangedMap_MagicEffectApplyFilterSet

// @f4 0x1412f9a60
namespace ns_BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy {
// Empties a hash set of object references: hands every used entry to a callback, releases its reference and optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// Drops one reference to an object and frees it when it was the last one.
inline void ReleaseObject(Unknown_Object* held)
{
    if (held && !BSScript_Object_DecRef(held)) {
        BSScript_Object_dtor(held);
        FreeToEngineHeap(held);
    }
}

struct Unknown_Entry
{
    Unknown_Object* key;
    Unknown_Entry* next;
};

class Unknown_Table
{
public:
    typedef void (*EntryCallback)(Unknown_Entry* entry, Unknown_Object** key);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_Entry* entries;
};

void Unknown_Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown_Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->key);
                Unknown_Object* held = entry->key;
                entry->next = 0;
                ReleaseObject(held);
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy

// @f4 0x1412f9b80
namespace ns_BSTScatterTableBase_KillTable_HitFilterSet {
// Empties a hash table: hands every used entry to a callback, releases its shared value and its key reference, and
// optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown_Object* object;
};

// A BSTArray of plain values.
struct Unknown_Array
{
    ~Unknown_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A reference-counted block shared between table values.
struct Unknown_Shared
{
    long refCount;
    uint32_t unk04;
    Unknown_Array array;
};

// Holds one count of an Unknown_Shared.
class Unknown_SharedPtr {
public:
    ~Unknown_SharedPtr()
    {
        Unknown_Shared* held = shared;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown_Shared();
            FreeToEngineHeap(held);
        }
    }

    Unknown_Shared* shared;
};

struct Unknown_Entry
{
    Unknown_Ref key;
    Unknown_SharedPtr value;
    Unknown_Entry* next;
};

class Unknown_Table
{
public:
    typedef void (*EntryCallback)(Unknown_Entry* entry, Unknown_SharedPtr* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_Entry* entries;
};

void Unknown_Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown_Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->value);
                entry->next = 0;
                Unknown_Shared* shared = entry->value.shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->~Unknown_Shared();
                    FreeToEngineHeap(shared);
                }
                entry->key.~Unknown_Ref();
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_HitFilterSet

// @f4 0x1412f9d00
namespace ns_BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet {
// Empties a hash table: hands every used entry to a callback, releases its shared value and its key reference, and
// optionally frees the entry block.

// A reference-counted object; the class is not identified yet.
class Unknown_Object;

int BSScript_Object_DecRef(Unknown_Object* object);
void BSScript_Object_dtor(Unknown_Object* object);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Returns a block to the engine heap, setting the heap up first if needed.
inline void FreeToEngineHeap(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(block, false);
}

// Holds a reference to an Unknown_Object.
class Unknown_Ref {
public:
    ~Unknown_Ref()
    {
        Unknown_Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            FreeToEngineHeap(held);
        }
    }

    Unknown_Object* object;
};

// A BSTArray of plain values.
struct Unknown_Array
{
    ~Unknown_Array()
    {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A reference-counted block shared between table values.
struct Unknown_Shared
{
    long refCount;
    uint32_t unk04;
    Unknown_Array array;
};

// Holds one count of an Unknown_Shared.
class Unknown_SharedPtr {
public:
    ~Unknown_SharedPtr()
    {
        Unknown_Shared* held = shared;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->~Unknown_Shared();
            FreeToEngineHeap(held);
        }
    }

    Unknown_Shared* shared;
};

struct Unknown_Entry
{
    Unknown_Ref key;
    Unknown_SharedPtr value;
    Unknown_Entry* next;
};

class Unknown_Table
{
public:
    typedef void (*EntryCallback)(Unknown_Entry* entry, Unknown_SharedPtr* value);

    void Clear(EntryCallback callback, bool freeEntries);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint64_t unk10;
    uint64_t unk18;
    Unknown_Entry* entries;
};

void Unknown_Table::Clear(EntryCallback callback, bool freeEntries)
{
    if (entries) {
        Unknown_Entry* entry = entries;
        uint32_t count = capacity;
        while (count) {
            --count;
            if (entry->next) {
                callback(entry, &entry->value);
                entry->next = 0;
                Unknown_Shared* shared = entry->value.shared;
                if (shared && _InterlockedDecrement(&shared->refCount) == 0) {
                    shared->~Unknown_Shared();
                    FreeToEngineHeap(shared);
                }
                entry->key.~Unknown_Ref();
            }
            ++entry;
        }
        if (freeEntries) {
            FreeToEngineHeap(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    free = capacity;
    lastFree = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet

// @f4 0x1412f9e80
namespace ns_BSTScatterTableBase_KillTable_HitRegistrationList {
extern char BSTScatterTableKernel_NoOpFunctor_HitFilterSet;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_HitFilterSet(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_HitRegistrationList(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_HitFilterSet(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_HitRegistrationList

// @f4 0x1412f9fa0
namespace ns_BSTScatterTableBase_KillTable_MagicEffectApplyRegistrationList {
extern char BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_MagicEffectApplyRegistrationList(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_MagicEffectApplyRegistrationList

// @f4 0x1412fa0c0
namespace ns_BSTScatterTableBase_KillTable_RadiationDamageRegistrationList {
extern char BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* object, void* table, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

struct SharedBlock {
    long refCount;
    long field_04;
    void* field_08;
    char payload;
};

struct Entry {
    void* field_00;
    SharedBlock* shared;
    void* active;
};

typedef void (*EntryCallback)(Entry* entry, SharedBlock** shared);

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

static inline void HeapFree(void* memory) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

// Runs a callback over every live entry, releases its shared block, and optionally frees the storage.
void BSTScatterTableBase_KillTable_RadiationDamageRegistrationList(EntryTable* table, EntryCallback callback, bool freeStorage) {
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->active) {
                    callback(entry, &entry->shared);
                    SharedBlock* shared = entry->shared;
                    entry->active = 0;
                    if (shared) {
                        if (_InterlockedDecrement(&shared->refCount) == 0) {
                            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&shared->payload, &BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
                            HeapFree(shared);
                        }
                    }
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            HeapFree(table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_RadiationDamageRegistrationList

// @f4 0x1412facc0
namespace ns_GameScript_LoadMap_RadiationDamageRegistrationList {
class BSStorage;

namespace BSCRC32 {
void GenerateCRC(uint32_t& aruiCRC, unsigned __int64 auiData, uint32_t auiSeed) throw();
}

struct BSTSmartPointerIntrusiveRefCount;


template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : pPtr(0) {}
    explicit BSTSmartPointer(T* apPtr) : pPtr(apPtr)
    {
        if (pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&pPtr->uiRefCount));
    }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr)
    {
        if (arOther.pPtr)
            _InterlockedIncrement(reinterpret_cast<long*>(&arOther.pPtr->uiRefCount));
    }
    const BSTSmartPointer& operator=(const BSTSmartPointer& arOther);
    const BSTSmartPointer& operator=(T* apPtr)
    {
        if (pPtr != apPtr) {
            T* pOld = pPtr;
            if (apPtr)
                _InterlockedIncrement(reinterpret_cast<long*>(&apPtr->uiRefCount));
            pPtr = apPtr;
            if (pOld) {
                if (_InterlockedDecrement(reinterpret_cast<long*>(&pOld->uiRefCount)) == 0)
                    delete pOld;
            }
        }
        return *this;
    }
    T* operator->() const { return pPtr; }
    T& operator*() const { return *pPtr; }
    operator bool() const { return pPtr != 0; }

    // no destructor of its own: the loader drops the reference it took, through the pointer it allocated
    T* pPtr;
};

namespace GameScript {
namespace Internal {
class RadiationDamageRegistrationList;
}
}  // namespace GameScript

typedef BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList, BSTSmartPointerIntrusiveRefCount> ListPtr;

struct BSTScatterTableDefaultKVStorage;
template <class K>
struct BSTScatterTableDefaultHashPolicy;
template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    BSTScatterTableEntry(const K& arKey, const V& arValue, BSTScatterTableEntry* apNext) :
        kKey(arKey), kValue(arValue), pNext(apNext)
    {
    }

    K kKey;
    V kValue;
    BSTScatterTableEntry* pNext;
};
template <class Entry>
struct BSTScatterTableHeapAllocator;
template <class K, class V, class Storage, class Hash, class Allocator, int N>
struct BSTScatterTableTraits {
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, Storage> entry_type;
};

extern const uint32_t BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy;

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* apEntry, void* apValue) throw();
void BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(void* apTable) throw();
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* apTable, void (*apFunctor)(void*, void*), bool abFree) throw();
void BSTScatterTableBase_ReserveImpl_RadiationDamageRegistrationList(void* apTable, uint32_t auiCount) throw();
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(void* apTable, void* apEntries, uint32_t auiHash, const unsigned __int64& arKey, const ListPtr& arValue,
    void* apPreviousValueFunctor) throw();

template <class Traits>
class BSTScatterTableKernel {
public:
    struct NoOpPreviousValueFunctor {
        void operator()(const typename Traits::mapped_type&) const {}
    };
    typedef typename Traits::entry_type entry_type;

    BSTScatterTableKernel() :
        uiSize(0), uiFree(0), uiGood(0), pSentinel(reinterpret_cast<const entry_type*>(&BSTScatterTableKernel_deadbeef_Object_BSTSetKeyValuePolicy))
    {
    }

    bool QEmpty() const { return (uiSize - uiFree) == 0; }

    entry_type* GetAt(entry_type* apEntries, uint32_t auiHash, const typename Traits::key_type& arKey) const
    {
        entry_type* pFound = 0;
        if (apEntries) {
            entry_type* pEntry = &apEntries[auiHash & (uiSize - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->kKey == arKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    uint32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiGood;
    const entry_type* pSentinel;
};

// Q14: stand-in for the table's hash policy
inline uint32_t HashKey(unsigned __int64 auiKey)
{
    // Q14: align(8) is shaping: the game keeps this 4-byte hash in its own 8-byte stack unit
    __declspec(align(8)) uint32_t uiHash;
    BSCRC32::GenerateCRC(uiHash, auiKey, 0);
    return uiHash;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::entry_type entry_type;
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    BSTScatterTableBase() : pEntries(0) {}

    void Reserve(uint32_t auiCount) { ReserveImpl(auiCount); }

    bool GetAtImpl(const typename Traits::key_type& arKey, typename Traits::mapped_type& arValue) const
    {
        uint32_t uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        const entry_type* pEntry = this->GetAt(pEntries, uiHash, arKey);
        const bool bFound = pEntry != 0;
        if (bFound)
            arValue = pEntry->kValue;
        return bFound;
    }

    // The hash is a by-value parameter here: that keeps it in a register across the Rehash loop
    __forceinline void SetAtHash(uint32_t auiHash, const typename Traits::key_type& arKey,
        const typename Traits::mapped_type& arValue)
    {
        NoOpPreviousValueFunctor functor;
        while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(this, pEntries, auiHash, arKey, arValue, &functor))
            BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(this);
    }
    __forceinline void SetAtImpl(const typename Traits::key_type& arKey, const typename Traits::mapped_type& arValue)
    {
        SetAtHash(HashKey(arKey), arKey, arValue);
    }

    void* unk18;
    entry_type* pEntries;

    void Clear(void (*apFunctor)(void*, void*), bool abFree) { BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(this, apFunctor, abFree); }

protected:
    void ReserveImpl(uint32_t auiCount) { BSTScatterTableBase_ReserveImpl_RadiationDamageRegistrationList(this, auiCount); }
};

// Q14: stand-in for BSTHashMap, with only the calls this function has inline
template <class K, class V>
class BSTHashMap {
public:
    typedef BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage,
        BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> >
        table_type;

    void SetAt(const K& arKey, const V& arValue) { kTable.SetAtImpl(arKey, arValue); }
    void Reserve(uint32_t auiCount) { kTable.Reserve(auiCount); }

    void* unk00;
    table_type kTable;
};

namespace BSStorageDefs {
enum ErrorCode {
    kErrorNone = 0
};
}

class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiSize, void* apBuffer) const;

    template <class T>
    BSStorageDefs::ErrorCode Read(T& arValue) const
    {
        // Q14: align(8) is shaping: the game keeps this 4-byte temporary in its own 8-byte stack unit
        __declspec(align(8)) T temp;
        BSStorageDefs::ErrorCode eError = Read(sizeof(T), &temp);
        if (eError == BSStorageDefs::kErrorNone)
            arValue = temp;
        return eError;
    }
};

namespace BSScript {
class Object;
class IVMSaveLoadInterface;
struct IHandleReaderWriter {
    virtual ~IHandleReaderWriter();
    virtual void Unk01();
    virtual void Unk02();
    virtual bool ReadHandle(const BSStorage& arStorage, unsigned __int64& aruiHandle) const;
};
}  // namespace BSScript

extern __declspec(thread) int32_t etMemContextS;   // per-thread marker at .tls + 0x9c0

struct MemoryContextScope {
    MemoryContextScope(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }
    ~MemoryContextScope() { etMemContextS = iPrevious; }

    int32_t iPrevious;
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

// Q14: stand-in for the set the registration list holds: one table behind eight bytes of state
template <class Traits>
class RegistrationSetTable {
public:
    typedef typename Traits::entry_type entry_type;
    typedef BSTScatterTableBase<Traits> table_type;

    RegistrationSetTable() : kTable() {}
    ~RegistrationSetTable() { kTable.Clear(BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true); }

    bool QEmpty() const { return kTable.QEmpty(); }

    void* unk00;
    table_type kTable;
};

// Q14: stand-in for the key-loading closure the set loader is given
struct SetLoadFunctor {
    SetLoadFunctor(const BSStorage& arStorage, const BSScript::IVMSaveLoadInterface& arSaveLoadInterface) :
        rStorage(arStorage), rSaveLoadInterface(arSaveLoadInterface)
    {
    }

    const BSStorage& rStorage;
    const BSScript::IVMSaveLoadInterface& rSaveLoadInterface;
};

namespace GameScript {
namespace Internal {

typedef BSTScatterTableTraits<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<ObjectPtr>,
    BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr, ObjectPtr, BSTScatterTableDefaultKVStorage> >, 8>
    set_traits;

typedef RegistrationSetTable<set_traits> RegistrationSet;

// Q14: noalias on this out-of-line callee is shaping: the game's compiler knew it keeps no address of entryValid,
// so the store of that flag stays where the game has it, right before the key reader's call.
__declspec(noalias) bool __declspec(nothrow) GameScript_LoadSet_lambda_85f69012(RegistrationSet& arSet, const SetLoadFunctor& arKeyFunctor,
    const BSStorage& arStorage, bool& arDataValid);

class RadiationDamageRegistrationList {
public:
    RadiationDamageRegistrationList() : uiRefCount(0) {}

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    bool Load(const BSScript::IVMSaveLoadInterface& arSaveLoadInterface,
        const BSScript::IHandleReaderWriter& arHandleReaderWriter, const BSStorage& arStorage, bool& arDataValid)
    {
        MemoryContextScope context(0x12);
        return GameScript_LoadSet_lambda_85f69012(RegistrationSet, SetLoadFunctor(arStorage, arSaveLoadInterface), arStorage, arDataValid);
    }

    uint32_t uiRefCount;
    RegistrationSet RegistrationSet;
};
}  // namespace Internal
}  // namespace GameScript

// Q14: stand-in for the key-loading closure
struct LoadKeyFunctor {
    bool operator()(unsigned __int64& aruiKey) const { return rHandleReaderWriter.ReadHandle(rStorage, aruiKey); }

    const BSScript::IHandleReaderWriter& rHandleReaderWriter;
    const BSStorage& rStorage;
};

// src: PC_PDB_2019 0x1412facc0
bool GameScript_LoadMap_RadiationDamageRegistrationList(BSTHashMap<unsigned __int64, ListPtr>& aMapToLoad, const LoadKeyFunctor& aLoadKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    const BSStorage& aStorage, bool& arDataValid)
{
    unsigned __int64 key;
    uint32_t uiCount = 0;
    bool bResult = aStorage.Read(uiCount) == BSStorageDefs::kErrorNone;
    aMapToLoad.Reserve(uiCount);
    for (uint32_t i = 0; bResult && i < uiCount; ++i) {
        bool entryValid = true;
        bResult = aLoadKeyFunctor(key);
        if (bResult) {
            GameScript::Internal::RadiationDamageRegistrationList* pnewValue =
                new GameScript::Internal::RadiationDamageRegistrationList;
            ListPtr spnewValue(pnewValue);
            bResult = pnewValue->Load(aSaveLoadInterface, aHandleReaderWriter, aStorage, entryValid);
            if (bResult && entryValid && !pnewValue->RegistrationSet.QEmpty())
                aMapToLoad.SetAt(key, spnewValue);
            // the map holds its own reference to the new list; drop the one taken for loading
            if (pnewValue && _InterlockedDecrement(reinterpret_cast<long*>(&pnewValue->uiRefCount)) == 0)
                delete pnewValue;
        }
        arDataValid = arDataValid && entryValid;
    }
    return bResult;
}
}   // namespace ns_GameScript_LoadMap_RadiationDamageRegistrationList

// @f4 0x1412faf70
namespace ns_GameScript_LoadSet_lambda_85f69012 {
// src: PC_PDB_2019 0x1426ed160, 0x1426ed210, and 0x1426ebfa0
namespace BSScript {
class Object {
public:
    void IncRef();
    unsigned int DecRef();
    ~Object();
};
}

extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(char* buffer, unsigned int* initFence);

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, uint64_t value, unsigned int seed); // src: PC_PDB_2019 0x141b10830
}

// src: PC_PDB_2019, intrusive pointer type used for script objects
template <class T>
class BSTSmartPointer {
public:
    BSTSmartPointer() : object(nullptr) {}

    void AcquireFrom(const BSTSmartPointer& other)
    {
        object = other.object;
        if (other.object)
            other.object->IncRef();
    }

    void Release()
    {
        T* released = object;
        if (released && released->DecRef() == 0) {
            released->~T();
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer)->Deallocate(released, false);
        }
    }

    T* get() const { return object; }

private:
    T* object;
};

// src: PC_PDB_2019, set key type
typedef BSTSmartPointer<BSScript::Object> ScriptObjectPtr;

// src: reasoned name, entry links implement coalesced hashing
struct ScriptObjectEntry {
    ScriptObjectPtr key;
    ScriptObjectEntry* next;

    void Construct(const ScriptObjectPtr& object, ScriptObjectEntry* successor)
    {
        key.AcquireFrom(object);
        next = successor;
    }
};

// src: reasoned layout, counts and entry links used by insertion
struct ScriptObjectTable {
    unsigned int sizeLimit;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    ScriptObjectEntry* chainEnd;
    void* allocator;
    ScriptObjectEntry* entries;

    void Insert(const ScriptObjectPtr& key);
};

void BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(ScriptObjectTable* table);

// Q14: The table insertion is inlined at the load site.
__forceinline void ScriptObjectTable::Insert(const ScriptObjectPtr& key)
{
    unsigned int keyHash;
    BSCRC32::GenerateCRC(keyHash, reinterpret_cast<uint64_t>(key.get()), 0);
    const unsigned int hash = keyHash;
    for (;;) {
        ScriptObjectEntry* tableEntries = entries;
        if (tableEntries) {
            const unsigned int mask = capacity - 1;
            ScriptObjectEntry* bucket = tableEntries + (static_cast<uint64_t>(hash) & mask);
            if (!bucket->next) {
                bucket->Construct(key, chainEnd);
                --freeCount;
                return;
            }

            ScriptObjectEntry* current = bucket;
            do {
                if (current->key.get() == key.get())
                    return;
                current = current->next;
            } while (current != chainEnd);

            const unsigned int available = freeCount;
            ScriptObjectEntry* freeEntry = nullptr;
            if (available != 0) {
                do {
                    freeIndex = (freeIndex - 1) & mask;
                    ScriptObjectEntry* candidate = tableEntries + freeIndex;
                    if (!candidate->next)
                        freeEntry = candidate;
                } while (!freeEntry);
                freeCount = available - 1;

                unsigned int occupantHash;
                BSCRC32::GenerateCRC(occupantHash, reinterpret_cast<uint64_t>(bucket->key.get()), 0);
                ScriptObjectEntry* home = tableEntries + ((capacity - 1) & static_cast<uint64_t>(occupantHash));
                if (bucket == home) {
                    freeEntry->Construct(key, bucket->next);
                    bucket->next = freeEntry;
                } else {
                    while (home->next != bucket)
                        home = home->next;
                    memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                    home->next = freeEntry;
                    bucket->Construct(key, chainEnd);
                }
                return;
            }
        }
        BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(this);
    }
}

// src: PC_PDB_2019, BSTSet layout with an embedded table
class ScriptObjectSet {
    virtual ~ScriptObjectSet();

public:
    ScriptObjectTable table;
};

// src: PC_PDB_2019, BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual unsigned int Seek(int64_t offset, unsigned int mode) const;
    virtual unsigned int Read(uint64_t size, unsigned char* buffer) const;

    template <class T>
    T ReadValue(unsigned int& status) const
    {
        T value;
        status = Read(sizeof(value), reinterpret_cast<unsigned char*>(&value));
        return status == 0 ? value : T();
    }
};

// src: reasoned name, captured function object for loading one object key
class ScriptObjectKeyLoader {
public:
    bool BGSGameScriptCombatEventHandler_lambda_85f69012_operator_call(ScriptObjectPtr& key, bool& keyValid) const;

    bool ReadKey(ScriptObjectPtr& key, bool& loaded) const
    {
        bool keyValid = true;
        loaded = BGSGameScriptCombatEventHandler_lambda_85f69012_operator_call(key, keyValid);
        return keyValid;
    }
};

// src: PC_PDB_2019 0x1412faf70, GameScript::LoadSet for script object keys
bool GameScript_LoadSet_lambda_85f69012(ScriptObjectSet& aSetToLoad, const ScriptObjectKeyLoader& aLoadKeyFunctor,
                   const BSStorage& aStorage, bool& arDataValid)
{
    unsigned int status;
    const unsigned int count = aStorage.ReadValue<unsigned int>(status);
    ScriptObjectPtr key;
    bool success = status == 0;
    unsigned long index = 0;
    while (success) {
        if (index >= count)
            break;
        const bool keyValid = aLoadKeyFunctor.ReadKey(key, success);
        if (success && keyValid)
            aSetToLoad.table.Insert(key);
        arDataValid = arDataValid && keyValid;
        index++;
    }
    key.Release();
    return success;
}
}   // namespace ns_GameScript_LoadSet_lambda_85f69012

// @f4 0x1412fb240
namespace ns_BSScript_ErrorLogger_PostError_lambda_466dd68b {
struct ScriptErrorLog;
struct ScriptErrorContext;
struct ErrorText
{
    void* buffer;
};

extern const void* BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;
struct CachedErrorMessage;
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message);
void BSFixedString_ctor(ErrorText* text);
void BSFixedString_dtor(ErrorText* text);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(ScriptErrorLog* log, CachedErrorMessage* message, uint32_t severity);

struct CachedErrorMessage
{
    const void* vtable;
    const ScriptErrorContext* context;
    ErrorText text;

    __forceinline CachedErrorMessage(const ScriptErrorContext* source)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        context = source;
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;
        BSFixedString_ctor(&text);
    }

    void Release()
    {
        BSFixedString_dtor(&text);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};

void BSScript_ErrorLogger_PostError_lambda_466dd68b(ScriptErrorLog* log, const ScriptErrorContext* context, uint32_t severity)
{
    CachedErrorMessage message(context);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(log, &message, severity);
    message.Release();
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_466dd68b

// @f4 0x1412fb2c0
namespace ns_BSScript_ErrorLogger_PostError_lambda_58947988 {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_58947988(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_vftable;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScriptErrorLogger(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_58947988

// @f4 0x1412fb340
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_06ae5809 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_06ae5809(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_vftable;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_06ae5809

// @f4 0x1412fb3c0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_12ff1bd3 {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_12ff1bd3(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_vftable;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_12ff1bd3

// @f4 0x1412fb440
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_5f801f6d {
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

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_vftable;
void BSScript_ICachedErrorMessage_ctor(MessageObject* object);
void BSFixedString_ctor(StringHandle* handle);
void BSFixedString_dtor(StringHandle* handle);
void BSScript_ICachedErrorMessage_dtor(MessageObject* object);

// Builds a temporary message object around the text, passes it to the target, then releases it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_5f801f6d(Target* target, char* text, uint32_t flags)
{
    MessageObject message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_vftable;
    message.text = text;
    BSFixedString_ctor(&message.name);
    target->Report(&message, flags);
    BSFixedString_dtor(&message.name);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_5f801f6d

// @f4 0x1412fb4c0
namespace ns_GameScript_SaveMap_HitFilterSet {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs;
  unsigned char alignment[4];
  StreamBuffer *buffer;
  bool buffered;
  template <class T> __forceinline StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}

namespace BSScript
{
class Object;
struct IHandleReaderWriter;

// src: reasoned (only the slot SaveMap's key lambda calls: +0x40 gives an object's save ID)
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual unsigned __int64 GetSaveID(const Object* apObject) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
// Writes an empty set's size (0).  src: PC_PDB_2019 0x14135bfb0 (GameScript::SaveEmptySet)
__forceinline bool SaveEmptySet(BSStorage& arStorage)
{
    unsigned int uiSize = 0;
    return arStorage.put(uiSize) == Written;
}

namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::HitFilterSet)
class HitFilterSet
{
public:
    // HitFilterSet::Save (0x1412ed110); the class sits in another unit's anonymous namespace, so the member is bound by address.
    bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       BSStorage& arStorage) const;
};
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTSmartPointer<HitFilterSet, BSTSmartPointerIntrusiveRefCount> HitFilterSetPtr;

// src: PC_PDB_2019 (GameScript::SortBySaveIDFunctor; SaveMap does not use it)
struct SortBySaveIDFunctor
{
    const BSScript::IVMSaveLoadInterface* saveLoad;
};

// The key-save lambda: writes the key object's save ID.  src: PC_PDB_2019 (<lambda_d3ac920323600563096ad98bae52a445>)
struct lambda_d3ac920323600563096ad98bae52a445
{
    BSStorage* parStorage;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;

    __forceinline bool operator()(const ObjectPtr& aspObject) const
    {
        unsigned __int64 uiSaveID = paSaveLoadInterface->GetSaveID(aspObject.pPtr);
        BSStorage* output = parStorage;
        auto reserve = [output](StorageSize count) -> StorageError {
            StorageError error = Written;
            if (output->buffer->remaining() < count) {
                error = flush(output);
                if (error == Written && output->buffer->remaining() < count)
                    error = NoSpace;
            }
            return error;
        };

        StorageError error = Written;
        if (output->buffered && output->buffer) {
            error = reserve(sizeof(uiSaveID));
            if (error == Written) {
                StreamBuffer* active = output->buffer;
                *reinterpret_cast<uint64_t*>(active->cursor) = uiSaveID;
                active->cursor += sizeof(uiSaveID);
            }
        } else {
            error = output->write(sizeof(uiSaveID), &uiSaveID);
        }
        return error == Written;
    }
};

// The closure of SaveMap's per-entry save lambda (captures by reference; inlined here).  src: reasoned
struct HitFilterSetSaveEntryFunctor
{
    bool* pbretVal;
    const lambda_d3ac920323600563096ad98bae52a445* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    __forceinline BSContainer::ForEachResult operator()(const ObjectPtr& akKey, const HitFilterSetPtr& aspValue) const
    {
        *pbretVal = *pbretVal && (*paSaveKeyFunctor)(akKey);
        bool bKeySaved = *pbretVal;
        if (aspValue.pPtr)
            *pbretVal = bKeySaved && aspValue.pPtr->Save(*paSaveLoadInterface, *paHandleReaderWriter, *parStorage);
        else
            *pbretVal = bKeySaved && SaveEmptySet(*parStorage);
        return *pbretVal ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// SaveMap<BSTSmartPointer<BSScript::Object>, HitFilterSet, SortBySaveIDFunctor, <lambda_d3ac920323600563096ad98bae52a445>>:
// saves the map's size, then each key and its set (an empty set for a null value). The game's name carries the other
// unit's anonymous-namespace tag, so the instantiation is defined by its address.
// src: PC_PDB_2019 0x1412fb4c0
bool SaveMap(const BSTHashMap<ObjectPtr, HitFilterSetPtr, BSTDefaultScatterTable>& aMapToSave, const SortBySaveIDFunctor& aCompareFunctor,
                   const lambda_d3ac920323600563096ad98bae52a445& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.put(uiSize) == Written;
    if (bretVal) {
        typedef BSTHashMap<ObjectPtr, HitFilterSetPtr, BSTDefaultScatterTable> MapType;
        MapType::const_iterator it = aMapToSave.begin();
        MapType::Entry* pEnd = aMapToSave.end();
        HitFilterSetSaveEntryFunctor saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface, &aHandleReaderWriter, &arStorage };
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}
}
}   // namespace ns_GameScript_SaveMap_HitFilterSet

// @f4 0x1412fb770
namespace ns_GameScript_SaveMap_MagicEffectApplyFilterSet {

namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
struct BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize);
struct BSStorage {
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs;
  unsigned char alignment[4];
  StreamBuffer *buffer;
  bool buffered;
  template <class T> __forceinline StorageError put(T value) {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

inline StorageError flush(BSStorage *output) {
  StorageError error = Written;
  if (output->buffer->used()) {
    output->buffered = false;
    error =
        output->write(output->buffer->used(), output->buffer->storage.data());
    output->buffered = true;
    output->buffer->rewind();
  }
  return error;
}

namespace BSScript
{
class Object;
struct IHandleReaderWriter;

// src: reasoned (only the slot SaveMap's key lambda calls: +0x40 gives an object's save ID)
class IVMSaveLoadInterface
{
public:
    virtual ~IVMSaveLoadInterface();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual unsigned __int64 GetSaveID(const Object* apObject) const;
};
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
// Writes an empty set's size (0).  src: PC_PDB_2019 0x14135bfb0 (GameScript::SaveEmptySet)
__forceinline bool SaveEmptySet(BSStorage& arStorage)
{
    unsigned int uiSize = 0;
    return arStorage.put(uiSize) == Written;
}

namespace
{
// src: PC_PDB_2019 (GameScript::`anonymous namespace'::MagicEffectApplyFilterSet)
class MagicEffectApplyFilterSet
{
public:
    // MagicEffectApplyFilterSet::Save (0x1412eddb0); the class sits in another unit's anonymous namespace, so the member is bound by address.
    bool Save(const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                       BSStorage& arStorage) const;
};
}

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;
typedef BSTSmartPointer<MagicEffectApplyFilterSet, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyFilterSetPtr;

// src: PC_PDB_2019 (GameScript::SortBySaveIDFunctor; SaveMap does not use it)
struct SortBySaveIDFunctor
{
    const BSScript::IVMSaveLoadInterface* saveLoad;
};

// The key-save lambda: writes the key object's save ID.  src: PC_PDB_2019 (<lambda_a93e9d24ccf3292806f50092f1fb0717>)
struct lambda_a93e9d24ccf3292806f50092f1fb0717
{
    BSStorage* parStorage;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;

    __forceinline bool operator()(const ObjectPtr& aspObject) const
    {
        unsigned __int64 uiSaveID = paSaveLoadInterface->GetSaveID(aspObject.pPtr);
        BSStorage* output = parStorage;
        auto reserve = [output](StorageSize count) -> StorageError {
            StorageError error = Written;
            if (output->buffer->remaining() < count) {
                error = flush(output);
                if (error == Written && output->buffer->remaining() < count)
                    error = NoSpace;
            }
            return error;
        };

        StorageError error = Written;
        if (output->buffered && output->buffer) {
            error = reserve(sizeof(uiSaveID));
            if (error == Written) {
                StreamBuffer* active = output->buffer;
                *reinterpret_cast<uint64_t*>(active->cursor) = uiSaveID;
                active->cursor += sizeof(uiSaveID);
            }
        } else {
            error = output->write(sizeof(uiSaveID), &uiSaveID);
        }
        return error == Written;
    }
};

// The closure of SaveMap's per-entry save lambda (captures by reference; inlined here).  src: reasoned
struct MagicEffectApplyFilterSetSaveEntryFunctor
{
    bool* pbretVal;
    const lambda_a93e9d24ccf3292806f50092f1fb0717* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    __forceinline BSContainer::ForEachResult operator()(const ObjectPtr& akKey, const MagicEffectApplyFilterSetPtr& aspValue) const
    {
        *pbretVal = *pbretVal && (*paSaveKeyFunctor)(akKey);
        bool bKeySaved = *pbretVal;
        if (aspValue.pPtr)
            *pbretVal = bKeySaved && aspValue.pPtr->Save(*paSaveLoadInterface, *paHandleReaderWriter, *parStorage);
        else
            *pbretVal = bKeySaved && SaveEmptySet(*parStorage);
        return *pbretVal ? BSContainer::kContinue : BSContainer::kStop;
    }
};

// SaveMap<BSTSmartPointer<BSScript::Object>, MagicEffectApplyFilterSet, SortBySaveIDFunctor, <lambda_a93e9d24ccf3292806f50092f1fb0717>>:
// saves the map's size, then each key and its set (an empty set for a null value). The game's name carries the other
// unit's anonymous-namespace tag, so the instantiation is defined by its address.
// src: PC_PDB_2019 0x1412fb770
bool SaveMap(const BSTHashMap<ObjectPtr, MagicEffectApplyFilterSetPtr, BSTDefaultScatterTable>& aMapToSave, const SortBySaveIDFunctor& aCompareFunctor,
                   const lambda_a93e9d24ccf3292806f50092f1fb0717& aSaveKeyFunctor, const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                   const BSScript::IHandleReaderWriter& aHandleReaderWriter, BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.put(uiSize) == Written;
    if (bretVal) {
        typedef BSTHashMap<ObjectPtr, MagicEffectApplyFilterSetPtr, BSTDefaultScatterTable> MapType;
        MapType::const_iterator it = aMapToSave.begin();
        MapType::Entry* pEnd = aMapToSave.end();
        MagicEffectApplyFilterSetSaveEntryFunctor saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface, &aHandleReaderWriter, &arStorage };
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}
}
}   // namespace ns_GameScript_SaveMap_MagicEffectApplyFilterSet

// @f4 0x1412fba20
namespace ns_GameScript_SaveMap_HitRegistrationList {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one.
    template <class T>
    BSStorageDefs::ErrorCode Write(const T& aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

namespace BSScript
{
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
namespace Internal
{
class HitRegistrationList;
}

typedef BSTSmartPointer<Internal::HitRegistrationList, BSTSmartPointerIntrusiveRefCount> HitRegistrationListPtr;

// The two functors SaveMap is given (their bodies are not used here).  src: PC_PDB_2019 (<lambda_a09b...>, <lambda_dbb4...>)
struct lambda_a09b02c15e432f0d980b54733843f1ef
{
};
struct lambda_dbb40a797b8255cfdb5a0ed475f612be
{
};

// The closure of SaveMap's per-entry save lambda (captures by reference).  src: PC_PDB_2019 (<lambda_afa2e97053b4a3b8869ee8086519c9d1>)
struct lambda_afa2e97053b4a3b8869ee8086519c9d1
{
    bool* pbretVal;
    const lambda_dbb40a797b8255cfdb5a0ed475f612be* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    BSContainer::ForEachResult operator()(const unsigned __int64& akKey, const HitRegistrationListPtr& aspValue) const
    {
        return BGSGameScriptCombatEventHandler_lambda_afa2e970_operator_call(akKey, aspValue);
    }
    // The lambda's operator() (0x1412f1f40); the shared map has no name for it.
    BSContainer::ForEachResult BGSGameScriptCombatEventHandler_lambda_afa2e970_operator_call(const unsigned __int64& akKey, const HitRegistrationListPtr& aspValue) const;
};

// Saves the map's size, then every entry through the save lambda.
template <class Key, class Value, class CompareFunctor, class SaveKeyFunctor>
bool SaveMap(const BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& aMapToSave,
             const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor,
             const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
             BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.Write(uiSize) == BSStorageDefs::kSuccess;
    if (bretVal) {
        lambda_afa2e97053b4a3b8869ee8086519c9d1 saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface,
                                                                &aHandleReaderWriter, &arStorage };
        typedef BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MapType;
        typename MapType::const_iterator it = aMapToSave.begin();
        typename MapType::Entry* pEnd = aMapToSave.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}

// src: PC_PDB_2019 0x1412fba20
template bool SaveMap<unsigned __int64, Internal::HitRegistrationList, lambda_a09b02c15e432f0d980b54733843f1ef,
                      lambda_dbb40a797b8255cfdb5a0ed475f612be>(
    const BSTHashMap<unsigned __int64, HitRegistrationListPtr, BSTDefaultScatterTable>& aMapToSave,
    const lambda_a09b02c15e432f0d980b54733843f1ef& aCompareFunctor, const lambda_dbb40a797b8255cfdb5a0ed475f612be& aSaveKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    BSStorage& arStorage);
}
}   // namespace ns_GameScript_SaveMap_HitRegistrationList

// @f4 0x1412fbb70
namespace ns_GameScript_SaveMap_MagicEffectApplyRegistrationList {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

namespace BSStorageDefs
{
// src: PC_PDB_2019 (BSStorageDefs::ErrorCode; 0 is success)
enum ErrorCode
{
    kSuccess = 0
};

// src: reasoned layout (the stream buffer's write position at +0x10)
struct StreamBuffer
{
    void* pBuffer;              // 0x00
    unsigned __int64 uiSize;    // 0x08
    unsigned char* pCurrent;    // 0x10
};
}

// src: PC_PDB_2019 (BSStorage, 32 bytes: vftable, BSIntrusiveRefCounted at +8, upStreamBuffer at +0x10,
// UseStreamBuffer at +0x18; the virtual order follows the engine's storage interface)
class BSStorage
{
public:
    virtual ~BSStorage();
    virtual unsigned __int64 GetSize() const;
    virtual unsigned __int64 GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(unsigned __int64 auiOffset, int aeSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(unsigned __int64 auiNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const unsigned char* apBytes);

    // Writes one value, straight into the stream buffer when there is one.
    template <class T>
    BSStorageDefs::ErrorCode Write(const T& aValue)
    {
        BSStorageDefs::ErrorCode eResult;
        if (UseStreamBuffer && upStreamBuffer) {
            eResult = PrepareStreamBuffer(sizeof(T));
            if (eResult == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pStream = upStreamBuffer;
                *reinterpret_cast<T*>(pStream->pCurrent) = aValue;
                pStream->pCurrent += sizeof(T);
            }
        } else {
            eResult = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eResult;
    }

protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiNumBytes);   // 0x140466520

public:
    unsigned int uiRefCount;                        // 0x08 (BSIntrusiveRefCounted)
    BSStorageDefs::StreamBuffer* upStreamBuffer;    // 0x10 (std::unique_ptr<BSStorageDefs::StreamBuffer>)
    bool UseStreamBuffer;                           // 0x18
};

namespace BSScript
{
class IVMSaveLoadInterface;
struct IHandleReaderWriter;
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* pPtr;
};

template <class Key, class Value>
struct BSTDefaultScatterTable;

// src: reasoned layout (BSTHashMap over the default scatter table: capacity +0xc, free +0x10, entries +0x28; an entry is key, value, next)
template <class Key, class Value, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap
{
public:
    struct Entry
    {
        Key key;          // 0x00
        Value value;      // 0x08
        Entry* pNext;     // 0x10 (null for an empty slot)
    };

    // Walks the used slots of the table.
    struct const_iterator
    {
        Entry* pCurrent;
        Entry* pEnd;

        const_iterator(Entry* apEntries, unsigned int auiCapacity) : pCurrent(0), pEnd(0)
        {
            if (apEntries) {
                pCurrent = apEntries;
                pEnd = apEntries + auiCapacity;
                while (IsEmptySlot())
                    ++pCurrent;
            }
        }
        bool IsEmptySlot() const { return pCurrent < pEnd && !pCurrent->pNext; }
        const_iterator& operator++()
        {
            do {
                ++pCurrent;
            } while (pCurrent < pEnd && !pCurrent->pNext);
            return *this;
        }
    };

    unsigned int size() const { return uiCapacity - uiFree; }
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    Entry* end() const { return pEntries ? pEntries + uiCapacity : 0; }

    void* pHeader;            // 0x00
    unsigned int uiPad08;     // 0x08
    unsigned int uiCapacity;  // 0x0c
    unsigned int uiFree;      // 0x10
    unsigned int uiGood;      // 0x14
    Entry* pSentinel;         // 0x18
    void* pAllocatorPad;      // 0x20
    Entry* pEntries;          // 0x28
};

namespace GameScript
{
namespace Internal
{
class MagicEffectApplyRegistrationList;
}

typedef BSTSmartPointer<Internal::MagicEffectApplyRegistrationList, BSTSmartPointerIntrusiveRefCount> MagicEffectApplyRegistrationListPtr;

// The two functors SaveMap is given (their bodies are not used here).  src: PC_PDB_2019 (<lambda_a09b...>, <lambda_dbb4...>)
struct lambda_a09b02c15e432f0d980b54733843f1ef
{
};
struct lambda_dbb40a797b8255cfdb5a0ed475f612be
{
};

// The closure of SaveMap's per-entry save lambda (captures by reference).  src: PDB 1.10.155 (<lambda_8f48773a360e6f58f280288c18a1620c>)
struct lambda_8f48773a360e6f58f280288c18a1620c
{
    bool* pbretVal;
    const lambda_dbb40a797b8255cfdb5a0ed475f612be* paSaveKeyFunctor;
    const BSScript::IVMSaveLoadInterface* paSaveLoadInterface;
    const BSScript::IHandleReaderWriter* paHandleReaderWriter;
    BSStorage* parStorage;

    BSContainer::ForEachResult operator()(const unsigned __int64& akKey, const MagicEffectApplyRegistrationListPtr& aspValue) const
    {
        return BGSGameScriptCombatEventHandler_lambda_8f48773a_operator_call(akKey, aspValue);
    }
    // The lambda's operator() (0x1412f2050); the shared map has no name for it.
    BSContainer::ForEachResult BGSGameScriptCombatEventHandler_lambda_8f48773a_operator_call(const unsigned __int64& akKey, const MagicEffectApplyRegistrationListPtr& aspValue) const;
};

// Saves the map's size, then every entry through the save lambda.
template <class Key, class Value, class CompareFunctor, class SaveKeyFunctor>
bool SaveMap(const BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable>& aMapToSave,
             const CompareFunctor& aCompareFunctor, const SaveKeyFunctor& aSaveKeyFunctor,
             const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
             BSStorage& arStorage)
{
    unsigned int uiSize = aMapToSave.size();
    bool bretVal = arStorage.Write(uiSize) == BSStorageDefs::kSuccess;
    if (bretVal) {
        lambda_8f48773a360e6f58f280288c18a1620c saveFunctor = { &bretVal, &aSaveKeyFunctor, &aSaveLoadInterface,
                                                                &aHandleReaderWriter, &arStorage };
        typedef BSTHashMap<Key, BSTSmartPointer<Value, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> MapType;
        typename MapType::const_iterator it = aMapToSave.begin();
        typename MapType::Entry* pEnd = aMapToSave.end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it.pCurrent != pEnd; ++it) {
            if (eResult != BSContainer::kContinue)
                break;
            eResult = saveFunctor(it.pCurrent->key, it.pCurrent->value);
        }
    }
    return bretVal;
}

// src: PC_PDB_2019 0x1412fbb70
template bool SaveMap<unsigned __int64, Internal::MagicEffectApplyRegistrationList, lambda_a09b02c15e432f0d980b54733843f1ef,
                      lambda_dbb40a797b8255cfdb5a0ed475f612be>(
    const BSTHashMap<unsigned __int64, MagicEffectApplyRegistrationListPtr, BSTDefaultScatterTable>& aMapToSave,
    const lambda_a09b02c15e432f0d980b54733843f1ef& aCompareFunctor, const lambda_dbb40a797b8255cfdb5a0ed475f612be& aSaveKeyFunctor,
    const BSScript::IVMSaveLoadInterface& aSaveLoadInterface, const BSScript::IHandleReaderWriter& aHandleReaderWriter,
    BSStorage& arStorage);
}
}   // namespace ns_GameScript_SaveMap_MagicEffectApplyRegistrationList

// @f4 0x1412fbcc0
namespace ns_GameScript_SaveMap_RadiationDamageRegistrationList {
namespace BSStorageDefs
{
    enum ErrorCode
    {
        kNoError = 0
    };
}

struct BSStorageStreamBuffer
{
    uint64_t unk00;
    uint64_t unk08;
    char* m_pCur;

    void WriteUInt32(uint32_t aValue)
    {
        *reinterpret_cast<uint32_t*>(m_pCur) = aValue;
        m_pCur += sizeof(uint32_t);
    }
};

class BSStorage
{
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(size_t aSize);

public:
    virtual ~BSStorage();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual BSStorageDefs::ErrorCode Write(size_t aSize, const void* apData);

    BSStorageDefs::ErrorCode WriteUInt32(uint32_t aValue)
    {
        BSStorageDefs::ErrorCode err;
        if (m_bBuffered && m_pBuffer)
        {
            err = PrepareStreamBuffer(sizeof(uint32_t));
            if (err == BSStorageDefs::kNoError)
            {
                m_pBuffer->WriteUInt32(aValue);
            }
        }
        else
        {
            err = Write(sizeof(uint32_t), &aValue);
        }
        return err;
    }

    uint64_t unk08;
    BSStorageStreamBuffer* m_pBuffer;
    bool m_bBuffered;
};

namespace BSScript
{
    class IVMSaveLoadInterface;

    struct IHandleReaderWriter
    {
        virtual ~IHandleReaderWriter();
        virtual void VFunc1();
        virtual bool SaveHandle(BSStorage& arStorage, unsigned __int64 aHandle) const;
    };
}

namespace GameScript
{
    bool SaveEmptySet(BSStorage& arStorage);

    namespace Internal
    {
        class RadiationDamageRegistrationList
        {
        public:
            bool Save(
                const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
                const BSScript::IHandleReaderWriter& aHandleReaderWriter,
                BSStorage& arStorage) const;
        };
    }

    struct RadiationDamageEntry
    {
        unsigned __int64 key;
        Internal::RadiationDamageRegistrationList* value;
        RadiationDamageEntry* pNext;
    };

    struct RadiationDamageIterator
    {
        RadiationDamageEntry* pEntry;
        RadiationDamageEntry* pEnd;

        RadiationDamageIterator() : pEntry(0), pEnd(0) {}

        void Start(RadiationDamageEntry* apFirst, RadiationDamageEntry* apEnd)
        {
            pEntry = apFirst;
            pEnd = apEnd;
            bool bSearching = true;
            while (bSearching && pEntry < pEnd)
            {
                if (pEntry->pNext != 0)
                {
                    bSearching = false;
                }
                else
                {
                    ++pEntry;
                }
            }
        }

        void Advance()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && pEntry->pNext == 0);
        }
    };

    struct RadiationDamageMap
    {
        uint64_t unk00;
        uint32_t unk08;
        uint32_t m_uiSize;
        uint32_t m_uiFreeCount;
        uint32_t m_uiLastFree;
        const RadiationDamageEntry* m_pSentinel;
        uint64_t unk20;
        RadiationDamageEntry* m_pEntries;

        template <typename Functor>
        void ForEach(Functor& arFunctor) const
        {
            RadiationDamageIterator it;
            if (m_pEntries)
            {
                it.Start(m_pEntries, m_pEntries + m_uiSize);
            }
            RadiationDamageEntry* pEnd = m_pEntries ? (m_pEntries + m_uiSize) : 0;

            int eResult = 1;
            while (it.pEntry != pEnd && eResult == 1)
            {
                eResult = arFunctor(*it.pEntry);
                it.Advance();
            }
        }
    };

    struct CompareFunctor
    {
    };

    struct SaveKeyFunctor
    {
        const BSScript::IHandleReaderWriter* m_pHandleReaderWriter;
        BSStorage* m_pStorage;

        bool operator()(unsigned __int64 aKey) const
        {
            return m_pHandleReaderWriter->SaveHandle(*m_pStorage, aKey);
        }
    };

    // src: PC_PDB_2019 0x1412fbcc0
    bool SaveMap(
        const RadiationDamageMap& aMapToSave,
        const CompareFunctor& aCompareFunctor,
        const SaveKeyFunctor& aSaveKeyFunctor,
        const BSScript::IVMSaveLoadInterface& aSaveLoadInterface,
        const BSScript::IHandleReaderWriter& aHandleReaderWriter,
        BSStorage& arStorage)
    {
        (void)aCompareFunctor;

        uint32_t uiCount = aMapToSave.m_uiSize - aMapToSave.m_uiFreeCount;
        bool bSuccess = (arStorage.WriteUInt32(uiCount) == BSStorageDefs::kNoError);
        if (bSuccess)
        {
            auto fn = [&](const RadiationDamageEntry& arEntry) -> int
            {
                bSuccess = bSuccess && aSaveKeyFunctor(arEntry.key);
                if (arEntry.value)
                {
                    bSuccess = bSuccess && arEntry.value->Save(aSaveLoadInterface, aHandleReaderWriter, arStorage);
                }
                else
                {
                    bSuccess = bSuccess && SaveEmptySet(arStorage);
                }
                return bSuccess ? 1 : 0;
            };
            aMapToSave.ForEach(fn);
        }

        return bSuccess;
    }
}
}   // namespace ns_GameScript_SaveMap_RadiationDamageRegistrationList

// @f4 0x1412fbe50
namespace ns_GameScript_SaveSet_lambda_60f920ac {
// The buffer a save stream writes into directly; its cursor is at +0x10.
struct SaveBuffer
{
	void* unk00;
	void* unk08;
	char* cursor;
};

// A save stream: writes go straight into the buffer when it is open, through virtual slot 5 otherwise.
struct SaveStream
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual int WriteRaw(uint32_t a_size, const void* a_data);

	void* unk08;
	SaveBuffer* buffer;
	bool direct;

	template <class T>
	int Write(const T& a_value);
};

int BSStorage_PrepareStreamBuffer(SaveStream* a_stream, uint32_t a_size);

template <class T>
int SaveStream::Write(const T& a_value)
{
	int result;
	if (direct && buffer)
	{
		result = BSStorage_PrepareStreamBuffer(this, sizeof(T));
		if (result == 0)
		{
			SaveBuffer* out = buffer;
			*reinterpret_cast<T*>(out->cursor) = a_value;
			out->cursor += sizeof(T);
		}
	}
	else
	{
		result = WriteRaw(sizeof(T), &a_value);
	}
	return result;
}

// The pool at +8: how many entries it can hold and how many are in use.
struct EntryPool
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t used;

	uint32_t FreeCount() const
	{
		return capacity - used;
	}
};

struct PoolOwner
{
	void* unk00;
	EntryPool pool;

	bool GameScript_SaveSet_lambda_60f920ac(void* a_unused, void* a_entry, SaveStream* a_stream);
};

struct Entry;

void BSTScatterTableBase_ForEachImpl_lambda_60f920ac(EntryPool* a_pool, Entry* const& a_entry);

// Saves the number of free entries of the pool and, when that went through, hands the entry on to BSTScatterTableBase_ForEachImpl_lambda_60f920ac.
bool PoolOwner::GameScript_SaveSet_lambda_60f920ac(void* a_unused, void* a_entry, SaveStream* a_stream)
{
	bool ok = a_stream->Write(pool.FreeCount()) == 0;
	if (ok)
		BSTScatterTableBase_ForEachImpl_lambda_60f920ac(&pool, static_cast<Entry*>(a_entry));
	return ok;
}
}   // namespace ns_GameScript_SaveSet_lambda_60f920ac

// @f4 0x1412fbef0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object: reference counted through out-of-line IncRef/DecRef)
class Object
{
public:
    void IncRef() throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
};
}

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount<T>: static Acquire/Release, kept copies e.g. 0x1400b3fa0)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        if (apPtr)
            apPtr->IncRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>: one pointer)
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arRHS) : pPtr(arRHS.pPtr)
    {
        RefManager<T>::Acquire(arRHS.pPtr);
    }
    bool operator==(const BSTSmartPointer& arRHS) const { return pPtr == arRHS.pPtr; }

    T* pPtr;
};

// src: PC_PDB_2019 (the key-only storage policy of a scatter-table set)
struct BSTSetKeyValuePolicy
{
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry;

// A set's entry holds the key only (16 bytes: key, next).
template <class Key, class Value>
struct BSTScatterTableEntry<Key, Value, BSTSetKeyValuePolicy>
{
    BSTScatterTableEntry(const Key& akKey, const Value&, BSTScatterTableEntry* apNext) : key(akKey), pNext(apNext) {}
    const Value& GetValue() const { return key; }
    void SetValue(const Value&) {}

    Key key;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pPtr), 0);
        return uiHash;
    }
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->GetValue());
                        pCurrent->SetValue(aValue);
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr_t;
typedef BSTScatterTableTraits<ObjectPtr_t, ObjectPtr_t, BSTSetKeyValuePolicy, BSTScatterTableDefaultHashPolicy<ObjectPtr_t>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<ObjectPtr_t, ObjectPtr_t, BSTSetKeyValuePolicy> >, 8>
    ObjectSetTraits_t;
typedef BSTScatterTableKernel<ObjectSetTraits_t> ObjectSetKernel_t;

// src: PC_PDB_2019 0x1412fbef0
template bool ObjectSetKernel_t::SetAt<ObjectSetKernel_t::NoOpPreviousValueFunctor>(
    ObjectSetKernel_t::Entry* apTable, unsigned int auiHashValue, const ObjectSetKernel_t::Key& aKey, const ObjectSetKernel_t::Value& aValue, ObjectSetKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler

// @f4 0x1412fc3b0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler {
struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_HitRegistrationList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(SmartPtr* dst, const SmartPtr* src);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_HitRegistrationList(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler

// @f4 0x1412fc550
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2 {
struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyRegistrationList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(SmartPtr* dst, const SmartPtr* src);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_MagicEffectApplyRegistrationList(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2

// @f4 0x1412fc6f0
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3 {
struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

struct ScatterEntry {
    uint64_t key;
    SmartPtr value;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, const SmartPtr& newValue, ScatterEntry* nextEntry)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_RadiationDamageRegistrationList(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(SmartPtr* dst, const SmartPtr* src);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x1412fc3b0
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(ScatterEntry* entries, uint32_t hash, const uint64_t* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_RadiationDamageRegistrationList(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3

// @f4 0x1412fc890
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_Object_BSTSetKeyValuePolicy(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler

// @f4 0x1412fc920
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_HitFilterSet(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_HitFilterSet(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2

// @f4 0x1412fc9b0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_MagicEffectApplyFilterSet(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3

// @f4 0x1412fca40
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler {
struct Table
{
    char pad00[0x20];
    void* entries;              // 0x20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler(Table* table, void* entries, uint32_t hash, const uint64_t* key, void* value, void* extra);
void BSTScatterTableBase_Rehash_HitRegistrationList(Table* table);

static inline uint32_t Hash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// Inserts the key, growing the table with BSTScatterTableBase_Rehash_HitRegistrationList until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler(Table* table, const uint64_t* key, void* value, void* extra)
{
    uint32_t hash = Hash(*key);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler(table, table->entries, hash, key, value, extra))
        BSTScatterTableBase_Rehash_HitRegistrationList(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler

// @f4 0x1412fcad0
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_MagicEffectApplyRegistrationList(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_MagicEffectApplyRegistrationList(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_2

// @f4 0x1412fcb60
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_RadiationDamageRegistrationList(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_3

// @f4 0x1412fd2e0
namespace ns_std_Func_class_Do_alloc_RadiationDamageRegistrationList {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_RadiationDamageRegistrationList;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
struct ScriptArrayCallbackImpl_898abd29 {
    explicit ScriptArrayCallbackImpl_898abd29(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_RadiationDamageRegistrationList), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_898abd29_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_898abd29));
    function->impl = new (block) ScriptArrayCallbackImpl_898abd29(*lambda);
}
}   // namespace ns_std_Func_class_Do_alloc_RadiationDamageRegistrationList

// @f4 0x1412fd510
namespace ns_std_Func_class_Reset_alloc_lambda_39ffcfa6 {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_lambda_39ffcfa6;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
struct ScriptArrayCallbackImpl_39ffcfa6 {
    explicit ScriptArrayCallbackImpl_39ffcfa6(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_lambda_39ffcfa6), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_39ffcfa6da85b565c1035d777af94bf4>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_39ffcfa6_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_39ffcfa6));
    function->impl = new (block) ScriptArrayCallbackImpl_39ffcfa6(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_lambda_39ffcfa6

// @f4 0x1412fd670
namespace ns_std_Func_class_Reset_alloc_RadiationDamageRegistrationList {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_RadiationDamageRegistrationList;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object is built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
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
struct ScriptArrayCallbackImpl_898abd29 {
    explicit ScriptArrayCallbackImpl_898abd29(const ScriptArrayCallbackLambda3& lambda)
        : vtable(&std_Func_impl_vftable_RadiationDamageRegistrationList), callee(lambda) {}
    const void* vtable;
    ScriptArrayCallbackLambda3 callee;
    ThreadScrapAllocatorCopy allocator;
};

// std::function<bool(BSScrapArray<BSScript::Variable>&)> with BSTThreadScrapSTLAllocator: the impl pointer is at 0x18.
struct ScriptArrayCallbackFunction {
    void* storage[3];
    void* impl;
};

// src: RTTI (vtable std::_Func_impl<_Callable_obj<lambda_898abd2961a84fe7b4220d0b27c32717>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>; std::function::_Reset_alloc): stores a copy of the lambda in a block from
// the thread's scrap heap as the function's target
void ThreadScrapFunction_898abd29_ResetAlloc(ScriptArrayCallbackFunction* function, const ScriptArrayCallbackLambda3* lambda)
{
    ThreadScrapSTLAllocator allocator;
    void* block = allocator.allocate(sizeof(ScriptArrayCallbackImpl_898abd29));
    function->impl = new (block) ScriptArrayCallbackImpl_898abd29(*lambda);
}
}   // namespace ns_std_Func_class_Reset_alloc_RadiationDamageRegistrationList

// @f4 0x1412fda10
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_ctor

// @f4 0x1412fda30
namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_ctor

// @f4 0x1412fde60
namespace ns_BSTScatterTableDefaultKVStorage_ctor_HitFilterSet {
extern "C" void BSScript_Object_IncRef(void* ptr);

struct RefCounted {
    volatile long refCount;
};

struct Result {
    void* ptr0;
    RefCounted* ptr8;
};

extern "C" Result* BSTScatterTableDefaultKVStorage_ctor_HitFilterSet(Result* self, void** src, RefCounted** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        BSScript_Object_IncRef(v2);
    }
    RefCounted* r = *src2;
    self->ptr8 = r;
    RefCounted* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_HitFilterSet

// @f4 0x1412fdeb0
namespace ns_BSTScatterTableDefaultKVStorage_ctor_MagicEffectApplyFilterSet {
extern "C" void BSScript_Object_IncRef(void* ptr);

struct RefCounted {
    volatile long refCount;
};

struct Result {
    void* ptr0;
    RefCounted* ptr8;
};

extern "C" Result* BSTScatterTableDefaultKVStorage_ctor_MagicEffectApplyFilterSet(Result* self, void** src, RefCounted** src2)
{
    void* v = *src;
    self->ptr0 = v;
    void* v2 = *src;
    if (v2 != nullptr) {
        BSScript_Object_IncRef(v2);
    }
    RefCounted* r = *src2;
    self->ptr8 = r;
    RefCounted* r2 = *src2;
    if (r2 != nullptr) {
        _InterlockedIncrement(&r2->refCount);
    }
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_MagicEffectApplyFilterSet

// @f4 0x1412fdf60
namespace ns_BSTScatterTableEntry_ctor_Object_BSTSetKeyValuePolicy {
extern "C" void BSScript_Object_IncRef(void* self);

struct BSTScatterTableEntry_ctor_Object_BSTSetKeyValuePolicy_Result {
    void* unk00;
    void* unk08;
};

extern "C" BSTScatterTableEntry_ctor_Object_BSTSetKeyValuePolicy_Result* BSTScatterTableEntry_ctor_Object_BSTSetKeyValuePolicy(BSTScatterTableEntry_ctor_Object_BSTSetKeyValuePolicy_Result* self, void* param_rdx, void** param_r8)
{
    void* value = *param_r8;
    self->unk00 = value;
    if (*param_r8 != nullptr) {
        BSScript_Object_IncRef(*param_r8);
        self->unk08 = param_rdx;
    } else {
        self->unk08 = param_rdx;
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_Object_BSTSetKeyValuePolicy

// @f4 0x1412fdfb0
namespace ns_BSTScatterTableEntry_ctor_HitFilterSet {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_HitFilterSet(char* arg0, char* arg1, char* arg2, char* arg3)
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
}   // namespace ns_BSTScatterTableEntry_ctor_HitFilterSet

// @f4 0x1412fe010
namespace ns_BSTScatterTableEntry_ctor_MagicEffectApplyFilterSet {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_MagicEffectApplyFilterSet(char* arg0, char* arg1, char* arg2, char* arg3)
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
}   // namespace ns_BSTScatterTableEntry_ctor_MagicEffectApplyFilterSet

// @f4 0x1412fe230
namespace ns_BSTSetKeyValuePolicy_ctor {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTSetKeyValuePolicy_ctor(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>(arg1);
    *reinterpret_cast<char**>(arg0) = value1;
    char* value2 = *reinterpret_cast<char**>(arg1);
    if (value2 != 0) {
        BSScript_Object_IncRef(value2);
    }
    return arg0;
}
}   // namespace ns_BSTSetKeyValuePolicy_ctor

// @f4 0x1412fe4d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_ctor

// @f4 0x1412fe510
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_ctor

// @f4 0x1412fe550
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_ctor

// @f4 0x1412fe590
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_ctor

// @f4 0x1412fe5d0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_ctor {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_vftable;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_ctor

// @f4 0x1412fea30
namespace ns_GameScript_HitFilterSet_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker {
    uint32_t value;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : value(0)
{
}
}   // namespace ns_GameScript_HitFilterSet_ctor

// @f4 0x1412feae0
namespace ns_GameScript_MagicEffectApplyFilterSet_ctor {
struct ArrayHeap;
struct ArrayCount;
void BSTArrayHeapAllocator_ctor(ArrayHeap* heap) throw();
void BSTArrayBase_ctor(ArrayCount* count) throw();

// The heap block of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayHeap {
    void* data;
    uint32_t capacity;
    ArrayHeap() { BSTArrayHeapAllocator_ctor(this); }
};

// The count of an array; its constructor is the shared one.  src: BSTArray.h note
struct ArrayCount {
    uint32_t size;
    ArrayCount() { BSTArrayBase_ctor(this); }
};

// src: reasoned name
struct Array {
    ArrayHeap heap;
    ArrayCount count;
};

// A value (starts at zero) and an array.  src: reasoned name
struct Tracker {
    uint32_t value;
    Array array;

    Tracker();
};

Tracker::Tracker()
    : value(0)
{
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_ctor

// @f4 0x1412feb70
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_dtor {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_HitFilterArray::BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_dtor

// @f4 0x1412febb0
namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_dtor {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_dtor

// @f4 0x1412feeb0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_HitFilterSet {
extern "C" void GameScript_HitFilterSet_scalar_deleting_dtor(void* self, int flag);
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTScatterTableDefaultKVStorage_dtor_HitFilterSet_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(BSTScatterTableDefaultKVStorage_dtor_HitFilterSet_Struct* self)
{
    void* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(ref)) == 0) {
            GameScript_HitFilterSet_scalar_deleting_dtor(ref, 1);
        }
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        if (BSScript_Object_DecRef(obj) == 0) {
            BSScript_Object_dtor(obj);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_HitFilterSet

// @f4 0x1412fef30
namespace ns_BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet {
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(void* self, int flag);
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct BSTScatterTableDefaultKVStorage_dtor_HitFilterSet_Struct {
    void* unk00;
    void* unk08;
};

extern "C" void BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(BSTScatterTableDefaultKVStorage_dtor_HitFilterSet_Struct* self)
{
    void* ref = self->unk08;
    if (ref != nullptr) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(ref)) == 0) {
            GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(ref, 1);
        }
    }
    void* obj = self->unk00;
    if (obj != nullptr) {
        if (BSScript_Object_DecRef(obj) == 0) {
            BSScript_Object_dtor(obj);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, obj, false);
        }
    }
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet

// @f4 0x1412fefb0
namespace ns_BSTScatterTableDefaultKVStorage_dtor_HitRegistrationList {
extern int MemoryManager_Instance_uiinitFence; extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_HitFilterSet(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_HitFilterSet();
struct SharedBlock { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder { void* owner; SharedBlock* block; void Release(); };
void SharedHolder::Release() { SharedBlock* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_HitFilterSet(b->data, &BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true); if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(b, false); } }
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_HitRegistrationList

// @f4 0x1412ff010
namespace ns_BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyRegistrationList {
extern int MemoryManager_Instance_uiinitFence; extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet();
struct SharedBlock { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder { void* owner; SharedBlock* block; void Release(); };
void SharedHolder::Release() { SharedBlock* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(b->data, &BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true); if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(b, false); } }
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyRegistrationList

// @f4 0x1412ff070
namespace ns_BSTScatterTableDefaultKVStorage_dtor_RadiationDamageRegistrationList {
extern int MemoryManager_Instance_uiinitFence; extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* pool, int* state);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* p, void (*fn)(), bool flag); void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy();
struct SharedBlock { volatile long refCount; uint32_t pad; uint64_t pad2; char data[1]; };
struct SharedHolder { void* owner; SharedBlock* block; void Release(); };
void SharedHolder::Release() { SharedBlock* b = block; if (b && _InterlockedDecrement(&b->refCount) == 0) { BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(b->data, &BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true); if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence); ((MemoryManager*)MemoryManager_Instance_cbuffer)->Deallocate(b, false); } }
}   // namespace ns_BSTScatterTableDefaultKVStorage_dtor_RadiationDamageRegistrationList

// @f4 0x1412ff0d0
namespace ns_BSTScatterTableEntry_dtor_Object_BSTSetKeyValuePolicy {
uint32_t BSScript_Object_DecRef(char*);
void BSScript_Object_dtor(char*);
void MemoryManager_UpdateInitState(char*, uint32_t*);
void MemoryManager_Deallocate(char*, char*, uint32_t);
extern char MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableEntry_dtor_Object_BSTSetKeyValuePolicy(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>(arg0);
    *reinterpret_cast<char**>((arg0 + 0x8)) = 0;
    if (value1 != 0) {
        uint32_t result2 = BSScript_Object_DecRef(value1);
        if (result2 == 0) {
            BSScript_Object_dtor(value1);
            uint32_t value4 = MemoryManager_Instance_uiinitFence;
            if (value4 != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value1, 0);
        }
        return;
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_Object_BSTSetKeyValuePolicy

// @f4 0x1412ff160
namespace ns_BSTScatterTableEntry_dtor_HitRegistrationList {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(void* entry, void* value);
void BSTScatterTableBase_KillTable_HitFilterSet(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap {
    uint64_t unk00;
};

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_HitRegistrationList(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_HitFilterSet(&block->map, BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_HitRegistrationList

// @f4 0x1412ff1d0
namespace ns_BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(void* entry, void* value);
void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap {
    uint64_t unk00;
};

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(&block->map, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList

// @f4 0x1412ff240
namespace ns_BSTScatterTableEntry_dtor_RadiationDamageRegistrationList {
// Releases a reference to a shared hash map block and frees it when the last reference goes away.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct SharedMap;

typedef void (*SharedMapVisitor)(void* entry, void* value);

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* entry, void* value);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(SharedMap* map, SharedMapVisitor visitor, bool freeEntries);

struct SharedMap {
    uint64_t unk00;
};

struct SharedMapBlock {
    volatile long refCount;
    uint32_t unk04;
    uint64_t unk08;
    SharedMap map;
};

struct SharedMapHandle {
    uint64_t unk00;
    SharedMapBlock* block;
    uint64_t cursor;
};

void BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(SharedMapHandle* handle)
{
    SharedMapBlock* block = handle->block;
    handle->cursor = 0;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&block->map, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(block, false);
    }
}
}   // namespace ns_BSTScatterTableEntry_dtor_RadiationDamageRegistrationList

// @f4 0x1412ff3b0
namespace ns_BSTSetKeyValuePolicy_dtor_BSTSmartPointer {
extern "C" int BSScript_Object_DecRef(void* self);
extern "C" void BSScript_Object_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" uint8_t MemoryManager_Instance_cbuffer;

struct GameScript_CleanupListFunctor_dtor_Struct
{
    void* unk00;
};

extern "C" void BSTSetKeyValuePolicy_dtor_BSTSmartPointer(GameScript_CleanupListFunctor_dtor_Struct* self)
{
    void* ptr = self->unk00;
    if (ptr == nullptr) {
        return;
    }
    if (BSScript_Object_DecRef(ptr) != 0) {
        return;
    }
    BSScript_Object_dtor(ptr);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, false);
}
}   // namespace ns_BSTSetKeyValuePolicy_dtor_BSTSmartPointer

// @f4 0x1412ff460
namespace ns_BSTSmartPointer_dtor_HitRegistrationList {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_HitFilterSet_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_HitFilterSet(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_HitRegistrationList(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_HitFilterSet(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_HitFilterSet_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_HitRegistrationList

// @f4 0x1412ff4e0
namespace ns_BSTSmartPointer_dtor_MagicEffectApplyRegistrationList {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_MagicEffectApplyRegistrationList(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_MagicEffectApplyRegistrationList

// @f4 0x1412ff540
namespace ns_BSTSmartPointer_dtor_RadiationDamageRegistrationList {
struct MemoryManager;

struct RefCounted
{
    long refCount;
    uint8_t unknown004[0xC];
    uint8_t unknown010;
};

struct Reference
{
    RefCounted* object;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy_address[];
extern MemoryManager MemoryManager_Instance_cbuffer;

extern "C" long _InterlockedDecrement(long* addend);

void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(uint8_t* object, unsigned char* info, bool flag);
void MemoryManager_UpdateInitState(MemoryManager* pool, int* state);
void MemoryManager_Deallocate(MemoryManager* pool, void* object, int flags);

void BSTSmartPointer_dtor_RadiationDamageRegistrationList(Reference* reference)
{
    RefCounted* object = reference->object;
    if (object == NULL)
        return;
    if (_InterlockedDecrement(&object->refCount) != 0)
        return;
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(&object->unknown010, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy_address, true);
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
}
}   // namespace ns_BSTSmartPointer_dtor_RadiationDamageRegistrationList

// @f4 0x1412ff5a0
namespace ns_BSTThreadScrapFunction_dtor_HitRegistrationList {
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
    void BSTThreadScrapFunction_dtor_HitRegistrationList();
};

void ObjectStub::BSTThreadScrapFunction_dtor_HitRegistrationList()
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
}   // namespace ns_BSTThreadScrapFunction_dtor_HitRegistrationList

// @f4 0x1412ff5f0
namespace ns_BSTThreadScrapFunction_dtor_MagicEffectApplyRegistrationList {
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
    void BSTThreadScrapFunction_dtor_MagicEffectApplyRegistrationList();
};

void ObjectStub::BSTThreadScrapFunction_dtor_MagicEffectApplyRegistrationList()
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
}   // namespace ns_BSTThreadScrapFunction_dtor_MagicEffectApplyRegistrationList

// @f4 0x1412ff640
namespace ns_BSTThreadScrapFunction_dtor_RadiationDamageRegistrationList {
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
    void BSTThreadScrapFunction_dtor_RadiationDamageRegistrationList();
};

void ObjectStub::BSTThreadScrapFunction_dtor_RadiationDamageRegistrationList()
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
}   // namespace ns_BSTThreadScrapFunction_dtor_RadiationDamageRegistrationList

// @f4 0x1412ff6f0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_dtor

// @f4 0x1412ff710
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_dtor

// @f4 0x1412ff730
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_dtor

// @f4 0x1412ff750
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_dtor

// @f4 0x1412ff770
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_dtor

// @f4 0x1412ff790
namespace ns_GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_dtor {
extern "C" void* GameScript_DispatchAndClean_vftable_HitRegistrationList;
extern "C" void* TESObjectREFRDef_IAliasFunctor_vftable;

typedef void (*FUN_VTABLE_FUNC)(void*, uint8_t);

struct Node {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node* next;
};

struct Obj {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    Node node;
};

extern "C" void GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_dtor(Obj* self)
{
    Node* node = &self->node;
    self->vtable = &GameScript_DispatchAndClean_vftable_HitRegistrationList;

    Node* p = node->next;
    if (p != nullptr) {
        FUN_VTABLE_FUNC fn = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(p->vtable)[4]);
        fn(p, p != node ? 1 : 0);
        node->next = nullptr;
    }

    p = node->next;
    if (p != nullptr) {
        FUN_VTABLE_FUNC fn = reinterpret_cast<FUN_VTABLE_FUNC>(
            reinterpret_cast<void**>(p->vtable)[4]);
        fn(p, p != node ? 1 : 0);
        node->next = nullptr;
    }

    self->vtable = &TESObjectREFRDef_IAliasFunctor_vftable;
}
}   // namespace ns_GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_dtor

// @f4 0x1412ff800
namespace ns_GameScript_DispatchAndClean_dtor_MagicEffectApplyRegistrationList {
extern "C" void* GameScript_DispatchAndClean_vftable_MagicEffectApplyRegistrationList;
extern "C" void* TESObjectREFRDef_IAliasFunctor_vftable;

struct Cls {
    void* vtable;
    uint8_t unk08[0x10];
    void* vtable18;
    uint8_t unk20[0x10];
    void* ptr30;
};

extern "C" void GameScript_DispatchAndClean_dtor_MagicEffectApplyRegistrationList(Cls* self)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self) + 0x18;
    self->vtable = &GameScript_DispatchAndClean_vftable_MagicEffectApplyRegistrationList;
    void* p = *reinterpret_cast<void**>(base + 0x18);
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    p = *reinterpret_cast<void**>(base + 0x18);
    if (p != nullptr) {
        void** vt = *reinterpret_cast<void***>(p);
        bool flag = (p != base);
        reinterpret_cast<void(*)(void*, bool)>(vt[4])(p, flag);
        *reinterpret_cast<void**>(base + 0x18) = nullptr;
    }
    self->vtable = &TESObjectREFRDef_IAliasFunctor_vftable;
}
}   // namespace ns_GameScript_DispatchAndClean_dtor_MagicEffectApplyRegistrationList

// @f4 0x1412ff910
namespace ns_std_Func_class_dtor_HitRegistrationList {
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
void std_Func_class_dtor_HitRegistrationList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_HitRegistrationList

// @f4 0x1412ff940
namespace ns_std_Func_class_dtor_MagicEffectApplyRegistrationList {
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
void std_Func_class_dtor_MagicEffectApplyRegistrationList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_MagicEffectApplyRegistrationList

// @f4 0x1412ff970
namespace ns_std_Func_class_dtor_RadiationDamageRegistrationList {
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
void std_Func_class_dtor_RadiationDamageRegistrationList(OwnerBlock239D* self)
{
    OwnedBlock239D* block = self->owned;

    if (block != NULL) {
        block->releaseOwner(static_cast<const void*>(block) != static_cast<const void*>(self));
        self->owned = NULL;
    }
}
}   // namespace ns_std_Func_class_dtor_RadiationDamageRegistrationList

// @f4 0x1412ffa00
namespace ns_std_function_dtor_HitRegistrationList {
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
    void std_function_dtor_HitRegistrationList();
};

void ObjectStub::std_function_dtor_HitRegistrationList()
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
}   // namespace ns_std_function_dtor_HitRegistrationList

// @f4 0x1412ffa50
namespace ns_std_function_dtor_MagicEffectApplyRegistrationList {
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
    void std_function_dtor_MagicEffectApplyRegistrationList();
};

void ObjectStub::std_function_dtor_MagicEffectApplyRegistrationList()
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
}   // namespace ns_std_function_dtor_MagicEffectApplyRegistrationList

// @f4 0x1412ffaa0
namespace ns_std_function_dtor_RadiationDamageRegistrationList {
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
    void std_function_dtor_RadiationDamageRegistrationList();
};

void ObjectStub::std_function_dtor_RadiationDamageRegistrationList()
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
}   // namespace ns_std_function_dtor_RadiationDamageRegistrationList

// @f4 0x1412ffb50
namespace ns_GameScript_HitFilterSet_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void GameScript_HitFilterSet_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_GameScript_HitFilterSet_dtor

// @f4 0x1412ffc00
namespace ns_GameScript_MagicEffectApplyFilterSet_dtor {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void GameScript_MagicEffectApplyFilterSet_dtor(char* apThis)
{
	Array* pArray = reinterpret_cast<Array*>(apThis + 8);
	if (pArray->kAlloc.data)
	{
		pArray->kAlloc.Deallocate();
		pArray->kBase.size = 0;
	}
	BSTArrayBase_dtor(&pArray->kBase);
	BSTArrayHeapAllocator_dtor(&pArray->kAlloc);
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_dtor

// @f4 0x1412ffca0
namespace ns_BSTScatterTableEntry_operator_assign_HitFilterSet {
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* self);
extern "C" void GameScript_HitFilterSet_scalar_deleting_dtor(void* self, int32_t flag);

struct RefCounted {
    volatile long refCount;
};

struct Obj {
    uint64_t unk00;
    RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" Obj* BSTScatterTableEntry_operator_assign_HitFilterSet(Obj* self, Obj* other)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(self);

    RefCounted* src = other->ptr08;
    RefCounted* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_HitFilterSet_scalar_deleting_dtor(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_HitFilterSet

// @f4 0x1412ffd00
namespace ns_BSTScatterTableEntry_operator_assign_MagicEffectApplyFilterSet {
extern "C" void BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(void* self);
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(void* self, int32_t flag);

struct RefCounted {
    volatile long refCount;
};

struct Obj {
    uint64_t unk00;
    RefCounted* ptr08;
    uint64_t unk10;
};

extern "C" Obj* BSTScatterTableEntry_operator_assign_MagicEffectApplyFilterSet(Obj* self, Obj* other)
{
    BSTSmartPointer_operator_assign_BSScript_BGSGameScriptAnimCallbackMgr(self);

    RefCounted* src = other->ptr08;
    RefCounted* old = self->ptr08;
    if (src != old) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        self->ptr08 = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(old, 1);
            }
        }
    }

    self->unk10 = other->unk10;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_MagicEffectApplyFilterSet

// @f4 0x1412ffd60
namespace ns_BSTScatterTableEntry_operator_assign_HitRegistrationList {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_operator_assign_HitRegistrationList(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_HitRegistrationList

// @f4 0x1412ffda0
namespace ns_BSTScatterTableEntry_operator_assign_MagicEffectApplyRegistrationList {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_operator_assign_MagicEffectApplyRegistrationList(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_MagicEffectApplyRegistrationList

// @f4 0x1412ffde0
namespace ns_BSTScatterTableEntry_operator_assign_RadiationDamageRegistrationList {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
};

void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(uint64_t* destination, uint64_t* source);

Object* BSTScatterTableEntry_operator_assign_RadiationDamageRegistrationList(Object* object, Object* source)
{
    object->unknown000 = source->unknown000;
    BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(&object->unknown008, &source->unknown008);
    object->unknown010 = source->unknown010;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_RadiationDamageRegistrationList

// @f4 0x1412ffe20
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler {
struct RefObject
{
    long refCount;
};

struct RefPointer
{
    RefObject* pointer;
};

void GameScript_HitFilterSet_scalar_deleting_dtor(RefObject* object, int decrement);

RefPointer* BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler(RefPointer* target, RefPointer* source)
{
    RefObject* newPointer = source->pointer;
    RefObject* oldPointer = target->pointer;
    if (newPointer != oldPointer)
    {
        if (newPointer != NULL)
            _InterlockedIncrement(&newPointer->refCount);
        target->pointer = newPointer;
        if (oldPointer != NULL)
        {
            if (_InterlockedDecrement(&oldPointer->refCount) == 0)
                GameScript_HitFilterSet_scalar_deleting_dtor(oldPointer, 1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler

// @f4 0x1412ffe60
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_2 {
void GameScript_HitFilterSet_scalar_deleting_dtor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_2(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                GameScript_HitFilterSet_scalar_deleting_dtor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_2

// @f4 0x1412ffea0
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_HitFilterSet;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_HitFilterSet(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_HitFilterSet(previous->payload, &BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler

// @f4 0x1412fff20
namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler_2 {
// BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler_2: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_HitFilterSet and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_HitFilterSet(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_HitFilterSet(BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler_2(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler_2(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler_2

// @f4 0x1412fffa0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_3 {
// BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_3: counted-pointer assignment: takes a reference on the new object, then drops
// the old one (destroying it with the last reference).

struct CountedBlock
{
    void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(unsigned int a_flags);

    long refCount;
};

struct CountedBlockPtr
{
    CountedBlockPtr* BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_3(const CountedBlockPtr& a_other);

    CountedBlock* ptr;
};

CountedBlockPtr* CountedBlockPtr::BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_3(const CountedBlockPtr& a_other)
{
    CountedBlock* incoming = a_other.ptr;
    CountedBlock* old = ptr;
    if (incoming != old) {
        if (incoming) {
            _InterlockedIncrement(&incoming->refCount);
        }
        ptr = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0) {
            old->GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(1);
        }
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_3

// @f4 0x1412fffe0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_4 {
extern "C" void GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(void* self, uint32_t flag);

struct RefCounted {
    long refCount;
};

extern "C" RefCounted** BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_4(RefCounted** self, RefCounted* ptr)
{
    RefCounted* old = *self;
    if (ptr != old) {
        if (ptr != nullptr) {
            _InterlockedIncrement(&ptr->refCount);
        }
        *self = ptr;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(old, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_4

// @f4 0x141300020
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(previous->payload, &BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5

// @f4 0x1413000a0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_6 {
// BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_6: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_6(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_6(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_6

// @f4 0x141300120
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7 {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(previous->payload, &BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7

// @f4 0x1413001a0
namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_8 {
// BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_8: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_8(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_8(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_8

// @f4 0x141300780
namespace ns_GameScript_DispatchAndClean_operator_call_HitRegistrationList {
extern "C" const char* BGSRefAlias_CollType;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class HitRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void GameScript_GetFromMapCallAndClear_HitRegistrationList_function(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300780
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::HitRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == BGSRefAlias_CollType)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        GameScript_GetFromMapCallAndClear_HitRegistrationList_function(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace ns_GameScript_DispatchAndClean_operator_call_HitRegistrationList

// @f4 0x141300800
namespace ns_GameScript_DispatchAndClean_operator_call_MagicEffectApplyRegistrationList {
extern "C" const char* BGSRefAlias_CollType;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class MagicEffectApplyRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void GameScript_GetFromMapCallAndClear_MagicEffectApplyRegistrationList_function(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300800
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::MagicEffectApplyRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == BGSRefAlias_CollType)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        GameScript_GetFromMapCallAndClear_MagicEffectApplyRegistrationList_function(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace ns_GameScript_DispatchAndClean_operator_call_MagicEffectApplyRegistrationList

// @f4 0x141300880
namespace ns_GameScript_DispatchAndClean_operator_call_RadiationDamageRegistrationList {
extern "C" const char* BGSRefAlias_CollType;

namespace BSContainer {
    enum ForEachResult { kStop = 0, kContinue = 1 };
}

struct BSFixedString {
    const char* pData;
};

class BGSBaseAlias {
public:
    virtual ~BGSBaseAlias();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual const BSFixedString& GetAliasType() const;
};

class BGSRefAlias : public BGSBaseAlias {};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual uint64_t GetInvalidHandle() const;
    virtual uint64_t GetHandleForObject(uint32_t auiTypeID, const void* apObject) const;
};

namespace GameScript {
    namespace Internal { class RadiationDamageRegistrationList; }
    struct RegistrationMap;
    struct RegistrationCallback;
}

extern "C" void GameScript_GetFromMapCallAndClear_RadiationDamageRegistrationList_function(GameScript::RegistrationMap& arMap, const uint64_t& arHandle, const GameScript::RegistrationCallback& arCallback);

namespace GameScript {
    template <typename T>
    class DispatchAndClean {
    public:
        virtual BSContainer::ForEachResult operator()(const BGSRefAlias& arRefAlias);
        IObjectHandlePolicy* pHandlePolicy;
        RegistrationMap* pMap;
        uint8_t kCallback[0x28];
    };

    // src: PC_PDB_2019 0x141300880
    template <>
    BSContainer::ForEachResult DispatchAndClean<Internal::RadiationDamageRegistrationList>::operator()(const BGSRefAlias& arRefAlias) {
        pHandlePolicy->GetInvalidHandle();
        uint64_t uiHandle;
        if (&arRefAlias && arRefAlias.GetAliasType().pData == BGSRefAlias_CollType)
            uiHandle = pHandlePolicy->GetHandleForObject(0xA5, &arRefAlias);
        else
            uiHandle = pHandlePolicy->GetHandleForObject(0xA1, &arRefAlias);
        GameScript_GetFromMapCallAndClear_RadiationDamageRegistrationList_function(*pMap, uiHandle, *reinterpret_cast<const RegistrationCallback*>(kCallback));
        return BSContainer::kContinue;
    }
}
}   // namespace ns_GameScript_DispatchAndClean_operator_call_RadiationDamageRegistrationList

// @f4 0x141300930
namespace ns_std_Func_class_operator_call_HitRegistrationList {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_HitRegistrationList(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_HitRegistrationList

// @f4 0x141300950
namespace ns_std_Func_class_operator_call_MagicEffectApplyRegistrationList {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_MagicEffectApplyRegistrationList(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_MagicEffectApplyRegistrationList

// @f4 0x141300970
namespace ns_std_Func_class_operator_call_RadiationDamageRegistrationList {
namespace std
{
	__declspec(dllimport) __declspec(noreturn) void _Xbad_function_call();
}
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2();
};

void std_Func_class_operator_call_RadiationDamageRegistrationList(char* apThis)
{
	Virtual3* pImpl = *reinterpret_cast<Virtual3**>(apThis + 0x18);
	if (!pImpl)
		std::_Xbad_function_call();
	pImpl->F2();
}
}   // namespace ns_std_Func_class_operator_call_RadiationDamageRegistrationList

// @f4 0x141300a00
namespace ns_BSTEventSink_BGSRadiationDamageEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BGSRadiationDamageEvent;

// src: RTTI (BSTEventSink<BGSRadiationDamageEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BGSRadiationDamageEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BGSRadiationDamageEvent>::BSTEventSink_BGSRadiationDamageEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BGSRadiationDamageEvent_scalar_deleting_dtor

// @f4 0x141300a50
namespace ns_BSTEventSink_TESMagicEffectApplyEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct TESMagicEffectApplyEvent;

// src: RTTI (BSTEventSink<TESMagicEffectApplyEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_TESMagicEffectApplyEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<TESMagicEffectApplyEvent>::BSTEventSink_TESMagicEffectApplyEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_TESMagicEffectApplyEvent_scalar_deleting_dtor

// @f4 0x141300aa0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Object {
struct Object;

struct Object
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSScript_Object_dtor(void*);
int BSScript_Object_DecRef(void*, int);

Object* BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Object(Object* apArg1, int apArg2)
{
    void* value = apArg1->m0;
    apArg1->m8 = 0;
    if (value != 0)
    {
        int result = BSScript_Object_DecRef(value, apArg2);
        if (result == 0)
        {
            BSScript_Object_dtor(value);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value, 0);
        }
    }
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BSScript_Object

// @f4 0x141300b50
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HitFilterSet {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_HitFilterSet(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_HitFilterSet(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HitFilterSet

// @f4 0x141300bb0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicEffectApplyFilterSet {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(void*, int);

void* BSTScatterTableEntry_scalar_deleting_dtor_MagicEffectApplyFilterSet(void* apArg1, int apArg2)
{
    *(void**)((char*)apArg1 + 0x10) = 0;
    BSTScatterTableDefaultKVStorage_dtor_MagicEffectApplyFilterSet(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicEffectApplyFilterSet

// @f4 0x141300c10
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HitRegistrationList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_HitRegistrationList(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_HitRegistrationList(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_HitRegistrationList(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_HitRegistrationList

// @f4 0x141300c70
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicEffectApplyRegistrationList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_MagicEffectApplyRegistrationList(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_MagicEffectApplyRegistrationList(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_MagicEffectApplyRegistrationList

// @f4 0x141300cd0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadiationDamageRegistrationList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_RadiationDamageRegistrationList(void* apArg1, int apArg2)
{
    BSTScatterTableEntry_dtor_RadiationDamageRegistrationList(apArg1, apArg2);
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
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_RadiationDamageRegistrationList

// @f4 0x141300d30
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_06ae5809 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_06ae5809

// @f4 0x141300da0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_12ff1bd3 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_12ff1bd3

// @f4 0x141300e10
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_466dd68b {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_466dd68b

// @f4 0x141300e80
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_58947988 {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_58947988

// @f4 0x141300ef0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5f801f6d {
extern int MemoryManager_Instance_uiinitFence;       // memory manager init state
extern uint8_t MemoryManager_Instance_cbuffer[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct LocalCachedErrorMessageImpl {
    const void* const* vtable;
    void* capture;
    void* message;

    LocalCachedErrorMessageImpl* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(LocalCachedErrorMessageImpl* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
LocalCachedErrorMessageImpl* LocalCachedErrorMessageImpl::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_lambda_5f801f6d

// @f4 0x141300f60
namespace ns_GameScript_DispatchAndClean_scalar_deleting_dtor_HitRegistrationList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_DispatchAndClean_scalar_deleting_dtor_HitRegistrationList(void* apArg1, int apArg2)
{
    GameScript_DispatchAndClean_GameScript_Internal_HitRegistrationList_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_DispatchAndClean_scalar_deleting_dtor_HitRegistrationList

// @f4 0x141300fc0
namespace ns_GameScript_DispatchAndClean_scalar_deleting_dtor_MagicEffectApplyRegistrationList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_DispatchAndClean_dtor_MagicEffectApplyRegistrationList(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_DispatchAndClean_scalar_deleting_dtor_MagicEffectApplyRegistrationList(void* apArg1, int apArg2)
{
    GameScript_DispatchAndClean_dtor_MagicEffectApplyRegistrationList(apArg1, apArg2);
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
}   // namespace ns_GameScript_DispatchAndClean_scalar_deleting_dtor_MagicEffectApplyRegistrationList

// @f4 0x141301020
namespace ns_GameScript_DispatchAndClean_scalar_deleting_dtor_RadiationDamageRegistrationList {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_DispatchAndClean_dtor_RadiationDamageRegistrationList(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_DispatchAndClean_scalar_deleting_dtor_RadiationDamageRegistrationList(void* apArg1, int apArg2)
{
    GameScript_DispatchAndClean_dtor_RadiationDamageRegistrationList(apArg1, apArg2);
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
}   // namespace ns_GameScript_DispatchAndClean_scalar_deleting_dtor_RadiationDamageRegistrationList

// @f4 0x141301080
namespace ns_std_Func_base_scalar_deleting_dtor_HitRegistrationList {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_HitRegistrationList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_HitRegistrationList(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_HitRegistrationList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_HitRegistrationList

// @f4 0x1413010d0
namespace ns_std_Func_base_scalar_deleting_dtor_MagicEffectApplyRegistrationList {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_MagicEffectApplyRegistrationList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_MagicEffectApplyRegistrationList(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_MagicEffectApplyRegistrationList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_MagicEffectApplyRegistrationList

// @f4 0x141301120
namespace ns_std_Func_base_scalar_deleting_dtor_RadiationDamageRegistrationList {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_RadiationDamageRegistrationList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_base_scalar_deleting_dtor_RadiationDamageRegistrationList(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_RadiationDamageRegistrationList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_base_scalar_deleting_dtor_RadiationDamageRegistrationList

// @f4 0x141301170
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_39ffcfa6 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_39ffcfa6(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_39ffcfa6

// @f4 0x1413011c0
namespace ns_std_Func_impl_scalar_deleting_dtor_MagicEffectApplyRegistrationList {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_MagicEffectApplyRegistrationList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_MagicEffectApplyRegistrationList(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_MagicEffectApplyRegistrationList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_MagicEffectApplyRegistrationList

// @f4 0x141301210
namespace ns_std_Func_impl_scalar_deleting_dtor_HitRegistrationList {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_HitRegistrationList[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_HitRegistrationList(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_HitRegistrationList;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_HitRegistrationList

// @f4 0x141301260
namespace ns_std_Func_impl_scalar_deleting_dtor_RadiationDamageRegistrationList {
extern const unsigned char std_Func_base_vftable_RadiationDamageRegistrationList[];  // base vtable (_Func_base)
extern unsigned char MemoryManager_Instance_cbuffer[];        // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence;           // MemoryManager initFence

extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned int *fence);  // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// std::_Func_impl<...>::`scalar deleting destructor'  // src: PDB 1.10.155
void *std_Func_impl_scalar_deleting_dtor_RadiationDamageRegistrationList(void *thisPtr, int shouldDeallocate)
{
    *reinterpret_cast<const void **>(thisPtr) = std_Func_base_vftable_RadiationDamageRegistrationList;

    if (shouldDeallocate & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_RadiationDamageRegistrationList

// @f4 0x1413012b0
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b3fc61b5 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_b3fc61b5(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_b3fc61b5

// @f4 0x141301300
namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c09462a9 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_BSScrapArray[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_lambda_c09462a9(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_BSScrapArray;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_lambda_c09462a9

// @f4 0x141301350
namespace ns_GameScript_CombatEventHandler_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void GameScript_CombatEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_CombatEventHandler_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    GameScript_CombatEventHandler_dtor(apArg1, apArg2);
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
}   // namespace ns_GameScript_CombatEventHandler_scalar_deleting_dtor

// @f4 0x1413013b0
namespace ns_GameScript_HitFilterSet_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* GameScript_HitFilterSet_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    LocalBSTArray<void*> items;    // 0x08
};

void* Holder::GameScript_HitFilterSet_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_GameScript_HitFilterSet_scalar_deleting_dtor

// @f4 0x141301440
namespace ns_GameScript_Internal_HitRegistrationList_scalar_deleting_dtor {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_HitFilterSet(void* member);
void BSTScatterTableBase_KillTable_HitFilterSet(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_Internal_HitRegistrationList_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_HitFilterSet(object->members, BSTScatterTableKernel_NoOpFunctor_HitFilterSet, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_scalar_deleting_dtor

// @f4 0x1413014b0
namespace ns_GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~LocalBSTArray() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder
{
public:
    void* GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(uint32_t flags);

    static void operator delete(void* memory) throw()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
    }

    void* unknown00;                    // 0x00
    LocalBSTArray<void*> items;    // 0x08
};

void* Holder::GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor(uint32_t flags)
{
    this->Holder::~Holder();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_scalar_deleting_dtor

// @f4 0x141301540
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_scalar_deleting_dtor {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet(void* member);
void BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_Internal_MagicEffectApplyRegistrationList_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_MagicEffectApplyFilterSet(object->members, BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_scalar_deleting_dtor

// @f4 0x1413015b0
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_scalar_deleting_dtor {
struct ManagedObject {
    uint8_t header[0x10];
    uint8_t members[0x10];
};

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy(void* member);
void BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(void* members, void (*destroy)(void*), bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

void* GameScript_Internal_RadiationDamageRegistrationList_scalar_deleting_dtor(ManagedObject* object, uint32_t flags)
{
    BSTScatterTableBase_KillTable_Object_BSTSetKeyValuePolicy(object->members, BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy, true);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_scalar_deleting_dtor

// @f4 0x141301670
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Add {
// GameScript::`anonymous_namespace'::HitFilter
struct GameScript_Anonymous_namespace_HitFilter {
    uint64_t value0;
    uint64_t value1;
    uint64_t value2;
    uint64_t value3;
    uint64_t value4;
};

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(const GameScript_Anonymous_namespace_HitFilter& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a copy of item at the end; returns its index, or -1 when the block could not grow.
uint32_t GameScript_Anonymous_namespace_HitFilterArray::Add(const GameScript_Anonymous_namespace_HitFilter& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(GameScript_Anonymous_namespace_HitFilter));
    if (index != (uint32_t)-1) {
        new (&static_cast<GameScript_Anonymous_namespace_HitFilter*>(data)[index]) GameScript_Anonymous_namespace_HitFilter(item);
    }
    return index;
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Add

// @f4 0x141301700
namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Add {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Add

// @f4 0x141301780
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_AddUninitialized {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_HitFilterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(GameScript::`anonymous_namespace'::HitFilter) */);
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x1413017c0
namespace ns_BSTArray_AddUninitialized_MagicEffectApplyFilter {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(GameScript::`anonymous_namespace'::MagicEffectApplyFilter) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MagicEffectApplyFilter

// @f4 0x141301800
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScript_Object_BSTSetKeyValuePolicy {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScript_Object_BSTSetKeyValuePolicy(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScript_Object_BSTSetKeyValuePolicy

// @f4 0x141301850
namespace ns_BSTScatterTableHeapAllocator_Allocate_HitFilterSet {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_HitFilterSet(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_HitFilterSet

// @f4 0x1413018a0
namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicEffectApplyFilterSet {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MagicEffectApplyFilterSet(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicEffectApplyFilterSet

// @f4 0x1413018f0
namespace ns_BSTScatterTableHeapAllocator_Allocate_HitRegistrationList {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_HitRegistrationList(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_HitRegistrationList

// @f4 0x141301940
namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicEffectApplyRegistrationList {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_MagicEffectApplyRegistrationList(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_MagicEffectApplyRegistrationList

// @f4 0x141301990
namespace ns_BSTScatterTableHeapAllocator_Allocate_RadiationDamageRegistrationList {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_RadiationDamageRegistrationList(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_RadiationDamageRegistrationList

// @f4 0x141301cc0
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Clear {
struct GameScript_Anonymous_namespace_HitFilter;  // GameScript::`anonymous_namespace'::HitFilter

// BSTArray<GameScript::`anonymous_namespace'::HitFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_HitFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_HitFilterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_Clear

// @f4 0x141301cf0
namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Clear {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_GameScript_MagicEffectApplyFilter_BSTArrayHeapAllocator_Clear

// @f4 0x141301de0
namespace ns_BSTScatterTableKernel_ConstructEntry_Object_BSTSetKeyValuePolicy {
void BSScript_Object_IncRef(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_Object_BSTSetKeyValuePolicy(char* arg0, char* arg1, char* arg2)
{
    if (arg0 != 0) {
        char* value1 = *reinterpret_cast<char**>(arg2);
        *reinterpret_cast<char**>(arg0) = value1;
        char* value2 = *reinterpret_cast<char**>(arg2);
        if (value2 != 0) {
            BSScript_Object_IncRef(value2);
        }
        *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_Object_BSTSetKeyValuePolicy

// @f4 0x141301e20
namespace ns_BSTScatterTableKernel_ConstructEntry_HitFilterSet {
struct TargetObject
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
};

void BSScript_Object_IncRef(void* ptr);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_HitFilterSet(TargetObject* object, void* value, void** source, void** refCount)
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
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_HitFilterSet

// @f4 0x141301e80
namespace ns_BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet {
struct Resource;
struct CallbackTarget;

void BSScript_Object_IncRef(Resource* resource);

struct ResourceRef
{
    Resource* resource;

    void CopyFrom(const ResourceRef& source)
    {
        resource = source.resource;
        if (source.resource)
            BSScript_Object_IncRef(source.resource);
    }
};

struct CallbackRefCount
{
    long references;
};

struct CallbackLifetime
{
    CallbackRefCount* count;

    void CopyFrom(const CallbackLifetime& source)
    {
        count = source.count;
        if (source.count)
            _InterlockedIncrement(&source.count->references);
    }
};

struct ResourceCallback
{
    ResourceRef resource;
    CallbackLifetime lifetime;
    CallbackTarget* target;
};

void BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet(ResourceCallback* destination, CallbackTarget* target, const ResourceRef& resource, const CallbackLifetime& lifetime)
{
    if (destination)
    {
        destination->resource.CopyFrom(resource);
        destination->lifetime.CopyFrom(lifetime);
        destination->target = target;
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_MagicEffectApplyFilterSet

// @f4 0x141301f70
namespace ns_BSScript_TypeTraits_BGSProjectile_CreateVarFromValue {
void BSScript_Internal_CreateVarFromValue_BGSProjectile(void* apThis);

void* BSScript_TypeTraits_BGSProjectile_CreateVarFromValue(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_BGSProjectile(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_BGSProjectile_CreateVarFromValue

// @f4 0x141301f90
namespace ns_BSScript_TypeTraits_EffectSetting_CreateVarFromValue_BGSGameScriptCombatEventHandler {
void BSScript_Internal_CreateVarFromValue_EffectSetting_BGSGameScriptCombatEventHandler(void* apThis);

void* BSScript_TypeTraits_EffectSetting_CreateVarFromValue_BGSGameScriptCombatEventHandler(void* apThis)
{
	BSScript_Internal_CreateVarFromValue_EffectSetting_BGSGameScriptCombatEventHandler(apThis);
	return apThis;
}
}   // namespace ns_BSScript_TypeTraits_EffectSetting_CreateVarFromValue_BGSGameScriptCombatEventHandler

// @f4 0x141301fb0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScript_Object_BSTSetKeyValuePolicy {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BSScript_Object_BSTSetKeyValuePolicy(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BSScript_Object_BSTSetKeyValuePolicy

// @f4 0x141301ff0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_HitFilterSet {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_HitFilterSet(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_HitFilterSet

// @f4 0x141302030
namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicEffectApplyFilterSet {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_MagicEffectApplyFilterSet(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicEffectApplyFilterSet

// @f4 0x141302070
namespace ns_BSTScatterTableHeapAllocator_Deallocate_HitRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_HitRegistrationList(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_HitRegistrationList

// @f4 0x1413020b0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicEffectApplyRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_MagicEffectApplyRegistrationList(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_MagicEffectApplyRegistrationList

// @f4 0x1413020f0
namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadiationDamageRegistrationList {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_RadiationDamageRegistrationList(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_RadiationDamageRegistrationList

// @f4 0x1413023c0
namespace ns_BSTHashMapBase_GetAt_HitFilterSet {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_HitFilterSet(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_HitFilterSet

// @f4 0x141302420
namespace ns_BSTHashMapBase_GetAt_MagicEffectApplyFilterSet {
struct HashTable;

void BSCRC32_GenerateCRC_uint64(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_MagicEffectApplyFilterSet(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_MagicEffectApplyFilterSet

// @f4 0x1413024b0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3 {
// Hash table lookup: walks the chain of the bucket the hash selects and returns the entry holding the key, or null.

struct KeyedEntry
{
	uint64_t key;        // 00
	void* value;         // 08
	KeyedEntry* next;    // 10 (null: bucket unused)
};

struct KeyedTable
{
	KeyedEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(KeyedEntry* a_entries, uint32_t a_hash, const uint64_t& a_key);

	uint32_t unk00;        // 00
	uint32_t capacity;     // 04
	uint32_t unk08;        // 08
	uint32_t unk0C;        // 0C
	KeyedEntry* eolPtr;    // 10
};

KeyedEntry* KeyedTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3(KeyedEntry* a_entries, uint32_t a_hash, const uint64_t& a_key)
{
	KeyedEntry* result = 0;
	if (a_entries) {
		KeyedEntry* entry = &a_entries[a_hash & (capacity - 1)];
		if (entry && entry->next) {
			do {
				if (entry->key == a_key) {
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != eolPtr);
		}
	}
	return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_3

// @f4 0x141302510
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4 {
struct ScatterEntry
{
    const void* key;
    void* value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t freeCount;
    uint32_t capacity;
    uint32_t freeHint;
    ScatterEntry* endOfChain;

    ScatterEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(ScatterEntry* buckets, uint32_t hash, const void* const& key) const;
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4(ScatterEntry* buckets, uint32_t hash, const void* const& key) const
{
    ScatterEntry* found = 0;
    if (buckets)
    {
        const size_t mask = capacity - 1;
        ScatterEntry* entry = buckets + (mask & hash);
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == key)
                {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != endOfChain);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_4

// @f4 0x141302570
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_4

// @f4 0x1413025d0
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_5

// @f4 0x141302630
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6 {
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

    TableEntry* BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6(TableEntry* table, uint32_t hash, const uint64_t& key) const {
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
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_uint64_BSTSmartPointer_BGSGameScriptCombatEventHandler_6

// @f4 0x141302690
namespace ns_BSTScatterTableBase_GetAtImpl_HitFilterSet {
// BSTScatterTableBase_GetAtImpl_HitFilterSet: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_HitFilterSet(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_HitFilterSet(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_HitFilterSet

// @f4 0x1413026f0
namespace ns_BSTScatterTableBase_GetAtImpl_MagicEffectApplyFilterSet {
// BSTScatterTableBase_GetAtImpl_MagicEffectApplyFilterSet: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_uint64(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(void* a_entries, uint32_t a_hash, void* const& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_MagicEffectApplyFilterSet(void* const& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_MagicEffectApplyFilterSet(void* const& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSTSmartPointer_BSScript_BGSGameScriptCombatEventHandler_2(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MagicEffectApplyFilterSet

// @f4 0x141302750
namespace ns_BSTScatterTableBase_GetAtImpl_HitRegistrationList {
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

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_HitRegistrationList(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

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
        BSTSmartPointer_operator_assign_GameScript_Internal_HitRegistrationList_BGSGameScriptCombatEventHandler(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_HitRegistrationList

// @f4 0x1413027f0
namespace ns_BSTScatterTableBase_GetAtImpl_MagicEffectApplyRegistrationList {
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

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_MagicEffectApplyRegistrationList(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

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
        BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_5(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_MagicEffectApplyRegistrationList

// @f4 0x141302890
namespace ns_BSTScatterTableBase_GetAtImpl_RadiationDamageRegistrationList {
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

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_RadiationDamageRegistrationList(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);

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
        BSTSmartPointer_operator_assign_BGSGameScriptCombatEventHandler_7(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_RadiationDamageRegistrationList

// @f4 0x141302950
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_GetErrorMsg {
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
extern char str_empty[];
extern char str_Object_with_save_ID_0x_016I64X_is_missin_4[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = str_empty;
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
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Object_with_save_ID_0x_016I64X_is_missin_4, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_06ae5809_GetErrorMsg

// @f4 0x141302a20
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_GetErrorMsg {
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
extern char str_empty[];
extern char str_Object_with_save_ID_0x_016I64X_is_missin_3[];

void BSFixedString_ctor_char(BSFixedString* message, const char* text);
void BSFixedString_operator_shl(BSFixedString* message, const char* text);
void atexit_atonexit(void (*function)());
void atexit_BSFixedString_QEmptyString_empty();
void* BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormattedMessageBuffer* buffer, const char* format, void* argument);
void* BSFixedString_operator_assign(void* name, BSFixedString* message);

// Virtual slot 1: formats the message once and binds it when the name is still the default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_GetErrorMsg(CachedErrorMessageStandIn* self, void* name) {
    const char* text = str_empty;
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
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buffer, str_Object_with_save_ID_0x_016I64X_is_missin_3, **self->field_08);
        if (buffer.formatted != 0) {
            text = buffer.formatted;
        }
        BSFixedString_operator_shl(&self->name, text);
    }
    return BSFixedString_operator_assign(name, &self->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_12ff1bd3_GetErrorMsg

// @f4 0x141302af0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_GetErrorMsg {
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
extern char str_empty;
extern void atexit_BSFixedString_QEmptyString_empty_address();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void BGSGameScriptCombatEventHandler_lambda_466dd68b_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &str_empty);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        BGSGameScriptCombatEventHandler_lambda_466dd68b_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_466dd68b_GetErrorMsg

// @f4 0x141302b70
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_GetErrorMsg {
// src: PC_PDB_2019 0x141302b70
// BSScript::Internal::CachedErrorMessageImpl<lambda>::GetErrorMsg, from BGSGameScriptCombatEventHandler.cpp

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

struct CombatEventsMessageFunctor
{
    static void Print(BSFixedString& arMessage, const char* apPrefix)
    {
        ErrorText message;
        message.SPrintF("%sCombat Events:", apPrefix);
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

class CachedErrorMessageImpl_58947988 : public ICachedErrorMessage
{
public:
    virtual void GetErrorMsg(BSFixedString& arMessage) const;

    CombatEventsMessageFunctor functor;     // 08 lambda
    mutable BSFixedString sCachedMessage;   // 10
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;          // guard of the shared empty string
extern BSFixedString BSFixedString_QEmptyString_empty;     // empty BSFixedString
void atexit_BSFixedString_QEmptyString_empty();                   // atexit destructor of the empty string
extern "C" int atexit(void (*apFunc)());

void CachedErrorMessageImpl_58947988::GetErrorMsg(BSFixedString& arMessage) const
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
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_58947988_GetErrorMsg

// @f4 0x141302c40
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_GetErrorMsg {
// BSScript::Internal::CachedErrorMessageImpl<lambda>::vftable[1]  // src: RTTI
class BSFixedString {
public:
    const char* value;
    __declspec(nothrow) BSFixedString(const char* s);
    __declspec(nothrow) BSFixedString& operator=(const char* s);
};

struct VTableHeader {
    const void* first;
};
struct CallbackRef {
    VTableHeader* vtbl;
};
struct CachedErrorMessageImpl {
    void* reserved;
    CallbackRef* callback;
    BSFixedString message;
};

struct FormatBuffer {
    char text[1024];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(nullptr), length(0) {}
};

extern "C" {
    extern uint32_t BSFixedString_QEmptyString_local_static_guard;
    extern BSFixedString BSFixedString_QEmptyString_empty;
    extern const char str_empty[];
    __declspec(nothrow) void atexit_BSFixedString_QEmptyString_empty_address();
    extern const char str_Object_with_save_ID_0x_016I64X_is_missin_5[];
    __declspec(nothrow) void atexit_atonexit(void (*fn)());
    __declspec(nothrow) void BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(FormatBuffer* buffer, const char* format, uint64_t arg);
    __declspec(nothrow) BSFixedString& BSFixedString_operator_assign(BSFixedString& dst, const BSFixedString& src);
}

__declspec(nothrow) BSFixedString& BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_GetErrorMsg(CachedErrorMessageImpl* self, BSFixedString& out)
{
    const char* fallback = str_empty;
    uint32_t guard = BSFixedString_QEmptyString_local_static_guard;
    if (!(guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard = guard | 1;
        ::new (&BSFixedString_QEmptyString_empty) BSFixedString(fallback);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty_address);
    }
    if (self->message.value == BSFixedString_QEmptyString_empty.value) {
        FormatBuffer buf;
        BSStringT_char_1024_FixedLengthMemoryManagementPol_SPrintF(&buf, str_Object_with_save_ID_0x_016I64X_is_missin_5, (uint64_t)self->callback->vtbl->first);
        self->message = buf.result ? buf.result : fallback;
    }
    return BSFixedString_operator_assign(out, self->message);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_5f801f6d_GetErrorMsg

// @f4 0x141302d70
namespace ns_BSTScatterTableKernel_GetNewEntry_Object_BSTSetKeyValuePolicy {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_Object_BSTSetKeyValuePolicy(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_Object_BSTSetKeyValuePolicy

// @f4 0x141302dc0
namespace ns_BSTScatterTableKernel_GetNewEntry_HitFilterSet {
// BSTScatterTableEntry<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>, BSTSmartPointer<GameScript::`anonymous_namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> and values BSTSmartPointer<GameScript::`anonymous_namespace'::HitFilterSet,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSTSmartPointerBSScript_ObjectBSTSmartPointerIntrusiveRefCountBSTSmartPointerGameScript_Anonymous_namespace_HitFilterSetBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_HitFilterSet

// @f4 0x141302e20
namespace ns_BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet {
struct ScatterSlot
{
    uint64_t key;
    uint64_t value;
    ScatterSlot* next;
};

struct ScatterTableState
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterSlot* BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(ScatterSlot* entries);
};

ScatterSlot* ScatterTableState::BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet(ScatterSlot* entries)
{
    const uint32_t available = freeCount;
    ScatterSlot* result = 0;
    if (available)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterSlot* entry = &entries[freeHint];
            if (!entry->next)
                result = entry;
        }
        while (!result);
        freeCount = available - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MagicEffectApplyFilterSet

// @f4 0x141302e80
namespace ns_BSTScatterTableKernel_GetNewEntry_HitRegistrationList {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<GameScript::Internal::HitRegistrationList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerGameScript_Internal_HitRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_HitRegistrationList

// @f4 0x141302ee0
namespace ns_BSTScatterTableKernel_GetNewEntry_MagicEffectApplyRegistrationList {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<GameScript::Internal::MagicEffectApplyRegistrationList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerGameScript_Internal_MagicEffectApplyRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_MagicEffectApplyRegistrationList

// @f4 0x141302f40
namespace ns_BSTScatterTableKernel_GetNewEntry_RadiationDamageRegistrationList {
// BSTScatterTableEntry<unsigned___int64, BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry {
    uint64_t key;
    void* value;
    UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys unsigned___int64 and values BSTSmartPointer<GameScript::Internal::RadiationDamageRegistrationList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    UInt64BSTSmartPointerGameScript_Internal_RadiationDamageRegistrationListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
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
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_RadiationDamageRegistrationList

// @f4 0x1413030a0
namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSScript {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash_BSScript(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_Hash_BSScript

// @f4 0x141303340
namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_MoveItems {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize28(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x28);
}
}   // namespace ns_BSTArray_GameScript_HitFilter_BSTArrayHeapAllocator_MoveItems

// @f4 0x141303370
namespace ns_BSTArray_MoveItems_MagicEffectApplyFilter {
struct GameScript_Anonymous_namespace_MagicEffectApplyFilter;  // GameScript::`anonymous_namespace'::MagicEffectApplyFilter

// BSTArray<GameScript::`anonymous_namespace'::MagicEffectApplyFilter, BSTArrayHeapAllocator>
struct GameScript_Anonymous_namespace_MagicEffectApplyFilterArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void GameScript_Anonymous_namespace_MagicEffectApplyFilterArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 16  /* sizeof(GameScript::`anonymous_namespace'::MagicEffectApplyFilter) */);
}
}   // namespace ns_BSTArray_MoveItems_MagicEffectApplyFilter

// @f4 0x1413033a0
namespace ns_BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_Object_BSTSetKeyValuePolicy

// @f4 0x1413033b0
namespace ns_BSTScatterTableKernel_NoOpFunctor_HitFilterSet {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_HitFilterSet()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_HitFilterSet

// @f4 0x1413033c0
namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyFilterSet

// @f4 0x1413033d0
namespace ns_BSTScatterTableKernel_NoOpFunctor_HitRegistrationList {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_HitRegistrationList()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_HitRegistrationList

// @f4 0x1413033e0
namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyRegistrationList {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyRegistrationList()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_MagicEffectApplyRegistrationList

// @f4 0x1413033f0
namespace ns_BSTScatterTableKernel_NoOpFunctor_RadiationDamageRegistrationList {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_RadiationDamageRegistrationList()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_RadiationDamageRegistrationList

// @f4 0x141303400
namespace ns_GameScript_MagicEffectApplyFilter_QCaster {
// Returns the pointer the given holder starts with.
void* GameScript_MagicEffectApplyFilter_QCaster(void* const* holder)
{
    return *holder;
}
}   // namespace ns_GameScript_MagicEffectApplyFilter_QCaster

// @f4 0x141303410
namespace ns_GameScript_HitFilter_QCause {
// The object whose first pointer this returns (src: reasoned name).
struct UnkObject
{
    void* unk00;
};

void* GameScript_HitFilter_QCause(UnkObject* object)
{
    return object->unk00;
}
}   // namespace ns_GameScript_HitFilter_QCause

// @f4 0x141303420
namespace ns_GameScript_HitFilterSet_QEmpty {
struct Self {
    void* f00; void* f08; void* f10;
    unsigned int value;
};

// src: reasoned — true when the dword field at 0x18 is zero
bool GameScript_HitFilterSet_QEmpty(Self* self)
{
    return !self->value;
}
}   // namespace ns_GameScript_HitFilterSet_QEmpty

// @f4 0x141303430
namespace ns_GameScript_Internal_HitRegistrationList_QEmpty {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool GameScript_Internal_HitRegistrationList_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter::GameScript_Internal_HitRegistrationList_QEmpty() const
{
	return m_first - m_second == 0;
}
}   // namespace ns_GameScript_Internal_HitRegistrationList_QEmpty

// @f4 0x141303440
namespace ns_GameScript_MagicEffectApplyFilterSet_QEmpty {
// src: reasoned - negated dword field test at 0x18
bool GameScript_MagicEffectApplyFilterSet_QEmpty(void* self)
{
    return !(*(int*)((char*)self + 0x18));
}
}   // namespace ns_GameScript_MagicEffectApplyFilterSet_QEmpty

// @f4 0x141303450
namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_QEmpty {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool GameScript_Internal_MagicEffectApplyRegistrationList_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter::GameScript_Internal_MagicEffectApplyRegistrationList_QEmpty() const
{
	return m_first - m_second == 0;
}
}   // namespace ns_GameScript_Internal_MagicEffectApplyRegistrationList_QEmpty

// @f4 0x141303460
namespace ns_GameScript_Internal_RadiationDamageRegistrationList_QEmpty {
// An object with two signed 32-bit values at +0x14 and +0x18.
struct Counter
{
	void* unk00;   // 00
	void* unk08;   // 08
	int unk10;     // 10
	int m_first;   // 14
	int m_second;  // 18

	bool GameScript_Internal_RadiationDamageRegistrationList_QEmpty() const;
};

// True when the two values are equal (their difference is zero).
bool Counter::GameScript_Internal_RadiationDamageRegistrationList_QEmpty() const
{
	return m_first - m_second == 0;
}
}   // namespace ns_GameScript_Internal_RadiationDamageRegistrationList_QEmpty

// @f4 0x141303470
namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatEventHandler {
extern char BSTSingletonSDMBase_pinstanceS_CombatEventHandler;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_CombatEventHandler() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_CombatEventHandler() const
{
    return &BSTSingletonSDMBase_pinstanceS_CombatEventHandler;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_CombatEventHandler

// @f4 0x141303480
namespace ns_BSTScatterTableDefaultKVStorage_QKey_HitFilterSet {
void* BSTScatterTableDefaultKVStorage_QKey_HitFilterSet(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_HitFilterSet

// @f4 0x141303490
namespace ns_BSTScatterTableDefaultKVStorage_QKey_MagicEffectApplyFilterSet {
void* BSTScatterTableDefaultKVStorage_QKey_MagicEffectApplyFilterSet(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_MagicEffectApplyFilterSet

// @f4 0x1413034a0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_HitRegistrationList {
void* BSTScatterTableDefaultKVStorage_QKey_HitRegistrationList(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_HitRegistrationList

// @f4 0x1413034b0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_MagicEffectApplyRegistrationList {
void* BSTScatterTableDefaultKVStorage_QKey_MagicEffectApplyRegistrationList(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_MagicEffectApplyRegistrationList

// @f4 0x1413034c0
namespace ns_BSTScatterTableDefaultKVStorage_QKey_RadiationDamageRegistrationList {
void* BSTScatterTableDefaultKVStorage_QKey_RadiationDamageRegistrationList(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_RadiationDamageRegistrationList

// @f4 0x1413034d0
namespace ns_BSTScatterTableEntry_QKey_Object_BSTSetKeyValuePolicy {
void* BSTScatterTableEntry_QKey_Object_BSTSetKeyValuePolicy(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_Object_BSTSetKeyValuePolicy

// @f4 0x1413034e0
namespace ns_BSTScatterTableEntry_QKey_HitFilterSet {
void* BSTScatterTableEntry_QKey_HitFilterSet(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_HitFilterSet

// @f4 0x1413034f0
namespace ns_BSTScatterTableEntry_QKey_MagicEffectApplyFilterSet {
void* BSTScatterTableEntry_QKey_MagicEffectApplyFilterSet(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_MagicEffectApplyFilterSet

// @f4 0x141303500
namespace ns_BSTScatterTableEntry_QKey_HitRegistrationList {
void* BSTScatterTableEntry_QKey_HitRegistrationList(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_HitRegistrationList

// @f4 0x141303510
namespace ns_BSTScatterTableEntry_QKey_MagicEffectApplyRegistrationList {
void* BSTScatterTableEntry_QKey_MagicEffectApplyRegistrationList(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_MagicEffectApplyRegistrationList

// @f4 0x141303520
namespace ns_BSTScatterTableEntry_QKey_RadiationDamageRegistrationList {
void* BSTScatterTableEntry_QKey_RadiationDamageRegistrationList(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_RadiationDamageRegistrationList

// @f4 0x141303530
namespace ns_BSTSetKeyValuePolicy_QKey_BSTSmartPointer {
void* BSTSetKeyValuePolicy_QKey_BSTSmartPointer(void* value)
{
    return value;
}
}   // namespace ns_BSTSetKeyValuePolicy_QKey_BSTSmartPointer

// @f4 0x141303540
namespace ns_BSTHashMapBase_QSize_HitFilterSet {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_HitFilterSet(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_HitFilterSet

// @f4 0x141303550
namespace ns_BSTHashMapBase_QSize_MagicEffectApplyFilterSet {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_MagicEffectApplyFilterSet(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_MagicEffectApplyFilterSet

// @f4 0x141303560
namespace ns_BSTHashMapBase_QSize_HitRegistrationList {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_HitRegistrationList(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_HitRegistrationList

// @f4 0x141303570
namespace ns_BSTHashMapBase_QSize_MagicEffectApplyRegistrationList {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_MagicEffectApplyRegistrationList(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_MagicEffectApplyRegistrationList
