// Functions of game/magic/TargetValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "NiRefObject.h"
#include "NiPoint3.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <stddef.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140c87da0
namespace ns_TargetValueModifierEffect_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* TargetValueModifierEffect_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_TargetValueModifierEffect_lambda_3763db3e_ctor

// @f4 0x140c87dc0
namespace ns_TargetValueModifierEffect_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool TargetValueModifierEffect_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::TargetValueModifierEffect_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_TargetValueModifierEffect_lambda_3763db3e_operator_call

// @f4 0x140c87e00
namespace ns_TargetValueModifierEffect_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* TargetValueModifierEffect_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_TargetValueModifierEffect_lambda_3917b636_ctor

// @f4 0x140c87e10
namespace ns_TargetValueModifierEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_3917b636_operator_call

// @f4 0x140c87e60
namespace ns_TargetValueModifierEffect_lambda_4b841932_operator_call {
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
bool TargetValueModifierEffect_lambda_4b841932_operator_call(void* context, Entry** item)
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
}   // namespace ns_TargetValueModifierEffect_lambda_4b841932_operator_call

// @f4 0x140c87eb0
namespace ns_TargetValueModifierEffect_Instantiate {
extern void *AllocateDefaultAlignedBytes(size_t);
extern __declspec(thread) unsigned etMemContextS;
struct Context {
  unsigned previous;
  Context(unsigned id) : previous(etMemContextS) { etMemContextS = id; }
  void restore() { etMemContextS = previous; }
};
struct MagicTarget;
struct MagicItem;
enum Archetype {
  Demoralize = 7,
  TurnUndead = 24,
  Rally = 38,
  Calm = 6,
  Frenzy = 8,
  Banish = 42
};
struct EffectSetting {
  char formAndData[0xd0];
  Archetype archetype;
};
struct EffectItem {
  float magnitude;
  unsigned area, duration;
  EffectSetting *setting;
};
struct DispatchTable;
extern const DispatchTable DemoralizeEffect_vftable;
extern const DispatchTable TurnUndeadEffect_vftable;
extern const DispatchTable RallyEffect_vftable;
extern const DispatchTable CalmEffect_vftable;
extern const DispatchTable FrenzyEffect_vftable;
extern const DispatchTable BanishEffect_vftable;
struct ValueModifierEffect {
  const DispatchTable *dispatch;
  unsigned char activeEffectState[0x90];
  void *actorValue;
  float value;
  static void *operator new(size_t size) {
    return AllocateDefaultAlignedBytes(size);
  }
  ValueModifierEffect(MagicTarget *target, MagicItem *spell, EffectItem *item) {
    ValueModifierEffect_ctor(target, spell, item);
  }
  void ValueModifierEffect_ctor(MagicTarget *, MagicItem *, EffectItem *) throw();
};
struct DemoralizeEffect : ValueModifierEffect {
  DemoralizeEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &DemoralizeEffect_vftable;
  }
};
struct TurnUndeadEffect : ValueModifierEffect {
  TurnUndeadEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &TurnUndeadEffect_vftable;
  }
};
struct RallyEffect : ValueModifierEffect {
  RallyEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &RallyEffect_vftable;
  }
};
struct CalmEffect : ValueModifierEffect {
  CalmEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &CalmEffect_vftable;
  }
};
struct FrenzyEffect : ValueModifierEffect {
  FrenzyEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &FrenzyEffect_vftable;
  }
};
struct BanishEffect : ValueModifierEffect {
  BanishEffect(MagicTarget *target, MagicItem *spell, EffectItem *item)
      : ValueModifierEffect(target, spell, item) {
    dispatch = &BanishEffect_vftable;
  }
};

ValueModifierEffect *TargetValueModifierEffect_Instantiate(MagicTarget *target, MagicItem *spell,
                                   EffectItem *item) {
  Context context(0x5c);
  ValueModifierEffect *result = 0;
  if (item) {
    switch (item->setting->archetype) {
    case Demoralize:
      result = new DemoralizeEffect(target, spell, item);
      break;
    case TurnUndead:
      result = new TurnUndeadEffect(target, spell, item);
      break;
    case Rally:
      result = new RallyEffect(target, spell, item);
      break;
    case Calm:
      result = new CalmEffect(target, spell, item);
      break;
    case Frenzy:
      result = new FrenzyEffect(target, spell, item);
      break;
    case Banish:
      result = new BanishEffect(target, spell, item);
      break;
    }
  }
  context.restore();
  return result;
}
}   // namespace ns_TargetValueModifierEffect_Instantiate

// @f4 0x140c880d0
namespace ns_TargetValueModifierEffect_CheckTarget {
struct Object;
struct Result0;

struct Object
{
	unsigned __int64 u0;
};

struct Result0
{
	char pad00[0x130];
	unsigned int u130;
};

Result0* MagicTarget_GetTargetAsActor(unsigned __int64);
unsigned char ValueModifierEffect_CheckTarget(Object*);
unsigned short Actor_GetLevel(Result0*);
unsigned char ActiveEffectFactory_CheckTargetLevelMagnitude(unsigned int, Object*);

unsigned char TargetValueModifierEffect_CheckTarget(Object* apThis)
{
	unsigned __int64 v0 = apThis->u0;
	if (v0)
	{
	Result0* r0 = MagicTarget_GetTargetAsActor(v0);
	if (r0)
	{
	unsigned char r1 = ValueModifierEffect_CheckTarget(apThis);
	if ((unsigned char)r1)
	{
	if ((r0->u130 & 0x1e0000) != 0x20000)
	{
	unsigned short r2 = Actor_GetLevel(r0);
	unsigned char r3 = ActiveEffectFactory_CheckTargetLevelMagnitude((unsigned short)r2, apThis);
	if ((unsigned char)r3)
	{
	return 1;
	}
	}
	}
	}
	}
	return 0;
}
}   // namespace ns_TargetValueModifierEffect_CheckTarget

// @f4 0x140c88150
namespace ns_TargetValueModifierEffect_GetAllowMultipleCastingSourceStacking {
class TargetValueModifierEffect;

bool TargetValueModifierEffect_GetAllowMultipleCastingSourceStacking(const TargetValueModifierEffect*)
{
    return false;
}
}   // namespace ns_TargetValueModifierEffect_GetAllowMultipleCastingSourceStacking

// @f4 0x140c88160
namespace ns_TargetValueModifierEffect_Start {
class ActorValueInfo
{
public:
    bool IsFlag2() const { return (flags >> 2) & 1; }

    char pad00[0x16c];
    uint32_t flags;                 // 0x16c
};

class ActorValueOwner
{
public:
    virtual void V0();
    virtual float GetValue(const ActorValueInfo* apInfo);   // 0x08
};

class Actor
{
public:
    char pad00[0x58];
    ActorValueOwner avOwner;        // 0x58
};

class MagicTarget
{
public:
    Actor* GetTargetAsActor();
};

class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04();
    virtual void V05(); virtual void V06(); virtual void V07(); virtual void V08();
    virtual void V09(); virtual void V10(); virtual void V11(); virtual void V12();
    virtual void V13(); virtual void V14(); virtual void V15(); virtual void V16();
    virtual void V17(); virtual void V18(); virtual void V19(); virtual void V20();
    virtual void V21();
    virtual void Start();           // slot 22 (+0xb0)
    virtual void V23(); virtual void V24(); virtual void V25(); virtual void V26();
    virtual bool V27();             // 0xd8
    virtual void V28();             // 0xe0
    virtual void V29(); virtual void V30(); virtual void V31(); virtual void V32();
    virtual void V33();
    virtual float V34();            // 0x110

    char pad08[0x50];
    MagicTarget* pTarget;           // 0x58
    char pad60[0x7c - 0x60];
    float f7c;                      // 0x7c
    float f80;                      // 0x80
    char pad84[0x98 - 0x84];
};

class ValueModifierEffect : public ActiveEffect
{
public:
    const ActorValueInfo* pWhichActorValue;     // 0x98
    float fLastAVDelta;                         // 0xa0
};

class TargetValueModifierEffect : public ValueModifierEffect
{
public:
    virtual void Start();
};

// src: PC_PDB_2019 0x140c88160
void TargetValueModifierEffect::Start()
{
    Actor* pActor = pTarget ? pTarget->GetTargetAsActor() : 0;
    const ActorValueInfo* pAV = pWhichActorValue;
    float fDelta = V34() - pActor->avOwner.GetValue(pAV);
    if (V27())
    {
        f80 = fDelta;
        V28();
    }
    else if (!pWhichActorValue->IsFlag2())
    {
        f80 = fDelta / f7c;
    }
}
}   // namespace ns_TargetValueModifierEffect_Start

// @f4 0x140c88220
namespace ns_RallyEffect_GetTargetValue {
extern float real_40800000;

float RallyEffect_GetTargetValue()
{
    return real_40800000;
}
}   // namespace ns_RallyEffect_GetTargetValue

// @f4 0x140c88230
namespace ns_DemoralizeEffect_GetTargetValue {
// No result yet, so the value starts at zero.
float DemoralizeEffect_GetTargetValue()
{
    return 0.0f;
}
}   // namespace ns_DemoralizeEffect_GetTargetValue

// @f4 0x140c88240
namespace ns_TurnUndeadEffect_CheckTarget {
// The object whose state is checked.  src: reasoned name
struct CheckedThing
{
    void* object;  // +0x00
};

extern "C" bool TargetValueModifierEffect_CheckTarget(CheckedThing* self);
extern "C" void* MagicTarget_GetTargetAsActor(void* apObject);
extern "C" bool Actor_IsUndead(void* apObject);

// True when the thing passes its own check and the object it holds passes both
// of its checks.  src: reasoned name
bool CheckedThing_Check(CheckedThing* self)
{
    bool result = TargetValueModifierEffect_CheckTarget(self);
    if (result)
    {
        void* object = MagicTarget_GetTargetAsActor(self->object);
        if (object && Actor_IsUndead(object))
            result = true;
        else
            result = false;
    }
    return result;
}
}   // namespace ns_TurnUndeadEffect_CheckTarget

// @f4 0x140c88290
namespace ns_BanishEffect_Start {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void* Actor_CheckSummonedActor(void* self, uint8_t flag);
extern "C" void TargetValueModifierEffect_Start(void* self);

extern "C" void BanishEffect_Start(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x58);
    void* result;
    if (obj != nullptr) {
        result = MagicTarget_GetTargetAsActor(obj);
    } else {
        result = nullptr;
    }
    void* found = Actor_CheckSummonedActor(result, 1);
    if (found != nullptr) {
        *reinterpret_cast<uint32_t*>(p + 0x80) = 0;
        return;
    }
    TargetValueModifierEffect_Start(self);
}
}   // namespace ns_BanishEffect_Start

// @f4 0x140c882e0
namespace ns_CalmEffect_GetTargetValue {
extern float real_bf800000;

float CalmEffect_GetTargetValue()
{
    return real_bf800000;
}
}   // namespace ns_CalmEffect_GetTargetValue

// @f4 0x140c882f0
namespace ns_CalmEffect_Start {
class MagicTarget;
class CombatManagerLike;

// src: reasoned layout from this function: the object AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2 gives (a kind byte at +0x24; 0x16 is the kind)
struct CalmPackage {
    uint8_t unk00[0x24];
    uint8_t kind;   // 24
};

// src: RTTI (.?AVActor@@); fields from this function; slot 256 is called when +0x328 is set
class CalmTargetActor {
public:
    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
    virtual void v228();
    virtual void v229();
    virtual void v230();
    virtual void v231();
    virtual void v232();
    virtual void v233();
    virtual void v234();
    virtual void v235();
    virtual void v236();
    virtual void v237();
    virtual void v238();
    virtual void v239();
    virtual void v240();
    virtual void v241();
    virtual void v242();
    virtual void v243();
    virtual void v244();
    virtual void v245();
    virtual void v246();
    virtual void v247();
    virtual void v248();
    virtual void v249();
    virtual void v250();
    virtual void v251();
    virtual void v252();
    virtual void v253();
    virtual void v254();
    virtual void v255();
    virtual void v256();

    uint8_t unk008[0x2f8];
    void* unk300;   // 300
    uint8_t unk308[0x20];
    void* unk328;   // 328
};

// src: RTTI (.?AVCalmEffect@@, an ActiveEffect); fields from this function
struct CalmEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;   // 58
};

extern CombatManagerLike* BSTSingletonSDMBase_pinstanceS_CombatManager;                                 // the manager told about the actor
CalmTargetActor* MagicTarget_GetTargetAsActor(MagicTarget* target);                     // the target's actor
void CombatManager_StopCombatWithActor(CombatManagerLike* manager, CalmTargetActor* actor);  // tells the manager about the actor
bool Actor_IsFleeing(CalmTargetActor* actor);                              // a state test
CalmPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(void* value);                                 // the actor's current package
void Actor_EndInterruptPackage(CalmTargetActor* actor, uint32_t value);              // an actor update
void TargetValueModifierEffect_Start(CalmEffectView* effect);                              // the base effect's step

// src: RTTI (slot 22 of CalmEffect's vtable); the function's name is not known. For a target actor with +0x328 set,
// calls its slot 256 and tells BSTSingletonSDMBase_pinstanceS_CombatManager; otherwise, with +0x300 set, the state test passing and a kind-0x16
// package, updates the actor with 0. Then runs the base step.
void CalmEffect_Start(CalmEffectView* effect)
{
    if (effect->target) {
        CalmTargetActor* actor = MagicTarget_GetTargetAsActor(effect->target);
        if (actor) {
            if (actor->unk328) {
                actor->v256();
                CombatManager_StopCombatWithActor(BSTSingletonSDMBase_pinstanceS_CombatManager, actor);
            } else if (actor->unk300 && Actor_IsFleeing(actor)) {
                CalmPackage* package = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(actor->unk300);
                if (package && package->kind == 0x16) {
                    Actor_EndInterruptPackage(actor, 0);
                }
            }
        }
    }
    TargetValueModifierEffect_Start(effect);
}
}   // namespace ns_CalmEffect_Start

// @f4 0x140c883a0
namespace ns_FrenzyEffect_GetTargetValue {
extern float real_40400000;

float FrenzyEffect_GetTargetValue()
{
    return real_40400000;
}
}   // namespace ns_FrenzyEffect_GetTargetValue

// @f4 0x140c883b0
namespace ns_FrenzyEffect_Start {
extern "C" void* MagicTarget_GetTargetAsActor(void* self);
extern "C" void TargetValueModifierEffect_Start(void* self);

struct Cls {
    uint8_t unk00[0x58];
    void* ptr58;
};

extern "C" void FrenzyEffect_Start(Cls* self)
{
    void* p = self->ptr58;
    if (p != nullptr) {
        void* r = MagicTarget_GetTargetAsActor(p);
        if (r != nullptr && *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x328) != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(*)(void*)>(vtbl[0x100])(r);
        }
    }
    TargetValueModifierEffect_Start(self);
}
}   // namespace ns_FrenzyEffect_Start

// @f4 0x140c88400
namespace ns_FrenzyEffect_Finish {
class MagicTarget;
class TESObjectREFR;
class Actor;
class CombatManager;
class ProcessLists;

template <class T, class Handle>
class BSPointerHandle {
public:
    uint32_t handle;
};

template <int Bits1, int Bits2>
class BSUntypedPointerHandle {};

class HandleManager {};

template <class T>
class NiPointer {
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject) {}
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static __declspec(noalias) bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arOut);
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    T& operator[](uint32_t aIndex) { return static_cast<T*>(this->data)[aIndex]; }
    const T& operator[](uint32_t aIndex) const { return static_cast<const T*>(this->data)[aIndex]; }
};

class MagicTarget {
public:
    Actor* GetTargetAsActor();
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void IncRefCount() {
        _InterlockedIncrement(&uiRefCount);
    }
    void DecRefCount() {
        if ((_InterlockedDecrement(&uiRefCount) & 0x3FF) == 0) {
            DeleteThis();
        }
    }

    long uiRefCount;
};

class TESForm {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual void VFunc51();
    virtual void VFunc52();
    virtual void VFunc53();
    virtual void VFunc54();
    virtual void VFunc55();
    virtual void VFunc56();
    virtual void VFunc57();
    virtual void VFunc58();
    virtual void VFunc59();
    virtual void VFunc60();
    virtual void VFunc61();
    virtual void VFunc62();
    virtual void VFunc63();
    virtual void VFunc64();
    virtual void VFunc65();
    virtual void VFunc66();
    virtual void VFunc67();
    virtual void VFunc68();
    virtual void VFunc69();
    virtual void VFunc70();
    virtual void VFunc71();
    virtual void VFunc72();
    virtual void VFunc73();
    virtual void VFunc74();
    virtual void VFunc75();
    virtual void VFunc76();
    virtual void VFunc77();
    virtual void VFunc78();
    virtual void VFunc79();
    virtual void VFunc80();
    virtual void VFunc81();
    virtual void VFunc82();
    virtual void VFunc83();
    virtual void VFunc84();
    virtual void VFunc85();
    virtual void VFunc86();
    virtual void VFunc87();
    virtual void VFunc88();
    virtual void VFunc89();
    virtual void VFunc90();
    virtual void VFunc91();
    virtual void VFunc92();
    virtual void VFunc93();
    virtual void VFunc94();
    virtual void VFunc95();
    virtual void VFunc96();
    virtual void VFunc97();
    virtual void VFunc98();
    virtual void VFunc99();
    virtual void VFunc100();
    virtual void VFunc101();
    virtual void VFunc102();
    virtual void VFunc103();
    virtual void VFunc104();
    virtual void VFunc105();
    virtual void VFunc106();
    virtual void VFunc107();
    virtual void VFunc108();
    virtual void VFunc109();
    virtual void VFunc110();
    virtual void VFunc111();
    virtual void VFunc112();
    virtual void VFunc113();
    virtual void VFunc114();
    virtual void VFunc115();
    virtual void VFunc116();
    virtual void VFunc117();
    virtual void VFunc118();
    virtual void VFunc119();
    virtual void VFunc120();
    virtual void VFunc121();
    virtual void VFunc122();
    virtual void VFunc123();
    virtual void VFunc124();
    virtual void VFunc125();
    virtual void VFunc126();
    virtual void VFunc127();
    virtual void VFunc128();
    virtual void VFunc129();
    virtual void VFunc130();
    virtual void VFunc131();
    virtual void VFunc132();
    virtual void VFunc133();
    virtual void VFunc134();
    virtual void VFunc135();
    virtual void VFunc136();
    virtual void VFunc137();
    virtual void VFunc138();
    virtual void VFunc139();
    virtual void VFunc140();
    virtual void VFunc141();
    virtual void VFunc142();
    virtual void VFunc143();
    virtual void VFunc144();
    virtual void VFunc145();
    virtual void VFunc146();
    virtual void VFunc147();
    virtual void VFunc148();
    virtual void VFunc149();
    virtual void VFunc150();
    virtual void VFunc151();
    virtual void VFunc152();
    virtual void VFunc153();
    virtual void VFunc154();
    virtual void VFunc155();
    virtual void VFunc156();
    virtual void VFunc157();
    virtual void VFunc158();
    virtual void VFunc159();
    virtual void VFunc160();
    virtual void VFunc161();
    virtual void VFunc162();
    virtual void VFunc163();
    virtual void VFunc164();
    virtual void VFunc165();
    virtual void VFunc166();
    virtual void VFunc167();
    virtual void VFunc168();
    virtual void VFunc169();
    virtual void VFunc170();
    virtual void VFunc171();
    virtual void VFunc172();
    virtual void VFunc173();
    virtual void VFunc174();
    virtual void VFunc175();
    virtual void VFunc176();
    virtual void VFunc177();
    virtual void VFunc178();
    virtual void VFunc179();
    virtual void VFunc180();
    virtual void VFunc181();
    virtual void VFunc182();
    virtual void VFunc183();
    virtual void VFunc184();
    virtual void VFunc185();
    virtual void VFunc186();
    virtual void VFunc187();
    virtual void VFunc188();
    virtual void VFunc189();
    virtual void VFunc190();
    virtual void VFunc191();
    virtual void VFunc192();
    virtual void VFunc193();
    virtual void VFunc194();
    virtual void VFunc195();
    virtual void VFunc196();
    virtual void VFunc197();
    virtual void VFunc198();
    virtual void VFunc199();
    virtual void VFunc200();
    virtual void VFunc201();
    virtual void VFunc202();
    virtual void VFunc203();
    virtual void VFunc204();
    virtual void VFunc205();
    virtual void VFunc206();
    virtual void VFunc207();
    virtual void VFunc208();
    virtual void VFunc209();
    virtual void VFunc210();
    virtual void VFunc211();
    virtual void VFunc212();
    virtual void VFunc213();
    virtual void VFunc214();
    virtual void VFunc215();
    virtual void VFunc216();
    virtual void VFunc217();
    virtual void VFunc218();
    virtual void VFunc219();
    virtual void VFunc220();
    virtual void VFunc221();
    virtual void VFunc222();
    virtual void VFunc223();
    virtual void VFunc224();
    virtual void VFunc225();
    virtual void VFunc226();
    virtual void VFunc227();
    virtual void VFunc228();
    virtual void VFunc229();
    virtual void VFunc230();
    virtual void VFunc231();
    virtual void VFunc232();
    virtual void VFunc233();
    virtual void VFunc234();
    virtual void VFunc235();
    virtual void VFunc236();
    virtual void VFunc237();
    virtual void VFunc238();
    virtual void VFunc239();
    virtual void VFunc240();
    virtual void VFunc241();
    virtual void VFunc242();
    virtual void VFunc243();
    virtual void VFunc244();
    virtual void VFunc245();
    virtual void VFunc246();
    virtual void VFunc247();
    virtual void VFunc248();
    virtual void VFunc249();
    virtual void VFunc250();
    virtual void VFunc251();
    virtual void VFunc252();
    virtual void VFunc253();
    virtual void VFunc254();
    virtual void VFunc255();
    virtual void VFunc256();
    uint8_t pad08[0x18];
};

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    uint8_t pad30[0xE0];
};

class Actor : public TESObjectREFR {
public:
    void RemoveFleeTarget(TESObjectREFR* apTarget);

    uint8_t pad110[0x218];
    void* currentProcess;
};

class CombatManager {
public:
    void StopCombatWithActor(Actor* apActor);
};

class ProcessLists {
public:
    uint8_t pad00[0x40];
    BSTArray<BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> highActorHandles;
};

extern CombatManager* BSTSingletonSDMBase_pinstanceS_CombatManager;
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class ActiveEffect {
public:
    virtual ~ActiveEffect();

    uint8_t pad08[0x50];
    MagicTarget* target;
};

class ValueModifierEffect : public ActiveEffect {
protected:
    virtual void Finish();
};

class TargetValueModifierEffect : public ValueModifierEffect {
};

class FrenzyEffect : public TargetValueModifierEffect {
protected:
    virtual void Finish();
};

// src: PC_PDB_2019 0x140c88400
void FrenzyEffect::Finish() {
    if (target) {
        Actor* pkActor = target->GetTargetAsActor();
        if (pkActor && pkActor->currentProcess) {
            pkActor->VFunc256();
            BSTSingletonSDMBase_pinstanceS_CombatManager->StopCombatWithActor(pkActor);

            pkActor->IncRefCount();
            ProcessLists* pkProcessLists = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            for (uint32_t i = 0; i < pkProcessLists->highActorHandles.size; ++i) {
                NiPointer<Actor> spOther;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pkProcessLists->highActorHandles[i], spOther);
                Actor* pkOther = spOther.m_pObject;
                if (pkOther) {
                    if (pkOther != pkActor) {
                        pkOther->RemoveFleeTarget(pkActor);
                    }
                    pkOther->DecRefCount();
                }
            }
            pkActor->DecRefCount();
        }
    }
    ValueModifierEffect::Finish();
}
}   // namespace ns_FrenzyEffect_Finish

// @f4 0x140c88540
namespace ns_TargetValueModifierEffect_lambda_22b7a708_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TargetValueModifierEffect_lambda_22b7a708_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TargetValueModifierEffect_lambda_22b7a708_operator_call

// @f4 0x140c88570
namespace ns_TargetValueModifierEffect_lambda_2c975393_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int TargetValueModifierEffect_lambda_2c975393_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_TargetValueModifierEffect_lambda_2c975393_operator_call

// @f4 0x140c885a0
namespace ns_TargetValueModifierEffect_lambda_ca48269a_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_ca48269a_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_ca48269a_operator_call

// @f4 0x140c88620
namespace ns_TargetValueModifierEffect_lambda_ec8f72de_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_ec8f72de_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_ec8f72de_operator_call

// @f4 0x140c886a0
namespace ns_TargetValueModifierEffect_lambda_241f5de3_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool TargetValueModifierEffect_lambda_241f5de3_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_TargetValueModifierEffect_lambda_241f5de3_operator_call

// @f4 0x140c88730
namespace ns_TargetValueModifierEffect_lambda_0b06d84e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TargetValueModifierEffect_lambda_0b06d84e_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_TargetValueModifierEffect_lambda_0b06d84e_operator_call

// @f4 0x140c88780
namespace ns_TargetValueModifierEffect_lambda_0b06d84e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TargetValueModifierEffect_lambda_0b06d84e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TargetValueModifierEffect_lambda_0b06d84e_helper_func_cdecl

// @f4 0x140c88800
namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool TargetValueModifierEffect_lambda_5a3a93a3_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_operator_call

// @f4 0x140c88820
namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool TargetValueModifierEffect_lambda_5a3a93a3_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}
}   // namespace ns_TargetValueModifierEffect_lambda_5a3a93a3_helper_func_cdecl

// @f4 0x140c88870
namespace ns_TargetValueModifierEffect_lambda_dbb60543_operator_call {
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
bool TargetValueModifierEffect_lambda_dbb60543_operator_call(void* context, Entry** item)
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
}   // namespace ns_TargetValueModifierEffect_lambda_dbb60543_operator_call

// @f4 0x140c888c0
namespace ns_TargetValueModifierEffect_lambda_dbb60543_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool TargetValueModifierEffect_lambda_dbb60543_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_TargetValueModifierEffect_lambda_dbb60543_helper_func_cdecl

// @f4 0x140c88940
namespace ns_TargetValueModifierEffect_lambda_97e3bcfe_operator_call {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int TargetValueModifierEffect_lambda_97e3bcfe_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_TargetValueModifierEffect_lambda_97e3bcfe_operator_call

// @f4 0x140c88980
namespace ns_TargetValueModifierEffect_lambda_db47aaa1_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int TargetValueModifierEffect_lambda_db47aaa1_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_TargetValueModifierEffect_lambda_db47aaa1_operator_call

// @f4 0x140c889c0
namespace ns_TargetValueModifierEffect_lambda_c7fe4241_operator_call {
struct Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector
{
    void* unk00;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* collector, Form** form);

struct Functor
{
    const uint8_t* formType;
    Collector** collector;

    uint32_t operator()(Form** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add((*collector)->unk00, form);
        return 1;
    }
};

uint32_t TargetValueModifierEffect_lambda_c7fe4241_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_TargetValueModifierEffect_lambda_c7fe4241_operator_call

// @f4 0x140c88a80
namespace ns_BanishEffect_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const BanishEffect_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* BanishEffect_ctor();
};
// Base class constructor.
void ValueModifierEffect_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::BanishEffect_ctor()
{
    ValueModifierEffect_ctor(this);
    vftable = BanishEffect_vftable;
    return this;
}
}   // namespace ns_BanishEffect_ctor

// @f4 0x140c88ab0
namespace ns_CalmEffect_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CalmEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* CalmEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = CalmEffect_vftable;
    return self;
}
}   // namespace ns_CalmEffect_ctor

// @f4 0x140c88ae0
namespace ns_DemoralizeEffect_ctor {
struct DispatchObject { const void* dispatch; };
extern const char DemoralizeEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* DemoralizeEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = DemoralizeEffect_vftable;
    return self;
}
}   // namespace ns_DemoralizeEffect_ctor

// @f4 0x140c88b30
namespace ns_FrenzyEffect_ctor {
struct DispatchObject { const void* dispatch; };
extern const char FrenzyEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* FrenzyEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = FrenzyEffect_vftable;
    return self;
}
}   // namespace ns_FrenzyEffect_ctor

// @f4 0x140c88b60
namespace ns_RallyEffect_ctor {
struct DispatchObject { const void* dispatch; };
extern const char RallyEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* RallyEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = RallyEffect_vftable;
    return self;
}
}   // namespace ns_RallyEffect_ctor

// @f4 0x140c88b90
namespace ns_TargetValueModifierEffect_ctor {
struct DispatchObject { const void* dispatch; };
extern const char TargetValueModifierEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* TargetValueModifierEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = TargetValueModifierEffect_vftable;
    return self;
}
}   // namespace ns_TargetValueModifierEffect_ctor

// @f4 0x140c88bc0
namespace ns_TurnUndeadEffect_ctor {
struct DispatchObject { const void* dispatch; };
extern const char TurnUndeadEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* TurnUndeadEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = TurnUndeadEffect_vftable;
    return self;
}
}   // namespace ns_TurnUndeadEffect_ctor

// @f4 0x140c88c90
namespace ns_FinishFrenzyFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct Object3
{
    virtual void unk0();
    virtual void* unk8();
    int m8; // +0x8
};


void* BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(void*, void*);
void* Actor_RemoveFleeTarget(void*, void*);

bool FinishFrenzyFunctor_operator_call(Object* apArg1, void* apArg2)
{
    void* tmp;
    tmp = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(apArg2, &tmp);
    void* value8 = tmp;
    if (tmp != 0)
    {
        Object2* value4 = (Object2*)tmp;
        if ((void*)tmp != (void*)apArg1->m0)
        {
            void* value2 = tmp;
            Actor_RemoveFleeTarget(tmp, apArg1->m0);
            value4 = (Object2*)value2;
        }
        Object3* sub = (Object3*)&value4->m20;
        long result3 = _InterlockedExchangeAdd((long*)&sub->m8, -1);
        if (((result3 - 1) & 0x3ff) == 0)
        {
            sub->unk8();
        }
        value8 = value4;
    }
    return true;
}
}   // namespace ns_FinishFrenzyFunctor_operator_call

// @f4 0x140c88d00
namespace ns_BanishEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class BanishEffect;

void ActiveEffect_dtor(BanishEffect* object);  // BanishEffect's destructor

// src: RTTI (slot 0 of BanishEffect's vtable, .?AVBanishEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BanishEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_BanishEffect_scalar_deleting_dtor

// @f4 0x140c88d60
namespace ns_CalmEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CalmEffect;

void ActiveEffect_dtor(CalmEffect* object);  // CalmEffect's destructor

// src: RTTI (slot 0 of CalmEffect's vtable, .?AVCalmEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CalmEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CalmEffect_scalar_deleting_dtor

// @f4 0x140c88dc0
namespace ns_DemoralizeEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class DemoralizeEffect;

void ActiveEffect_dtor(DemoralizeEffect* object);  // DemoralizeEffect's destructor

// src: RTTI (slot 0 of DemoralizeEffect's vtable, .?AVDemoralizeEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DemoralizeEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_DemoralizeEffect_scalar_deleting_dtor

// @f4 0x140c88e20
namespace ns_FrenzyEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class FrenzyEffect;

void ActiveEffect_dtor(FrenzyEffect* object);  // FrenzyEffect's destructor

// src: RTTI (slot 0 of FrenzyEffect's vtable, .?AVFrenzyEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(FrenzyEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_FrenzyEffect_scalar_deleting_dtor

// @f4 0x140c88e80
namespace ns_RallyEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class RallyEffect;

void ActiveEffect_dtor(RallyEffect* object);  // RallyEffect's destructor

// src: RTTI (slot 0 of RallyEffect's vtable, .?AVRallyEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(RallyEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_RallyEffect_scalar_deleting_dtor

// @f4 0x140c88ee0
namespace ns_TargetValueModifierEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class TargetValueModifierEffect;

void ActiveEffect_dtor(TargetValueModifierEffect* object);  // TargetValueModifierEffect's destructor

// src: RTTI (slot 0 of TargetValueModifierEffect's vtable, .?AVTargetValueModifierEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TargetValueModifierEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TargetValueModifierEffect_scalar_deleting_dtor

// @f4 0x140c88f40
namespace ns_TurnUndeadEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class TurnUndeadEffect;

void ActiveEffect_dtor(TurnUndeadEffect* object);  // TurnUndeadEffect's destructor

// src: RTTI (slot 0 of TurnUndeadEffect's vtable, .?AVTurnUndeadEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TurnUndeadEffect* object, unsigned int flags)
{
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_TurnUndeadEffect_scalar_deleting_dtor

// @f4 0x142a98f10
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect

// @f4 0x142a98f40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TargetValueModifierEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TargetValueModifierEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_TargetValueModifierEffect

// @f4 0x142a98f50
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect

// @f4 0x142a98f60
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect

// @f4 0x142a98f70
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect

// @f4 0x142a98f80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect

// @f4 0x142a98f90
namespace ns_init_DEG_15_TargetValueModifierEffect {
extern float DEG_1_TargetValueModifierEffect;
extern float real_41700000;
extern float DEG_15_TargetValueModifierEffect;

void init_DEG_15_TargetValueModifierEffect()
{
	DEG_15_TargetValueModifierEffect = real_41700000 * DEG_1_TargetValueModifierEffect;
}
}   // namespace ns_init_DEG_15_TargetValueModifierEffect

// @f4 0x142a98fb0
namespace ns_init_DEG_1_TargetValueModifierEffect {
extern float DEG_TO_RAD_TargetValueModifierEffect;
extern float DEG_1_TargetValueModifierEffect;

void init_DEG_1_TargetValueModifierEffect()
{
    DEG_1_TargetValueModifierEffect = DEG_TO_RAD_TargetValueModifierEffect;
}
}   // namespace ns_init_DEG_1_TargetValueModifierEffect

// @f4 0x142a98fd0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TargetValueModifierEffect {
extern unsigned char EmptyIdentifierSC_TargetValueModifierEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_TargetValueModifierEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_TargetValueModifierEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_TargetValueModifierEffect

// @f4 0x142a98fe0
namespace ns_init_banishRegistrar {
extern unsigned char banishRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_banishRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(banishRegistrar, 42, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_banishRegistrar

// @f4 0x142a99010
namespace ns_init_calmRegistrar {
typedef void (*EffectFn)();

extern "C" {
    void* ActiveEffectFactory_AutoAERegistrar_ctor(void* registrar, int effectId, EffectFn instantiate, void* unused, EffectFn checkTarget);
    void TargetValueModifierEffect_Instantiate();
    void TargetValueModifierEffect_CheckTarget();
}
extern unsigned char calmRegistrar[];

// Dynamic initializer for the calm active-effect registrar. // src: PDB 1.10.155
void* init_calmRegistrar()
{
    return ActiveEffectFactory_AutoAERegistrar_ctor(calmRegistrar, 6, TargetValueModifierEffect_Instantiate, nullptr, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_calmRegistrar

// @f4 0x142a99040
namespace ns_init_demoralizeRegistrar {
extern unsigned char demoralizeRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_demoralizeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(demoralizeRegistrar, 7, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_demoralizeRegistrar

// @f4 0x142a99070
namespace ns_init_bhkConvert_fBS2HkScaleSC_TargetValueModifierEffect {
extern float fHk2BSScaleSC_TargetValueModifierEffect;
extern float fBS2HkScaleSC_TargetValueModifierEffect;

float init_bhkConvert_fBS2HkScaleSC_TargetValueModifierEffect()
{
    fBS2HkScaleSC_TargetValueModifierEffect = 1.0f / fHk2BSScaleSC_TargetValueModifierEffect;
    return 1.0f / fHk2BSScaleSC_TargetValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_TargetValueModifierEffect

// @f4 0x142a99090
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TargetValueModifierEffect {
extern float DEG_15_TargetValueModifierEffect;
extern float fMaxAngleToConsiderForwardC_TargetValueModifierEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_TargetValueModifierEffect()
{
    fMaxAngleToConsiderForwardC_TargetValueModifierEffect = DEG_15_TargetValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_TargetValueModifierEffect

// @f4 0x142a990b0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect {
extern float DEG_15_TargetValueModifierEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect = DEG_15_TargetValueModifierEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_TargetValueModifierEffect

// @f4 0x142a990d0
namespace ns_init_Movement_Constants_fSmallAngleS_TargetValueModifierEffect {
extern float DEG_1_TargetValueModifierEffect;
extern float fSmallAngleS_TargetValueModifierEffect;

void init_Movement_Constants_fSmallAngleS_TargetValueModifierEffect()
{
    fSmallAngleS_TargetValueModifierEffect = DEG_1_TargetValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_TargetValueModifierEffect

// @f4 0x142a990f0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TargetValueModifierEffect {
extern float DEG_1_TargetValueModifierEffect;
extern float fSmallAngleSpeedS_TargetValueModifierEffect;

void init_Movement_Constants_fSmallAngleSpeedS_TargetValueModifierEffect()
{
    fSmallAngleSpeedS_TargetValueModifierEffect = DEG_1_TargetValueModifierEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_TargetValueModifierEffect

// @f4 0x142a99110
namespace ns_init_frenzyRegistrar {
extern unsigned char frenzyRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_frenzyRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(frenzyRegistrar, 8, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_frenzyRegistrar

// @f4 0x142a99140
namespace ns_init_rallyRegistrar {
extern unsigned char rallyRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TargetValueModifierEffect_CheckTarget();

void init_rallyRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(rallyRegistrar, 38, TargetValueModifierEffect_Instantiate, 0, TargetValueModifierEffect_CheckTarget);
}
}   // namespace ns_init_rallyRegistrar

// @f4 0x142a99170
namespace ns_init_turnUndeadRegistrar {
extern unsigned char turnUndeadRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void TargetValueModifierEffect_Instantiate();
void TurnUndeadEffect_CheckTarget();

void init_turnUndeadRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(turnUndeadRegistrar, 24, TargetValueModifierEffect_Instantiate, 0, TurnUndeadEffect_CheckTarget);
}
}   // namespace ns_init_turnUndeadRegistrar

// @f4 0x142a991a0
namespace ns_init_bhkConvert_vBS2HkScaleSC_TargetValueModifierEffect {
extern float fBS2HkScaleSC_TargetValueModifierEffect;
extern float vBS2HkScaleSC_TargetValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_1_TargetValueModifierEffect;
extern float vBS2HkScaleSC_m128_f32_2_TargetValueModifierEffect;

void init_bhkConvert_vBS2HkScaleSC_TargetValueModifierEffect()
{
	vBS2HkScaleSC_TargetValueModifierEffect = fBS2HkScaleSC_TargetValueModifierEffect;
	vBS2HkScaleSC_m128_f32_1_TargetValueModifierEffect = fBS2HkScaleSC_TargetValueModifierEffect;
	vBS2HkScaleSC_m128_f32_2_TargetValueModifierEffect = fBS2HkScaleSC_TargetValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_TargetValueModifierEffect

// @f4 0x142a991d0
namespace ns_init_bhkConvert_vHk2BSScaleSC_TargetValueModifierEffect {
extern float fHk2BSScaleSC_TargetValueModifierEffect;
extern float vHk2BSScaleSC_TargetValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_1_TargetValueModifierEffect;
extern float vHk2BSScaleSC_m128_f32_2_TargetValueModifierEffect;

void init_bhkConvert_vHk2BSScaleSC_TargetValueModifierEffect()
{
	vHk2BSScaleSC_TargetValueModifierEffect = fHk2BSScaleSC_TargetValueModifierEffect;
	vHk2BSScaleSC_m128_f32_1_TargetValueModifierEffect = fHk2BSScaleSC_TargetValueModifierEffect;
	vHk2BSScaleSC_m128_f32_2_TargetValueModifierEffect = fHk2BSScaleSC_TargetValueModifierEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_TargetValueModifierEffect

// @f4 0x142bd6330
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_TargetValueModifierEffect

// @f4 0x142bd6390
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_TargetValueModifierEffect

// @f4 0x142bd63a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_TargetValueModifierEffect

// @f4 0x142bd63b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_TargetValueModifierEffect

// @f4 0x142bd63c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_TargetValueModifierEffect
