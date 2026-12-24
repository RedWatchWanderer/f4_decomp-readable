// Functions of game/interface/hud/HUDTargetHealthModel in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "Setting.h"
#include <new>
#include <type_traits>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x140ad9b30
#pragma push_macro("DEFER")
namespace ns_HUDTargetHealthModel_UpdateHUDModel {
class HUDTargetHealthModel;
class HUDEnemyHealthDisplayEvent;

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    BSFixedString& operator=(const BSFixedString&);

private:
    const char* text;
};

struct HUDEnemyHealthDisplayData {
    BSFixedString name;
    float healthPercent;
    float actualHealthPercent;
    bool hostile;
    bool legendary;
    bool highLevel;
};

template <class Event>
class BSTValueEventSource {
public:
    bool SetValueIfDifferent(const HUDEnemyHealthDisplayData&);
    void ClearValueIfHasValue();

private:
    void* sinkVtable;
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedExchangeAdd(&referenceCount, -1) - 1 & 0x3ff) == 0) {
            DeleteThis();
        }
    }

private:
    volatile long referenceCount;
};

class TESObjectREFR {
public:
    unsigned char form[0x20];
    BSHandleRefObject handleRef;
};

class Actor : public TESObjectREFR {};

namespace ActorUtils {
bool IsLegendaryNPC(const TESObjectREFR&);
}

template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (pointer) {
            pointer->handleRef.DecRefCount();
        }
    }

    T* pointer;
};

struct EventSmartPointer;
extern EventSmartPointer* BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(EventSmartPointer*, unsigned int);

struct EventSmartPointer {
    ~EventSmartPointer() { BSPointerHandleSmartPointer_scalar_deleting_dtor_TESObjectREFR(this, 0); }
    TESObjectREFR* pointer;
};

template <class T>
class DeferredValue {
public:
    DeferredValue() : present(false) {}
    ~DeferredValue() { Clear(); }

    T& Get() { return *reinterpret_cast<T*>(&storage); }

    void Set(const T& value)
    {
        if (present) {
            Get() = value;
        } else {
            new (&storage) T(value);
            present = true;
        }
    }

    void Clear()
    {
        if (present) {
            Get().~T();
            present = false;
        }
    }

    typename std::aligned_storage<sizeof(T), __alignof(T)>::type storage;
    bool present;
};

template <class T, class Evaluate>
struct Deferred {
    typedef Evaluate Capture;

    explicit Deferred(const Evaluate& function) : evaluate(function) {}

    template <class A, class B>
    Deferred(const A& a, const B& b) : evaluate(a, b) {}

    DeferredValue<T> value;
    Evaluate evaluate;

    const T& Get()
    {
        if (!value.present) {
            value.Set(evaluate());
        }
        return value.Get();
    }
};

template <class T, class Evaluate>
struct OneShotQuery {
    typedef Evaluate Capture;
    explicit OneShotQuery(const Evaluate& function) : evaluated(false), evaluate(function) {}

    T result;
    bool evaluated;
    Evaluate evaluate;
};

typedef OneShotQuery<bool, struct ClearOldTargetCapture> OldTargetQuery;

struct RefHandle {
    uint32_t id;
};

template <class T>
struct EventData {
    DeferredValue<T> data;
    bool changed;
};

struct ModelCapture {
    HUDTargetHealthModel* model;
};

typedef Deferred<EventData<RefHandle>, ModelCapture> RefEvent;
typedef Deferred<EventData<float>, ModelCapture> HealthEvent;
typedef Deferred<bool, ModelCapture> ModelTest;

struct RefEventCapture { RefEvent* event; };
typedef Deferred<bool, RefEventCapture> RefEventTest;
typedef Deferred<RefHandle, RefEventCapture> EventHandle;

struct VATSReleasedCapture {
    HUDTargetHealthModel* model;
    RefEvent* vatsEvent;
};
typedef Deferred<bool, VATSReleasedCapture> VATSReleasedTest;

struct AutoAimClearedCapture {
    HUDTargetHealthModel* model;
    RefEventTest* autoAimChanged;
    RefEventTest* autoAimHasHandle;
};
typedef Deferred<bool, AutoAimClearedCapture> AutoAimClearedTest;

struct ClearOldTargetCapture {
    HUDTargetHealthModel* model;
    ModelTest* graceExpired;
    VATSReleasedTest* vatsReleased;
    bool operator()() const;
};

struct EventHandleCapture { EventHandle* handle; };
typedef Deferred<EventSmartPointer, EventHandleCapture> EventRef;
typedef Deferred<NiPointer<TESObjectREFR>, EventHandleCapture> ActivationRef;

struct EventRefCapture {
    RefEvent* event;
    EventRef* ref;
};
typedef Deferred<bool, EventRefCapture> EventRefTest;

struct PickRefCapture { ActivationRef* ref; };
typedef Deferred<Actor*, PickRefCapture> PickActor;

struct PickActorCapture { PickActor* actor; };
typedef Deferred<bool, PickActorCapture> PickActorTest;

struct CommandedActorCapture {};
typedef Deferred<Actor*, CommandedActorCapture> CommandedActor;

struct PickMatchesCommandCapture {
    PickActor* actor;
    CommandedActor* commandedActor;
};
typedef Deferred<bool, PickMatchesCommandCapture> PickMatchesCommandTest;

struct PickCommandAvailabilityCapture {
    PickMatchesCommandTest* matchesCommand;
    PickActorTest* actorIsCommandable;
    PickActorTest* actorCanDoFavor;
};
typedef Deferred<bool, PickCommandAvailabilityCapture> PickCommandAvailabilityTest;

struct PickCommandTargetCapture {
    PickCommandAvailabilityTest* commandAvailable;
    PickActorTest* actorIsOrderTarget;
};
typedef Deferred<bool, PickCommandTargetCapture> PickCommandTargetTest;

struct ActivationPickCapture {
    RefEvent* event;
    ActivationRef* ref;
    PickCommandTargetTest* commandTarget;
};
typedef Deferred<bool, ActivationPickCapture> ActivationPickTest;

enum TargetSource {
    kVATS,
    kAutoAim,
    kActivationPick,
    kNoTarget
};

struct CandidateSourceCapture {
    EventRefTest* validVATS;
    EventRefTest* validAutoAim;
    ActivationPickTest* validActivationPick;
    EventRef* autoAimRef;
    ActivationRef* activationRef;
    TargetSource operator()() const;
};

struct CandidateSourceEvaluator {
    const CandidateSourceCapture* source;
    TargetSource operator()() const { return (*source)(); }
};
typedef Deferred<TargetSource, CandidateSourceEvaluator> CandidateSource;

struct PreferCandidateCapture {
    CandidateSource* candidate;
    HUDTargetHealthModel* model;
    bool operator()() const;
};
typedef Deferred<bool, PreferCandidateCapture> PreferCandidateTest;

struct CandidateHandleCapture {
    CandidateSource* source;
    EventHandle* vats;
    EventHandle* autoAim;
    EventHandle* activation;
};

struct ReplaceTargetCapture {
    PreferCandidateTest* preferCandidate;
    HUDTargetHealthModel* model;
    CandidateHandleCapture* handle;
    bool operator()() const;
};
typedef Deferred<bool, ReplaceTargetCapture> ReplaceTargetTest;

typedef Deferred<NiPointer<TESObjectREFR>, ModelCapture> SelectedRef;
struct SelectedRefCapture {
    SelectedRef* ref;
    Actor* operator()() const;
};
typedef Deferred<Actor*, SelectedRefCapture> SelectedActor;

struct SelectedActorCapture { SelectedActor* actor; };
typedef Deferred<bool, SelectedActorCapture> SelectedActorTest;
typedef Deferred<BSFixedString, SelectedActorCapture> SelectedName;

struct SelectedAngleCapture {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
};
typedef Deferred<int, SelectedAngleCapture> SelectedAngle;
struct AngleCapture { SelectedAngle* angle; };
typedef Deferred<bool, AngleCapture> AngleTest;

struct CrosshairCapture {};
typedef Deferred<RefHandle, CrosshairCapture> CrosshairHandle;
class NiAVObject;
typedef Deferred<NiAVObject*, SelectedActorCapture> SelectedNode;

struct SelectedNodeTestCapture {
    CrosshairHandle* crosshairHandle;
    HUDTargetHealthModel* model;
    SelectedNode* node;
};
typedef Deferred<bool, SelectedNodeTestCapture> SelectedNodeTest;

struct VisibilityTarget {
    HUDTargetHealthModel* model;
    SelectedActor* actor;
    ModelTest* vatsSelected;
    SelectedActorTest* actorIsDead;
};

struct VisibilityPredicates {
    AngleTest* outsideAngle;
    SelectedNodeTest* interactionNode;
    SelectedActorTest* inCombat;
    ActivationPickTest* validActivationPick;
};

struct ShowTargetCapture {
    ShowTargetCapture(const VisibilityTarget& givenTarget, const VisibilityPredicates& givenPredicates)
        : target(givenTarget), predicates(givenPredicates)
    {}

    VisibilityTarget target;
    VisibilityPredicates predicates;

    bool operator()() const;
};
typedef Deferred<bool, ShowTargetCapture> ShowTargetTest;

struct RecomputeHostilityCapture {
    HUDTargetHealthModel* model;
    ReplaceTargetTest* targetChanged;
    PreferCandidateTest* preferCandidate;
    SelectedActorTest* actorIsDead;
};
typedef Deferred<bool, RecomputeHostilityCapture> RecomputeHostilityTest;

struct HostilityCapture {
    ModelTest* vatsSelected;
    SelectedActorTest* hostileToPlayer;
    SelectedActorTest* inCombat;
};
typedef Deferred<bool, HostilityCapture> Hostility;

struct DisplayHostilityCapture {
    RecomputeHostilityTest* recomputeHostility;
    Hostility* hostility;
    HUDTargetHealthModel* model;
    bool operator()() const;
};

struct ActorHealthCapture {
    SelectedActorTest* actorIsDead;
    SelectedActor* actor;
};
typedef Deferred<float, ActorHealthCapture> ActorHealth;
struct ScaledHealthCapture { ActorHealth* health; };
typedef Deferred<float, ScaledHealthCapture> ScaledHealth;

struct HealthEventCapture { HealthEvent* event; };
typedef Deferred<float, HealthEventCapture> ForcedHealth;
typedef Deferred<bool, HealthEventCapture> ForcedHealthPresent;

struct UseForcedHealthCapture {
    ModelTest* vatsSelected;
    ForcedHealthPresent* forcedHealthPresent;
};
typedef Deferred<bool, UseForcedHealthCapture> UseForcedHealthTest;

struct DisplayHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ForcedHealth* forcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ActualHealthCapture {
    UseForcedHealthTest* useForcedHealth;
    ScaledHealth* scaledHealth;
    float operator()() const;
};

struct ClearGraceCapture {
    ShowTargetTest* showTarget;
    ModelTest* vatsSelected;
    HUDTargetHealthModel* model;
    EventRefTest* validAutoAim;
    RefEventTest* autoAimChanged;
    bool operator()() const;
};
typedef Deferred<bool, ClearGraceCapture> ClearGraceTest;

struct RestartGraceCapture {
    ClearGraceTest* clearGrace;
    PreferCandidateTest* preferCandidate;
    AutoAimClearedTest* autoAimCleared;
    bool operator()() const;
};

extern bool HUDTargetHealthModel_lambda_165293f3_operator_call(const ClearOldTargetCapture*);
extern TargetSource HUDTargetHealthModel_lambda_80ecd673_operator_call(const CandidateSourceCapture*);
extern bool HUDTargetHealthModel_lambda_fc4892b8_operator_call(const ReplaceTargetCapture*);
extern bool HUDTargetHealthModel_lambda_52100ce3_operator_call(const RestartGraceCapture*);
extern bool HUDTargetHealthModel_lambda_ede42fd1_operator_call(const ClearGraceCapture*);
extern bool HUDTargetHealthModel_lambda_5dbb9043_operator_call(const ShowTargetCapture*);
extern const BSFixedString& BSTCachedCalculation_lambda_db3130bb_operator_call(SelectedName*);
extern float HUDTargetHealthModel_lambda_d21961f4_operator_call(const DisplayHealthCapture*);
extern float HUDTargetHealthModel_lambda_3d413924_operator_call(const ActualHealthCapture*);
extern bool HUDTargetHealthModel_lambda_f736af1e_operator_call(const DisplayHostilityCapture*);
extern const NiPointer<TESObjectREFR>& BSTCachedCalculation_lambda_bf069a7c_operator_call(SelectedRef*);
extern Actor* GetAsActor_TESForm(TESObjectREFR*);
extern bool HUDTargetHealthModel_lambda_c802a36f_operator_call(const SelectedActorCapture*);
extern uint64_t appTimer_uiLastTime;
extern SettingT<GameSettingCollection> iEnemyHealthDisplayTime;

inline bool ClearOldTargetCapture::operator()() const { return HUDTargetHealthModel_lambda_165293f3_operator_call(this); }
inline TargetSource CandidateSourceCapture::operator()() const { return HUDTargetHealthModel_lambda_80ecd673_operator_call(this); }
inline bool ReplaceTargetCapture::operator()() const { return HUDTargetHealthModel_lambda_fc4892b8_operator_call(this); }
inline Actor* SelectedRefCapture::operator()() const { return GetAsActor_TESForm(BSTCachedCalculation_lambda_bf069a7c_operator_call(ref).pointer); }
inline bool ShowTargetCapture::operator()() const { return HUDTargetHealthModel_lambda_5dbb9043_operator_call(this); }
inline bool DisplayHostilityCapture::operator()() const { return HUDTargetHealthModel_lambda_f736af1e_operator_call(this); }
inline float DisplayHealthCapture::operator()() const { return HUDTargetHealthModel_lambda_d21961f4_operator_call(this); }
inline float ActualHealthCapture::operator()() const { return HUDTargetHealthModel_lambda_3d413924_operator_call(this); }
inline bool ClearGraceCapture::operator()() const { return HUDTargetHealthModel_lambda_ede42fd1_operator_call(this); }
inline bool RestartGraceCapture::operator()() const { return HUDTargetHealthModel_lambda_52100ce3_operator_call(this); }

class HUDTargetHealthModel {
public:
    void UpdateHUDModel();

private:
    friend struct PreferCandidateCapture;
    unsigned char targetEventSinks[0x80];
    uint64_t graceStart;
    uint64_t graceEnd;
    bool graceActive;
    unsigned char gracePadding[7];
    DeferredValue<RefHandle> target;
    TargetSource targetSource;
    BSTValueEventSource<HUDEnemyHealthDisplayEvent> displayEvent;
};

inline bool PreferCandidateCapture::operator()() const { return candidate->Get() <= model->targetSource; }

#define DEFER(Type, name, ...) const Type::Capture name##Capture = { __VA_ARGS__ }; Type name(name##Capture)

// src: PC_PDB_2019 0x140ad9b30
void HUDTargetHealthModel::UpdateHUDModel()
{
    DEFER(ModelTest, graceExpired, this);
    DEFER(RefEvent, vatsEvent, this);
    DEFER(VATSReleasedTest, vatsReleased, this, &vatsEvent);
    DEFER(RefEvent, autoAimEvent, this);
    DEFER(RefEventTest, autoAimChanged, &autoAimEvent);
    DEFER(RefEventTest, autoAimHasHandle, &autoAimEvent);
    DEFER(AutoAimClearedTest, autoAimCleared, this, &autoAimChanged, &autoAimHasHandle);
    DEFER(OldTargetQuery, clearOldTarget, this, &graceExpired, &vatsReleased);
    if (clearOldTarget.evaluate()) {
        target.Clear();
        targetSource = kNoTarget;
        graceActive = false;
    }

    DEFER(RefEvent, activationEvent, this);
    DEFER(EventHandle, vatsHandle, &vatsEvent);
    DEFER(EventHandle, autoAimHandle, &autoAimEvent);
    DEFER(EventHandle, activationHandle, &activationEvent);
    DEFER(EventRef, vatsRef, &vatsHandle);
    DEFER(EventRef, autoAimRef, &autoAimHandle);
    DEFER(ActivationRef, activationRef, &activationHandle);
    DEFER(EventRefTest, validVATS, &vatsEvent, &vatsRef);
    DEFER(EventRefTest, validAutoAim, &autoAimEvent, &autoAimRef);
    DEFER(PickActor, activationActor, &activationRef);
    DEFER(PickActorTest, activationIsCommandable, &activationActor);
    DEFER(CommandedActor, commandedActor);
    DEFER(PickMatchesCommandTest, activationMatchesCommand, &activationActor, &commandedActor);
    DEFER(PickActorTest, activationCanDoFavor, &activationActor);
    DEFER(PickActorTest, activationIsOrderTarget, &activationActor);
    DEFER(PickCommandAvailabilityTest, commandAvailable, &activationMatchesCommand, &activationIsCommandable,
          &activationCanDoFavor);
    DEFER(PickCommandTargetTest, commandTarget, &commandAvailable, &activationIsOrderTarget);
    DEFER(ActivationPickTest, validActivationPick, &activationEvent, &activationRef, &commandTarget);

    const CandidateSourceCapture resolveCandidate = {
        &validVATS, &validAutoAim, &validActivationPick, &autoAimRef, &activationRef
    };
    DEFER(CandidateSource, candidate, &resolveCandidate);
    DEFER(PreferCandidateTest, preferCandidate, &candidate, this);
    CandidateHandleCapture candidateHandle = { &candidate, &vatsHandle, &autoAimHandle, &activationHandle };
    if (preferCandidate.Get()) {
        targetSource = candidate.Get();
    }

    DEFER(ReplaceTargetTest, targetChanged, &preferCandidate, this, &candidateHandle);
    targetChanged.Get();

    DEFER(SelectedRef, selectedRef, this);
    DEFER(SelectedActor, selectedActor, &selectedRef);
    DEFER(SelectedActorTest, inCombat, &selectedActor);
    DEFER(SelectedActorTest, hostileToPlayer, &selectedActor);
    DEFER(SelectedActorTest, actorIsDead, &selectedActor);
    DEFER(SelectedAngle, selectedAngle, this, &selectedActor);
    DEFER(AngleTest, outsideAngle, &selectedAngle);
    DEFER(CrosshairHandle, crosshairHandle);
    DEFER(SelectedNode, selectedNode, &selectedActor);
    DEFER(SelectedNodeTest, interactionNode, &crosshairHandle, this, &selectedNode);
    DEFER(ModelTest, vatsSelected, this);
    const VisibilityTarget visibilityTarget = { this, &selectedActor, &vatsSelected, &actorIsDead };
    const VisibilityPredicates visibilityPredicates = { &outsideAngle, &interactionNode, &inCombat, &validActivationPick };
    ShowTargetTest showTarget(visibilityTarget, visibilityPredicates);
    DEFER(SelectedName, selectedName, &selectedActor);
    DEFER(RecomputeHostilityTest, recomputeHostility, this, &targetChanged, &preferCandidate, &actorIsDead);
    DEFER(Hostility, hostility, &vatsSelected, &hostileToPlayer, &inCombat);
    typedef OneShotQuery<bool, DisplayHostilityCapture> HostilityQuery;
    DEFER(HostilityQuery, displayHostility, &recomputeHostility, &hostility, this);
    DEFER(ActorHealth, actorHealth, &actorIsDead, &selectedActor);
    DEFER(ScaledHealth, scaledHealth, &actorHealth);
    DEFER(HealthEvent, forcedHealthEvent, this);
    DEFER(ForcedHealth, forcedHealth, &forcedHealthEvent);
    DEFER(ForcedHealthPresent, forcedHealthPresent, &forcedHealthEvent);
    DEFER(UseForcedHealthTest, useForcedHealth, &vatsSelected, &forcedHealthPresent);
    typedef OneShotQuery<float, DisplayHealthCapture> DisplayHealthQuery;
    typedef OneShotQuery<float, ActualHealthCapture> ActualHealthQuery;
    DEFER(DisplayHealthQuery, displayHealth, &useForcedHealth, &forcedHealth, &scaledHealth);
    DEFER(ActualHealthQuery, actualHealth, &useForcedHealth, &scaledHealth);

    DEFER(ClearGraceTest, clearGrace, &showTarget, &vatsSelected, this, &validAutoAim, &autoAimChanged);
    typedef OneShotQuery<bool, RestartGraceCapture> RestartGraceQuery;
    DEFER(RestartGraceQuery, restartGrace, &clearGrace, &preferCandidate, &autoAimCleared);
    if (restartGrace.evaluate()) {
        const uint64_t start = appTimer_uiLastTime;
        const uint32_t duration = static_cast<uint32_t>(iEnemyHealthDisplayTime.uValue.i);
        graceStart = start;
        graceEnd = appTimer_uiLastTime + duration;
        graceActive = true;
    } else if (graceActive && clearGrace.Get()) {
        graceActive = false;
    }

    typedef OneShotQuery<bool, SelectedActorCapture> HighLevelQuery;
    DEFER(HighLevelQuery, highLevel, &selectedActor);
    if (showTarget.Get()) {
        HUDEnemyHealthDisplayData data;
        data.name = BSTCachedCalculation_lambda_db3130bb_operator_call(&selectedName);
        data.healthPercent = displayHealth.evaluate();
        data.actualHealthPercent = actualHealth.evaluate();
        data.hostile = displayHostility.evaluate();
        data.legendary = ActorUtils::IsLegendaryNPC(*selectedActor.Get());
        data.highLevel = HUDTargetHealthModel_lambda_c802a36f_operator_call(&highLevel.evaluate);
        displayEvent.SetValueIfDifferent(data);
    } else {
        target.Clear();
        targetSource = kNoTarget;
        displayEvent.ClearValueIfHasValue();
    }
}

#undef DEFER
}   // namespace ns_HUDTargetHealthModel_UpdateHUDModel
#pragma pop_macro("DEFER")

// @f4 0x140adac60
namespace ns_HUDTargetHealthModel_lambda_ba986178_operator_call {
template <uint32_t A, uint32_t B> class BSUntypedPointerHandle
{
public:
    uint32_t m_uiHandleValue;
};

template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle
{
public:
    H m_Handle;
};

template <class T> class NiPointer
{
public:
    NiPointer(T* p = 0) : m_pObject(p) { if (m_pObject) m_pObject->IncRefCount(); }
    NiPointer(const NiPointer& sp) : m_pObject(sp.m_pObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer() { if (m_pObject) m_pObject->DecRefCount(); }
    T* m_pObject;
};

class HandleManager;

template <class T, class M> class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;

template <class T> class BSTOptional
{
public:
    bool HasValue() const { return bHasValue; }
    T& GetValue() { return Value; }
    BSTOptional& operator=(const T& arValue)
    {
        if (bHasValue)
            Value = arValue;
        else
        {
            new (&Value) T(arValue);
            bHasValue = true;
        }
        return *this;
    }

    T Value;
    bool bHasValue;
};

// BSTCachedCalculation<<lambda_c5b5acc74751226b440a3634d1a93d8b> > (lambda type, not bindable)
class CachedTarget
{
public:
    const ObjectRefHandle& BSTCachedCalculation_lambda_c5b5acc7_operator_call();
};

// the cached calculation's lambda: captures the other cached calculation by reference
struct HandleCalc
{
    CachedTarget& rTarget;
    ObjectRefHandle operator()() const { return rTarget.BSTCachedCalculation_lambda_c5b5acc7_operator_call(); }
};

template <class F> class BSTCachedCalculation
{
public:
    ObjectRefHandle& operator()()
    {
        if (!cachedValue.HasValue())
            cachedValue = calculate();
        return cachedValue.GetValue();
    }

    BSTOptional<ObjectRefHandle> cachedValue;
    F calculate;
};

struct Closure
{
    NiPointer<TESObjectREFR> HUDTargetHealthModel_lambda_ba986178_operator_call() const;
    BSTCachedCalculation<HandleCalc>& rCachedHandle;
};

// <lambda_ba98617837fa1a780a8bad2ae1e3d4b8>::operator() (HUDTargetHealthModel.cpp; lambda closure stand-in)
NiPointer<TESObjectREFR> Closure::HUDTargetHealthModel_lambda_ba986178_operator_call() const
{
    ObjectRefHandle& hRef = rCachedHandle();
    NiPointer<TESObjectREFR> spRef;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hRef, spRef);
    return spRef;
}
}   // namespace ns_HUDTargetHealthModel_lambda_ba986178_operator_call

// @f4 0x140ade770
namespace ns_BSTCachedCalculation_lambda_ab606b13_operator_call {
// src: PC_PDB_2019 0x140ade770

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
    uint64_t m_unk00;
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad11[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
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
}   // namespace ns_BSTCachedCalculation_lambda_ab606b13_operator_call

// @f4 0x140ade860
namespace ns_BSTCachedCalculation_lambda_b43d9181_operator_call {
// src: PC_PDB_2019 0x140ade860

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
    char m_unk00[0x28];
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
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
}   // namespace ns_BSTCachedCalculation_lambda_b43d9181_operator_call

// @f4 0x140aded30
namespace ns_BSTCachedCalculation_lambda_c5b5acc7_operator_call {
// src: PC_PDB_2019 0x140aded30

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
    char m_unk00[0x48];
    BSTOptional<uint32_t> m_opt;
    bool m_dirty;
    char m_pad[3];
    BSSpinLock m_lock;

    EventData ReadAndClear() {
        BSAutoLock<BSSpinLock> guard(m_lock);
        EventData out(m_opt);
        out.m_dirty = m_dirty;
        m_dirty = false;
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
}   // namespace ns_BSTCachedCalculation_lambda_c5b5acc7_operator_call

// @f4 0x140adeec0
namespace ns_BSTCachedCalculation_lambda_d2ce6ae4_operator_call {
// src: PC_PDB_2019 0x140adeec0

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
    EventData(const BSTOptional<float>& opt)
        : m_opt(opt) {}

    BSTOptional<float> m_opt;
    bool m_dirty;
};

struct EventSource {
    char m_unk00[0x68];
    BSTOptional<float> m_opt;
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
}   // namespace ns_BSTCachedCalculation_lambda_d2ce6ae4_operator_call

// @f4 0x142a81c20
namespace ns_init_iEnemyHealthDisplayAngle {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace ns_init_iEnemyHealthDisplayAngle

// @f4 0x142a81c80
namespace ns_init_iEnemyHealthDisplayTime {
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
}   // namespace ns_init_iEnemyHealthDisplayTime

// @f4 0x142bcb3c0
namespace ns_atexit_iEnemyHealthDisplayAngle {
// src: PC_PDB_2019 0x142a81c20: iEnemyHealthDisplayAngle. One definition, two functions: its dynamic initializer 0x142a81c20 and its atexit
// destructor 0x142bcb3c0.
SettingT<GameSettingCollection> iEnemyHealthDisplayAngle("iEnemyHealthDisplayAngle:Interface", 90);
}   // namespace ns_atexit_iEnemyHealthDisplayAngle

// @f4 0x142bcb400
namespace ns_atexit_iEnemyHealthDisplayTime {
// src: PC_PDB_2019 0x142a81c80: iEnemyHealthDisplayTime. One definition, two functions: its dynamic initializer 0x142a81c80 and its atexit
// destructor 0x142bcb400.
SettingT<GameSettingCollection> iEnemyHealthDisplayTime("iEnemyHealthDisplayTime:Interface", 2000);
}   // namespace ns_atexit_iEnemyHealthDisplayTime
