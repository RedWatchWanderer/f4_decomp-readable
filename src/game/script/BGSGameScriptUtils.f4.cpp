// Functions of game/script/BGSGameScriptUtils in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "Actor.h"
#include "TESObjectREFR.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include <stdint.h>
#include "BSSpinLock.h"
#include <string.h>
#include "BSScrapArray.h"
#include <stdlib.h>
#include "Setting.h"
#include "BSTArray.h"
#include <utility>

// @f4 0x141359590
namespace ns_GameScript_TranslateAndDispatchStoryEvent {
// A pooled string handle.
class BSFixedString
{
public:
    const void* data;
};

// An intrusive reference to a counted object.
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer()
    {
        T* object = ptr;
        if (object && _InterlockedDecrement(&object->refCount) == 0)
            delete object;
    }

    T* ptr;
};

template <class T>
class BSScrapArray;

class ScrapHeap;
void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t size, size_t alignment);

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* buffer, uint32_t* initFence);
ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);

class MemoryManager
{
public:
    static MemoryManager& Instance()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Instance_cbuffer;
    }
    ScrapHeap* GetThreadScrapHeap() { return MemoryManager_GetThreadScrapHeap(this); }
};

// The standard-library allocator over the calling thread's scrap heap.
template <class T>
class BSTThreadScrapSTLAllocator
{
public:
    BSTThreadScrapSTLAllocator() {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    template <class Other>
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator<Other>&) {}
    ~BSTThreadScrapSTLAllocator() {}

    T* allocate(size_t count)
    {
        return static_cast<T*>(ScrapHeap_Allocate_u_int64_u_int64(MemoryManager::Instance().GetThreadScrapHeap(), count * sizeof(T), 8));
    }
};

typedef BSTThreadScrapSTLAllocator<void> ScrapAllocator;

// A story event as the story manager hands it out.
class BGSStoryEvent
{
public:
    uint32_t id;
    uint32_t index;
};

class BGSStoryEventManager
{
public:
    uint32_t GetEventMemberIndex(uint32_t eventIndex, uint32_t memberID) const;
};
BGSStoryEventManager& BSTSingletonImplicit_BGSStoryEventManager_QInstance();

// The story event type indices, in the order the dispatcher tests them.
extern uint32_t BGSKillActorEvent_uiIndex;
extern uint32_t BGSAssualtActorEvent_uiIndex;
extern uint32_t BGSChangeLocationEvent_uiIndex;
extern uint32_t BGSClearLocationEvent_uiIndex;
extern uint32_t BGSScriptEvent_uiIndex;
extern uint32_t BGSDialogueEvent_uiIndex;
extern uint32_t BGSHelloEvent_uiIndex;
extern uint32_t BGSFavorEvent_uiIndex;
extern uint32_t BGSAddToPlayerInventoryEvent_uiIndex;
extern uint32_t BGSRemoveFromPlayerEvent_uiIndex;
extern uint32_t BGSCraftItemEvent_uiIndex;
extern uint32_t BGSPickLockEvent_uiIndex;
extern uint32_t BGSInfectionEvent_uiIndex;
extern uint32_t BGSCureEvent_uiIndex;
extern uint32_t BGSNewVoicePowerEvent_uiIndex;
extern uint32_t BGSDiscoverDeadBodyEvent_uiIndex;
extern uint32_t BGSIncreaseLevelEvent_uiIndex;
extern uint32_t BGSRelationshipChangeRankEvent_uiIndex;
extern uint32_t BGSIntimidateNPCEvent_uiIndex;
extern uint32_t BGSBribeNPCEvent_uiIndex;
extern uint32_t BGSFlatterNPCEvent_uiIndex;
extern uint32_t BGSPlayerGetsFavorEvent_uiIndex;
extern uint32_t BGSPayFine_uiIndex;
extern uint32_t BGSJailEvent_uiIndex;
extern uint32_t BGSServedTime_uiIndex;
extern uint32_t BGSEscapeJailEvent_uiIndex;
extern uint32_t BGSTrespassEvent_uiIndex;
extern uint32_t BGSCrimeGoldEvent_uiIndex;
extern uint32_t BGSArrestEvent_uiIndex;
extern uint32_t BGSCastMagicEvent_uiIndex;
extern uint32_t BGSOnActorAttachEvent_uiIndex;
extern uint32_t BGSLocationLoadedStoryEvent_uiIndex;
extern uint32_t BGSAttractionObject_uiIndex;
extern uint32_t BGSIronSights_uiIndex;
extern uint32_t BGSHackTerminal_uiIndex;
extern uint32_t BGSTriggerMineExplosionEvent_uiIndex;

// The script event names, one per story event type.
extern BSFixedString sOnStoryKillActorEventNameC;
extern BSFixedString sOnStoryAssaultActorEventNameC;
extern BSFixedString sOnStoryChangeLocationEventNameC;
extern BSFixedString sOnStoryClearLocationEventNameC;
extern BSFixedString sOnStoryScriptEventNameC;
extern BSFixedString sOnStoryDialogueEventNameC;
extern BSFixedString sOnStoryHelloEventNameC;
extern BSFixedString sOnStoryActivateActorEventNameC;
extern BSFixedString sOnStoryAddToPlayerEventNameC;
extern BSFixedString sOnStoryRemoveFromPlayerEventNameC;
extern BSFixedString sOnStoryCraftItemEventNameC;
extern BSFixedString sOnStoryPickLockEventNameC;
extern BSFixedString sStoryInfectionEventNameC;
extern BSFixedString sOnStoryCureEventNameC;
extern BSFixedString sOnStoryNewVoicePowerEventNameC;
extern BSFixedString sOnStoryDiscoverDeadBodyEventNameC;
extern BSFixedString sOnStoryIncreaseLevelEventNameC;
extern BSFixedString sOnStoryRelationshipChangeEventNameC;
extern BSFixedString sOnStoryIntimidateNPCEventNameC;
extern BSFixedString sOnStoryBribeNPCEventNameC;
extern BSFixedString sOnStoryFlatterNPCEventNameC;
extern BSFixedString sOnStoryPlayerGetsFavorEventNameC;
extern BSFixedString sOnStoryPayFineEventNameC;
extern BSFixedString sOnStoryJailEventNameC;
extern BSFixedString sOnStoryServedTimeEventNameC;
extern BSFixedString sOnStoryEscapeJailEventNameC;
extern BSFixedString sOnStoryTrespassEventNameC;
extern BSFixedString sOnStoryCrimeGoldEventNameC;
extern BSFixedString sOnStoryArrestEventNameC;
extern BSFixedString sOnStoryCastMagicEventNameC;
extern BSFixedString sOnStoryActorAttachEventNameC;
extern BSFixedString sOnStoryLocationLoadedEventNameC;
extern BSFixedString sOnStoryAttractionObjectEventNameC;
extern BSFixedString sOnStoryIronSightsEventNameC;
extern BSFixedString sOnStoryHackTerminalEventNameC;
extern BSFixedString sOnStoryMineExplosionEventNameC;

// The member ids of a story event's data, as two-character codes.
const uint32_t kF1 = 0x3146;
const uint32_t kK1 = 0x314b;
const uint32_t kL1 = 0x314c;
const uint32_t kL2 = 0x324c;
const uint32_t kR1 = 0x3152;
const uint32_t kR2 = 0x3252;
const uint32_t kV1 = 0x3156;
const uint32_t kV2 = 0x3256;

// The same ids as the objects the out-of-line constructors read them from.
extern const uint32_t string_494;   // R1
extern const uint32_t string_495;   // R2
extern const uint32_t string_496;   // L1
extern const uint32_t string_497;   // V1
extern const uint32_t string_498;   // V2
extern const uint32_t string_503;   // F1

// The stored callable of a function object.
template <class Result, class Argument>
class __declspec(novtable) FunctionImplBase
{
public:
    virtual FunctionImplBase* Copy(void* where) = 0;
    virtual FunctionImplBase* Move(void* where) = 0;
    virtual Result Call(Argument argument) = 0;
    virtual const void* TargetType() const = 0;
    virtual void DeleteThis(bool deallocate) = 0;
};

// A polymorphic function object: three pointers of local storage, then the callable.
template <class Result, class Argument>
class FunctionClass
{
public:
    typedef FunctionImplBase<Result, Argument> Impl;

    bool Local() const { return static_cast<const void*>(impl) == static_cast<const void*>(&space); }
    void Set(Impl* callable) { impl = callable; }
    void Tidy()
    {
        if (impl != 0)
        {
            impl->DeleteThis(!Local());
            impl = 0;
        }
    }

    union
    {
        void* pointers[3];
        char alias[3 * sizeof(void*)];
    } space;
    Impl* impl;
};

namespace BSScript
{
class Variable;
class Object;
class IVirtualMachine;

class IStackCallbackFunctor
{
public:
    virtual ~IStackCallbackFunctor();

    volatile long refCount;
};
}

typedef FunctionClass<bool, BSScrapArray<BSScript::Variable>&> ArgumentFunction;
typedef FunctionClass<bool, const BSTSmartPointer<BSScript::Object>&> FilterFunction;

void BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor(ArgumentFunction* function);
void BSTThreadScrapFunction_dtor_BGSGameScriptFragmentEventHandler(FilterFunction* function);

namespace BSScript
{
class IVirtualMachine
{
public:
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
    virtual void SendEvent(uint64_t handle, const BSFixedString& eventName, const ArgumentFunction& arguments, const FilterFunction& filter,
        const BSTSmartPointer<IStackCallbackFunctor>& callback);
};
}

namespace GameScript
{
namespace
{
// Looks up and keeps the index of one member of the event's data.
class StoryEventMemberIndex
{
public:
    StoryEventMemberIndex() {}
    StoryEventMemberIndex(const BGSStoryEvent& akEvent, const uint32_t* memberID)
    {
        const uint32_t eventIndex = akEvent.index;
        memberIndex = BSTSingletonImplicit_BGSStoryEventManager_QInstance().GetEventMemberIndex(eventIndex, *memberID);
    }
    StoryEventMemberIndex(const StoryEventMemberIndex& rhs) : memberIndex(rhs.memberIndex) {}

    uint32_t memberIndex;
};

class RefStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    RefStoryEventArgConverter() {}
    RefStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class LocationStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    LocationStoryEventArgConverter() {}
    LocationStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class FormStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    FormStoryEventArgConverter() {}
    FormStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class KeywordStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    KeywordStoryEventArgConverter() {}
    KeywordStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class UIntStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    UIntStoryEventArgConverter() {}
    UIntStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

class BoolStoryEventArgConverter : public StoryEventMemberIndex
{
public:
    BoolStoryEventArgConverter() {}
    BoolStoryEventArgConverter(const BGSStoryEvent& akEvent, const uint32_t* memberID) : StoryEventMemberIndex(akEvent, memberID) {}
};

// Stands in for an argument the event does not have.
class EmptyStoryEventArgConverter
{
public:
    EmptyStoryEventArgConverter() {}
    EmptyStoryEventArgConverter(const BGSStoryEvent&, const uint32_t*) {}
};

template <class Converter>
struct ArgCount
{
    enum { kValue = 1 };
};
template <>
struct ArgCount<EmptyStoryEventArgConverter>
{
    enum { kValue = 0 };
};

// The script arguments of one story event: up to six converters, the event, the machine and the argument count.
template <class A, class B, class C, class D, class E, class F>
class StoryEventArguments
{
public:
    StoryEventArguments() {}
    StoryEventArguments(const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1, const uint32_t* member2, const uint32_t* member3,
        const uint32_t* member4, const uint32_t* member5, const uint32_t* member6) :
        argument1(akEvent, member1),
        argument2(akEvent, member2),
        argument3(akEvent, member3),
        argument4(akEvent, member4),
        argument5(akEvent, member5),
        argument6(akEvent, member6),
        event(&akEvent),
        vm(&arVM),
        argumentCount(ArgCount<A>::kValue + ArgCount<B>::kValue + ArgCount<C>::kValue + ArgCount<D>::kValue + ArgCount<E>::kValue + ArgCount<F>::kValue)
    {
    }

    A argument1;
    B argument2;
    C argument3;
    D argument4;
    E argument5;
    F argument6;
    const BGSStoryEvent* event;
    BSScript::IVirtualMachine* vm;
    uint32_t argumentCount;
};

typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationUIntUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefLocationLocationArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationArguments;
typedef StoryEventArguments<KeywordStoryEventArgConverter, LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter> KeywordLocationRefRefUIntUIntArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationRefRefArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationRefArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationFormUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefLocationFormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefFormArguments;
typedef StoryEventArguments<FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> FormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationArguments;
typedef StoryEventArguments<UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> UIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefUIntUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefFormUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, FormStoryEventArgConverter, LocationStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefFormLocationUIntArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationFormUIntUIntArguments;
typedef StoryEventArguments<LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> LocationFormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, FormStoryEventArgConverter, UIntStoryEventArgConverter, UIntStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefFormUIntUIntArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, FormStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationFormArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, LocationStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefLocationArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, LocationStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefRefLocationBoolArguments;
typedef StoryEventArguments<RefStoryEventArgConverter, BoolStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter, EmptyStoryEventArgConverter> RefBoolArguments;

// The heap-stored callable around one argument pack.
template <class Arguments>
struct ArgumentFunctionImpl
{
    typedef BSTThreadScrapSTLAllocator<ArgumentFunctionImpl> Allocator;

    ArgumentFunctionImpl(const void* table, Arguments& arguments, const Allocator& allocator) : vtable(table), callee(arguments), allocator(allocator) {}

    const void* vtable;
    Arguments callee;
    Allocator allocator;
};

extern const void* const std_Func_impl_vftable_98;

// The out-of-line storage builders, one per argument pack.
void std_Func_class_Do_alloc_BGSGameScriptUtils_15(ArgumentFunction* function, RefRefLocationUIntUIntArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_BGSGameScriptUtils_16(ArgumentFunction* function, RefRefLocationUIntArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_BGSGameScriptUtils_22(ArgumentFunction* function, RefLocationLocationArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_BGSGameScriptUtils_2(ArgumentFunction* function, KeywordLocationRefRefUIntUIntArguments& arguments, ScrapAllocator allocator);
void std_Func_class_Do_alloc_BGSGameScriptUtils_6(ArgumentFunction* function, LocationRefRefArguments& arguments, ScrapAllocator allocator);

inline void DoAlloc(ArgumentFunction* function, RefRefLocationUIntUIntArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_BGSGameScriptUtils_15(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, RefRefLocationUIntArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_BGSGameScriptUtils_16(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, RefLocationLocationArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_BGSGameScriptUtils_22(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, KeywordLocationRefRefUIntUIntArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_BGSGameScriptUtils_2(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, LocationRefRefArguments& arguments, ScrapAllocator allocator) { std_Func_class_Do_alloc_BGSGameScriptUtils_6(function, arguments, allocator); }
inline void DoAlloc(ArgumentFunction* function, LocationArguments& arguments, ScrapAllocator allocator)
{
    typedef ArgumentFunctionImpl<LocationArguments> Impl;
    Impl::Allocator implAllocator = allocator;
    void* storage = implAllocator.allocate(1);
    function->Set(reinterpret_cast<ArgumentFunction::Impl*>(::new (storage) Impl(&std_Func_impl_vftable_98, arguments, allocator)));
}

// The out-of-line constructors.
ArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_6(ArgumentFunction* function, const LocationRefArguments& arguments);
RefRefLocationFormUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12(RefRefLocationFormUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14(ArgumentFunction* function, const RefRefLocationFormUIntArguments& arguments);
RefLocationFormArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_22(RefLocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24(ArgumentFunction* function, const RefLocationFormArguments& arguments);
RefRefArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6(RefRefArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_7(ArgumentFunction* function, const RefRefArguments& arguments);
RefFormArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_18(RefFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18(ArgumentFunction* function, const RefFormArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils(ArgumentFunction* function, const FormArguments& arguments);
RefRefLocationArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10(RefRefLocationArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12(ArgumentFunction* function, const RefRefLocationArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_26(ArgumentFunction* function, const UIntArguments& arguments);
RefRefUIntUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_15(RefRefUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17(ArgumentFunction* function, const RefRefUIntUIntArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19(ArgumentFunction* function, const RefArguments& arguments);
RefUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_23(RefUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_23(ArgumentFunction* function, const RefUIntArguments& arguments);
RefRefFormUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8(RefRefFormUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10(ArgumentFunction* function, const RefRefFormUIntArguments& arguments);
RefFormLocationUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_19(RefFormLocationUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21(ArgumentFunction* function, const RefFormLocationUIntArguments& arguments);
LocationFormUIntUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4(LocationFormUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5(ArgumentFunction* function, const LocationFormUIntUIntArguments& arguments);
LocationFormArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3(LocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_3(ArgumentFunction* function, const LocationFormArguments& arguments);
RefRefLocationUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14(RefRefLocationUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16(ArgumentFunction* function, const RefRefLocationUIntArguments& arguments);
RefRefFormUIntUIntArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7(RefRefFormUIntUIntArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9(ArgumentFunction* function, const RefRefFormUIntUIntArguments& arguments);
RefRefLocationFormArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11(RefRefLocationFormArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13(ArgumentFunction* function, const RefRefLocationFormArguments& arguments);
RefLocationArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_21(RefLocationArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_21(ArgumentFunction* function, const RefLocationArguments& arguments);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3(ArgumentFunction* function, const LocationArguments& arguments);
RefRefLocationBoolArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9(RefRefLocationBoolArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11(ArgumentFunction* function, const RefRefLocationBoolArguments& arguments);
RefBoolArguments* GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_16(RefBoolArguments* arguments, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM, const uint32_t* member1,
    const uint32_t* member2, const uint32_t* member3, const uint32_t* member4, const uint32_t* member5, const uint32_t* member6);
ArgumentFunction* BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_17(ArgumentFunction* function, const RefBoolArguments& arguments);

// A function object built in place from an argument pack.
class InlineArgumentFunction : public ArgumentFunction
{
public:
    template <class Arguments>
    InlineArgumentFunction(const Arguments& arguments)
    {
        Construct(arguments, ScrapAllocator());
    }
    template <class Arguments>
    void Construct(Arguments arguments, const ScrapAllocator& allocator)
    {
        ResetAlloc(arguments, allocator);
    }
    ~InlineArgumentFunction() { Tidy(); }

    template <class Arguments>
    void ResetAlloc(Arguments& arguments, ScrapAllocator allocator)
    {
        DoAlloc(this, arguments, allocator);
    }
};

// A function object whose constructor and destructor are the game's out-of-line ones.
class CalledArgumentFunction : public ArgumentFunction
{
public:
    template <class Arguments>
    CalledArgumentFunction(ArgumentFunction* (*construct)(ArgumentFunction*, const Arguments&), const Arguments& arguments)
    {
        construct(this, arguments);
    }
    ~CalledArgumentFunction() { BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_dtor(this); }
};

// An empty filter: every object receives the event.
class InlineFilterFunction : public FilterFunction
{
public:
    InlineFilterFunction() { Set(0); }
    ~InlineFilterFunction() { Tidy(); }
};

class CalledFilterFunction : public FilterFunction
{
public:
    CalledFilterFunction() { Set(0); }
    ~CalledFilterFunction() { BSTThreadScrapFunction_dtor_BGSGameScriptFragmentEventHandler(this); }
};

// Sends one event with no completion callback.
inline void SendStoryEvent(BSScript::IVirtualMachine& arVM, uint64_t ahTargetObj, const BSFixedString& eventName, const ArgumentFunction& arguments,
    const FilterFunction& filter)
{
    BSTSmartPointer<BSScript::IStackCallbackFunctor> callback;
    arVM.SendEvent(ahTargetObj, eventName, arguments, filter, callback);
}
}

// src: PC_PDB_2019 0x141359590
void TranslateAndDispatchStoryEvent(uint64_t ahTargetObj, const BGSStoryEvent& akEvent, BSScript::IVirtualMachine& arVM)
{
    if (akEvent.index == BGSKillActorEvent_uiIndex)
    {
        // kill actor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryKillActorEventNameC, InlineArgumentFunction(RefRefLocationUIntUIntArguments(akEvent, arVM, &kR1, &kR2, &kL1, &kV1, &kV2, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSAssualtActorEvent_uiIndex)
    {
        // assault actor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryAssaultActorEventNameC, InlineArgumentFunction(RefRefLocationUIntArguments(akEvent, arVM, &kR1, &kR2, &kL1, &kV1, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSChangeLocationEvent_uiIndex)
    {
        // change location
        SendStoryEvent(arVM, ahTargetObj, sOnStoryChangeLocationEventNameC, InlineArgumentFunction(RefLocationLocationArguments(akEvent, arVM, &kR1, &kL1, &kL2, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSClearLocationEvent_uiIndex)
    {
        // clear location
        SendStoryEvent(arVM, ahTargetObj, sOnStoryClearLocationEventNameC, InlineArgumentFunction(LocationArguments(akEvent, arVM, &kL1, 0, 0, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSScriptEvent_uiIndex)
    {
        // script
        SendStoryEvent(arVM, ahTargetObj, sOnStoryScriptEventNameC, InlineArgumentFunction(KeywordLocationRefRefUIntUIntArguments(akEvent, arVM, &kK1, &kL1, &kR1, &kR2, &kV1, &kV2)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSDialogueEvent_uiIndex)
    {
        // dialogue
        SendStoryEvent(arVM, ahTargetObj, sOnStoryDialogueEventNameC, InlineArgumentFunction(LocationRefRefArguments(akEvent, arVM, &kL1, &kR1, &kR2, 0, 0, 0)), InlineFilterFunction());
    }
    else if (akEvent.index == BGSHelloEvent_uiIndex)
    {
        // hello
        SendStoryEvent(arVM, ahTargetObj, sOnStoryHelloEventNameC, InlineArgumentFunction(LocationRefRefArguments(akEvent, arVM, &kL1, &kR1, &kR2, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSFavorEvent_uiIndex)
    {
        // activate actor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryActivateActorEventNameC, CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_6, LocationRefArguments(akEvent, arVM, &kL1, &kR1, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSAddToPlayerInventoryEvent_uiIndex)
    {
        // add to player
        RefRefLocationFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryAddToPlayerEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12(&arguments, akEvent, arVM, &string_494, &string_495, &string_496, &string_503, &string_497, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSRemoveFromPlayerEvent_uiIndex)
    {
        // remove from player
        RefRefLocationFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryRemoveFromPlayerEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_14, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_12(&arguments, akEvent, arVM, &string_494, &string_495, &string_496, &string_503, &string_497, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCraftItemEvent_uiIndex)
    {
        // craft item
        RefLocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCraftItemEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_24, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_22(&arguments, akEvent, arVM, &string_494, &string_496, &string_503, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSPickLockEvent_uiIndex)
    {
        // pick lock
        RefRefArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryPickLockEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_7, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6(&arguments, akEvent, arVM, &string_494, &string_495, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSInfectionEvent_uiIndex)
    {
        // infection
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sStoryInfectionEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_18(&arguments, akEvent, arVM, &string_494, &string_503, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCureEvent_uiIndex)
    {
        // cure
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCureEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils, FormArguments(akEvent, arVM, &kF1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSNewVoicePowerEvent_uiIndex)
    {
        // new voice power
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryNewVoicePowerEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_18(&arguments, akEvent, arVM, &string_494, &string_503, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSDiscoverDeadBodyEvent_uiIndex)
    {
        // discover dead body
        RefRefLocationArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryDiscoverDeadBodyEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_12, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_10(&arguments, akEvent, arVM, &string_494, &string_495, &string_496, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSIncreaseLevelEvent_uiIndex)
    {
        // increase level
        SendStoryEvent(arVM, ahTargetObj, sOnStoryIncreaseLevelEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_26, UIntArguments(akEvent, arVM, &kV1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSRelationshipChangeRankEvent_uiIndex)
    {
        // relationship change
        RefRefUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryRelationshipChangeEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_17, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_15(&arguments, akEvent, arVM, &string_494, &string_495, &string_497, &string_498, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSIntimidateNPCEvent_uiIndex)
    {
        // intimidate
        SendStoryEvent(arVM, ahTargetObj, sOnStoryIntimidateNPCEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSBribeNPCEvent_uiIndex)
    {
        // bribe
        RefUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryBribeNPCEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_23, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_23(&arguments, akEvent, arVM, &string_494, &string_497, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSFlatterNPCEvent_uiIndex)
    {
        // flatter
        SendStoryEvent(arVM, ahTargetObj, sOnStoryFlatterNPCEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSPlayerGetsFavorEvent_uiIndex)
    {
        // player gets favor
        SendStoryEvent(arVM, ahTargetObj, sOnStoryPlayerGetsFavorEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_19, RefArguments(akEvent, arVM, &kR1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSPayFine_uiIndex)
    {
        // pay fine
        RefRefFormUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryPayFineEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_10, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_8(&arguments, akEvent, arVM, &string_494, &string_495, &string_503, &string_497, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSJailEvent_uiIndex)
    {
        // jail
        RefFormLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryJailEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_21, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_19(&arguments, akEvent, arVM, &string_494, &string_503, &string_496, &string_497, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSServedTime_uiIndex)
    {
        // served time
        LocationFormUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryServedTimeEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_5, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_4(&arguments, akEvent, arVM, &string_496, &string_503, &string_497, &string_498, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSEscapeJailEvent_uiIndex)
    {
        // escape jail
        LocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryEscapeJailEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_3, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_3(&arguments, akEvent, arVM, &string_496, &string_503, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSTrespassEvent_uiIndex)
    {
        // trespass
        RefRefLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryTrespassEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14(&arguments, akEvent, arVM, &string_494, &string_495, &string_496, &string_497, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCrimeGoldEvent_uiIndex)
    {
        // crime gold
        RefRefFormUIntUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCrimeGoldEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_9, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_7(&arguments, akEvent, arVM, &string_494, &string_495, &string_503, &string_497, &string_498, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSArrestEvent_uiIndex)
    {
        // arrest
        RefRefLocationUIntArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryArrestEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_16, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_14(&arguments, akEvent, arVM, &string_494, &string_495, &string_496, &string_497, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSCastMagicEvent_uiIndex)
    {
        // cast magic
        RefRefLocationFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryCastMagicEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_13, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_11(&arguments, akEvent, arVM, &string_494, &string_495, &string_496, &string_503, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSOnActorAttachEvent_uiIndex)
    {
        // actor attach
        RefLocationArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryActorAttachEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_21, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_21(&arguments, akEvent, arVM, &string_494, &string_496, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSLocationLoadedStoryEvent_uiIndex)
    {
        // location loaded
        SendStoryEvent(arVM, ahTargetObj, sOnStoryLocationLoadedEventNameC, CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_3, LocationArguments(akEvent, arVM, &kL1, 0, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSAttractionObject_uiIndex)
    {
        // attraction object
        RefRefLocationBoolArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryAttractionObjectEventNameC,
            CalledArgumentFunction(BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BGSGameScriptUtils_11, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_9(&arguments, akEvent, arVM, &string_494, &string_495, &string_496, &string_497, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSIronSights_uiIndex)
    {
        // iron sights
        RefFormArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryIronSightsEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_18, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_18(&arguments, akEvent, arVM, &string_494, &string_503, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSHackTerminal_uiIndex)
    {
        // hack terminal
        RefBoolArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryHackTerminalEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_17, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_16(&arguments, akEvent, arVM, &string_494, &string_497, 0, 0, 0, 0)), CalledFilterFunction());
    }
    else if (akEvent.index == BGSTriggerMineExplosionEvent_uiIndex)
    {
        // mine explosion
        RefRefArguments arguments;
        SendStoryEvent(arVM, ahTargetObj, sOnStoryMineExplosionEventNameC,
            CalledArgumentFunction(BSCore_CreateThreadScrapFunction_BGSGameScriptUtils_7, *GameScript_StoryEventArguments_ctor_BGSGameScriptUtils_6(&arguments, akEvent, arVM, &string_494, &string_495, 0, 0, 0, 0)), CalledFilterFunction());
    }
}
}
}   // namespace ns_GameScript_TranslateAndDispatchStoryEvent

// @f4 0x14135b850
namespace ns_GameScript_CheckDetectionLOSValid {
class BSFixedString
{
public:
    BSFixedString();    // src: PC_PDB_2019 0x141b41ca0
    ~BSFixedString();   // src: PC_PDB_2019 0x141b41e60

    const char* data;
};

class PlayerCharacter : public Actor
{
};

// The player.
extern PlayerCharacter* TESObjectREFR_pPlayerRefr;

namespace BSScript
{
    class ErrorLogger
    {
    public:
        enum Severity
        {
            kInfo,
            kWarning,
            kError,
            kFatal
        };
    };

    // src: RTTI
    class ICachedErrorMessage
    {
    public:
        ICachedErrorMessage();            // src: PC_PDB_2019 0x14270a120
        virtual ~ICachedErrorMessage();   // src: PC_PDB_2019 0x14270a140
        virtual void GetErrorMsg(BSFixedString& a_message) const = 0;   // src: reasoned name
    };

    namespace Internal
    {
        // src: RTTI
        template <class T>
        class CachedErrorMessageImpl : public ICachedErrorMessage
        {
        public:
            explicit CachedErrorMessageImpl(T a_source) : source(a_source) {}

            virtual void GetErrorMsg(BSFixedString& a_message) const;

            T source;
            BSFixedString cachedMessage;
        };
    }

    class IVirtualMachine
    {
    public:
        // src: PC_PDB_2019 0x141361ec0 / 0x141361f50
        template <class T>
        void PostErrorToLogger(T& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const;

        virtual void Unk00() = 0;
        virtual void Unk01() = 0;
        virtual void Unk02() = 0;
        virtual void Unk03() = 0;
        virtual void Unk04() = 0;
        virtual void Unk05() = 0;
        virtual void Unk06() = 0;
        virtual void Unk07() = 0;
        virtual void Unk08() = 0;
        virtual void Unk09() = 0;
        virtual void Unk0A() = 0;
        virtual void Unk0B() = 0;
        virtual void Unk0C() = 0;
        virtual void Unk0D() = 0;
        virtual void Unk0E() = 0;
        virtual void Unk0F() = 0;
        virtual void Unk10() = 0;
        virtual void Unk11() = 0;
        virtual void Unk12() = 0;
        virtual void Unk13() = 0;
        virtual void Unk14() = 0;
        virtual void Unk15() = 0;
        virtual void Unk16() = 0;
        virtual void Unk17() = 0;
        virtual void Unk18() = 0;
        virtual void Unk19() = 0;
        virtual void Unk1A() = 0;
        virtual void Unk1B() = 0;
        virtual void Unk1C() = 0;
        virtual void Unk1D() = 0;
        virtual void Unk1E() = 0;
        virtual void Unk1F() = 0;
        virtual void Unk20() = 0;
        virtual void Unk21() = 0;
        virtual void Unk22() = 0;
        virtual void Unk23() = 0;
        virtual void Unk24() = 0;
        virtual void Unk25() = 0;
        virtual void Unk26() = 0;
        virtual void Unk27() = 0;
        virtual void Unk28() = 0;
        virtual void Unk29() = 0;
        virtual void Unk2A() = 0;
        virtual void Unk2B() = 0;
        virtual void Unk2C() = 0;
        virtual void Unk2D() = 0;
        virtual void Unk2E() = 0;
        virtual void Unk2F() = 0;
        virtual void Unk30() = 0;
        virtual void Unk31() = 0;
        virtual void Unk32() = 0;
        virtual void Unk33() = 0;
        virtual void Unk34() = 0;
        virtual void Unk35() = 0;
        virtual void Unk36() = 0;
        virtual void Unk37() = 0;
        virtual void Unk38() = 0;
        virtual void Unk39() = 0;
        virtual void Unk3A() = 0;

        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, uint32_t a_stackID, ErrorLogger::Severity a_severity) const = 0;
        virtual void PostCachedErrorToLogger(const ICachedErrorMessage& a_message, ErrorLogger::Severity a_severity) const = 0;
    };
}

namespace GameScript
{
    bool CheckDetectionLOSValid(Actor* a_actor, TESObjectREFR* a_target, BSScript::IVirtualMachine* a_vm, uint32_t a_stackID);
}

// src: PC_PDB_2019 0x14135b850
bool GameScript::CheckDetectionLOSValid(Actor* a_actor, TESObjectREFR* a_target, BSScript::IVirtualMachine* a_vm, uint32_t a_stackID)
{
    if (a_actor) {
        if (a_target) {
            Actor* targetActor = a_target->cFormType == 0x41 ? static_cast<Actor*>(a_target) : 0;
            bool targetIsActor = targetActor != 0;
            if (!targetIsActor) {
                if (a_actor != TESObjectREFR_pPlayerRefr) {
                    a_vm->PostErrorToLogger("Non-player actors cannot request detection-based LOS to a non-actor", a_stackID, BSScript::ErrorLogger::kError);
                } else {
                    return true;
                }
            }
            return targetIsActor;
        }
        a_vm->PostErrorToLogger("Cannot check for detection LOS with a None target", a_stackID, BSScript::ErrorLogger::kError);
        return false;
    }
    a_vm->PostCachedErrorToLogger(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot check for detection LOS from a None actor"), a_stackID, BSScript::ErrorLogger::kError);
    return false;
}
}   // namespace ns_GameScript_CheckDetectionLOSValid

// @f4 0x14135b960
namespace ns_GameScript_SaveObjectReferenceHandle {
// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x140023870 (Actor), 0x14000ac90 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object; a stale handle is cleared.
// src: PC_PDB_2019 0x14000ab60 (TESObjectREFR)
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


namespace BSStorageDefs {
// src: PC_PDB_2019 BSStorageDefs::ErrorCode
enum ErrorCode {
    kSuccess = 0
};
}

// A stream of bytes.  src: PC_PDB_2019 BSStorage
class BSStorage {
public:
    virtual ~BSStorage();
    virtual void Unknown08();
    virtual void Unknown10();
    virtual void Unknown18();
    virtual BSStorageDefs::ErrorCode Read(uint64_t auiNumBytes, void* apBuffer) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t auiNumBytes, const void* apBuffer);
};

// A form ID packed into three bytes.  src: PC_PDB_2019 BGSNumericIDIndex
class BGSNumericIDIndex {
public:
    BGSNumericIDIndex() : cData1(0), cData2(0), cData3(0) {}

    void SetNumericID(unsigned int auiID);

    unsigned char cData1;
    unsigned char cData2;
    unsigned char cData3;
};

namespace GameScript {
bool WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID);
bool SaveObjectReferenceHandle(BSStorage& arkStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahObj);
}

// Writes a form ID as its three-byte index.  src: PC_PDB_2019 0x141359470
inline bool GameScript::WriteFormIDToSave(BSStorage& arkStorage, unsigned int auiFormID)
{
    BGSNumericIDIndex formIDIndex;
    formIDIndex.SetNumericID(auiFormID);
    return arkStorage.Write(3, &formIDIndex) == BSStorageDefs::kSuccess;
}

// Writes the form ID of the handle's reference, or 0 when it has none.
// src: PC_PDB_2019 0x14135b960
bool GameScript::SaveObjectReferenceHandle(BSStorage& arkStorage, const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >& ahObj)
{
    NiPointer<TESObjectREFR> pobjToMove;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ahObj, pobjToMove);
    return WriteFormIDToSave(arkStorage, pobjToMove ? pobjToMove->iFormID : 0);
}
}   // namespace ns_GameScript_SaveObjectReferenceHandle

// @f4 0x14135baf0
namespace ns_GameScript_CreateVarFromValue_BGSGameScriptUtils {
struct BSTSmartPointerIntrusiveRefCount;
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned int *) throw();
extern void MemoryManager_Deallocate(MemoryManager *, void *, bool) throw();

struct BSFixedString {
    const char *entry;
};
extern const char *BSFixedString_QString(const BSFixedString *) throw();

namespace BSScript {
class Object {
public:
    unsigned DecRef() throw();
    ~Object() throw();
    static void operator delete(void *memory) throw() {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), memory, false);
    }
};
}


template <class T, class Policy> class BSTSmartPointer {
public:
    T *ptr;
    BSTSmartPointer() throw() : ptr(0) {}
    T *operator->() const throw() { return ptr; }
    ~BSTSmartPointer() throw() {
        T *current = ptr;
        if (current && !current->DecRef()) delete current;
    }
};

namespace BSScript {
struct ObjectTypeInfo {
    virtual ~ObjectTypeInfo();
    long refCount;
    BSFixedString name;
};

struct TypeInfo {
    unsigned __int64 type;
};

struct Variable {
    TypeInfo varType;
    unsigned __int64 value;
};

class IObjectHandlePolicy {
public:
    virtual ~IObjectHandlePolicy() throw();
    virtual bool HandleIsLoaded(unsigned id, unsigned __int64 handle) throw();
    virtual void pad2() throw();
    virtual void pad3() throw();
    virtual void pad4() throw();
    virtual void pad5() throw();
    virtual unsigned __int64 GetInvalidHandle() throw();
};

class ObjectBindPolicy;

class IVirtualMachine {
public:
    virtual ~IVirtualMachine() throw();
    virtual void pad1() throw();
    virtual void pad2() throw();
    virtual void pad3() throw();
    virtual void pad4() throw();
    virtual void pad5() throw();
    virtual void pad6() throw();
    virtual void pad7() throw();
    virtual void pad8() throw();
    virtual void pad9() throw();
    virtual void pad10() throw();
    virtual void pad11() throw();
    virtual bool GetTypeForName(const BSFixedString &, unsigned *) throw();
    virtual void pad13() throw();
    virtual void pad14() throw();
    virtual void pad15() throw();
    virtual void pad16() throw();
    virtual void pad17() throw();
    virtual void pad18() throw();
    virtual void pad19() throw();
    virtual void pad20() throw();
    virtual void pad21() throw();
    virtual void pad22() throw();
    virtual bool CreateObject(const BSFixedString &, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> &) throw();
    virtual void pad24() throw();
    virtual void pad25() throw();
    virtual void pad26() throw();
    virtual void pad27() throw();
    virtual void pad28() throw();
    virtual void pad29() throw();
    virtual void pad30() throw();
    virtual bool GetObjectForHandle(unsigned __int64, const char *, bool, BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> *, bool) throw();
    virtual void pad32() throw();
    virtual void pad33() throw();
    virtual void pad34() throw();
    virtual void pad35() throw();
    virtual void pad36() throw();
    virtual void pad37() throw();
    virtual void pad38() throw();
    virtual void pad39() throw();
    virtual void pad40() throw();
    virtual void pad41() throw();
    virtual void pad42() throw();
    virtual void pad43() throw();
    virtual void pad44() throw();
    virtual void pad45() throw();
    virtual void pad46() throw();
    virtual void pad47() throw();
    virtual void pad48() throw();
    virtual void pad49() throw();
    virtual void pad50() throw();
    virtual IObjectHandlePolicy *GetHandlePolicy() throw();
    virtual void pad52() throw();
    virtual ObjectBindPolicy *GetObjectBindPolicy() throw();
};
}

extern const char *BSFixedString_QString(const BSFixedString *) throw();
extern BSScript::TypeInfo *BSScript_TypeInfo_ctor_BSScriptTypeInfo(BSScript::TypeInfo *, const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &, bool) throw();
extern void BSScript_Variable_Cleanup(BSScript::Variable *) throw();
extern void BSScript_Variable_FromObject_BSScriptVariable(BSScript::Variable *, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &) throw();
extern void BSScript_ObjectBindPolicy_BindObject(BSScript::ObjectBindPolicy *, const BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> &, unsigned __int64) throw();

namespace GameScript {
// src: PC_PDB_2019 0x14135baf0
bool CreateVarFromValue(unsigned __int64 ahObjToConvert,
                        const BSTSmartPointer<BSScript::ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> &apTargetType,
                        BSScript::IVirtualMachine &arVM, BSScript::Variable &arVarOut)
{
    unsigned uinativeTypeID = 0;
    bool bNative = arVM.GetTypeForName(apTargetType->name, &uinativeTypeID);
    BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> pnewObj;
    bool bResult;
    BSScript::IObjectHandlePolicy &rkPolicy = *arVM.GetHandlePolicy();
    if (ahObjToConvert == rkPolicy.GetInvalidHandle()) {
        bResult = true;
    } else {
        const char *name = BSFixedString_QString(&apTargetType->name);
        if (arVM.GetObjectForHandle(ahObjToConvert, name, !bNative, &pnewObj, false) && pnewObj.ptr) {
            bResult = true;
        } else {
            bResult = false;
            if (bNative) {
                if (arVM.GetHandlePolicy()->HandleIsLoaded(uinativeTypeID, ahObjToConvert)
                    && arVM.CreateObject(apTargetType->name, pnewObj) && pnewObj.ptr) {
                    bResult = true;
                    BSScript_ObjectBindPolicy_BindObject(arVM.GetObjectBindPolicy(), pnewObj, ahObjToConvert);
                }
            }
        }
    }
    if (bResult) {
        BSScript::TypeInfo kInfo;
        BSScript::TypeInfo newType = *BSScript_TypeInfo_ctor_BSScriptTypeInfo(&kInfo, apTargetType, false);
        BSScript::Variable kOld;
        kOld.varType = arVarOut.varType;
        arVarOut.varType = newType;
        kOld.value = arVarOut.value;
        arVarOut.value = 0;
        BSScript_Variable_Cleanup(&kOld);
        BSScript_Variable_FromObject_BSScriptVariable(&arVarOut, pnewObj);
    }
    return bResult;
}
}
}   // namespace ns_GameScript_CreateVarFromValue_BGSGameScriptUtils

// @f4 0x14135bd00
namespace ns_GameScript_GetQuestFormIDToTrack {
struct Node135bd00 {
    uint8_t unk00[0x14];
    uint32_t id14;
    uint8_t unk18[2];
    uint8_t b1a;
};

struct Str135bd00 {
    void* p;
    Str135bd00() : p(0) {}
    void Init(const void* src);
};

extern void BSScript_ICachedErrorMessage_ctor(void* p);
extern void BSScript_ICachedErrorMessage_dtor(void* p);
extern void BSFixedString_ctor_void(void* s);
extern void BSFixedString_dtor(void* s);

struct MsgBase {
    void* vftable;
    void* ptr;
    MsgBase(void* vt, void* p) : vftable(vt), ptr(p) {}
};

struct Obj135bd00 {
    // 0x1e8 / 8 = 61
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60();
    virtual void vfn1e8(void* msg, uint32_t level);
};

extern BSSpinLock GameScript_ConverterLock;
extern uint8_t converted_BGSGameScriptUtils;
extern uint32_t questFormIDToTrack;
extern char* sVMTraceStatusOfQuest_uValue_str;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable;
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable;

extern Node135bd00* TESForm_GetFormByString(const char* name, uint8_t type);

struct Msg1 {
    void* vt;
    void* ptr;
    uint8_t unk10[8];
    Msg1() {
        BSScript_ICachedErrorMessage_ctor(this);
    }
    void Init(void* v, void* p) {
        vt = v;
        ptr = p;
        BSFixedString_ctor_void(unk10);
    }
    ~Msg1() {
        BSFixedString_dtor(unk10);
        BSScript_ICachedErrorMessage_dtor(this);
    }
};

// src: PC_PDB_2019 0x14135bd00
uint32_t fn_14135bd00(Obj135bd00* self) {
    GameScript_ConverterLock.Lock();
    if (!converted_BGSGameScriptUtils) {
        const char* name = sVMTraceStatusOfQuest_uValue_str;
        converted_BGSGameScriptUtils = 1;
        if (name && *name) {
            Node135bd00* n = TESForm_GetFormByString(name, 0x2c);
            if (n) {
                if (n->b1a == 0x50) {
                    questFormIDToTrack = n->id14;
                    Node135bd00* s = n;
                    Msg1 m;
                    m.Init(&BSScript_Internal_CachedErrorMessageImpl_lambda_3f05b228_vftable, &s);
                    self->vfn1e8(&m, 0);
                } else {
                    Node135bd00* s = n;
                    Msg1 m;
                    m.Init(&BSScript_Internal_CachedErrorMessageImpl_lambda_336031de_vftable, &s);
                    self->vfn1e8(&m, 2);
                }
            } else {
                const char* s = name;
                Msg1 m;
                m.Init(&BSScript_Internal_CachedErrorMessageImpl_lambda_b3124df4_vftable, &s);
                self->vfn1e8(&m, 2);
            }
        }
    }
    uint32_t res = questFormIDToTrack;
    GameScript_ConverterLock.Unlock();
    return res;
}
}   // namespace ns_GameScript_GetQuestFormIDToTrack

// @f4 0x14135c100
namespace ns_lambda_a1c4875e_operator_call {
// The thread's memory context (declared the same way in Setting.h): allocations are filed under its current value.
extern __declspec(thread) uint32_t etMemContextS_2;

// The memory contexts allocations are filed under. Only the one this function uses is listed; its enumerator name
// is reasoned.
enum MEM_CONTEXT
{
    MEM_CONTEXT_SCRIPT_UTILS = 0x12
};

// Files the allocations of its scope under a memory context and restores the previous one at scope exit.
// src: shared symbol map ??0AutoMemContext@@QEAA@W4MEM_CONTEXT@@_NPEBDH@Z (the constructor, which the game inlines
// here). Its last three parameters leave no code in this build, so their defaults are reasoned.
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool = false, const char* = 0, int = 0) : uiPreviousContext(etMemContextS_2)
    {
        etMemContextS_2 = aeContext;
    }
    ~AutoMemContext() { etMemContextS_2 = uiPreviousContext; }

private:
    uint32_t uiPreviousContext;
};

// The engine's interned string handle (BSFixedString.h does not declare its members yet).
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arOther);

    void* pData;
};

// sNoneObjNameC (src: PC_PDB_2019): the name a script gives an object that is not there.
extern BSFixedString sNoneObjNameC_BGSGameScriptUtils;

namespace BSScript
{
// How the script VM turns game objects into handles and back. Only the two slots used here are named, after the
// overrides in the shared symbol map:
//   ?GetHandleForObject@HandlePolicy@GameScript@@UEBA_KIPEBX@Z
//   ?ConvertHandleToString@HandlePolicy@GameScript@@UEBAX_KAEAVBSFixedString@@@Z
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual unsigned __int64 GetHandleForObject(unsigned int auiType, const void* apObject) const;   // 0x38
    virtual void Unk40();
    virtual void Unk48();
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const;   // 0x78
};

// The script VM; only the slot used here is named (by use: it returns the policy the two calls above go to).
class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;   // 0x198
};
}

// The captures of the callback that names a form for a script message: the form and the VM.
struct FormObjectNameCallback
{
    void operator()(BSFixedString& arName) const;

    const TESForm* pForm;                   // 0x0
    const BSScript::IVirtualMachine* pVM;   // 0x8
};

// A lambda's operator() in the game (BGSGameScriptUtils.cpp); the closure's name and its two captures are reasoned.
// Gives the handle string of the captured form, or the "none" name when there is no form.
// src: PC_PDB_2019 0x14135c100
void FormObjectNameCallback::operator()(BSFixedString& arName) const
{
    AutoMemContext memContext(MEM_CONTEXT_SCRIPT_UTILS);
    const BSScript::IObjectHandlePolicy& rPolicy = pVM->GetObjectHandlePolicy();
    if (pForm)
    {
        const unsigned __int64 uiHandle = rPolicy.GetHandleForObject(pForm->cFormType, pForm);
        rPolicy.ConvertHandleToString(uiHandle, arName);
    }
    else
    {
        arName = sNoneObjNameC_BGSGameScriptUtils;
    }
}
}   // namespace ns_lambda_a1c4875e_operator_call

// @f4 0x14135c250
namespace ns_lambda_c64b4243_operator_call {
// The thread's current memory context (the TLS slot AutoMemContext switches).
extern __declspec(thread) int etMemContextS_2;

// Memory contexts; only the one this lambda switches to is known here.
enum MEM_CONTEXT
{
    MC_14135c250 = 0x12
};

// Switches the thread's memory context for the lifetime of the object.  src: PC_PDB_2019 (constructor 0x1400078e0)
class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT aeContext, bool abPush, const char* apFile, int aiLine)
    {
        eOldContext = static_cast<MEM_CONTEXT>(etMemContextS_2);
        etMemContextS_2 = aeContext;
    }
    ~AutoMemContext() { etMemContextS_2 = eOldContext; }

    MEM_CONTEXT eOldContext;
};

// src: PC_PDB_2019 (class BSFixedString, 8 bytes)
class BSFixedString
{
public:
    BSFixedString& operator=(const BSFixedString& arRHS);  // 0x141b41ed0

    void* pData;
};

// sNoneObjNameC (pack data_names)
extern const BSFixedString sNoneObjNameC_BGSGameScriptUtils;

namespace BSScript
{
    class ILoader;
    class ITypeLinkedCallback;
    class ObjectTypeInfo;
    class StructTypeInfo;
    class Object;
    class Struct;
    class Array;
    class TypeInfo;
    class IFunction;
    class Variable;
    class BoundScript;
    class IStackCallbackFunctor;
    class ErrorLogger;

    // Slot order from the modding community's published layout of the 1.10.163 interface; the names
    // GetHandleForObject and ConvertHandleToString and their signatures are confirmed by
    // GameScript::HandlePolicy's overrides (PC_PDB_2019 0x1412e2370, 0x1412e31e0).
    class IObjectHandlePolicy
    {
    public:
        virtual ~IObjectHandlePolicy();
        virtual bool HandleIsType(unsigned int auiTypeID, unsigned __int64 aHandle) const = 0;
        virtual bool GetHandleType(unsigned __int64 aHandle, unsigned int& auiTypeID) const = 0;
        virtual bool IsHandleLoaded(unsigned __int64 aHandle) const = 0;
        virtual bool IsHandleObjectAvailable(unsigned __int64 aHandle) const = 0;
        virtual bool ShouldAttemptToCleanHandle(unsigned __int64 aHandle) const = 0;
        virtual unsigned __int64 EmptyHandle() const = 0;
        virtual unsigned __int64 GetHandleForObject(unsigned int auiTypeID, const void* apObject) const = 0;  // +0x38
        virtual bool HasParent(unsigned __int64 aChildHandle) const = 0;
        virtual unsigned __int64 GetParentHandle(unsigned __int64 aChildHandle) const = 0;
        virtual unsigned __int64 GetHandleScriptsMovedFrom(unsigned __int64 aNewHandle) const = 0;
        virtual unsigned __int64 GetSaveRemappedHandle(unsigned __int64 aSaveHandle) const = 0;
        virtual void* GetObjectForHandle(unsigned int auiTypeID, unsigned __int64 aHandle) const = 0;
        virtual void PersistHandle(unsigned __int64 aHandle) = 0;
        virtual void ReleaseHandle(unsigned __int64 aHandle) = 0;
        virtual void ConvertHandleToString(unsigned __int64 aHandle, BSFixedString& arString) const = 0;  // +0x78
    };

    // Slot order from the modding community's published layout of the 1.10.163 interface. Smart-pointer
    // and functor parameters are written as plain pointers; only the slot positions matter here.
    class IVirtualMachine
    {
    public:
        virtual ~IVirtualMachine();                                                                       // 00
        virtual void SetLoader(ILoader* apLoader) = 0;                                                    // 01
        virtual void SetLinkedCallback(ITypeLinkedCallback* apCallback) = 0;                              // 02
        virtual void Update(float afBudget) = 0;                                                          // 03
        virtual void UpdateTasklets(float afBudget) = 0;                                                  // 04
        virtual void SetOverstressed(bool abOverstressed) = 0;                                            // 05
        virtual bool IsCompletelyFrozen() const = 0;                                                      // 06
        virtual bool RegisterObjectType(unsigned int auiTypeID, const char* apName) = 0;                  // 07
        virtual bool GetScriptObjectType(unsigned int auiTypeID, ObjectTypeInfo*& arpType) = 0;           // 08-09
        virtual bool GetScriptObjectType(const BSFixedString& arName, ObjectTypeInfo*& arpType) = 0;
        virtual bool GetScriptObjectTypeNoLoad(unsigned int auiTypeID, ObjectTypeInfo*& arpType) const = 0;  // 0A-0B
        virtual bool GetScriptObjectTypeNoLoad(const BSFixedString& arName, ObjectTypeInfo*& arpType) const = 0;
        virtual bool GetTypeIDForScriptObject(const BSFixedString& arName, unsigned int& auiTypeID) const = 0;  // 0C
        virtual void GetScriptObjectsWithATypeID(void* apNameList) const = 0;                            // 0D
        virtual bool GetParentNativeType(const BSFixedString& arChild, ObjectTypeInfo*& arpParent) = 0;    // 0E
        virtual bool TypeIsValid(const BSFixedString& arName) = 0;                                        // 0F
        virtual bool ReloadType(const char* apName) = 0;                                                  // 10
        virtual void TasksToJobs(void* apJobList) = 0;                                                    // 11
        virtual void CalculateFullReloadList(const void* apTypes, void* apList) const = 0;               // 12
        virtual bool GetScriptStructType(const BSFixedString& arName, StructTypeInfo*& arpType) = 0;      // 13
        virtual bool GetScriptStructTypeNoLoad(const BSFixedString& arName, StructTypeInfo*& arpType) const = 0;  // 14
        virtual bool GetChildStructTypes(const BSFixedString& arParent, void* apTypes) const = 0;         // 15
        virtual bool CreateObject(const BSFixedString& arName, Object*& arpObject) = 0;                   // 16-17
        virtual bool CreateObject(const BSFixedString& arName, const void* apProperties, Object*& arpObject) = 0;
        virtual bool CreateStruct(const BSFixedString& arName, Struct*& arpStruct) = 0;                   // 18
        virtual bool CreateArray(unsigned int aeElementType, const BSFixedString& arElementTypeName, unsigned int auiCount, Array*& arpArray) = 0;  // 19-1A
        virtual bool CreateArray(const TypeInfo& arType, unsigned int auiCount, Array*& arpArray) = 0;
        virtual bool BindNativeMethod(IFunction* apFunction) = 0;                                         // 1B
        virtual void SetCallableFromTasklets(const char* apObject, const char* apFunction, bool abCallable) = 0;  // 1C-1D
        virtual void SetCallableFromTasklets(const char* apObject, const char* apState, const char* apFunction, bool abCallable) = 0;
        virtual void ForEachBoundObject(unsigned __int64 aHandle, const void* apFunctor) = 0;             // 1E
        virtual bool FindBoundObject(unsigned __int64 aHandle, const char* apTypeName, bool abAllowConst, Object*& arpObject, bool abExactMatch) const = 0;  // 1F
        virtual void MoveBoundObjects(unsigned __int64 aSourceHandle, unsigned __int64 aDestHandle) = 0;  // 20
        virtual void ResetAllBoundObjects(unsigned __int64 aHandle) = 0;                                  // 21
        virtual bool CastObject(Object* const& arpSource, ObjectTypeInfo* const& arpTargetType, Object*& arpCast) = 0;  // 22
        virtual bool SetPropertyValue(Object* const& arpSelf, const char* apProperty, const Variable& arValue, IStackCallbackFunctor* const& arpCallback) = 0;  // 23
        virtual bool GetPropertyValue(Object* const& arpSelf, const char* apProperty, IStackCallbackFunctor* const& arpCallback) = 0;  // 24
        virtual bool GetVariableValue(Object* const& arpObject, unsigned int auiIndex, Variable& arValue) const = 0;  // 25-26
        virtual bool GetVariableValue(unsigned __int64 aHandle, const BSFixedString& arScript, unsigned int auiIndex, Variable& arValue) const = 0;
        virtual bool HandleImplementsEvent(unsigned __int64 aHandle, const BSFixedString& arEvent) const = 0;  // 27
        virtual bool AddEventRelay(unsigned __int64 aSourceHandle, const BSFixedString& arEvent, Object* const& arpDest) = 0;  // 28
        virtual void RemoveEventRelay(unsigned __int64 aSourceHandle, const BSFixedString& arEvent, Object* const& arpDest) = 0;  // 29
        virtual void RemoveAllEventRelays(Object* const& arpDest) = 0;                                    // 2A
        virtual void SendEvent(unsigned __int64 aHandle, const BSFixedString& arEvent, const void* apArgs, const void* apFilter, IStackCallbackFunctor* const& arpCallback) = 0;  // 2B
        virtual bool DispatchStaticCall(const BSFixedString& arObject, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2C
        virtual bool DispatchMethodCall(unsigned __int64 aHandle, const BSFixedString& arObject, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2D-2E
        virtual bool DispatchMethodCall(Object* const& arpSelf, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;
        virtual bool DispatchUnboundMethodCall(unsigned __int64 aHandle, BoundScript* const& arpScript, const BSFixedString& arFunction, const void* apArgs, IStackCallbackFunctor* const& arpCallback) = 0;  // 2F
        virtual bool IsWaitingOnLatent(unsigned int auiStackID) const = 0;                                // 30
        virtual void ReturnFromLatent(unsigned int auiStackID, const Variable& arValue) = 0;             // 31
        virtual ErrorLogger& GetErrorLogger() const = 0;                                                  // 32
        virtual IObjectHandlePolicy& GetObjectHandlePolicy() = 0;                                         // 33 (+0x198)
    };
}

// The lambda's closure: the object it names (+0) and the script virtual machine (+8).
struct NameClosure
{
    const void* pObject;
    BSScript::IVirtualMachine* pVM;
};

// <lambda_c64b4243e6ee272369864dd28396c1d2>::operator()(BSFixedString& arName), written as a free
// function over its closure (a lambda's call operator cannot be defined out of line).
// src: PC_PDB_2019 0x14135c250
void lambda_c64b4243_operator_call(const NameClosure* apClosure, BSFixedString& arName)
{
    AutoMemContext kMemContext(MC_14135c250, true, 0, 0);
    BSScript::IObjectHandlePolicy& rPolicy = apClosure->pVM->GetObjectHandlePolicy();
    if (apClosure->pObject)
    {
        unsigned __int64 uiHandle = rPolicy.GetHandleForObject(0xA0, apClosure->pObject);
        rPolicy.ConvertHandleToString(uiHandle, arName);
    }
    else
    {
        arName = sNoneObjNameC_BGSGameScriptUtils;
    }
}
}   // namespace ns_lambda_c64b4243_operator_call

// @f4 0x14135c860
namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils {
struct _14135c860_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14135c860_TypePtr {
    _14135c860_TypeInfo* ptr;
    _14135c860_TypePtr() : ptr(0) {}
    ~_14135c860_TypePtr() {
        _14135c860_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _14135c860_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _14135c860_Variable {
    _14135c860_VarType type;
    uint64_t value;
};

struct _14135c860_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _14135c860_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _14135c860_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _14135c860_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_14135c860_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_14135c860_VarType* out, _14135c860_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_14135c860_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils(void** objPtr, void* obj, _14135c860_Policy* pol, _14135c860_VM* vm);
_14135c860_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_14135c860_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_14135c860_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_14135c860_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _14135c860_ObjPtr {
    void* ptr;
    _14135c860_ObjPtr() : ptr(0) {}
    ~_14135c860_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_14135c860_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_14135c860_Variable* v, const _14135c860_VarType& t) {
    _14135c860_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x0 and stores it in the output variable.
// src: reasoned name
_14135c860_Variable* BindScriptObject(_14135c860_Variable* out, void* obj, _14135c860_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _14135c860_VarType vt;
        {
            _14135c860_TypePtr tp;
            _14135c860_VarType tmp;
            _14135c860_VarType def;
            _14135c860_VarType* p;
            if (vm->ResolveType(0x0, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _14135c860_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x0, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_TESForm_BGSGameScriptUtils(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _14135c860_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils

// @f4 0x14135ccc0
namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptUtils {
struct _14135ccc0_TypeInfo {
    virtual void DeleteThis(uint32_t flags);
    long refCount;
};

struct _14135ccc0_TypePtr {
    _14135ccc0_TypeInfo* ptr;
    _14135ccc0_TypePtr() : ptr(0) {}
    ~_14135ccc0_TypePtr() {
        _14135ccc0_TypeInfo* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis(1);
        }
    }
};

struct _14135ccc0_VarType {
    union {
        uint64_t raw64;
        uint32_t raw;
    };
};

struct _14135ccc0_Variable {
    _14135ccc0_VarType type;
    uint64_t value;
};

struct _14135ccc0_Policy {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void* GetHandle(uint32_t kind, void* obj);
};

struct _14135ccc0_VM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual bool ResolveType(uint32_t kind, _14135ccc0_TypeInfo** out);
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22();
    virtual bool CreateObject(void* namePtr, void** outObj);
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30();
    virtual bool FindBoundObject(void* handle, const char* name, uint32_t a, void** outObj, bool b);
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50();
    virtual _14135ccc0_Policy* GetPolicy();
};

extern "C" {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
_14135ccc0_VarType* BSScript_TypeInfo_ctor_BSScriptTypeInfo(_14135ccc0_VarType* out, _14135ccc0_TypePtr* ptr, bool arr);
uint8_t* BSScript_TypeInfo_GetObjectTypeInfo(_14135ccc0_VarType* vt);
const char* BSFixedString_QString(void* p);
void BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(void** objPtr, void* obj, _14135ccc0_Policy* pol, _14135ccc0_VM* vm);
_14135ccc0_VarType* BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(_14135ccc0_VarType* out, uint8_t* info, bool arr);
void BSScript_Variable_Cleanup(_14135ccc0_Variable* v);
void BSScript_Variable_FromObject_BSScriptVariable(_14135ccc0_Variable* dst, void** objPtr);
int BSScript_Object_DecRef(void* p);
void BSScript_Object_dtor(void* p);
void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
void MemoryManager_Deallocate(void* mgr, void* p, bool aligned);
}

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

struct _14135ccc0_ObjPtr {
    void* ptr;
    _14135ccc0_ObjPtr() : ptr(0) {}
    ~_14135ccc0_ObjPtr() {
        void* p = ptr;
        if (p && BSScript_Object_DecRef(p) == 0) {
            BSScript_Object_dtor(p);
            MemoryManager_Deallocate(GetMemMgr(), p, false);
        }
    }
};

static inline void InitType(_14135ccc0_VarType* t) {
    t->raw64 = 0;
    t->raw = 0;
}

static inline void ResetVar(_14135ccc0_Variable* v, const _14135ccc0_VarType& t) {
    _14135ccc0_Variable old;
    old.type = v->type;
    v->type = t;
    old.value = v->value;
    v->value = 0;
    BSScript_Variable_Cleanup(&old);
}

// Binds a script object of VM type 0x4 and stores it in the output variable.
// src: reasoned name
_14135ccc0_Variable* BindScriptObject(_14135ccc0_Variable* out, void* obj, _14135ccc0_VM* vm) {
    InitType(&out->type);
    out->value = 0;
    if (obj) {
        _14135ccc0_VarType vt;
        {
            _14135ccc0_TypePtr tp;
            _14135ccc0_VarType tmp;
            _14135ccc0_VarType def;
            _14135ccc0_VarType* p;
            if (vm->ResolveType(0x4, &tp.ptr)) {
                p = BSScript_TypeInfo_ctor_BSScriptTypeInfo(&tmp, &tp, false);
            } else {
                def.raw64 = 0;
                def.raw = 1;
                p = &def;
            }
            vt = *p;
        }
        uint8_t* info = BSScript_TypeInfo_GetObjectTypeInfo(&vt);
        _14135ccc0_ObjPtr objPtr;
        void* handle = vm->GetPolicy()->GetHandle(0x4, obj);
        const char* clsName = BSFixedString_QString(info + 0x10);
        if (!vm->FindBoundObject(handle, clsName, 0, &objPtr.ptr, false)) {
            if (vm->CreateObject(info + 0x10, &objPtr.ptr) && objPtr.ptr) {
                BSScript_Internal_BindCObject_BGSKeyword_BGSGameScriptUtils(&objPtr.ptr, obj, vm->GetPolicy(), vm);
            }
        }
        if (objPtr.ptr) {
            _14135ccc0_VarType tmp2;
            ResetVar(out, *BSScript_TypeInfo_ctor_BSScript_ObjectTypeInfo_bool(&tmp2, info, false));
            BSScript_Variable_FromObject_BSScriptVariable(out, &objPtr.ptr);
        }
    }
    return out;
}
}   // namespace ns_BSScript_Internal_CreateVarFromValue_BGSKeyword_BGSGameScriptUtils

// @f4 0x14135d050
namespace ns_lambda_4ae70dc3_operator_call {
namespace BSStringPool { class Entry; }

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& other);
    BSFixedString& operator=(const char* text);
    const char* QString() const;

private:
    BSStringPool::Entry* pData;
};

class FixedLengthMemoryManagementPol {};

template <class T, unsigned int N, class Policy>
class BSStringT
{
public:
    int SPrintF(const char* format, ...);

    T storage[N];
    const T* data;
    uint16_t length;
    uint16_t capacity;
};

namespace BSScript
{
struct IObjectHandlePolicy
{
    virtual ~IObjectHandlePolicy();
    virtual bool HandleIsType(unsigned int type, uint64_t handle) const;
    virtual bool GetHandleType(uint64_t handle, unsigned int& type) const;
    virtual bool IsHandleLoaded(uint64_t handle) const;
    virtual bool IsHandleObjectAvailable(uint64_t handle) const;
    virtual void Unk28();
    virtual uint64_t EmptyHandle() const;
    virtual uint64_t GetHandleForObject(unsigned int type, const void* object) const;
    virtual bool HasParent(uint64_t handle) const;
    virtual uint64_t GetParentHandle(uint64_t handle) const;
    virtual uint64_t GetSaveRemappedHandle(uint64_t handle) const;
    virtual void Unk58();
    virtual void* GetObjectForHandle(unsigned int type, uint64_t handle) const;
    virtual void PersistHandle(uint64_t handle);
    virtual void ReleaseHandle(uint64_t handle);
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& text) const;
};

class IVirtualMachine
{
public:
    virtual void unk000() = 0;
    virtual void unk008() = 0;
    virtual void unk010() = 0;
    virtual void unk018() = 0;
    virtual void unk020() = 0;
    virtual void unk028() = 0;
    virtual void unk030() = 0;
    virtual void unk038() = 0;
    virtual void unk040() = 0;
    virtual void unk048() = 0;
    virtual void unk050() = 0;
    virtual void unk058() = 0;
    virtual void unk060() = 0;
    virtual void unk068() = 0;
    virtual void unk070() = 0;
    virtual void unk078() = 0;
    virtual void unk080() = 0;
    virtual void unk088() = 0;
    virtual void unk090() = 0;
    virtual void unk098() = 0;
    virtual void unk0a0() = 0;
    virtual void unk0a8() = 0;
    virtual void unk0b0() = 0;
    virtual void unk0b8() = 0;
    virtual void unk0c0() = 0;
    virtual void unk0c8() = 0;
    virtual void unk0d0() = 0;
    virtual void unk0d8() = 0;
    virtual void unk0e0() = 0;
    virtual void unk0e8() = 0;
    virtual void unk0f0() = 0;
    virtual void unk0f8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void unk190() = 0;
    virtual const IObjectHandlePolicy* GetObjectHandlePolicy() = 0;
};
}

struct ScriptMessageContext
{
    TESForm* object;
    BSScript::IVirtualMachine* vm;
};

struct lambda_6a687ddff64d23766f697065ce3dd808
{
    const ScriptMessageContext* context;
    const char* message;
    void operator()(BSFixedString& arMessage) const;
};

extern "C" __declspec(thread) unsigned int etMemContextS_2;

class MemoryContextScope
{
public:
    explicit MemoryContextScope(unsigned int context)
        : previous(etMemContextS_2)
    {
        etMemContextS_2 = context;
    }

    ~MemoryContextScope() { etMemContextS_2 = previous; }

private:
    unsigned int previous;
};

extern const BSFixedString sNoneObjNameC_BGSGameScriptUtils;
extern const char string_2[];
extern const char string_1093[];

// src: PC_PDB_2019 0x14135d050
void lambda_6a687ddff64d23766f697065ce3dd808::operator()(BSFixedString& arMessage) const
{
    BSFixedString objectName;
    const ScriptMessageContext* script = context;
    {
        MemoryContextScope scope(0x12);
        const BSScript::IObjectHandlePolicy* policy = script->vm->GetObjectHandlePolicy();
        const TESForm* object = script->object;

        if (object)
        {
            const uint64_t handle = policy->GetHandleForObject(object->cFormType, object);
            policy->ConvertHandleToString(handle, objectName);
        }
        else
        {
            objectName = sNoneObjNameC_BGSGameScriptUtils;
        }
    }

    char messageBuffer[260];
    strncpy_s(messageBuffer, sizeof(messageBuffer), message, sizeof(messageBuffer) - 1);
    messageBuffer[sizeof(messageBuffer) - 1] = '\0';

    BSStringT<char, 520, FixedLengthMemoryManagementPol> errorBuffer;
    errorBuffer.data = 0;
    errorBuffer.length = 0;
    errorBuffer.capacity = 0;
    errorBuffer.SPrintF(string_1093, objectName.QString(), messageBuffer);
    arMessage = errorBuffer.data ? errorBuffer.data : string_2;
    errorBuffer.data = 0;
}
}   // namespace ns_lambda_4ae70dc3_operator_call

// @f4 0x14135d310
namespace ns_lambda_d889a3e5_operator_call {
// src: PC_PDB_2019 0x14135d310

class BSFixedString {
public:
    const char* m_data;

    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString& rhs);
    BSFixedString& operator=(const char* rhs);
    const char* QString() const;
};

class FixedLengthMemoryManagementPol {
};

template <typename CharT, uint32_t Size, typename MemPol>
class BSStringT {
public:
    CharT m_buffer[Size];
    CharT* m_data;
    uint16_t m_size;
    uint16_t m_capacity;

    BSStringT() : m_data(nullptr), m_size(0), m_capacity(0) {}
    ~BSStringT() { m_data = nullptr; }

    int SPrintF(const char* fmt, ...);

    const char* Get() const {
        return m_data ? m_data : "";
    }
};

struct IObjectHandlePolicy {
    virtual ~IObjectHandlePolicy();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual uint64_t GetHandleForObject(uint32_t typeID, const void* obj);
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void ConvertHandleToString(uint64_t handle, BSFixedString& out);
};

struct IVirtualMachine {
    virtual void vfn00();
    virtual void vfn01();
    virtual void vfn02();
    virtual void vfn03();
    virtual void vfn04();
    virtual void vfn05();
    virtual void vfn06();
    virtual void vfn07();
    virtual void vfn08();
    virtual void vfn09();
    virtual void vfn0a();
    virtual void vfn0b();
    virtual void vfn0c();
    virtual void vfn0d();
    virtual void vfn0e();
    virtual void vfn0f();
    virtual void vfn10();
    virtual void vfn11();
    virtual void vfn12();
    virtual void vfn13();
    virtual void vfn14();
    virtual void vfn15();
    virtual void vfn16();
    virtual void vfn17();
    virtual void vfn18();
    virtual void vfn19();
    virtual void vfn1a();
    virtual void vfn1b();
    virtual void vfn1c();
    virtual void vfn1d();
    virtual void vfn1e();
    virtual void vfn1f();
    virtual void vfn20();
    virtual void vfn21();
    virtual void vfn22();
    virtual void vfn23();
    virtual void vfn24();
    virtual void vfn25();
    virtual void vfn26();
    virtual void vfn27();
    virtual void vfn28();
    virtual void vfn29();
    virtual void vfn2a();
    virtual void vfn2b();
    virtual void vfn2c();
    virtual void vfn2d();
    virtual void vfn2e();
    virtual void vfn2f();
    virtual void vfn30();
    virtual void vfn31();
    virtual void vfn32();
    virtual IObjectHandlePolicy* GetHandlePolicy();
};

struct ScriptObjectContext {
    void* obj;
    IVirtualMachine* vm;
};

struct FormatScriptMessageLambda {
    ScriptObjectContext* context;
    const char* message;
};

extern BSFixedString sNoneObjNameC_BGSGameScriptUtils;
extern __declspec(thread) int32_t etMemContextS_2;

struct ScopedAllocContext {
    int32_t previous;

    explicit ScopedAllocContext(int32_t next) {
        previous = etMemContextS_2;
        etMemContextS_2 = next;
    }

    ~ScopedAllocContext() {
        etMemContextS_2 = previous;
    }
};

void lambda_d889a3e5_operator_call(FormatScriptMessageLambda* self, BSFixedString& arMessage) {
    BSFixedString objectName;
    {
        ScriptObjectContext* ctx = self->context;
        ScopedAllocContext allocScope(18);
        IObjectHandlePolicy* policy = ctx->vm->GetHandlePolicy();
        if (ctx->obj) {
            uint64_t handle = policy->GetHandleForObject(160, ctx->obj);
            policy->ConvertHandleToString(handle, objectName);
        } else {
            objectName = sNoneObjNameC_BGSGameScriptUtils;
        }
    }

    char messageBuffer[260];
    strncpy_s(messageBuffer, sizeof(messageBuffer), self->message, 259);
    messageBuffer[259] = '\0';

    BSStringT<char, 520, FixedLengthMemoryManagementPol> errorBuffer;
    errorBuffer.SPrintF("%s: %s.", objectName.QString(), messageBuffer);
    arMessage = errorBuffer.Get();
}
}   // namespace ns_lambda_d889a3e5_operator_call

// @f4 0x141361e30
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_char_49_u_int_BSScript_ErrorLogger_Severity {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_49_char_49_u_int_BSScript_ErrorLogger_Severity(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_49_char_49_u_int_BSScript_ErrorLogger_Severity

// @f4 0x141361ec0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_50_char_50_u_int_BSScript_ErrorLogger_Severity {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_50_char_50_u_int_BSScript_ErrorLogger_Severity(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_50_char_50_u_int_BSScript_ErrorLogger_Severity

// @f4 0x141361f50
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_68 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_char_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_char_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_char_68(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_char_68

// @f4 0x1413620e0
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4ae70dc3 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_4ae70dc3_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_4ae70dc3(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_4ae70dc3

// @f4 0x141362170
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7294799d {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_7294799d_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_7294799d(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_7294799d

// @f4 0x141362310
namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d889a3e5 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor_void(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_d889a3e5_vftable;
        text = messageText;
        BSFixedString_ctor_void(&name);
    }
};

struct MessageBase;

class Handler {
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
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_lambda_d889a3e5(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace ns_BSScript_IVirtualMachine_PostErrorToLogger_lambda_d889a3e5

// @f4 0x141367e90
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSKeyword : public TESForm
{
};

class BGSStoryEvent
{
public:
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Form, Empty, Empty, Empty, Empty, Empty>
        class StoryEventArguments_141367e90
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            FormStoryEventArgConverter kArg1;       // 00
            EmptyStoryEventArgConverter kArg2;      // 04
            EmptyStoryEventArgConverter kArg3;      // 05
            EmptyStoryEventArgConverter kArg4;      // 06
            EmptyStoryEventArgConverter kArg5;      // 07
            EmptyStoryEventArgConverter kArg6;      // 08
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141367e90 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141367e90::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils

// @f4 0x1413680e0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSKeyword>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSKeyword(BGSKeyword* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;   // unnamed keyword query (8 bytes; no name in the shared symbol map)
};

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class KeywordStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSKeyword(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class UIntStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        // StoryEventArguments<Keyword, Location, Ref, Ref, UInt, UInt>
        class StoryEventArguments_1413680e0
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            KeywordStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            RefStoryEventArgConverter kArg3;   // 08
            RefStoryEventArgConverter kArg4;   // 0C
            UIntStoryEventArgConverter kArg5;   // 10
            UIntStoryEventArgConverter kArg6;   // 14
            const BGSStoryEvent& rEvent;   // 18
            BSScript::IVirtualMachine& rVM;   // 20
            unsigned int uiNumArgs;   // 28
        };

        // src: PC_PDB_2019 0x1413680e0 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_1413680e0::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_2

// @f4 0x141368280
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Empty, Empty, Empty, Empty, Empty>
        class StoryEventArguments_141368280
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            EmptyStoryEventArgConverter kArg2;      // 04
            EmptyStoryEventArgConverter kArg3;      // 05
            EmptyStoryEventArgConverter kArg4;      // 06
            EmptyStoryEventArgConverter kArg5;      // 07
            EmptyStoryEventArgConverter kArg6;      // 08
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141368280 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368280::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_3

// @f4 0x1413684d0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Form, Empty, Empty, Empty, Empty>
        class StoryEventArguments_1413684d0
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            FormStoryEventArgConverter kArg2;   // 04
            EmptyStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 09
            EmptyStoryEventArgConverter kArg5;   // 0A
            EmptyStoryEventArgConverter kArg6;   // 0B
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x1413684d0 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_1413684d0::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_4

// @f4 0x141368730
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class UIntStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Form, UInt, UInt, Empty, Empty>
        class StoryEventArguments_141368730
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            FormStoryEventArgConverter kArg2;   // 04
            UIntStoryEventArgConverter kArg3;   // 08
            UIntStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 10
            EmptyStoryEventArgConverter kArg6;   // 11
            const BGSStoryEvent& rEvent;   // 18
            BSScript::IVirtualMachine& rVM;   // 20
            unsigned int uiNumArgs;   // 28
        };

        // src: PC_PDB_2019 0x141368730 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368730::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_5

// @f4 0x141368930
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Ref, Ref, Empty, Empty, Empty>
        class StoryEventArguments_141368930
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            RefStoryEventArgConverter kArg2;   // 04
            RefStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x141368930 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368930::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_6

// @f4 0x141368b20
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Location, Ref, Empty, Empty, Empty, Empty>
        class StoryEventArguments_141368b20
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            LocationStoryEventArgConverter kArg1;   // 00
            RefStoryEventArgConverter kArg2;   // 04
            EmptyStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 09
            EmptyStoryEventArgConverter kArg5;   // 0A
            EmptyStoryEventArgConverter kArg6;   // 0B
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x141368b20 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141368b20::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_7

// @f4 0x141369430
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Ref, Ref, Location, Empty, Empty, Empty>
        class StoryEventArguments_141369430
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;        // 00
            RefStoryEventArgConverter kArg2;        // 04
            LocationStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;      // 0C
            EmptyStoryEventArgConverter kArg5;      // 0D
            EmptyStoryEventArgConverter kArg6;      // 0E
            const BGSStoryEvent& rEvent;            // 10
            BSScript::IVirtualMachine& rVM;         // 18
            unsigned int uiNumArgs;                 // 20
        };

        // src: PC_PDB_2019 0x141369430 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_141369430::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_12

// @f4 0x141369d20
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17 {
// Sets the thread's memory context for its scope and restores the previous one (name is a guess).
class MemoryContextScope
{
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS_2) { etMemContextS_2 = auiContext; }
    ~MemoryContextScope() { etMemContextS_2 = uiPrevious; }

    uint32_t uiPrevious;
};

class BGSStoryEvent;

namespace BSScript
{
    class IVirtualMachine;

    // The type of a script value; the low word holds the raw type for the simple types.
    class TypeInfo
    {
    public:
        enum RawType
        {
            kNone,
            kObject,
            kString,
            kInt,
            kFloat,
            kBool
        };

        TypeInfo(RawType eType) : uiRawType(0) { *reinterpret_cast<RawType*>(&uiRawType) = eType; }

        uint64_t uiRawType;
    };

    // A script value.
    class Variable
    {
    public:
        Variable() : kType(TypeInfo::kNone) { kValue.i = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arRhs)
        {
            Assign(arRhs);
            return *this;
        }

        TypeInfo kType;
        union
        {
            int64_t i;
            bool b;
        } kValue;

    private:
        void Assign(const Variable& arRhs);
        void Cleanup();
    };
}

class BSScrapArrayAllocator;

// The engine's array template, cut down to what this function uses.
template <class T, class Allocator>
class BSTArray
{
public:
    bool SetSize(uint32_t auiSize);

    T& operator[](uint32_t auiIndex) { return pData[auiIndex]; }

    uint64_t uiUnknown00;   // meaning unknown (allocator)
    T* pData;
    uint32_t uiCapacity;
    uint32_t uiSize;
    uint64_t uiUnknown18;   // meaning unknown
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

extern "C" uint64_t BSScript_Variable_QNoneValue_noneVar;
extern "C" uint64_t noneVar_uiValue;
extern "C" uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" uint8_t atexit_BSScript_Variable_QNoneValue_noneVar;
void atexit_atonexit(void* arg);
void BSScript_Variable_Assign(BSScript::Variable* target, const BSScript::Variable* source);

// The engine keeps a shared None value and registers its cleanup once, on first use.
static inline void EnsureNoneVariable()
{
    uint32_t flags = BSScript_Variable_QNoneValue_local_static_guard;
    if (!(flags & 1))
    {
        BSScript_Variable_QNoneValue_noneVar = 0;
        *reinterpret_cast<uint32_t*>(&BSScript_Variable_QNoneValue_noneVar) = 0;
        noneVar_uiValue = 0;
        flags |= 1;
        BSScript_Variable_QNoneValue_local_static_guard = flags;
        atexit_atonexit(&atexit_BSScript_Variable_QNoneValue_noneVar);
    }
}

namespace GameScript
{
    namespace
    {
        // Each converter fills one script argument from the story event; uiIndex selects the event's value.
        struct RefStoryEventArgConverter
        {
            uint32_t uiIndex;
        };

        struct UIntStoryEventArgConverter
        {
            uint32_t uiIndex;
        };

        // Fills its argument with the None value.
        struct EmptyStoryEventArgConverter
        {
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                EnsureNoneVariable();
                BSScript_Variable_Assign(&arVar, reinterpret_cast<const BSScript::Variable*>(&BSScript_Variable_QNoneValue_noneVar));
            }
        };

        template <class A0, class A1, class A2, class A3, class A4, class A5>
        class StoryEventArguments
        {
        public:
            bool operator()(BSScrapArray<BSScript::Variable>& arArgs) const;

            A0 kArg0;
            A1 kArg1;
            A2 kArg2;
            A3 kArg3;
            A4 kArg4;
            A5 kArg5;
            const BGSStoryEvent* pEvent;
            BSScript::IVirtualMachine* pVM;   // the type is a guess: the converters make virtual calls on it
            uint32_t uiArgCount;
        };
    }
}

// The converters' out-of-line bodies (not bound in the symbol map).
void GameScript_RefStoryEventArgConverter_ConvertVariable(const GameScript::RefStoryEventArgConverter* apConverter, const BGSStoryEvent& arEvent,
                   BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);
void GameScript_UIntStoryEventArgConverter_ConvertVariable(const GameScript::UIntStoryEventArgConverter* apConverter, const BGSStoryEvent& arEvent,
                   BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar);

namespace GameScript
{
    namespace
    {
        // src: PC_PDB_2019 0x141369d20
        template <>
        bool StoryEventArguments<RefStoryEventArgConverter, RefStoryEventArgConverter, UIntStoryEventArgConverter,
                                 UIntStoryEventArgConverter, EmptyStoryEventArgConverter,
                                 EmptyStoryEventArgConverter>::operator()(BSScrapArray<BSScript::Variable>& arArgs) const
        {
            MemoryContextScope kContext(0x12);

            arArgs.SetSize(uiArgCount);
            GameScript_RefStoryEventArgConverter_ConvertVariable(&kArg0, *pEvent, *pVM, arArgs[0]);
            if (uiArgCount > 1)
                GameScript_RefStoryEventArgConverter_ConvertVariable(&kArg1, *pEvent, *pVM, arArgs[1]);
            if (uiArgCount > 2)
                GameScript_UIntStoryEventArgConverter_ConvertVariable(&kArg2, *pEvent, *pVM, arArgs[2]);
            if (uiArgCount > 3)
                GameScript_UIntStoryEventArgConverter_ConvertVariable(&kArg3, *pEvent, *pVM, arArgs[3]);
            if (uiArgCount > 4)
            {
                BSScript::Variable* vars = arArgs.pData;
                EnsureNoneVariable();
                BSScript_Variable_Assign(&vars[4], reinterpret_cast<const BSScript::Variable*>(&BSScript_Variable_QNoneValue_noneVar));
            }
            if (uiArgCount > 5)
            {
                BSScript::Variable* vars = arArgs.pData;
                EnsureNoneVariable();
                BSScript_Variable_Assign(&vars[5], reinterpret_cast<const BSScript::Variable*>(&BSScript_Variable_QNoneValue_noneVar));
            }
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_17

// @f4 0x14136a290
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20 {
// src: PC_PDB_2019 0x14136a290
// GameScript::StoryEventArguments<Ref,Form,Empty,Empty,Empty,Empty>::operator()(BSScrapArray<BSScript::Variable>&) const
extern __declspec(thread) int32_t etMemContextS_2; // src: reasoned (TLS memory context)

struct BGSKeyword;
struct BGSStoryEvent;
BGSKeyword* BGSStoryEvent_QForm(const BGSStoryEvent* self, uint32_t idx); // BGSStoryEvent::QKeyword

namespace BSScript {
class Variable {
private:
  void Assign(const Variable& other);
public:
  void operator=(const Variable& other) { Assign(other); }
private:
  void Cleanup();
public:
  ~Variable() { Cleanup(); }
  struct TypeInfo { union { uint64_t bits; uint32_t rawType; }; } varType;
  uint64_t value;
};
}
using BSScript::Variable;

Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(BGSKeyword* form, void* vm);       // CreateVarFromValue<TESForm>

struct ScrapStorage { // BSScrapArray<BSScript::Variable>
  void* heap;
  Variable* data;
  uint32_t capacity;
};
struct VarArray : ScrapStorage, BSTArrayBase {};
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VarArray* self, uint32_t n); // BSTArray::SetSize

struct StoryEventArgs { // src: reasoned
  uint32_t referenceIndex;
  uint32_t keywordIndex;
  uint8_t emptyConverters[4];
  BGSStoryEvent* event;
  void* vm;
  uint32_t argCount;
};
void GameScript_RefStoryEventArgConverter_ConvertVariable(const StoryEventArgs* self, BGSStoryEvent* event, void* vm, Variable* out); // RefStoryEventArgConverter::ConvertVariable

extern Variable BSScript_Variable_QNoneValue_noneVar; // noneVar
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard; // src: reasoned (noneVar init guard)
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar(); // src: reasoned (noneVar atexit dtor)
extern "C" int __cdecl atexit(void (__cdecl*)(void));

template<unsigned Index>
static inline void EmptyConvert(Variable* data)
{
  uint32_t guard = BSScript_Variable_QNoneValue_local_static_guard;
  if (!(guard & 1)) {
    BSScript_Variable_QNoneValue_noneVar.varType.bits = 0;
    BSScript_Variable_QNoneValue_noneVar.varType.rawType = 0;
    BSScript_Variable_QNoneValue_noneVar.value = 0;
    BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
  }
  data[Index] = BSScript_Variable_QNoneValue_noneVar;
}

struct ContextScope {
  int32_t previous;
  explicit ContextScope(int32_t next) : previous(etMemContextS_2) { etMemContextS_2 = next; }
  ~ContextScope() { etMemContextS_2 = previous; }
};
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20(const StoryEventArgs* self, VarArray* arArgs)
{
  ContextScope scope(0x12);
  BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, self->argCount);
  GameScript_RefStoryEventArgConverter_ConvertVariable(self, self->event, self->vm, arArgs->data);
  if (self->argCount > 1) {
    Variable* dst = arArgs->data;
    void* vm = self->vm;
    Variable tmp = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(BGSStoryEvent_QForm(self->event, self->keywordIndex), vm);
    Variable::TypeInfo newType = tmp.varType;
    tmp.varType = dst[1].varType;
    uint64_t newValue = tmp.value;
    dst[1].varType = newType;
    uint64_t oldValue = dst[1].value;
    dst[1].value = newValue;
    tmp.value = oldValue;
  }
  if (self->argCount > 2) EmptyConvert<2>(arArgs->data);
  if (self->argCount > 3) EmptyConvert<3>(arArgs->data);
  if (self->argCount > 4) EmptyConvert<4>(arArgs->data);
  if (self->argCount > 5) EmptyConvert<5>(arArgs->data);
  return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_20

// @f4 0x14136a690
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_22 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Ref, Location, Location, Empty, Empty, Empty>
        class StoryEventArguments_14136a690
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_22(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            LocationStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x14136a690 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_14136a690::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_22(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_22

// @f4 0x14136a8b0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_23 {
// src: PC_PDB_2019 0x14136a290
// GameScript::StoryEventArguments<Ref,Form,Empty,Empty,Empty,Empty>::operator()(BSScrapArray<BSScript::Variable>&) const
extern __declspec(thread) int32_t etMemContextS_2; // src: reasoned (TLS memory context)

struct BGSKeyword;
struct BGSStoryEvent;
BGSKeyword* BGSStoryEvent_QLocation(const BGSStoryEvent* self, uint32_t idx); // BGSStoryEvent::QKeyword

namespace BSScript {
class Variable {
private:
  void Assign(const Variable& other);
public:
  void operator=(const Variable& other) { Assign(other); }
private:
  void Cleanup();
public:
  ~Variable() { Cleanup(); }
  struct TypeInfo { union { uint64_t bits; uint32_t rawType; }; } varType;
  uint64_t value;
};
}
using BSScript::Variable;

Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSKeyword* form, void* vm);       // CreateVarFromValue<TESForm>

struct ScrapStorage { // BSScrapArray<BSScript::Variable>
  void* heap;
  Variable* data;
  uint32_t capacity;
};
struct VarArray : ScrapStorage, BSTArrayBase {};
bool BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(VarArray* self, uint32_t n); // BSTArray::SetSize

struct StoryEventArgs { // src: reasoned
  uint32_t referenceIndex;
  uint32_t keywordIndex;
  uint8_t emptyConverters[4];
  BGSStoryEvent* event;
  void* vm;
  uint32_t argCount;
};
void GameScript_RefStoryEventArgConverter_ConvertVariable(const StoryEventArgs* self, BGSStoryEvent* event, void* vm, Variable* out); // RefStoryEventArgConverter::ConvertVariable

extern Variable BSScript_Variable_QNoneValue_noneVar; // noneVar
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard; // src: reasoned (noneVar init guard)
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar(); // src: reasoned (noneVar atexit dtor)
extern "C" int __cdecl atexit(void (__cdecl*)(void));

template<unsigned Index>
static inline void EmptyConvert(Variable* data)
{
  uint32_t guard = BSScript_Variable_QNoneValue_local_static_guard;
  if (!(guard & 1)) {
    BSScript_Variable_QNoneValue_noneVar.varType.bits = 0;
    BSScript_Variable_QNoneValue_noneVar.varType.rawType = 0;
    BSScript_Variable_QNoneValue_noneVar.value = 0;
    BSScript_Variable_QNoneValue_local_static_guard = guard | 1;
    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
  }
  data[Index] = BSScript_Variable_QNoneValue_noneVar;
}

struct ContextScope {
  int32_t previous;
  explicit ContextScope(int32_t next) : previous(etMemContextS_2) { etMemContextS_2 = next; }
  ~ContextScope() { etMemContextS_2 = previous; }
};
bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_23(const StoryEventArgs* self, VarArray* arArgs)
{
  ContextScope scope(0x12);
  BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(arArgs, self->argCount);
  GameScript_RefStoryEventArgConverter_ConvertVariable(self, self->event, self->vm, arArgs->data);
  if (self->argCount > 1) {
    Variable* dst = arArgs->data;
    void* vm = self->vm;
    Variable tmp = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSStoryEvent_QLocation(self->event, self->keywordIndex), vm);
    Variable::TypeInfo newType = tmp.varType;
    tmp.varType = dst[1].varType;
    uint64_t newValue = tmp.value;
    dst[1].varType = newType;
    uint64_t oldValue = dst[1].value;
    dst[1].value = newValue;
    tmp.value = oldValue;
  }
  if (self->argCount > 2) EmptyConvert<2>(arArgs->data);
  if (self->argCount > 3) EmptyConvert<3>(arArgs->data);
  if (self->argCount > 4) EmptyConvert<4>(arArgs->data);
  if (self->argCount > 5) EmptyConvert<5>(arArgs->data);
  return true;
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_23

// @f4 0x14136aac0
namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_24 {
extern __declspec(thread) int etMemContextS_2;   // current memory context

// stand-in for the scoped memory-context switch (as verified 0x14066dc80)
struct AutoMemContext
{
    AutoMemContext(int aiContext) : iOld(etMemContextS_2) { etMemContextS_2 = aiContext; }
    ~AutoMemContext() { etMemContextS_2 = iOld; }
    int iOld;
};

namespace BSScript
{
    class IVirtualMachine;

    class TypeInfo
    {
    public:
        TypeInfo() : uiData(0) { eType = 0; }

        union
        {
            unsigned int eType;
            unsigned __int64 uiData;
        };
    };

    class Variable
    {
    public:
        Variable() { kValue.p = 0; }
        ~Variable() { Cleanup(); }

        Variable& operator=(const Variable& arOther)
        {
            Assign(arOther);
            return *this;
        }
        Variable& operator=(Variable&& arOther)
        {
            TypeInfo kTmpType = arOther.kType;
            arOther.kType = kType;
            kType = kTmpType;
            void* pTmp = arOther.kValue.p;
            arOther.kValue.p = kValue.p;
            kValue.p = pTmp;
            return *this;
        }

    private:
        void Cleanup();
        void Assign(const Variable& arOther);

        TypeInfo kType;   // 00
        union
        {
            int i;
            unsigned int u;
            float f;
            bool b;
            void* p;
        } kValue;         // 08
    };
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int auiSize);
    // the data pointer goes through a local first: this decides that the game sets up the element address (rcx)
    // before the noneVar address (rdx) at the three inlined Assign calls
    T& operator[](unsigned int auiIndex)
    {
        T* pData = static_cast<T*>(this->data);
        return pData[auiIndex];
    }
};

class BGSLocation : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<BGSLocation>
BSScript::Variable BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(BGSLocation* apValue, BSScript::IVirtualMachine& arVM);

class BGSKeyword : public TESForm
{
};

// BSScript::Internal::CreateVarFromValue<TESForm>
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(TESForm* apValue, BSScript::IVirtualMachine& arVM);

class BGSStoryEvent
{
public:
    TESForm* QForm(unsigned int auiIndex) const;
    BGSKeyword* QKeyword(unsigned int auiIndex) const;
};

// Stand-ins for the function-local `static BSScript::Variable noneVar;` (BSScript_Variable_QNoneValue_noneVar), its init guard (0x145a69260)
// and its atexit destructor stub (0x142bd23c0): the guard and stub have no names in the shared symbol map.
extern BSScript::Variable BSScript_Variable_QNoneValue_noneVar;
extern uint32_t BSScript_Variable_QNoneValue_local_static_guard;
extern "C" void atexit_BSScript_Variable_QNoneValue_noneVar();

namespace GameScript
{
    namespace
    {
        class RefStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const;

            unsigned int uiIndex;   // 00
        };

        class LocationStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_BGSLocation_BGSGameScriptUtils(static_cast<BGSLocation*>(arEvent.QForm(uiIndex)), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class FormStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent& arEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVar) const
            {
                BSScript::Variable kVar = BSScript_Internal_CreateVarFromValue_TESForm_BGSGameScriptUtils(arEvent.QKeyword(uiIndex), arVM);
                arVar = static_cast<BSScript::Variable&&>(kVar);
            }

            unsigned int uiIndex;   // 00
        };

        class EmptyStoryEventArgConverter
        {
        public:
            void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable& arVar) const
            {
                if (!(BSScript_Variable_QNoneValue_local_static_guard & 1))
                {
                    BSScript_Variable_QNoneValue_local_static_guard |= 1;
                    ::new (static_cast<void*>(&BSScript_Variable_QNoneValue_noneVar)) BSScript::Variable;
                    atexit(atexit_BSScript_Variable_QNoneValue_noneVar);
                }
                arVar = BSScript_Variable_QNoneValue_noneVar;
            }
        };

        // StoryEventArguments<Ref, Location, Form, Empty, Empty, Empty>
        class StoryEventArguments_14136aac0
        {
        public:
            bool GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_24(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const;

            RefStoryEventArgConverter kArg1;   // 00
            LocationStoryEventArgConverter kArg2;   // 04
            FormStoryEventArgConverter kArg3;   // 08
            EmptyStoryEventArgConverter kArg4;   // 0C
            EmptyStoryEventArgConverter kArg5;   // 0D
            EmptyStoryEventArgConverter kArg6;   // 0E
            const BGSStoryEvent& rEvent;   // 10
            BSScript::IVirtualMachine& rVM;   // 18
            unsigned int uiNumArgs;   // 20
        };

        // src: PC_PDB_2019 0x14136aac0 (StoryEventArguments<...>::operator())
        bool StoryEventArguments_14136aac0::GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_24(BSTArray<BSScript::Variable, BSScrapArrayAllocator>& arArgs) const
        {
            AutoMemContext kContext(0x12);
            arArgs.SetSize(uiNumArgs);
            kArg1.ConvertVariable(rEvent, rVM, arArgs[0]);
            if (uiNumArgs > 1)
                kArg2.ConvertVariable(rEvent, rVM, arArgs[1]);
            if (uiNumArgs > 2)
                kArg3.ConvertVariable(rEvent, rVM, arArgs[2]);
            if (uiNumArgs > 3)
                kArg4.ConvertVariable(rEvent, rVM, arArgs[3]);
            if (uiNumArgs > 4)
                kArg5.ConvertVariable(rEvent, rVM, arArgs[4]);
            if (uiNumArgs > 5)
                kArg6.ConvertVariable(rEvent, rVM, arArgs[5]);
            return true;
        }
    }
}
}   // namespace ns_GameScript_StoryEventArguments_operator_call_BGSGameScriptUtils_24

// @f4 0x14136bcc0
namespace ns_GameScript_BoolStoryEventArgConverter_ConvertVariable {
class BGSStoryEvent {public:unsigned int uiID,uiIndex;unsigned __int64 MemberArray[6];unsigned int QValue(unsigned int)const;};
namespace BSScript {
class IVirtualMachine;
class TypeInfo {
public:
 enum RawType { None=0,Object=1,String=2,Int=3,Bool=5 };
 union Data {unsigned __int64 uiRawData;RawType eRawType;Data():uiRawData(0){}}uData;
 TypeInfo(RawType raw){uData.eRawType=raw;}
 RawType GetRawType()const;
};
class Variable {
public:
 TypeInfo VarType;unsigned __int64 uiValue;
 explicit Variable(const TypeInfo& type):VarType(type),uiValue(0){}
 void SetBool(bool value){if(VarType.GetRawType()==TypeInfo::Bool)uiValue=value;}
 ~Variable(){Cleanup();}
 Variable& operator=(Variable&& other){std::swap(VarType.uData.uiRawData,other.VarType.uData.uiRawData);std::swap(uiValue,other.uiValue);return *this;}
private:void Cleanup();
};
}
namespace GameScript {namespace {
class StoryEventArgConverterBase {public:unsigned int uiIndex;};
class BoolStoryEventArgConverter:public StoryEventArgConverterBase {
public:void ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine& arVM,BSScript::Variable& arVariable)const;
};
// src: PC_PDB_2019 0x14136bcc0
void BoolStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine&,BSScript::Variable& arVariable)const {
 unsigned int value=aEvent.QValue(uiIndex);
 BSScript::TypeInfo type(BSScript::TypeInfo::Bool);
 BSScript::Variable converted(type);
 converted.SetBool(value!=0);
 arVariable=std::move(converted);
}
}}
}   // namespace ns_GameScript_BoolStoryEventArgConverter_ConvertVariable

// @f4 0x14136be30
namespace ns_GameScript_KeywordStoryEventArgConverter_ConvertVariable {
class BGSStoryEvent;
class TESForm;

namespace BSScript {

class IVirtualMachine;

// A value held by a script.  src: PC_PDB_2019
class Variable {
public:
    ~Variable() { Cleanup(); }

private:
    void Cleanup();

public:
    uint64_t varType;
    uint64_t value;
};

}

// The names below are the ones the binary's symbol map gives these calls.
struct _14135ccc0_Variable;
struct _14135ccc0_VM;
_14135ccc0_Variable* BindScriptObject(_14135ccc0_Variable* apVariable, void* apObject, _14135ccc0_VM* apVM);

TESForm* BGSStoryEvent_QKeyword(const BGSStoryEvent& aEvent, uint32_t auiIndex);

// Converts one story event argument (a keyword) into a script variable.
// src: PC_PDB_2019 0x14136be30
namespace GameScript {
namespace {

struct KeywordStoryEventArgConverter {
    uint32_t uiIndex;

    void ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const;
};

void KeywordStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const
{
    BSScript::Variable var;
    BindScriptObject((_14135ccc0_Variable*)&var, BGSStoryEvent_QKeyword(aEvent, uiIndex), (_14135ccc0_VM*)&arVM);
    uint64_t t = arVariable.varType; arVariable.varType = var.varType; var.varType = t;
    uint64_t v = var.value; var.value = arVariable.value; arVariable.value = v;
}

}
}
}   // namespace ns_GameScript_KeywordStoryEventArgConverter_ConvertVariable

// @f4 0x14136bf10
namespace ns_GameScript_RefStoryEventArgConverter_ConvertVariable {
// Variable payload move follows submitted UInt sibling sub_a1123b9062524d55831c,
// sol-1/clm_ff41e4c5692943f7b06c/candidate.cpp; adapted reference semantics below.
// Reconstructed using Library L0582 (measured, proposed), probe 0x140c7dc40.
// Current target 0x14136bf10 has its own packet and ownership semantics.

// A smart pointer that holds a reference.  src: PC_PDB_2019 (NiPointer<TESObjectREFR>)
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(nullptr) {}
    NiPointer(const NiPointer& aRhs) : m_pObject(aRhs.m_pObject)
    {
        if (m_pObject) {
            m_pObject->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (m_pObject) {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject) {
            if (apObject) {
                apObject->IncRefCount();
            }
            m_pObject = apObject;
            if (pOld) {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

// A handle: 21 bits of entry index, then 5 bits of age.  src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>)
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}

    unsigned int iBits;
};

// A handle to an object.  src: PC_PDB_2019 (BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >)
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

// The table of objects that handles point at.  src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle>
class BSPointerHandleManager {
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};

// src: PC_PDB_2019 HandleManager
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {
};

// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.  src: PC_PDB_2019 BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    typedef T Object;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object; clears a stale handle and the pointer.
// src: PC_PDB_2019 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = nullptr;
        }
    } else {
        spSmartPointerOut = nullptr;
    }
    return spSmartPointerOut.m_pObject != nullptr;
}


template<class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::Object> {
public:
    typedef typename Interface::Object Object;
    explicit BSPointerHandleSmartPointer(const BSPointerHandle<Object, BSUntypedPointerHandle<21,5> >& handle) {
        Interface::GetSmartPointer(handle, *this);
    }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21,5> > ObjectRefHandle;
class BGSStoryEvent {
public:
    unsigned int uiID,uiIndex;
    unsigned __int64 MemberArray[6];
    ObjectRefHandle QRef(unsigned int) const;
};
namespace BSScript {
class IVirtualMachine;
class TypeInfo { public: union Data { unsigned __int64 uiRawData; } uData; };
class Variable {
public:
    TypeInfo VarType;
    unsigned __int64 uiValue;
    ~Variable() { Cleanup(); }
    Variable& operator=(Variable&& other) {
        std::swap(VarType.uData.uiRawData, other.VarType.uData.uiRawData);
        std::swap(other.uiValue, uiValue);
        return *this;
    }
private: void Cleanup();
};
}
// PDB identity: BSScript::Internal::CreateVarFromValue<TESObjectREFR>.
// This specialization's linkage name is not bound in the current shared map.
BSScript::Variable BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils(TESObjectREFR*, BSScript::IVirtualMachine&);
namespace GameScript { namespace {
class StoryEventArgConverterBase { public: unsigned int uiIndex; };
class RefStoryEventArgConverter : public StoryEventArgConverterBase {
public: void ConvertVariable(const BGSStoryEvent&, BSScript::IVirtualMachine&, BSScript::Variable&) const;
};
// src: PC_PDB_2019 0x14136bf10
void RefStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent, BSScript::IVirtualMachine& arVM, BSScript::Variable& arVariable) const {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > pobj(aEvent.QRef(uiIndex));
    BSScript::Variable converted = BSScript_Internal_CreateVarFromValue_TESObjectREFR_BGSGameScriptUtils(pobj.m_pObject, arVM);
    arVariable = std::move(converted);
}
} }
}   // namespace ns_GameScript_RefStoryEventArgConverter_ConvertVariable

// @f4 0x14136bfc0
namespace ns_GameScript_UIntStoryEventArgConverter_ConvertVariable {
class BGSStoryEvent {public:unsigned int uiID,uiIndex;unsigned __int64 MemberArray[6];unsigned int QValue(unsigned int)const;};
namespace BSScript {
class IVirtualMachine;
class TypeInfo {
public:
 enum RawType { None=0,Object=1,String=2,Int=3 };
 union Data {unsigned __int64 uiRawData;RawType eRawType;Data():uiRawData(0){}}uData;
 TypeInfo(RawType raw){uData.eRawType=raw;}
 RawType GetRawType()const;
};
class Variable {
public:
 TypeInfo VarType;unsigned __int64 uiValue;
 explicit Variable(const TypeInfo& type):VarType(type),uiValue(0){}
 void SetUInt(unsigned int value){if(VarType.GetRawType()==TypeInfo::Int)uiValue=value;}
 ~Variable(){Cleanup();}
 Variable& operator=(Variable&& other){std::swap(VarType.uData.uiRawData,other.VarType.uData.uiRawData);std::swap(uiValue,other.uiValue);return *this;}
private:void Cleanup();
};
}
namespace GameScript {namespace {
class StoryEventArgConverterBase {public:unsigned int uiIndex;};
class UIntStoryEventArgConverter:public StoryEventArgConverterBase {
public:void ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine& arVM,BSScript::Variable& arVariable)const;
};
// src: PC_PDB_2019 0x14136bfc0
void UIntStoryEventArgConverter::ConvertVariable(const BGSStoryEvent& aEvent,BSScript::IVirtualMachine&,BSScript::Variable& arVariable)const {
 unsigned int value=aEvent.QValue(uiIndex);
 BSScript::TypeInfo type(BSScript::TypeInfo::Int);
 BSScript::Variable converted(type);
 converted.SetUInt(value);
 arVariable=std::move(converted);
}
}}
}   // namespace ns_GameScript_UIntStoryEventArgConverter_ConvertVariable

// @f4 0x142ad5280
namespace ns_init_sVMTraceStatusOfQuest {
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
}   // namespace ns_init_sVMTraceStatusOfQuest

// @f4 0x142bf7e80
namespace ns_atexit_sVMTraceStatusOfQuest {
// src: PC_PDB_2019 0x142ad5280: sVMTraceStatusOfQuest. One definition, two functions: its dynamic initializer 0x142ad5280 and its atexit
// destructor 0x142bf7e80.
SettingT<INISettingCollection> sVMTraceStatusOfQuest("sTraceStatusOfQuest:Papyrus", "");
}   // namespace ns_atexit_sVMTraceStatusOfQuest
