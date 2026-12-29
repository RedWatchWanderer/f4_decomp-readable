// Functions of game/interface/hud/HUDRolloverModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include <type_traits>
#include <intrin.h>
#include <emmintrin.h>
#include <stdlib.h>
#include "BSIntrusiveRefCounted.h"
#include "MemoryManager.h"

// @f4 0x140ab6100
namespace ns_HUDRolloverModel_ctor {
// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    BSInputEventUser() : inputEventHandlingEnabled(true) {}
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;   // +08  src: modding community (CommonLibF4)
};

// The sizes of the value sinks this model holds.  src: reasoned (from the layout)
template <class T>
struct ValueEventSinkSize {
    enum { value = 0x18 };
};
// Receives the events of one kind and keeps the latest value.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSink {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSink();
    uint8_t pad00[ValueEventSinkSize<T>::value];
};
// Keeps the latest value of an event and sends it to whoever asks.  src: PC_PDB_2019 (class name)
template <class T>
class BSTValueEventSource {
public:
    // src: PC_PDB_2019 (bound name)
    BSTValueEventSource();
    uint8_t pad00[ValueEventSinkSize<T>::value];
};

struct TESCommandModeEnterEvent;
struct TESCommandModeExitEvent;
struct PickRefStateChangedEvent;
class QuickContainerStateEvent;
struct HUDReinitializedEvent;
class PlayerCommandTypeEvent;
class CompanionMenuEnabled;
class QuickContainerStateRequiresUpdate;
class RolloverSuppressedEvent;
class IsPipboyActiveEvent;
class PlayerCrosshairModeEvent;
class PlayerActivatePickRefEvent;
template <>
struct ValueEventSinkSize<QuickContainerStateEvent> {
    enum { value = 0xD8 };
};
template <>
struct ValueEventSinkSize<PlayerCommandTypeEvent> {
    enum { value = 0x20 };
};

// The sinks the symbols bind under one name each.  src: PC_PDB_2019 (class names)
class BSTValueEventSink_ViewCasterUpdateEvent {
public:
    BSTValueEventSink_ViewCasterUpdateEvent();
    uint8_t pad00[0x58];
};
class BSTValueEventSink_AutoLoadDoorRolloverEvent {
public:
    BSTValueEventSink_AutoLoadDoorRolloverEvent();
    uint8_t pad00[0x30];
};
class BSTValueEventSink_MultiActivateUseRolloverEvent {
public:
    BSTValueEventSink_MultiActivateUseRolloverEvent();
    uint8_t pad00[0x20];
};
class BSTValueEventSink_InventoryUpdateEvent {
public:
    BSTValueEventSink_InventoryUpdateEvent();
    uint8_t pad00[0x20];
};
// The value sources the symbols bind under one name each.  src: PC_PDB_2019 (class names)
class EventSource {
public:
    EventSource();
    uint8_t pad00[0x18];
};
class EventSourceCopy {
public:
    EventSourceCopy();
    uint8_t pad00[0x40];
};
class LocalEventSource {
public:
    LocalEventSource();
    uint8_t pad00[0x18];
};

// A value that may be absent.  src: PC_PDB_2019 (class name); layout src: reasoned
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    T value;
    bool hasValue;
};
// The UI's debug log (empty in this build).  src: PC_PDB_2019 (class name)
namespace nsUIDebug {
    class UIDebugLogger_NoOp {
    };
}

// The data of the HUD's quick container.  src: PC_PDB_2019 (class name)
class HUDQuickContainerDataModel {
public:
    // src: PC_PDB_2019 (bound name)
    HUDQuickContainerDataModel();
    uint8_t pad00[0x288];
};

// The events of placed objects.  src: PC_PDB_2019 (namespace name)
namespace TESObjectREFR_Events {
    // TESObjectREFR_Events::RegisterForCommandModeEnter  // src: modding community (Buffout 4 PDB) 0x140435220
    void RegisterForCommandModeEnter(BSTEventSink<TESCommandModeEnterEvent>* sink);
    // TESObjectREFR_Events::RegisterForCommandModeExit  // src: modding community (Buffout 4 PDB) 0x1404352e0
    void RegisterForCommandModeExit(BSTEventSink<TESCommandModeExitEvent>* sink);
}

// The data of the HUD's rollover (what the crosshair is on).  src: PC_PDB_2019 (class name, bases and field names)
class HUDRolloverModel : public nsUIDebug::UIDebugLogger_NoOp, public BSTEventSink<TESCommandModeEnterEvent>,
                         public BSTEventSink<TESCommandModeExitEvent>, public BSInputEventUser {
public:
    // src: PC_PDB_2019 (bound name)
    HUDRolloverModel();
    virtual ~HUDRolloverModel();

    HUDQuickContainerDataModel QuickContainerModel;                                 // +20
    BSTValueEventSink<PickRefStateChangedEvent> ActivatePromptUpdateQueued;         // +2A8
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;                // +2C0
    BSTValueEventSink<HUDReinitializedEvent> InitHUDValuesQueued;                   // +398
    BSTValueEventSink_ViewCasterUpdateEvent ViewCasterUpdate;                       // +3B0
    BSTValueEventSink_AutoLoadDoorRolloverEvent AutoLoadDoorRollover;               // +408
    BSTValueEventSink<PlayerCommandTypeEvent> PlayerCurrentCommandType;             // +438
    BSTValueEventSink_MultiActivateUseRolloverEvent MultiActivateUseRollover;       // +458
    BSTValueEventSink<CompanionMenuEnabled> CompanionMenuEnabledEvent;              // +478
    BSTValueEventSink_InventoryUpdateEvent InventoryUpdate;                         // +490
    BSTValueEventSink<QuickContainerStateRequiresUpdate> QuickContainerNeedsUpdate;     // +4B0
    BSTValueEventSink<RolloverSuppressedEvent> RolloverSuppressed;                  // +4C8
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;                          // +4E0
    EventSource InHUDCommandMode;          // +4F8  BSTValueEventSource<HUDCommmandModeEvent>
    EventSourceCopy CurrentRolloverState;      // +510  BSTValueEventSource<HUDRolloverStateEvent>
    BSTValueEventSource<PlayerCrosshairModeEvent> CurrentCrosshairMode;             // +550
    LocalEventSource RolloverIsCrime;           // +568  BSTValueEventSource<HUDRolloverIsCrime>
    BSTValueEventSource<PlayerActivatePickRefEvent> ActivatePickRef;                // +580
    BSTOptional<BSFixedString> ButtonPressRegistered;                               // +598
};

// Builds the HUD's rollover data: the quick container's data, the value events, and the command mode events.
// src: PC_PDB_2019 0x140ab6100
HUDRolloverModel::HUDRolloverModel()
{
    TESObjectREFR_Events::RegisterForCommandModeEnter(this);
    TESObjectREFR_Events::RegisterForCommandModeExit(this);
}
}   // namespace ns_HUDRolloverModel_ctor

// @f4 0x140ab6240
namespace ns_HUDRolloverModel_dtor {
// src: PC_PDB_2019 0x140ab6240
struct TESCommandModeEnterEvent; struct TESCommandModeExitEvent;
struct PickRefStateChangedEvent { };
class QuickContainerStateEvent { };
struct HUDReinitializedEvent { };
class ViewCasterUpdateEvent { };
struct AutoLoadDoorRolloverEvent { };
class PlayerCommandTypeEvent { int v; };
class MultiActivateUseRolloverEvent { int v; };
class CompanionMenuEnabled { };
class InventoryUpdateEvent { int v; };
class QuickContainerStateRequiresUpdate { };
class RolloverSuppressedEvent { };
class IsPipboyActiveEvent { };
struct HUDCommmandModeEvent { };
class HUDRolloverStateEvent { };
class PlayerCrosshairModeEvent { };
struct HUDRolloverIsCrime { };
class PlayerActivatePickRefEvent { };

template <class T> class BSTEventSink { public: virtual ~BSTEventSink() {} virtual void ProcessEvent() {} };
template <class T> struct BSTEventSource { void UnregisterSink(BSTEventSink<T>* s); char pad[8]; };
template <class T> struct GlobalSource { char pad[0x10]; BSTEventSource<T> src; };

template <class T> struct BSTValueEventSink;
template <class T> struct BSTValueEventSource { virtual ~BSTValueEventSource(); char pad[0x10]; };
template <> struct BSTValueEventSource<HUDRolloverStateEvent> { virtual ~BSTValueEventSource(); char pad[0x38]; };

struct BSFixedString { ~BSFixedString(); char* data; };
struct BSFixedStringCS { ~BSFixedStringCS(); char* data; };
struct HUDQuickContainerDataModel { virtual ~HUDQuickContainerDataModel(); char pad[0x288 - 8]; };


extern GlobalSource<PickRefStateChangedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent;
template <> struct BSTValueEventSink<PickRefStateChangedEvent> : BSTEventSink<PickRefStateChangedEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent) BSTSingletonSDMBase_pinstanceS_EventSource_PickRefStateChangedEvent->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<HUDReinitializedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;
template <> struct BSTValueEventSink<HUDReinitializedEvent> : BSTEventSink<HUDReinitializedEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent) BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<PlayerCommandTypeEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;
template <> struct BSTValueEventSink<PlayerCommandTypeEvent> : BSTEventSink<PlayerCommandTypeEvent> {
    char pre[0xc - 8]; bool has; char post[0x20 - 0xc - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent) BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<MultiActivateUseRolloverEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent;
template <> struct BSTValueEventSink<MultiActivateUseRolloverEvent> : BSTEventSink<MultiActivateUseRolloverEvent> {
    char pre[0xc - 8]; bool has; char post[0x20 - 0xc - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent) BSTSingletonSDMBase_pinstanceS_EventSource_MultiActivateUseRolloverEvent->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<CompanionMenuEnabled>* BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled;
template <> struct BSTValueEventSink<CompanionMenuEnabled> : BSTEventSink<CompanionMenuEnabled> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled) BSTSingletonSDMBase_pinstanceS_EventSource_CompanionMenuEnabled->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<InventoryUpdateEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;
template <> struct BSTValueEventSink<InventoryUpdateEvent> : BSTEventSink<InventoryUpdateEvent> {
    char pre[0xc - 8]; bool has; char post[0x20 - 0xc - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent) BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<QuickContainerStateRequiresUpdate>* BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate;
template <> struct BSTValueEventSink<QuickContainerStateRequiresUpdate> : BSTEventSink<QuickContainerStateRequiresUpdate> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate) BSTSingletonSDMBase_pinstanceS_EventSource_QuickContainerStateRequiresUpdate->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<RolloverSuppressedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent;
template <> struct BSTValueEventSink<RolloverSuppressedEvent> : BSTEventSink<RolloverSuppressedEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent) BSTSingletonSDMBase_pinstanceS_EventSource_RolloverSuppressedEvent->src.UnregisterSink(this); if (has) has = false; } };
extern GlobalSource<IsPipboyActiveEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent;
template <> struct BSTValueEventSink<IsPipboyActiveEvent> : BSTEventSink<IsPipboyActiveEvent> {
    char pre[9 - 8]; bool has; char post[0x18 - 9 - 1];
    ~BSTValueEventSink() { if (BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent) BSTSingletonSDMBase_pinstanceS_EventSource_IsPipboyActiveEvent->src.UnregisterSink(this); if (has) has = false; } };

extern GlobalSource<AutoLoadDoorRolloverEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent;
template <> struct BSTValueEventSink<AutoLoadDoorRolloverEvent> : BSTEventSink<AutoLoadDoorRolloverEvent> {
    char pre[8]; char str[8]; bool has; char post[0x17];
    ~BSTValueEventSink() {
        if (BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent) BSTSingletonSDMBase_pinstanceS_EventSource_AutoLoadDoorRolloverEvent->src.UnregisterSink(this);
        if (has) { reinterpret_cast<BSFixedStringCS*>(str)->~BSFixedStringCS(); has = false; }
    } };

extern GlobalSource<ViewCasterUpdateEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent;
template <> struct BSTValueEventSink<ViewCasterUpdateEvent> : BSTEventSink<ViewCasterUpdateEvent> {
    char pre[0x30]; bool inner; char mid[7]; bool has; char post[0x17];
    ~BSTValueEventSink() {
        if (BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent) BSTSingletonSDMBase_pinstanceS_EventSource_ViewCasterUpdateEvent->src.UnregisterSink(this);
        if (has) { if (inner) inner = false; has = false; }
    } };

template <> struct BSTValueEventSink<QuickContainerStateEvent> : BSTEventSink<QuickContainerStateEvent> {
    ~BSTValueEventSink(); char pad[0xd8 - 8]; };

namespace UserEvents { enum INPUT_CONTEXT_ID { ICx }; }
struct ControlMap { bool PopInputContext(UserEvents::INPUT_CONTEXT_ID id); };
extern ControlMap* BSTSingletonSDMBase_pinstanceS_ControlMap;

struct BSInputEventUser { virtual ~BSInputEventUser() {} bool enabled; };
void TESObjectREFR_Events_UnregisterForCommandModeExit(void*);
void TESObjectREFR_Events_UnregisterForCommandModeEnter(void*);

struct HUDRolloverModel : BSTEventSink<TESCommandModeEnterEvent>, BSTEventSink<TESCommandModeExitEvent>, BSInputEventUser {
    HUDQuickContainerDataModel QuickContainerModel;
    BSTValueEventSink<PickRefStateChangedEvent> ActivatePromptUpdateQueued;
    BSTValueEventSink<QuickContainerStateEvent> QuickContainerState;
    BSTValueEventSink<HUDReinitializedEvent> InitHUDValuesQueued;
    BSTValueEventSink<ViewCasterUpdateEvent> ViewCasterUpdate;
    BSTValueEventSink<AutoLoadDoorRolloverEvent> AutoLoadDoorRollover;
    BSTValueEventSink<PlayerCommandTypeEvent> PlayerCurrentCommandType;
    BSTValueEventSink<MultiActivateUseRolloverEvent> MultiActivateUseRollover;
    BSTValueEventSink<CompanionMenuEnabled> CompanionMenuEnabledEvent;
    BSTValueEventSink<InventoryUpdateEvent> InventoryUpdate;
    BSTValueEventSink<QuickContainerStateRequiresUpdate> QuickContainerNeedsUpdate;
    BSTValueEventSink<RolloverSuppressedEvent> RolloverSuppressed;
    BSTValueEventSink<IsPipboyActiveEvent> IsPipboyActive;
    BSTValueEventSource<HUDCommmandModeEvent> InHUDCommandMode;
    BSTValueEventSource<HUDRolloverStateEvent> CurrentRolloverState;
    BSTValueEventSource<PlayerCrosshairModeEvent> CurrentCrosshairMode;
    BSTValueEventSource<HUDRolloverIsCrime> RolloverIsCrime;
    BSTValueEventSource<PlayerActivatePickRefEvent> ActivatePickRef;
    char buttonStorage[8]; bool hasButton;
    virtual ~HUDRolloverModel();
};
struct LockGuard { explicit LockGuard(BSSpinLock* l) : target(l) { target->Lock(); } ~LockGuard() { if (target) target->Unlock(); } BSSpinLock* target; };

HUDRolloverModel::~HUDRolloverModel() {
    if (BSTSingletonSDMBase_pinstanceS_ControlMap) {
        char* self = reinterpret_cast<char*>(this);
        bool active;
        {
            LockGuard guard(reinterpret_cast<BSSpinLock*>(self + 0x548));
            active = *reinterpret_cast<bool*>(self + 0x540);
        }
        if (active && *reinterpret_cast<int*>(self + 0x538) != 0x22)
            BSTSingletonSDMBase_pinstanceS_ControlMap->PopInputContext(static_cast<UserEvents::INPUT_CONTEXT_ID>(*reinterpret_cast<int*>(self + 0x538)));
    }
    TESObjectREFR_Events_UnregisterForCommandModeExit(static_cast<BSTEventSink<TESCommandModeExitEvent>*>(this));
    TESObjectREFR_Events_UnregisterForCommandModeEnter(static_cast<BSTEventSink<TESCommandModeEnterEvent>*>(this));
    if (hasButton) { reinterpret_cast<BSFixedString*>(buttonStorage)->~BSFixedString(); hasButton = false; }
}
}   // namespace ns_HUDRolloverModel_dtor

// @f4 0x140ab6bc0
namespace ns_HUDRolloverModel_DoUpdateActivatePrompt {
// Refreshes the activate prompt the HUD shows for the reference under the crosshair. Every input is a deferred value
// (computed on first use, then kept); most inputs only feed other deferred values.
class BSFixedString {
public:
    ~BSFixedString();
    BSFixedString& operator=(const char* text);
    const char* data;
};
extern "C" const char str_empty[];
struct BSString {
    char* data;
    uint16_t length;
    uint16_t capacity;
    const char* c_str() const { return data ? data : str_empty; }
};
// A value that may be absent.
template <class T>
struct Opt {
    typename std::aligned_storage<sizeof(T), std::alignment_of<T>::value>::type raw;
    bool has;
    Opt() : has(false) {}
    ~Opt() { Reset(); }
    T& ref() { return *reinterpret_cast<T*>(&raw); }
    void Reset() {
        if (has) {
            ref().~T();
            has = false;
        }
    }
    Opt& operator=(const T& x) {
        if (has) {
            ref() = x;
        } else {
            new (&raw) T(x);
            has = true;
        }
        return *this;
    }
};
void BSTOptional_BSStringT_char_1_DynamicMemoryManagementPol_DestructValue(Opt<BSString>* value);
template <> inline Opt<BSString>::~Opt() { if (has) BSTOptional_BSStringT_char_1_DynamicMemoryManagementPol_DestructValue(this); }
// The same pair without clean-up, for values that are used once.
template <class T>
struct Plain {
    T v;
    bool has;
    Plain() : has(false) {}
};
// The inputs of one deferred computation and the function that reads them, one template per input count.
template <class R, R (*Body)(const void*) = nullptr>
struct In0 {
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In1 {
    void* a;
    In1(void* a_)
        : a(a_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In2 {
    void* a;
    void* b;
    In2(void* a_, void* b_)
        : a(a_), b(b_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In3 {
    void* a;
    void* b;
    void* c;
    In3(void* a_, void* b_, void* c_)
        : a(a_), b(b_), c(c_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In4 {
    void* a;
    void* b;
    void* c;
    void* d;
    In4(void* a_, void* b_, void* c_, void* d_)
        : a(a_), b(b_), c(c_), d(d_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In5 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    In5(void* a_, void* b_, void* c_, void* d_, void* e_)
        : a(a_), b(b_), c(c_), d(d_), e(e_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In6 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    In6(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In7 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    In7(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In8 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    In8(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In9 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    In9(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In10 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    void* j;
    In10(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_, void* j_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_), j(j_) {}
    R operator()() const { return Body(this); }
};
template <class R, R (*Body)(const void*) = nullptr>
struct In11 {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    void* g;
    void* h;
    void* i;
    void* j;
    void* k;
    In11(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_, void* g_, void* h_, void* i_, void* j_, void* k_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_), g(g_), h(h_), i(i_), j(j_), k(k_) {}
    R operator()() const { return Body(this); }
};
// A computation that only forwards to another one.
template <class R, class Inner>
struct Via {
    Inner* inner;
    Via(Inner* i) : inner(i) {}
    R operator()() const { return (*inner)(); }
};
// A value computed on first use.
template <class T, class F>
struct Lazy {
    Opt<T> value;
    F fn;
    Lazy() {}
    Lazy(const F& f) : fn(f) {}
    T& Get() {
        if (!value.has) value = fn();
        return value.ref();
    }
};
// A value computed where it is used.
template <class T, class F>
struct Direct {
    Plain<T> value;
    F fn;
    Direct(const F& f) : fn(f) {}
    T& Force() {
        value.v = fn();
        value.has = true;
        return value.v;
    }
};
template <class T, class F>
struct Once {
    T v;
    bool has;
    F fn;
    Once(const F& f) : fn(f) {}
    T& Force() {
        v = fn();
        has = true;
        return v;
    }
};
void BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(void* ref, uint32_t flags);
void BGSObjectInstance_scalar_deleting_dtor(void* ref, uint32_t flags);
void BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_ViewCasterUpdateEvent(void* state, uint32_t flags);
void BSFixedStringCS_dtor(void* text);
void MultiActivateManager_ButtonInfo_dtor(void* list);
struct RefA { void* p; ~RefA() { BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(this, 0); } };
struct RefB { void* object; void* instanceData; ~RefB() { BGSObjectInstance_scalar_deleting_dtor(this, 0); } };
struct State { uint64_t d[9]; ~State() { BSTValueEventSink_BSTEventValueData_scalar_deleting_dtor_ViewCasterUpdateEvent(this, 0); } };
struct Record { uint64_t d[5]; };
struct WideText { void* p; ~WideText() { BSFixedStringCS_dtor(this); } };
struct ItemList { uint64_t d[4]; ~ItemList() { MultiActivateManager_ButtonInfo_dtor(this); } };
struct Flag3 { Opt<bool> state; bool other; };
struct Target { Opt<uint32_t> handle; uint32_t state; };
struct Handle { uint32_t id; Handle() : id(0) {} };
struct Entry { uint64_t d[4]; };
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
struct Snapshot;
void BSTArray_DestructItems_MultiActivateManager(Snapshot* list, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Snapshot* list);
struct Snapshot {
    struct Header {
        uint32_t capacity : 31;
        uint32_t local : 1;
        Header() : capacity(0) {}
    } header;
    union { Entry* heap; Entry inPlace[4]; };
    BSTArrayBase base;
    Snapshot() { header.local = 1; BSTArrayBase_ctor(&base); }
    ~Snapshot() {
        if (header.local || heap) {
            BSTArray_DestructItems_MultiActivateManager(this, 0, base.size);
            BSTSmallArrayHeapAllocatorCore_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }
};
extern __declspec(thread) int32_t etMemContextS;
struct ContextScope {
    int32_t saved;
    explicit ContextScope(int32_t context) : saved(etMemContextS) { etMemContextS = context; }
    ~ContextScope() { etMemContextS = saved; }
};
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void BSFixedString_ctor(BSFixedString* text);
struct Info {
    BSFixedString name;
    BSFixedString action;
    BSFixedString extra;
    bool f0;
    bool f1;
    bool f2;
    bool f3;
    bool f4;
    uint32_t kind;
    Info() { BSFixedString_ctor(&name); BSFixedString_ctor(&action); BSFixedString_ctor(&extra); }
};
void BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent(void* changed);
void BSTValueEventSource_HUDRolloverStateEvent_ClearValueIfHasValue(void* changed);
bool BSTOptional_ShowRolloverParameters_SetValueIfDifferent(void* shown, Info* info);

// The rollover state the HUD shows; its sinks are told when it changes.
struct RolloverStateSource {
    uint64_t sinks;
    uint8_t state[0x30];
    BSSpinLock lock;

    void SetValue(Info& info) {
        BSAutoLock<BSSpinLock> guard(lock);
        if (BSTOptional_ShowRolloverParameters_SetValueIfDifferent(state, &info)) BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent(this);
    }
};

class HUDRolloverModel {
public:
    uint64_t models[162];    // 0x000: the quick container model and the queued event sinks
    RolloverStateSource rolloverState;
    uint8_t kindSlot[0x18];
    uint8_t flagSlot[0x18];
    uint8_t handleSlot[0x18];
    Opt<BSFixedString> title;

private:
    void DoUpdateActivatePrompt();
};
static_assert(offsetof(HUDRolloverModel, rolloverState) == 0x510, "HUDRolloverModel");
bool HUDRolloverModel_lambda_34357358_operator_call(const void* in);
bool HUDRolloverModel_lambda_f9cf8c49_operator_call(const void* in);
bool HUDRolloverModel_lambda_ea3ec669_operator_call(const void* in);
bool HUDRolloverModel_lambda_bda0d8e5_operator_call(const void* in);
bool HUDRolloverModel_lambda_5a1c4b39_operator_call(const void* in);
void* HUDRolloverModel_lambda_3ca64c34_operator_call(const void* in);
uint32_t HUDRolloverModel_lambda_c5c594b1_operator_call(const void* in);
uint32_t HUDRolloverModel_lambda_d183f9fc_operator_call(const void* in);
bool HUDRolloverModel_lambda_bb72c6e1_operator_call(const void* in);
bool HUDRolloverModel_lambda_ea7887a4_operator_call(const void* in);
uint32_t HUDRolloverModel_lambda_8022aa1e_operator_call(const void* in);
extern void* BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
bool BSInputEnableManager_UserEventEnabled(void* settings, uint32_t index);
struct ReadSetting {
    bool operator()() const { return BSInputEnableManager_UserEventEnabled(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager, 12); }
};
struct Handle;
struct Chooser {
    void* a;
    void* b;
    void* c;
    void* d;
    void* e;
    void* f;
    Chooser(void* a_, void* b_, void* c_, void* d_, void* e_, void* f_)
        : a(a_), b(b_), c(c_), d(d_), e(e_), f(f_) {}
    Handle HUDRolloverModel_lambda_f68d4242_operator_call() const;
    Handle operator()() const { return HUDRolloverModel_lambda_f68d4242_operator_call(); }
};
extern void* BSTSingletonSDMBase_pinstanceS_MultiActivateManager;
void MultiActivateManager_CopyOutButtonDataArray(void* source, Snapshot* out);
BSString* BSTCachedCalculation_lambda_c1fd63a3_operator_call(void* lazy);
BSString* BSTCachedCalculation_lambda_de86d76b_operator_call(void* lazy);
BSString* BSTCachedCalculation_lambda_ec15795b_operator_call(void* lazy);
RefA* BSTCachedCalculation_lambda_074410dc_operator_call(void* lazy);
extern void* BSTSingletonSDMBase_pinstanceS_FavoritesManager;
bool FavoritesManager_DoesItemProvideComponentForFavoritedItem(void* manager, void* form);
extern void* BSTSingletonSDMBase_pinstanceS_ControlMap;
void ControlMap_PopInputContext(void* controls, uint32_t context);
void ControlMap_PushInputContext(void* controls, uint32_t context);
bool BSTOptional_ShowRolloverParameters_SetValueIfDifferent(void* shown, Info* info);
void BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent(void* changed);
void BSTValueEventSource_HUDRolloverIsCrime_SetValueIfDifferent(void* slot, bool* value);
bool BSTValueEventSource_PlayerActivatePickRefEvent_SetValueIfDifferent(void* slot, Handle* value);
void BSTValueEventSource_PlayerCrosshairModeEvent_SetValueIfDifferent(void* slot, uint32_t* value);
void BSTValueEventSource_HUDRolloverStateEvent_ClearValueIfHasValue(void* changed);
void BSTValueEventSource_HUDRolloverIsCrime_ClearValueIfHasValue(void* slot);
void BSTValueEventSource_PlayerActivatePickRefEvent_ClearValueIfHasValue(void* slot);
typedef In1<bool > B1;
typedef In2<bool > B2;
typedef In3<bool > B3;
typedef In4<bool > B4;
typedef In5<bool > B5;
typedef In8<bool > B8;
typedef In9<bool > B9;
typedef In11<bool > B11;
typedef Lazy<bool, In0<bool > > LB0;
typedef Lazy<bool, B1> LB1;
typedef Lazy<bool, B2> LB2;
typedef Lazy<bool, B3> LB3;
typedef Lazy<bool, B4> LB4;
typedef Lazy<bool, B5> LB5;
typedef In1<uint32_t > U1;
typedef Lazy<uint32_t, U1> LU1;
typedef In1<void* > P1;
typedef In2<void* > P2;
typedef Lazy<void*, In0<void* > > LP0;
typedef Lazy<void*, P1> LP1;
typedef In1<RefA > RA1;
typedef Lazy<RefA, RA1> LRA1;
typedef In1<BSString > S1;
typedef Lazy<BSString, S1> LS1;
typedef In1<Flag3 > F1;
typedef In1<ItemList > I1;
typedef In2<uint32_t, HUDRolloverModel_lambda_c5c594b1_operator_call > KindPick;
typedef In6<uint32_t, HUDRolloverModel_lambda_8022aa1e_operator_call > StatePick;
template <class TForm>
inline bool QTagged(void* ref, TForm& form) {
    if (ref != 0 && FavoritesManager_DoesItemProvideComponentForFavoritedItem(BSTSingletonSDMBase_pinstanceS_FavoritesManager, form.Get()))
        return true;
    return false;
}
// src: PC_PDB_2019 0x140ab6bc0
void HUDRolloverModel::DoUpdateActivatePrompt() {
    HUDRolloverModel* const owner = this;
    ContextScope context(66);
    Lazy<State, In1<State > > q1((In1<State >(owner)));
    Lazy<Flag3, F1> q2((F1(owner)));
    LB1 q3((B1(&q2)));
    LB0 q4;
    Lazy<Record, In1<Record > > q5((In1<Record >(&q1)));
    LU1 q6((U1(&q5)));
    LU1 q7((U1(&q5)));
    LU1 q8((U1(&q5)));
    LB0 q9;
    Lazy<uint32_t, In0<uint32_t > > q10;
    LRA1 q11((RA1(&q6)));
    LRA1 q12((RA1(&q7)));
    LRA1 q13((RA1(&q8)));
    LRA1 q14((RA1(&q10)));
    LB2 q15((B2(&q1, &q11)));
    LB2 q16((B2(&q1, &q12)));
    LB2 q17((B2(&q1, &q13)));
    LB1 q18((B1(&q14)));
    Chooser pick(&q15, &q6, &q16, &q7, &q17, &q8);
    Lazy<Handle, Via<Handle, Chooser> > q19((Via<Handle, Chooser>(&pick)));
    LRA1 q20((RA1(&q19)));
    Lazy<RefB, In1<RefB > > q21((In1<RefB >(&q20)));
    LB0 q22;
    LB4 q23((B4(&q16, &q19, &q7, &q22)));
    LB3 q24((B3(&q17, &q19, &q8)));
    LB4 q25((B4(&q9, &q18, &q19, &q10)));
    LB2 q26((B2(&q23, &q24)));
    LP1 q27((P1(&q20)));
    LB1 q28((B1(&q27)));
    LB0 q29;
    LB2 q30((B2(&q28, &q27)));
    LB0 q31;
    LB0 q32;
    LB0 q33;
    LB1 q34((B1(&q20)));
    LB0 q35;
    LB1 q36((B1(&q27)));
    LB1 q37((B1(&q27)));
    LB1 q38((B1(&q27)));
    LB1 q39((B1(&q27)));
    LB1 q40((B1(&q27)));
    LB1 q41((B1(owner)));
    LB1 q42((B1(&q20)));
    LP0 q43;
    LB3 q44((B3(&q28, &q27, &q43)));
    LB2 q45((B2(&q28, &q27)));
    LB1 q46((B1(&q43)));
    LB1 q47((B1(&q43)));
    LB3 q48((B3(&q43, &q46, &q47)));
    LP1 q49((P1(&q43)));
    LB2 q50((B2(&q34, &q48)));
    LB1 q51((B1(&q1)));
    LB1 q52((B1(&q20)));
    LP0 q53;
    LB2 q54((B2(&q53, &q20)));
    LB2 q55((B2(&q20, &q54)));
    LB2 q56((B2(&q28, &q27)));
    LB2 q57((B2(&q28, &q27)));
    LB2 q58((B2(&q28, &q27)));
    LU1 q59((U1(&q21)));
    LB1 q60((B1(&q59)));
    LB0 q61;
    LS1 q62((S1(&q21)));
    LB2 q63((B2(&q61, &q62)));
    LS1 q64((S1(&q20)));
    LB1 q65((B1(&q64)));
    LB2 q66((B2(&q44, &q27)));
    LB5 q67((B5(&q45, &q51, &q58, &q66, &q48)));
    LU1 q68((U1(owner)));
    Lazy<void*, P2> q69((P2(&q68, &q20)));
    LB1 q70((B1(&q68)));
    B2 both(&q28, &q27);
    LB1 q71((B1(&both)));
    LB0 q72;
    LB3 q73((B3(&q70, &q71, &q72)));
    LB1 q74((B1(&q20)));
    LB3 q75((B3(&q48, &q44, &q74)));
    Lazy<Target, In1<Target > > q76((In1<Target >(owner)));
    typedef In3<bool, HUDRolloverModel_lambda_34357358_operator_call > NeedList;
    Lazy<bool, NeedList> q77((NeedList(&q32, &q75, &q76)));
    Snapshot snapshot;
    if (q77.Get()) MultiActivateManager_CopyOutButtonDataArray(BSTSingletonSDMBase_pinstanceS_MultiActivateManager, &snapshot);
    Lazy<ItemList, I1> q78((I1(&snapshot)));
    Lazy<ItemList, I1> q79((I1(&snapshot)));
    LU1 q80((U1(&q76)));
    Lazy<bool, ReadSetting> q81;
    typedef In4<bool, HUDRolloverModel_lambda_ea3ec669_operator_call > Test1;
    Direct<bool, Test1> x1((Test1(&q81, &q77, &q80, &q79)));
    LB2 q82((B2(&q77, &q80)));
    Lazy<bool, B11> q83((B11(&q32, &q25, &q67, &q77, &q29, &q82, &q30, &q31, &q33, &q34, &q35)));
    Lazy<bool, B9> q84((B9(&q28, &q36, &q37, &q38, &q39, &q40, &q42, &q56, &q57)));
    Lazy<bool, B8> q85((B8(&q20, &q83, &q84, &q60, &q52, &q28, &q55, &q65)));
    B1 self(owner);
    Lazy<Opt<WideText>, In1<Opt<WideText> > > q86((In1<Opt<WideText> >(&self)));
    LB1 q87((B1(&q86)));
    Lazy<Flag3, F1> q88((F1(owner)));
    LB1 q89((B1(&q88)));
    typedef In10<bool, HUDRolloverModel_lambda_f9cf8c49_operator_call > Shown;
    Lazy<bool, Shown> q90((Shown(&q4, &q3, &q41, &q89, &q24, &q77, &q67, &q73, &q85, &q87)));
    LS1 q91((S1(&q78)));
    LB1 q92((B1(&q91)));
    In7<bool > parts(&q50, &q26, &q20, &q63, &q62, &q65, &q64);
    B8 kindInputs(&q77, &q92, &q20, &q67, &q68, &q43, &q85, &q87);
    LU1 q93((U1(&kindInputs)));
    In6<bool > nameInputs(&q93, &q78, &q20, &q49, &parts, &q86);
    LS1 q94((S1(&nameInputs)));
    B11 actionInputs(&q77, &q92, &q78, &q91, &q67, &q20, &q44, &q68, &q69, &q85, &parts);
    LS1 q95((S1(&actionInputs)));
    B3 extraInputs(&q77, &q80, &q79);
    LS1 q96((S1(&extraInputs)));
    LP1 q97((P1(&q20)));
    LU1 q98((U1(&q97)));
    LB2 q99((B2(&q20, &q98)));
    typedef In2<bool, HUDRolloverModel_lambda_bda0d8e5_operator_call > Test2;
    Direct<bool, Test2> x2((Test2(&q99, &q67)));
    LB1 q100((B1(&q20)));
    typedef In2<bool, HUDRolloverModel_lambda_5a1c4b39_operator_call > Test3;
    Direct<bool, Test3> x3((Test3(&q100, &q93)));
    LB1 q101((B1(&q98)));
    LP1 q102((P1(&q97)));
    typedef In3<void*, HUDRolloverModel_lambda_3ca64c34_operator_call > FormPick;
    Lazy<void*, FormPick> q103((FormPick(&q101, &q102, &q97)));
    LB2 q104((B2(&q20, &q95)));
    LB1 q105((B1(&q95)));
    KindPick kindPick(&q77, &q80);
    typedef In3<bool, HUDRolloverModel_lambda_ea7887a4_operator_call > Test4;
    Direct<bool, Test4> x4((Test4(&q105, &q20, &q104)));
    Lazy<uint32_t, Via<uint32_t, KindPick> > q106((Via<uint32_t, KindPick>(&kindPick)));
    typedef In1<uint32_t, HUDRolloverModel_lambda_d183f9fc_operator_call > OwnContext;
    Lazy<uint32_t, OwnContext> q107((OwnContext(owner)));
    if (q90.Get()) {
        Info info;
        info.name = BSTCachedCalculation_lambda_c1fd63a3_operator_call(&q94)->c_str();
        info.action = BSTCachedCalculation_lambda_de86d76b_operator_call(&q95)->c_str();
        info.extra = BSTCachedCalculation_lambda_ec15795b_operator_call(&q96)->c_str();
        info.f0 = q81.Get();
        info.f1 = x1.fn();
        info.f2 = x2.fn();
        info.f3 = x3.fn();
        info.f4 = QTagged(BSTCachedCalculation_lambda_074410dc_operator_call(&q20)->p, q103);
        info.kind = q106.Get();
        typedef In2<bool, HUDRolloverModel_lambda_bb72c6e1_operator_call > Test5;
        Direct<bool, Test5> x5((Test5(&q107, &q106)));
        bool swap = x5.fn();
        if (swap) {
            if (q107.Get() != 0x22) ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, q107.Get());
            if (q106.Get() != 0x22) ControlMap_PushInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, q106.Get());
        }
        owner->rolloverState.SetValue(info);
        BSTValueEventSource_HUDRolloverIsCrime_SetValueIfDifferent(owner->flagSlot, &x4.Force());
        bool moved = BSTValueEventSource_PlayerActivatePickRefEvent_SetValueIfDifferent(owner->handleSlot, &q19.Get());
        if (swap || moved) owner->title.Reset();
    } else {
        if (q107.Get() != 0x22) ControlMap_PopInputContext(BSTSingletonSDMBase_pinstanceS_ControlMap, q107.Get());
        owner->title.Reset();
        BSTValueEventSource_HUDRolloverStateEvent_ClearValueIfHasValue(&owner->rolloverState);
        BSTValueEventSource_HUDRolloverIsCrime_ClearValueIfHasValue(owner->flagSlot);
        BSTValueEventSource_PlayerActivatePickRefEvent_ClearValueIfHasValue(owner->handleSlot);
    }
    StatePick statePick(&q41, &q90, &q67, &q48, &q51, &q66);
    Once<uint32_t, Via<uint32_t, StatePick> > state((Via<uint32_t, StatePick>(&statePick)));
    BSTValueEventSource_PlayerCrosshairModeEvent_SetValueIfDifferent(owner->kindSlot, &state.Force());
}
}   // namespace ns_HUDRolloverModel_DoUpdateActivatePrompt

// @f4 0x140ab8390
namespace ns_HUDRolloverModel_ShouldHandleEvent {
class BSFixedString
{
public:
    explicit BSFixedString(const char* apText);
    ~BSFixedString();

    const char* pData;

    bool operator==(const BSFixedString& arOther) const
    {
        return pData == arOther.pData;
    }
};

namespace UserEvents
{
    const BSFixedString& QSecondaryActivate();
}

class InputEvent
{
public:
    virtual ~InputEvent();
    virtual bool IsIDEvent() const;
    virtual const BSFixedString& QUserEvent() const;
};

struct ShowRolloverParameters
{
    BSFixedString RolloverNoun;
    BSFixedString ActivateButtonText;
    BSFixedString ActivateButtonTextSecondary;
    bool ActivateButtonEnabled;
    bool SecondaryButtonEnabled;
    bool Holotape;
    bool Legendary;
    bool TaggedForSearch;
    int InputContextOverride;
};

template <class T>
class BSTOptional
{
public:
    union
    {
        double alignment;
        unsigned char AlignedBuffer[sizeof(T)];
    };
    bool hasValue;
};

class RolloverValueSource
{
public:
    virtual ~RolloverValueSource();
    BSTOptional<ShowRolloverParameters> OptionalValue;
    BSSpinLock DataLock;

    bool HasValue()
    {
        BSAutoLock<BSSpinLock> guard(DataLock);
        return OptionalValue.hasValue;
    }
};

class HUDRolloverModel
{
    uint8_t m_modelData[0x4f8];
    RolloverValueSource CurrentRolloverState;

    virtual bool ShouldHandleEvent(const InputEvent* apEvent);
};

extern BSFixedString UserEvents_QSpecialActivate_SpecialActivateStr;
extern unsigned int UserEvents_QSpecialActivate_local_static_guard;
extern "C" void atexit_UserEvents_QSpecialActivate_SpecialActivateStr();

namespace UserEvents
{
    inline const BSFixedString& QSpecialActivate()
    {
        if ((UserEvents_QSpecialActivate_local_static_guard & 1) == 0)
        {
            UserEvents_QSpecialActivate_local_static_guard |= 1;
            new (&UserEvents_QSpecialActivate_SpecialActivateStr) BSFixedString("SpecialActivate");
            atexit(atexit_UserEvents_QSpecialActivate_SpecialActivateStr);
        }
        return UserEvents_QSpecialActivate_SpecialActivateStr;
    }
}

// src: PC_PDB_2019 0x140ab8390
bool HUDRolloverModel::ShouldHandleEvent(const InputEvent* apEvent)
{
    return CurrentRolloverState.HasValue() &&
           (apEvent->QUserEvent() == UserEvents::QSpecialActivate() ||
            apEvent->QUserEvent() == UserEvents::QSecondaryActivate());
}
}   // namespace ns_HUDRolloverModel_ShouldHandleEvent

// @f4 0x140ab8c90
namespace ns_HUDRolloverModel_lambda_eb92ed9c_operator_call {
// src: reasoned name. HUD rollover model (Game/Interface/HUD/HUDRolloverModel.cpp): the robot being built at a
// robot workbench, looked up once through BuildABot::QBuildRobot and then kept as a handle; returns a smart pointer
// to it (null when the handle no longer resolves).

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21, 5>)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;    // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { Handle.iBits = 0; }

    Handle Handle;    // 00
};

// src: modding community (NiPointer<T>)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer();

    T* m_pObject;    // 00
};

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T, Manager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer);
};

// src: PC_PDB_2019 (BuildABot::QBuildRobot)
namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot();
}

// src: reasoned (an optional value: the value, then whether it is set)
template <class T>
class BSTOptional
{
public:
    BSTOptional& operator=(const T& arValue)
    {
        if (!bHasValue)
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
        else
            Value = arValue;
        return *this;
    }

    T Value;           // 00
    bool bHasValue;    // 04
};

class HUDRolloverBuildRobotGetter
{
public:
    NiPointer<TESObjectREFR> GetRobot() const;

    BSTOptional<BSPointerHandle<TESObjectREFR> >* pRobotHandle;    // 00
};

NiPointer<TESObjectREFR> HUDRolloverBuildRobotGetter::GetRobot() const
{
    BSTOptional<BSPointerHandle<TESObjectREFR> >& rHandle = *pRobotHandle;
    if (!rHandle.bHasValue)
    {
        BSPointerHandle<TESObjectREFR> hRobot = BuildABot::QBuildRobot();
        rHandle = hRobot;
    }
    NiPointer<TESObjectREFR> spRobot;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(rHandle.Value, spRobot);
    return spRobot;
}
}   // namespace ns_HUDRolloverModel_lambda_eb92ed9c_operator_call

// @f4 0x140abb730
namespace ns_HUDRolloverModel_lambda_708fe2cb_operator_call {
struct vc0 {
    virtual void s0();
    virtual void s1();
};

void BSSpinLock_Lock(__int64, int);

struct MyLock {
    void Lock() { BSSpinLock_Lock((__int64)this, 0); }
    unsigned int owningThread;
    volatile unsigned int lockCount;
};

struct Guard {
    MyLock* p;
    Guard(MyLock& l) : p(&l) { p->Lock(); }
    ~Guard() { if (p) ((BSSpinLock*)p)->Unlock(); }
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(__int64, __int64);
void BSSpinLock_Lock(__int64, int);
int BSTValueEventSink_AutoLoadDoorRolloverEvent_ClearEventData(__int64);
int BSFixedStringCS_ctor_2(__int64, __int64);
void BSFixedStringCS_dtor(__int64);
int BSFixedStringCS_operator_assign(__int64, __int64);

__int64 HUDRolloverModel_lambda_708fe2cb_operator_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1006;
    __int64 v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1025;
    __int64 v1027;
    unsigned int v1042;
    __int64 v1043;
    __int64 v1044;
    unsigned int v1058;
    __int64 v1059;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    unsigned int v1065;
    __int64 v_lh0;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1086;
    __int64 v1095;
    __int64 v1096;
    int v1101;
    __int64 v1122;
    __int64 v1123;
    __int64 v1136;
    unsigned int v1137;
    unsigned int v1139;
    __int64 v1140;
    __int64 v1154;
    __int64 v1172;
    __int64 t30;
    unsigned int t32;
    *(unsigned char*)((char*)((__int64)(a1)) + 8) = (unsigned char)((unsigned char)0);
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1007 = (__int64)((__int64)(a1));
    v1008 = (__int64)((__int64)(a0));
    v1009 = (__int64)(v1006 + (__int64)1072);
    {
        MyLock* lp1 = (MyLock*)v1009;
        Guard g1(*lp1);
        v1025 = (__int64)(*(__int64*)((char*)(v1008)));
        v1027 = (__int64)(v1025 + (__int64)1072);
        {
            MyLock* lp2 = (MyLock*)v1027;
        Guard g2(*lp2);
        *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)0);
    if ((unsigned char)*(unsigned char*)((char*)(v1025) + 1056) != (unsigned char)0) {
        v1042 = (unsigned int)(*(int*)((char*)(v1025) + 1040));
        v1043 = (__int64)(v1025 + (__int64)1048);
        v1044 = (__int64)((__int64)&lframe + (__int64)24);
        *(int*)((char*)((__int64)&lframe) + 16) = (int)(v1042);
        BSFixedStringCS_ctor_2((__int64)(v1044), (__int64)(v1043));
        *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)1);
    }
    v1058 = (unsigned int)(*(unsigned char*)((char*)(v1025) + 1064));
    v1059 = (unsigned int)((unsigned int)0);
    *(unsigned char*)((char*)((__int64)&lframe) + 40) = (unsigned char)((unsigned char)(v1058));
    }
    if ((unsigned char)*(unsigned char*)((char*)((__int64)&lframe) + 32) != (unsigned char)(v1059)) {
        v1062 = (__int64)((__int64)&lframe + (__int64)16);
        v1063 = (__int64)((__int64)&v_lh0);
        v1064 = (__int64)((__int64)&lframe);
        *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1062);
        v1065 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 16));
        *(unsigned char*)((char*)((__int64)&lframe) + 4) = (unsigned char)((unsigned char)1);
        *(int*)((char*)((__int64)&lframe)) = (int)(v1065);
        v_lh0 = (__int64)(v1059);
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive((__int64)(v1064), (__int64)(v1063));
        v1079 = (__int64)(v_lh0);
        if (v1079 != (__int64)0) {
            v1080 = (__int64)(*(__int64*)((char*)(v1079)));
            v1081 = (__int64)(v1079);
            v1086 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1080) + 1120)))((__int64)(v1081));
            if (v1086 != (__int64)0) {
                v1095 = (__int64)((__int64)&lframe + (__int64)24);
                v1096 = (__int64)(v1007);
                if ((unsigned char)*(unsigned char*)((char*)(v1007) + 8) != (unsigned char)(v1059)) {
                    v1101 = (int)BSFixedStringCS_operator_assign((__int64)(v1096), (__int64)(v1095));
                    goto LocalL;
                }
                v1101 = (int)BSFixedStringCS_ctor_2((__int64)(v1096), (__int64)(v1095));
                *(unsigned char*)((char*)(v1007) + 8) = (unsigned char)((unsigned char)1);
                goto LocalL;
            }
        }
        v1122 = (__int64)(*(__int64*)((char*)(v1008)));
        v1123 = (__int64)(v1122 + (__int64)1032);
        v1101 = (int)BSTValueEventSink_AutoLoadDoorRolloverEvent_ClearEventData((__int64)(v1123));
        LocalL:;
        if (v1079 != (__int64)0) {
            v1136 = (__int64)(v1079 + (__int64)32);
            v1137 = (unsigned int)((int)(-1));
            t30 = (__int64)((__int64)&*(int*)((char*)(v1136) + 8));
            v1139 = (int)_InterlockedDecrement((long*)(t30));
            t32 = (unsigned int)(v1139 & (unsigned int)1023);
            if (t32 == (unsigned int)0) {
                v1140 = (__int64)(*(__int64*)((char*)(v1136)));
                ((vc0*)(v1136))->s1();
            }
        }
        if ((unsigned char)*(unsigned char*)((char*)((__int64)&lframe) + 32) != (unsigned char)(v1059)) {
            v1154 = (__int64)((__int64)&lframe + (__int64)24);
            BSFixedStringCS_dtor((__int64)(v1154));
            *(unsigned char*)((char*)((__int64)&lframe) + 32) = (unsigned char)((unsigned char)(v1059));
        }
    }
    }
    v1172 = (__int64)(v1007);
    return v1172;
}
}   // namespace ns_HUDRolloverModel_lambda_708fe2cb_operator_call

// @f4 0x140ac2bb0
namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_ctor {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

template <class E>
class BSTValueRequestEvent;

template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual int ProcessEvent(const T& a_event, void* a_source) = 0;
};

template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

class PlayerCrosshairModeEvent;

enum CrosshairMode {};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<CrosshairMode> OptionalValue;   // +0x08
    BSSpinLock DataLock;                // +0x10
};

// src: PC_PDB_2019 0x140ac2bb0
// Starts with no value, registers itself for value requests with the global event source, then broadcasts.
template <>
BSTValueEventSource<PlayerCrosshairModeEvent>::BSTValueEventSource()
{
    DataLock.owningThread = 0;
    DataLock.lockCount = 0;
    DataLock;   // the game reads the new lock back once (its count is volatile)
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_PlayerCrosshairModeEvent) BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCrosshairModeEvent->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_ctor

// @f4 0x140ac2ca0
namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDCommmandModeEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDCommmandModeEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDCommmandModeEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDCommmandModeEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDCommmandModeEvent = static_cast<BSTGlobalEvent::EventSource<HUDCommmandModeEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDCommmandModeEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDCommmandModeEvent_ctor

// @f4 0x140ac2d50
namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDReinitializedEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<HUDReinitializedEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<HUDReinitializedEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<HUDReinitializedEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_HUDReinitializedEvent = static_cast<BSTGlobalEvent::EventSource<HUDReinitializedEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<HUDReinitializedEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_HUDReinitializedEvent_ctor

// @f4 0x140ac2e00
namespace ns_BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct AutoLoadDoorRolloverEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_AutoLoadDoorRolloverEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<AutoLoadDoorRolloverEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_AutoLoadDoorRolloverEvent

// @f4 0x140ac2eb0
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDCommmandModeEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDCommmandModeEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDCommmandModeEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDCommmandModeEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDCommmandModeEvent

// @f4 0x140ac2f60
namespace ns_BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct HUDReinitializedEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<HUDReinitializedEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<HUDReinitializedEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDReinitializedEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDReinitializedEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_HUDReinitializedEvent

// @f4 0x140ac3010
namespace ns_BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
struct PickRefStateChangedEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<PickRefStateChangedEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PickRefStateChangedEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PickRefStateChangedEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PickRefStateChangedEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PickRefStateChangedEvent

// @f4 0x140ac30c0
namespace ns_BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class CompanionMenuEnabled;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<CompanionMenuEnabled> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<CompanionMenuEnabled> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CompanionMenuEnabled = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<CompanionMenuEnabled> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_CompanionMenuEnabled

// @f4 0x140ac3170
namespace ns_BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class InventoryUpdateEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<InventoryUpdateEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<InventoryUpdateEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_InventoryUpdateEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<InventoryUpdateEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_InventoryUpdateEvent

// @f4 0x140ac3220
namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerCommandTypeEvent;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_PlayerCommandTypeEvent = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<PlayerCommandTypeEvent> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_PlayerCommandTypeEvent

// @f4 0x140ac32d0
namespace ns_BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class QuickContainerStateRequiresUpdate;
template <class T> class BSTValueRequestEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> > {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_QuickContainerStateRequiresUpdate = static_cast<BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<BSTValueRequestEvent<QuickContainerStateRequiresUpdate> >::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_ctor_QuickContainerStateRequiresUpdate

// @f4 0x140ac3380
namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class InventoryUpdateEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<InventoryUpdateEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<InventoryUpdateEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<InventoryUpdateEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_InventoryUpdateEvent = static_cast<BSTGlobalEvent::EventSource<InventoryUpdateEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<InventoryUpdateEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_InventoryUpdateEvent_ctor

// @f4 0x140ac3430
namespace ns_BSTGlobalEvent_EventSource_PipboyLightEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PipboyLightEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PipboyLightEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PipboyLightEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PipboyLightEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PipboyLightEvent = static_cast<BSTGlobalEvent::EventSource<PipboyLightEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PipboyLightEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PipboyLightEvent_ctor

// @f4 0x140ac34e0
namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(void* manager, void* source);

namespace BSTGlobalEvent {
    struct KillSDMEvent;
    template <class T> class EventSource;
}
class PlayerCommandTypeEvent;

template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual int ProcessEvent(const Event& event, void* source);
};

struct EventSourceSingleton {
    EventSourceSingleton();

    uint8_t unk08;
};

extern BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent;

struct EventSinkArray {
    EventSinkArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct EventSourceLock {
    EventSourceLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
    }

    volatile BSSpinLock lock;
};

template <class Event>
struct BSTEventSource {
    BSTEventSource() : notifying(false) {}

    EventSourceLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

namespace BSTGlobalEvent {
    template <>
    class EventSource<PlayerCommandTypeEvent> : public EventSourceSingleton, public BSTEventSink<KillSDMEvent>, public BSTEventSource<PlayerCommandTypeEvent> {
    public:
        EventSource(void* manager);
        virtual ~EventSource();
    };
}

inline EventSourceSingleton::EventSourceSingleton() {
    BSTSingletonSDMBase_pinstanceS_EventSource_PlayerCommandTypeEvent = static_cast<BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>*>(this);
}

// src: RTTI (vtable)
BSTGlobalEvent::EventSource<PlayerCommandTypeEvent>::EventSource(void* manager) {
    BSTEventSource_BSTGlobalEvent_KillSDMEvent_RegisterSink(manager, this);
}
}   // namespace ns_BSTGlobalEvent_EventSource_PlayerCommandTypeEvent_ctor

// @f4 0x140ac5700
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_dtor {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional() { Reset(); }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDRolloverStateEvent;
template <class Event>
class BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDRolloverStateEvent: three strings and 16 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (three BSFixedString destroyed, 40 bytes before the flag)
struct ShowRolloverParameters {
    BSFixedString first;
    BSFixedString second;
    BSFixedString third;
    uint32_t pad18;
    uint32_t pad1C;
    uint32_t pad20;
    uint32_t pad24;
};
template <>
struct BSTValueEventValue<HUDRolloverStateEvent> {
    typedef ShowRolloverParameters Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
public:
    // BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent>>::UnregisterSink  // src: modding community (Buffout 4 PDB)
    void UnregisterSink(BSTEventSink<Event>* sink);
};

namespace BSTGlobalEvent {
// A global event source: an event source that goes away with the data model.  src: modding community (Buffout 4 PDB)
template <class Event>
class EventSource {
public:
    uint8_t pad00[0x10];
    BSTEventSource<Event> source;  // src: reasoned (+0x10)
};
}

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
class BSTValueRequestEvent {
public:
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    ~BSTValueEventSource();
    // BSTValueEventSource<HUDRolloverStateEvent>::ClearValue  // src: modding community (Buffout 4 PDB)
    void ClearValue();
    // BSTValueEventSource<HUDRolloverStateEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// The global source of value requests for HUDRolloverStateEvent, when it exists.  src: reasoned
extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent;

// Stops answering requests and announces that the value is gone.  src: modding community (Buffout 4 PDB)
template <>
BSTValueEventSource<HUDRolloverStateEvent>::~BSTValueEventSource()
{
    if (BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_HUDRolloverStateEvent->source.UnregisterSink(this);
    }
    ClearValue();
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_dtor

// @f4 0x140ac6640
namespace ns_BSTCachedCalculation_lambda_17c8e172_operator_call {
// src: PC_PDB_2019 0x140ac6640

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint32_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x460];
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;

        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_17c8e172_operator_call

// @f4 0x140ac6a60
namespace ns_BSTCachedCalculation_lambda_28436c97_operator_call {
// src: PC_PDB_2019 0x140ac6a60

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint8_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint8_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x480];
    BSTOptional<uint8_t> m_opt;
    bool m_dirty;
    char m_pad[1];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;

        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_28436c97_operator_call

// @f4 0x140ac6c10
namespace ns_BSTCachedCalculation_lambda_2b8d0fee_operator_call {
// ported from the verified sibling 0x140a9e1a0 (f4decomp maintainers starting_draft)

// src: PC_PDB_2019 0x140ac6c10 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PDB 1.10.155 (class, virtual destructor): BSIntrusiveRefCounted base sits at 0x8 in this class
class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
};

// src: PDB 1.10.155 (policy, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, constructors, destructor and assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr)
            RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            if (arspOther.pPtr)
                RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            if (pOldPtr)
                RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (class template, members, constructors, destructor, QString and assignment;
// Set is bound in the shared symbol map at 0x140044040)
template <class TChar, int TLength, class TPolicy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }

    const TChar* QString() const { return pString ? pString : ""; }
    // Q14: in the original build BSStringT::Set's template body is visible and does not modify sibling locals
    __declspec(noalias) bool Set(const TChar* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    TChar* pString;               // 00
    unsigned short sLen;          // 08
    unsigned short sMaxLen;       // 0a
};

// src: PDB 1.10.155 (small-array heap allocator core)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        else
            return Buffer.pExternal;
    }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (buffer union and accessors)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the allocator and BSTArrayBase)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace MultiActivateManager
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum BUTTON_INDEX
    {
        BTN_A = 0,
        BTN_B = 1,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X = 2,
        BTN_Y = 3,
        BTN_COUNT = 4
    };

    // src: PDB 1.10.155 (struct and its members)
    struct ButtonInfo
    {
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;                                  // 00
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;     // 10
        BUTTON_INDEX eButtonIndex;                                                                // 18
        bool IsEnabled;                                                                           // 1c
    };
}

// src: PDB 1.10.155 (class template, buffer, flag and accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<double, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class TFunctor> class BSTCachedCalculation;

// Closure for the lambda in HUDRolloverModel.cpp capturing multiActivateButtonsA. src: reasoned (capture name)
// src: PDB 1.10.155 (lambda capture and call operator)
class lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b
{
public:
    MultiActivateManager::ButtonInfo operator()() const { return multiActivateButtonsA[MultiActivateManager::BTN_A]; }

    BSTSmallArray<MultiActivateManager::ButtonInfo, 4>& multiActivateButtonsA; // 00
};

// src: PC_PDB_2019 0x140ac6c10 (call operator); src: PDB 1.10.155 (template instance and functor member)
template <>
class BSTCachedCalculation<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b> : protected BSTOptional<MultiActivateManager::ButtonInfo>
{
public:
    MultiActivateManager::ButtonInfo& operator()();

    lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b Functor; // 28
};

// src: PC_PDB_2019 0x140ac6c10
MultiActivateManager::ButtonInfo& BSTCachedCalculation<lambda_2b8d0fee93a8399f31f3f9c9db4a7a6b>::operator()()
{
    if (!QHasValue()) SetValue(Functor());
    return QValue();
}
}   // namespace ns_BSTCachedCalculation_lambda_2b8d0fee_operator_call

// @f4 0x140ac76c0
namespace ns_BSTCachedCalculation_lambda_6888dd3e_operator_call {
// src: PC_PDB_2019 0x140ac76c0

template <class T>
struct BSTOptional {
    BSTOptional() : m_hasValue(false) {}
    BSTOptional(const BSTOptional& rhs) : m_hasValue(false) {
        if (rhs.m_hasValue) {
            new (&m_value) T(rhs.m_value);
            m_hasValue = true;
        }
    }
    BSTOptional& operator=(const BSTOptional& rhs) {
        if (&rhs != this) {
            if (rhs.m_hasValue) {
                if (m_hasValue) {
                    m_value = rhs.m_value;
                } else {
                    new (&m_value) T(rhs.m_value);
                    m_hasValue = true;
                }
            } else if (m_hasValue) {
                m_hasValue = false;
            }
        }
        return *this;
    }

    T m_value;
    bool m_hasValue;
};

struct EventData {
    EventData(const BSTOptional<uint8_t>& opt)
        : m_opt(opt) {}

    BSTOptional<uint8_t> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x4d0];
    BSTOptional<uint8_t> m_opt;
    bool m_dirty;
    char m_pad[1];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;

        return out;
    }
};

class EventSink {
public:
    const BSTOptional<EventData>& GetEventData();

    BSTOptional<EventData> m_data;
    EventSource* m_source;
};

const BSTOptional<EventData>& EventSink::GetEventData() {
    if (!m_data.m_hasValue) {
        EventData tmp = m_source->ReadAndClear();
        if (m_data.m_hasValue) {
            m_data.m_value = tmp;
        } else {
            new (&m_data.m_value) EventData(tmp);
            m_data.m_hasValue = true;
        }
    }
    return m_data;
}
}   // namespace ns_BSTCachedCalculation_lambda_6888dd3e_operator_call

// @f4 0x140ac7b10
namespace ns_BSTCachedCalculation_lambda_9752f469_operator_call {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-2 (kylechoidev)

// src: PC_PDB_2019 0x140ac7b10 (function name)
// src: PDB 1.10.155 (class, struct, member, method, enumerator and layout of the stand-in types)

// src: PDB 1.10.155 (class, virtual destructor): BSIntrusiveRefCounted base sits at 0x8 in this class
class IMultiActivateUser : public BSIntrusiveRefCounted
{
public:
    virtual ~IMultiActivateUser();
};

// src: PDB 1.10.155 (policy, Acquire and Release)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static void Acquire(T* apPtr)
    {
        _InterlockedIncrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount));
    }

    static void Release(T* apPtr)
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&const_cast<BSIntrusiveRefCounted*>(static_cast<const BSIntrusiveRefCounted*>(apPtr))->uiRefCount)) == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (class template, constructors, destructor and assignment)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr)
    {
        if (pPtr)
            RefCountPolicy<T>::Acquire(pPtr);
    }
    ~BSTSmartPointer()
    {
        if (pPtr)
            RefCountPolicy<T>::Release(pPtr);
    }

    BSTSmartPointer& operator=(const BSTSmartPointer& arspOther)
    {
        T* pOldPtr = pPtr;
        if (arspOther.pPtr != pOldPtr)
        {
            if (arspOther.pPtr)
                RefCountPolicy<T>::Acquire(arspOther.pPtr);
            pPtr = arspOther.pPtr;
            if (pOldPtr)
                RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    T* pPtr;
};

class DynamicMemoryManagementPol;

// src: PDB 1.10.155 (class template, members, constructors, destructor, QString and assignment;
// Set is bound in the shared symbol map at 0x140044040)
template <class TChar, int TLength, class TPolicy>
class BSStringT
{
public:
    BSStringT() : pString(0), sLen(0), sMaxLen(0) {}
    BSStringT(const BSStringT& arString) : pString(0), sLen(0), sMaxLen(0) { Set(arString.QString(), 0); }
    ~BSStringT()
    {
        if (pString)
        {
            MemoryManager::Instance().Deallocate(pString, false);
            pString = 0;
        }
    }

    const TChar* QString() const { return pString ? pString : ""; }
    // Q14: in the original build BSStringT::Set's template body is visible and does not modify sibling locals
    __declspec(noalias) bool Set(const TChar* apString, unsigned __int64 auiLength);

    BSStringT& operator=(const BSStringT& arString)
    {
        Set(arString.QString(), 0);
        return *this;
    }

    TChar* pString;               // 00
    unsigned short sLen;          // 08
    unsigned short sMaxLen;       // 0a
};

// src: PDB 1.10.155 (small-array heap allocator core)
class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer()
    {
        if (uiUsingInternalBuffer)
            return Buffer.InternalA;
        else
            return Buffer.pExternal;
    }
    void Deallocate();

    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

// src: PDB 1.10.155 (buffer union and accessors)
template <unsigned int BufferBytes>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }
    void Deallocate() { ExtendedBuffer.Core.Deallocate(); }

    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char RawBuffer[BufferBytes + 0x8];
    } ExtendedBuffer;
};

// src: PDB 1.10.155 (class template over the allocator and BSTArrayBase)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
};

template <class T, unsigned int ItemCount>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ItemCount> >
{
public:
    BSTSmallArray() {}
};

namespace MultiActivateManager
{
    // src: PDB 1.10.155 (enumeration and enumerators)
    enum BUTTON_INDEX
    {
        BTN_A = 0,
        BTN_B = 1,
        BTN_SECONDARYACTIVATE = 1,
        BTN_X = 2,
        BTN_Y = 3,
        BTN_COUNT = 4
    };

    // src: PDB 1.10.155 (struct and its members)
    struct ButtonInfo
    {
        BSStringT<char, -1, DynamicMemoryManagementPol> TextStr;                                  // 00
        BSTSmartPointer<IMultiActivateUser, BSTSmartPointerIntrusiveRefCount> spCallbackObj;     // 10
        BUTTON_INDEX eButtonIndex;                                                                // 18
        bool IsEnabled;                                                                           // 1c
    };
}

// src: PDB 1.10.155 (class template, buffer, flag and accessors)
template <class T>
class BSTOptional
{
public:
    bool QHasValue() const { return hasValue; }
    T& QValue() { return *reinterpret_cast<T*>(&AlignedBuffer); }
    const T& QValue() const { return *reinterpret_cast<const T*>(&AlignedBuffer); }

    void SetValue(const T& arValue)
    {
        if (hasValue)
        {
            QValue() = arValue;
        }
        else
        {
            new (&AlignedBuffer) T(arValue);
            hasValue = true;
        }
    }

    std::_Align_type<double, sizeof(T)> AlignedBuffer; // 00
    bool hasValue;
};

template <class TFunctor> class BSTCachedCalculation;

// Closure for the lambda in HUDQuickContainerDataModel.cpp capturing multiActivateButtonsA.
// src: PDB 1.10.155 (lambda capture and call operator)
class lambda_02b2de47ee87a9e4f40fbd9985f7b425
{
public:
    MultiActivateManager::ButtonInfo operator()() const { return multiActivateButtonsA[MultiActivateManager::BTN_SECONDARYACTIVATE]; }

    BSTSmallArray<MultiActivateManager::ButtonInfo, 4>& multiActivateButtonsA; // 00
};

// src: PC_PDB_2019 0x140ac7b10 (call operator); src: PDB 1.10.155 (template instance and functor member)
template <>
class BSTCachedCalculation<lambda_02b2de47ee87a9e4f40fbd9985f7b425> : protected BSTOptional<MultiActivateManager::ButtonInfo>
{
public:
    MultiActivateManager::ButtonInfo& operator()();

    lambda_02b2de47ee87a9e4f40fbd9985f7b425 Functor; // 28
};

// src: PC_PDB_2019 0x140ac7b10
MultiActivateManager::ButtonInfo& BSTCachedCalculation<lambda_02b2de47ee87a9e4f40fbd9985f7b425>::operator()()
{
    if (!QHasValue()) SetValue(Functor());
    return QValue();
}
}   // namespace ns_BSTCachedCalculation_lambda_9752f469_operator_call

// @f4 0x140ac8cd0
namespace ns_BSTCachedCalculation_lambda_eb92ed9c_operator_call {
// src: PC_PDB_2019 0x140ac8cd0
// BSPointerHandleSmartPointer<TESObjectREFR>& BSTCachedCalculation<lambda>::operator()() (Game/Interface/HUD/
// HUDRolloverModel.cpp): on first use resolves the (itself cached) robot-being-built handle to a reference and keeps
// it. The lambda's own name cannot be spelled in source, so this instance is written as a plain member under its
// placeholder name.

// src: RTTI (BSHandleRefObject: NiRefObject whose low 10 count bits are the reference count)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis() throw();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
            DeleteThis();
    }

    volatile long refCount;  // 08
};

// src: RTTI (TESObjectREFR; its BSHandleRefObject base sits at +0x20)
class TESObjectREFR
{
public:
    void* vtable;                  // 00
    void* formData[3];             // 08
    BSHandleRefObject handleRef;   // 20
};

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle
{
public:
    uint32_t iHandle;
};

// src: PC_PDB_2019 (BSPointerHandle<T>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() throw() {}
    BSPointerHandle(const BSPointerHandle& rhs) throw() : handle(rhs.handle) {}
    BSPointerHandle& operator=(const BSPointerHandle& rhs) throw() { handle = rhs.handle; return *this; }

    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

// src: Gamebryo NiPointer<T> (for references released through the handle ref count)
template <class T>
class NiPointer
{
public:
    NiPointer() throw() : ptr(0) {}
    NiPointer(const NiPointer& rhs) throw() : ptr(rhs.ptr)
    {
        if (ptr)
            ptr->handleRef.IncRefCount();
        ptr = rhs.ptr;
    }
    ~NiPointer() throw()
    {
        if (ptr)
            ptr->handleRef.DecRefCount();
    }
    NiPointer& operator=(const NiPointer& rhs) throw()
    {
        T* old = ptr;
        if (old != rhs.ptr) {
            if (rhs.ptr)
                rhs.ptr->handleRef.IncRefCount();
            ptr = rhs.ptr;
            if (old)
                old->handleRef.DecRefCount();
        }
        return *this;
    }

    T* ptr;
};

typedef NiPointer<TESObjectREFR> ObjectRefPtr;

class HandleManager;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<T,HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut) throw();
};

// src: PC_PDB_2019 (BuildABot::QBuildRobot)
namespace BuildABot
{
    BSPointerHandle<TESObjectREFR> QBuildRobot() throw();
}

// src: PC_PDB_2019 (BSTOptional: a value plus a has-value flag)
template <class T>
class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& operator*() { return value; }
    __forceinline BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue) {
            value = arValue;
        } else {
            new (&value) T(arValue);
            bHasValue = true;
        }
        return *this;
    }

    T value;
    bool bHasValue;
};

// src: PC_PDB_2019 (BSTCachedCalculation<F>: a value computed on first use)
template <class T, class F>
class BSTCachedCalculation
{
public:
    T& operator()()
    {
        if (!Cache.HasValue())
            Cache = Calculation();
        return *Cache;
    }

    BSTOptional<T> Cache;
    F Calculation;
};

// The inner lambda: the robot being built.
struct BuildRobotCalculation
{
    ObjectRefHandle operator()() const { return BuildABot::QBuildRobot(); }
};

typedef BSTCachedCalculation<ObjectRefHandle, BuildRobotCalculation> BuildRobotCache;

// The outer lambda: captures the cached handle and resolves it.
struct BuildRobotRefCalculation
{
    __forceinline ObjectRefPtr operator()() const throw()
    {
        ObjectRefHandle& hRef = (*pHandleCache)();
        ObjectRefPtr spRef;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
        return spRef;
    }

    BuildRobotCache* pHandleCache;   // 00
};

class BuildRobotRefCache
{
public:
    ObjectRefPtr& BSTCachedCalculation_lambda_eb92ed9c_operator_call() throw();

    BSTOptional<ObjectRefPtr> Cache;    // 00
    BuildRobotRefCalculation Calculation;   // 10
};

ObjectRefPtr& BuildRobotRefCache::BSTCachedCalculation_lambda_eb92ed9c_operator_call() throw()
{
    if (!Cache.HasValue())
        Cache = Calculation();
    return *Cache;
}
}   // namespace ns_BSTCachedCalculation_lambda_eb92ed9c_operator_call

// @f4 0x140acaf40
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent {
// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString destructor)
class BSFixedString {
public:
    ~BSFixedString();

    const char* data;
};

// The event sent to the sinks: three names and two more fields; the class is not identified yet.
struct Unknown_Event {
    BSFixedString unk00;
    BSFixedString unk08;
    BSFixedString unk10;
    uint64_t unk18;
    uint64_t unk20;
};

// The source data the event is built from.
struct Unknown_Data {
    uint64_t unk00;
};

void ShowRolloverParameters_ctor_HUDRollover(Unknown_Event* event, const Unknown_Data* data);

// An event that may be empty.
struct Unknown_Optional {
    Unknown_Optional() : engaged(false) {}
    explicit Unknown_Optional(const Unknown_Data& data) : engaged(false)
    {
        ShowRolloverParameters_ctor_HUDRollover(reinterpret_cast<Unknown_Event*>(&storage), &data);
        engaged = true;
    }
    ~Unknown_Optional()
    {
        if (engaged) {
            reinterpret_cast<Unknown_Event*>(&storage)->~Unknown_Event();
        }
    }

    struct Storage {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
    } storage;
    bool engaged;
};

// The event source the sinks register with.
class Unknown_Source {
public:
    uint64_t unk00;
};

// The global holder of the event source.
struct Unknown_Holder {
    void* unk00;
    void* unk08;
    Unknown_Source source;
};

extern Unknown_Holder* BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent[];
extern char* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

Unknown_Holder* BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(void* buffer, void* manager);
void BSTEventSource_HUDRolloverStateEvent_Notify(Unknown_Source* source, Unknown_Optional* event);
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline Unknown_Holder* BSTValueEventSource_HUDRolloverStateEvent_BroadcastEventHolder()
{
    Unknown_Holder* holder = BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent;
    if (!holder) {
        holder = BSTGlobalEvent_EventSource_HUDRolloverStateEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_HUDRolloverStateEvent, BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
        BSTSingletonSDMBase_pinstanceS_EventSource_HUDRolloverStateEvent = holder;
    }
    return holder;
}

// Holds the spin lock for a scope.
struct Unknown_Locker {
    Unknown_Locker(BSSpinLock* lock) : lock(lock) { BSSpinLock_Lock(lock, 0); }
    ~Unknown_Locker()
    {
        if (lock) {
            uint32_t count = lock->lockCount;
            uint32_t next = count - 1;
            if (next == 0) {
                lock->owningThread = next;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, next, count);
            } else {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }
    BSSpinLock* lock;
};

class Unknown {
public:
    void BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent();

    void* unk00;
    Unknown_Data unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    bool unk30;
    uint8_t unk31;
    uint16_t unk32;
    uint32_t unk34;
    BSSpinLock unk38;
};

void Unknown::BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent()
{
    Unknown_Locker locker(&unk38);
    if (unk30) {
        Unknown_Optional event(unk08);
        BSTEventSource_HUDRolloverStateEvent_Notify(&BSTValueEventSource_HUDRolloverStateEvent_BroadcastEventHolder()->source, &event);
    } else {
        Unknown_Optional event;
        BSTEventSource_HUDRolloverStateEvent_Notify(&BSTValueEventSource_HUDRolloverStateEvent_BroadcastEventHolder()->source, &event);
    }
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_BroadcastEvent

// @f4 0x140acb080
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent {
// BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent: under the object's spin lock, sends an event to the event source (created on first use): the value
// and true when the object's flag is set, otherwise just false. The object, the event and the event source are
// private stand-ins in own words; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Event
{
    Event() : active(false) {}
    Event(uint32_t value, bool active) : value(value), active(active) {}

    uint32_t value;
    bool active;
};

struct EventDispatcher
{
    void BSTEventSource_PlayerActivatePickRefEvent_Notify(const Event* event);   // sends the event
};

struct EventSource
{
    uint8_t unknown000[0x10];
    EventDispatcher dispatcher;
};

struct Owner;

struct OwnerHolder
{
    uint8_t unknown000[0x10];
    Owner* owner;
};

extern OwnerHolder* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActivatePickRefEvent[];          // the event source's storage
extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;       // the event source, once created
EventSource* BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ctor(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent)
        BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent = BSTGlobalEvent_EventSource_PlayerActivatePickRefEvent_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_PlayerActivatePickRefEvent, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->owner);
    return BSTSingletonSDMBase_pinstanceS_EventSource_PlayerActivatePickRefEvent;
}

struct Notifier
{
    void BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.BSTEventSource_PlayerActivatePickRefEvent_Notify(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.BSTEventSource_PlayerActivatePickRefEvent_Notify(&event);
    }
}
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_BroadcastEvent

// @f4 0x140acb760
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ClearValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDRolloverStateEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDRolloverStateEvent: three strings and 16 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (three BSFixedString destroyed, 40 bytes before the flag)
struct ShowRolloverParameters {
    BSFixedString first;
    BSFixedString second;
    BSFixedString third;
    uint32_t pad18;
    uint32_t pad1C;
    uint32_t pad20;
    uint32_t pad24;
};
template <>
struct BSTValueEventValue<HUDRolloverStateEvent> {
    typedef ShowRolloverParameters Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValue();
    // BSTValueEventSource<HUDRolloverStateEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces that there is none.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDRolloverStateEvent>::ClearValue()
{
    BSAutoLock locker(dataLock);
    optionalValue.Reset();
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ClearValue

// @f4 0x140acb910
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ClearValueIfHasValue {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    ~BSTOptional()
    {
        if (hasValue) {
            GetValue().~T();
        }
    }

    bool operator==(const T& other) const { return HasValue() && GetValue() == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(T& other)
    {
        if (HasValue()) {
            GetValue() = other;
        } else {
            new (storage) T(other);
            hasValue = true;
        }
        return *this;
    }

    // Destroys the value, if any.  src: modding community (CommonLibF4)
    void Reset()
    {
        if (hasValue) {
            GetValue().~T();
            hasValue = false;
        }
    }

    T& GetValue() { return *reinterpret_cast<T*>(storage); }
    const T& GetValue() const { return *reinterpret_cast<const T*>(storage); }

    // The value's storage (a T only while hasValue is set).  src: reasoned
    union {
        uint8_t storage[sizeof(T)];
        void* alignment;
    };
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class HUDRolloverStateEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
// A shared, reference-counted string.  src: modding community (Buffout 4 PDB)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    BSFixedString& operator=(const BSFixedString& other) { return BSFixedString_operator_assign(other); }

    // BSFixedString::operator=(BSFixedString&)  // src: modding community (Buffout 4 PDB)
    BSFixedString& BSFixedString_operator_assign(const BSFixedString& other);

    void* data;
};
// A case-sensitive shared string.  src: modding community (Buffout 4 PDB)
class BSFixedStringCS {
public:
    BSFixedStringCS(BSFixedStringCS& other) { BSFixedStringCS_ctor_2(other); }
    ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
    BSFixedStringCS& operator=(BSFixedStringCS& other) { return BSFixedStringCS_operator_assign(other); }

    // BSFixedStringCS::operator=(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    BSFixedStringCS& BSFixedStringCS_operator_assign(BSFixedStringCS& other);

    // BSFixedStringCS::BSFixedStringCS(BSFixedStringCS&)  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_ctor_2(BSFixedStringCS& other);
    // BSFixedStringCS::~BSFixedStringCS  // src: modding community (Buffout 4 PDB)
    void BSFixedStringCS_dtor();

    void* data;
};

// The value of HUDRolloverStateEvent: three strings and 16 bytes of plain data.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned (three BSFixedString destroyed, 40 bytes before the flag)
struct ShowRolloverParameters {
    BSFixedString first;
    BSFixedString second;
    BSFixedString third;
    uint32_t pad18;
    uint32_t pad1C;
    uint32_t pad20;
    uint32_t pad24;
};
template <>
struct BSTValueEventValue<HUDRolloverStateEvent> {
    typedef ShowRolloverParameters Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() {}
    explicit BSTValueEvent(ValueType& value) { optionalValue = value; }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);
    void ClearValueIfHasValue();
    // BSTValueEventSource<HUDRolloverStateEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Drops the held value and announces it, when there is one.  src: modding community (Buffout 4 PDB)
template <>
void BSTValueEventSource<HUDRolloverStateEvent>::ClearValueIfHasValue()
{
    BSAutoLock locker(dataLock);
    if (optionalValue.HasValue()) {
        optionalValue.Reset();
        BroadcastEvent();
    }
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ClearValueIfHasValue

// @f4 0x140acba00
namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_CopyEventData {
void BSSpinLock_Lock(BSSpinLock* lock, uint32_t pauseCount);

inline void UnlockSpinLock(BSSpinLock* lock) {
    uint32_t count = lock->lockCount;
    uint32_t newCount = count - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, count);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Holds a spin lock for a scope.  src: modding community (BSAutoLock)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock* lock) : lock(lock) {
        if (lock) {
            BSSpinLock_Lock(lock, 0);
        }
    }
    ~BSAutoLock() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};


struct LockGuard {
    __forceinline explicit LockGuard(BSSpinLock* lock) : lock(lock) {
        BSSpinLock_Lock(lock, 0);
    }
    __forceinline ~LockGuard() {
        if (lock) {
            UnlockSpinLock(lock);
        }
    }

    BSSpinLock* lock;
};

struct SharedName {
    __forceinline SharedName(const SharedName& other) {
        BSFixedStringCS_ctor_2(other);
    }

    void BSFixedStringCS_ctor_2(const SharedName& other);

    void* data;
};

struct TargetInfo {
    uint32_t id;
    SharedName name;
};

struct OptionalTarget {
    __forceinline OptionalTarget(const OptionalTarget& other) : hasValue(false) {
        if (other.hasValue) {
            new (storage) TargetInfo(other.Get());
            hasValue = true;
        }
    }

    __forceinline const TargetInfo& Get() const {
        return *reinterpret_cast<const TargetInfo*>(storage);
    }

    uint64_t storage[2];
    bool hasValue;
};

struct TargetSnapshot {
    __forceinline TargetSnapshot(const OptionalTarget& target, const uint8_t& flags) : target(target), flags(flags) {}

    OptionalTarget target;
    uint8_t flags;
};

struct TargetTracker {
    TargetSnapshot BSTValueEventSink_AutoLoadDoorRolloverEvent_CopyEventData();

    uint64_t unk00;
    OptionalTarget target;
    uint8_t flags;
    uint8_t pad21[7];
    BSSpinLock lock;
};

// Copies the current target under the lock.
TargetSnapshot TargetTracker::BSTValueEventSink_AutoLoadDoorRolloverEvent_CopyEventData() {
    LockGuard guard(&lock);
    return TargetSnapshot(target, flags);
}
}   // namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_CopyEventData

// @f4 0x140acfd70
namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_OnEventReceived {
class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& a_other);
    ~BSFixedStringCS();
    BSFixedStringCS& operator=(const BSFixedStringCS& a_other);

    const char* data;
};

struct AutoLoadDoorRolloverData {
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint32_t id;
    BSFixedStringCS name;
};

template <class T>
class BSTOptional {
public:
    T& Value() { return *reinterpret_cast<T*>(storage); }
    const T& Value() const { return *reinterpret_cast<const T*>(storage); }

    BSTOptional& operator=(const BSTOptional& a_other)
    {
        if (&a_other != this) {
            if (a_other.hasValue) {
                if (hasValue) {
                    Value() = a_other.Value();
                } else {
                    new (storage) T(a_other.Value());
                    hasValue = true;
                }
            } else if (hasValue) {
                Value().~T();
                hasValue = false;
            }
        }
        return *this;
    }

    uint64_t storage[sizeof(T) / 8];
    bool hasValue;
};

struct AutoLoadDoorRolloverEvent;

template <class E>
class BSTValueEventSink {
    void OnEventReceived(const BSTOptional<AutoLoadDoorRolloverData>& arRHS);

public:
    uint64_t unk00;
    BSTOptional<AutoLoadDoorRolloverData> value;   // +0x08
    bool changed;                                       // +0x20
    uint8_t pad21[7];
    BSSpinLock lock;                                    // +0x28
};

// src: PC_PDB_2019 0x140acfd70
// Stores the received optional value and marks it changed, under the lock.
template <>
void BSTValueEventSink<AutoLoadDoorRolloverEvent>::OnEventReceived(const BSTOptional<AutoLoadDoorRolloverData>& arRHS)
{
    BSAutoLock<BSSpinLock> guard(lock);
    value = arRHS;
    changed = true;
}
}   // namespace ns_BSTValueEventSink_AutoLoadDoorRolloverEvent_OnEventReceived

// @f4 0x140ad0440
namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ProcessEvent {
// What an event sink tells its source after an event.  src: PC_PDB_2019 (BSEventNotifyControl)
enum BSEventNotifyControl {
    BSEventNotify_Continue = 0,
    BSEventNotify_Stop = 1
};

template <class T>
class BSTEventSource;

// Event sink interface.  src: RTTI
template <class T>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
    virtual BSEventNotifyControl ProcessEvent(const T& arEvent, BSTEventSource<T>* source) = 0;
};

// The engine's pooled string handle.  src: f4decomp_symbols.json (BSFixedString copy constructor, destructor)
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

// An input context (values not needed here).  src: PC_PDB_2019 UserEvents::INPUT_CONTEXT_ID
namespace UserEvents {
enum INPUT_CONTEXT_ID {
};
}

// What the activation rollover shows.  src: PC_PDB_2019 ShowRolloverParameters (layout); f4decomp_symbols.json (copy constructor)
class ShowRolloverParameters {
public:
    ShowRolloverParameters(const ShowRolloverParameters& aOther);

    BSFixedString RolloverNoun;
    BSFixedString ActivateButtonText;
    BSFixedString ActivateButtonTextSecondary;
    bool ActivateButtonEnabled;
    bool SecondaryButtonEnabled;
    bool Holotape;
    bool Legendary;
    bool TaggedForSearch;
    UserEvents::INPUT_CONTEXT_ID InputContextOverride;
};

// An optional value in aligned storage.  src: PC_PDB_2019 BSTOptional<ShowRolloverParameters> (layout);
// f4decomp_symbols.json (BSTOptional::Create, BSTOptional::DestructValue)
template <class T>
class BSTOptional {
public:
    BSTOptional() : hasValue(false) {}
    BSTOptional(const T& aValue) : hasValue(false) { Create(aValue); }
    ~BSTOptional() { DestructValue(); }

    T& Value() { return *reinterpret_cast<T*>(&AlignedBuffer); }

private:
    void Create(const T& aValue)
    {
        new (&AlignedBuffer) T(aValue);
        hasValue = true;
    }
    void DestructValue()
    {
        if (hasValue) {
            Value().~T();
        }
    }

public:
    std::_Align_type<double, sizeof(T)> AlignedBuffer;
    bool hasValue;
};

// An event that carries an optional value.  src: PC_PDB_2019 BSTValueEvent<ShowRolloverParameters>
template <class T>
class BSTValueEvent {
public:
    BSTValueEvent() {}
    BSTValueEvent(const T& aValue) : OptionalValue(aValue) {}

    BSTOptional<T> OptionalValue;
};

// Sent when the activation rollover changes.  src: PC_PDB_2019 HUDRolloverStateEvent
class HUDRolloverStateEvent : public BSTValueEvent<ShowRolloverParameters> {
public:
    HUDRolloverStateEvent() {}
    HUDRolloverStateEvent(const ShowRolloverParameters& aValue) : BSTValueEvent<ShowRolloverParameters>(aValue) {}
};

// Asks a value event source to send its current value to one sink.  src: PC_PDB_2019 BSTValueRequestEvent
template <class T>
class BSTValueRequestEvent {
public:
    BSTEventSink<T>& rValueEventSink;
};

// The source of the activation rollover's value.  src: PC_PDB_2019 (BSTValueEventSource<HUDRolloverStateEvent>)
class Unknown_ValueEventSource : public BSTEventSink<BSTValueRequestEvent<HUDRolloverStateEvent> > {
public:
    // ProcessEvent.  src: PC_PDB_2019 0x140ad0440
    BSEventNotifyControl BSTValueEventSource_HUDRolloverStateEvent_ProcessEvent(const BSTValueRequestEvent<HUDRolloverStateEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >*);

    BSTOptional<ShowRolloverParameters> OptionalValue;
    BSSpinLock DataLock;
};

// Sends the current value, or none, to the sink that asked for it.
// src: PC_PDB_2019 0x140ad0440
BSEventNotifyControl Unknown_ValueEventSource::BSTValueEventSource_HUDRolloverStateEvent_ProcessEvent(const BSTValueRequestEvent<HUDRolloverStateEvent>& arEvent, BSTEventSource<BSTValueRequestEvent<HUDRolloverStateEvent> >*)
{
    BSAutoLock<BSSpinLock> guard(DataLock);
    BSTEventSink<HUDRolloverStateEvent>& rSink = arEvent.rValueEventSink;
    if (OptionalValue.hasValue) {
        rSink.ProcessEvent(HUDRolloverStateEvent(OptionalValue.Value()), nullptr);
    } else {
        rSink.ProcessEvent(HUDRolloverStateEvent(), nullptr);
    }
    return BSEventNotify_Continue;
}
}   // namespace ns_BSTValueEventSource_HUDRolloverStateEvent_ProcessEvent

// @f4 0x140ad0530
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerActivatePickRefEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerActivatePickRefEvent> {
    typedef uint32_t Type;  // BSPointerHandle<TESObjectREFR>: its 32-bit handle value  // src: reasoned
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<PlayerActivatePickRefEvent>::ProcessEvent(const BSTValueRequestEvent<PlayerActivatePickRefEvent>& event, BSTEventSource<BSTValueRequestEvent<PlayerActivatePickRefEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<PlayerActivatePickRefEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<PlayerActivatePickRefEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<PlayerActivatePickRefEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_ProcessEvent

// @f4 0x140ad05d0
namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerCrosshairModeEvent;
// src: modding community (Buffout 4 PDB)
enum CrosshairMode {
};
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerCrosshairModeEvent> {
    typedef CrosshairMode Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};

template <class Event>
class BSTEventSource;

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<PlayerCrosshairModeEvent>::ProcessEvent(const BSTValueRequestEvent<PlayerCrosshairModeEvent>& event, BSTEventSource<BSTValueRequestEvent<PlayerCrosshairModeEvent> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<PlayerCrosshairModeEvent> >* requester = event.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<PlayerCrosshairModeEvent>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<PlayerCrosshairModeEvent>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_ProcessEvent

// @f4 0x140ad34a0
namespace ns_BSTValueEventSource_HUDRolloverIsCrime_SetValueIfDifferent {
struct LockedValue
{
    char field_0[8];
    uint8_t value;
    uint8_t hasValue;
    char field_a[2];
    BSSpinLock lock;
};

void BSSpinLock_Lock(BSSpinLock* lock, uint32_t flags);
void BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(LockedValue* object);

struct SpinLockGuard
{
    BSSpinLock* lock;

    SpinLockGuard(BSSpinLock* target) : lock(target)
    {
        BSSpinLock_Lock(lock, 0);
    }
    ~SpinLockGuard()
    {
        if (lock) {
            lock->Unlock();
        }
    }
};

inline bool Matches(const LockedValue* object, uint8_t hasValue, uint8_t newValue)
{
    return hasValue != 0 && object->value == newValue ? 1 : 0;
}

// Sets a cached byte under its lock; returns whether the value changed.
bool BSTValueEventSource_HUDRolloverIsCrime_SetValueIfDifferent(LockedValue* object, const uint8_t* newValue)
{
    SpinLockGuard guard(&object->lock);
    uint8_t hadValue = object->hasValue;
    bool changed = !Matches(object, hadValue, *newValue);
    if (changed) {
        object->value = *newValue;
        if (!hadValue)
            object->hasValue = 1;
        BSTValueEventSource_HUDRolloverIsCrime_BroadcastEvent(object);
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_HUDRolloverIsCrime_SetValueIfDifferent

// @f4 0x140ad35e0
namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_SetValueIfDifferent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerActivatePickRefEvent;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerActivatePickRefEvent> {
    typedef uint32_t Type;  // BSPointerHandle<TESObjectREFR>: its 32-bit handle value  // src: reasoned
};

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<PlayerActivatePickRefEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<PlayerActivatePickRefEvent>::SetValueIfDifferent(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == value);
    if (changed) {
        optionalValue = value;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_PlayerActivatePickRefEvent_SetValueIfDifferent

// @f4 0x140ad3690
namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_SetValueIfDifferent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class PlayerCrosshairModeEvent;
// src: modding community (Buffout 4 PDB)
enum CrosshairMode {
};
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<PlayerCrosshairModeEvent> {
    typedef CrosshairMode Type;
};

// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<PlayerCrosshairModeEvent>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<PlayerCrosshairModeEvent>::SetValueIfDifferent(const ValueType& value)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == value);
    if (changed) {
        optionalValue = value;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_PlayerCrosshairModeEvent_SetValueIfDifferent
