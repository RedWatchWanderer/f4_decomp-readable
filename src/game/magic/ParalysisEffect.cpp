// Functions of game/magic/ParalysisEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include <typeinfo>

// @f4 0x140c78f40
namespace ns_ParalysisEffect_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_3917b636_operator_call

// @f4 0x140c78f90
namespace ns_ParalysisEffect_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ParalysisEffect_lambda_4b841932_operator_call

// @f4 0x140c78fe0
namespace ns_ParalysisEffect_ctor {
struct DispatchObject { const void* dispatch; };
extern const char ParalysisEffect_vftable[];
void ValueModifierEffect_ctor(DispatchObject* self);

DispatchObject* ParalysisEffect_ctor(DispatchObject* self)
{
    ValueModifierEffect_ctor(self);
    self->dispatch = ParalysisEffect_vftable;
    return self;
}
}   // namespace ns_ParalysisEffect_ctor

// @f4 0x140c79010
namespace ns_ParalysisEffect_Instantiate {
extern "C" {
    extern __declspec(thread) uint32_t etMemContextS;
    extern uint32_t MemoryManager_Instance_uiinitFence;
    extern uint8_t MemoryManager_Instance_cbuffer[];
    extern void* ParalysisEffect_vftable[];
    void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
    void* __fastcall MemoryManager_Allocate(void* mgr, uint64_t size, uint32_t align, bool aligned);
    void* ValueModifierEffect_ctor(void* mem, void* a, void* b, void* c);
}

struct Tls {
    uint32_t prev;
    Tls(uint32_t v) : prev(etMemContextS) { etMemContextS = v; }
    ~Tls() { etMemContextS = prev; }
};

struct Obj {
    void* vtbl;
};

// Allocates and constructs an active effect instance under guarded TLS state.
// src: reasoned name
void* CreateEffect(void* a, void* b, void* c) {
    Tls guard(0x5c);
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Obj* obj = (Obj*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0xa8, 0, false);
    if (obj) {
        ValueModifierEffect_ctor(obj, a, b, c);
        obj->vtbl = ParalysisEffect_vftable;
    } else {
        obj = 0;
    }
    return obj;
}
}   // namespace ns_ParalysisEffect_Instantiate

// @f4 0x140c790d0
namespace ns_ParalysisEffect_Start {
class MagicTarget;
class ProcessLists;

// src: RTTI (.?AVActor@@); slot 192 is a state test, slot 97 takes a value
class ParalysisTargetActor {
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
    virtual void v097(uint32_t value);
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
    virtual bool v192(bool flag);
};

// src: RTTI (.?AVParalysisEffect@@, an ActiveEffect); fields from this function
struct ParalysisEffectView {
    uint8_t unk00[0x58];
    MagicTarget* target;     // 58
};

extern ProcessLists* TaskQueueInterface_pInstance;                                                   // the process lists (modding-community name)
ParalysisTargetActor* MagicTarget_GetTargetAsActor(MagicTarget* target);                            // the target's actor
void ValueModifierEffect_Start(ParalysisEffectView* effect);                                     // the base effect's finish
void TaskQueueInterface_QueueActorKnockParalyze(ProcessLists* lists, ParalysisTargetActor* actor, uint32_t flags);  // updates the actor in the lists

// src: RTTI (slot 22 of ParalysisEffect's vtable); the function's name is not known. Unless the target actor's slot
// 192 (true) holds, runs the base finish, updates the actor in the process lists and calls its slot 97 with 0.
void ParalysisEffect_Start(ParalysisEffectView* effect)
{
    if (effect->target) {
        ParalysisTargetActor* actor = MagicTarget_GetTargetAsActor(effect->target);
        if (actor && !actor->v192(true)) {
            ValueModifierEffect_Start(effect);
            TaskQueueInterface_QueueActorKnockParalyze(TaskQueueInterface_pInstance, actor, 0);
            actor->v097(0);
        }
    }
}
}   // namespace ns_ParalysisEffect_Start

// @f4 0x140c79140
namespace ns_ParalysisEffect_Update {
struct Node;

struct Resolver {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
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
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual void unk2b8();
    virtual void unk2c0();
    virtual void unk2c8();
    virtual void unk2d0();
    virtual void unk2d8();
    virtual void unk2e0();
    virtual void unk2e8();
    virtual void unk2f0();
    virtual void unk2f8();
    virtual void unk300();
    virtual void unk308();
    virtual void unk310();
    virtual void unk318();
    virtual void unk320();
    virtual void unk328();
    virtual void unk330();
    virtual void unk338();
    virtual void unk340();
    virtual void unk348();
    virtual void unk350();
    virtual void unk358();
    virtual void unk360();
    virtual void unk368();
    virtual void unk370();
    virtual void unk378();
    virtual void unk380();
    virtual void unk388();
    virtual void unk390();
    virtual void unk398();
    virtual void unk3a0();
    virtual void unk3a8();
    virtual void unk3b0();
    virtual void unk3b8();
    virtual void unk3c0();
    virtual void unk3c8();
    virtual void unk3d0();
    virtual void unk3d8();
    virtual void unk3e0();
    virtual void unk3e8();
    virtual void unk3f0();
    virtual void unk3f8();
    virtual void unk400();
    virtual void unk408();
    virtual void unk410();
    virtual void unk418();
    virtual void unk420();
    virtual void unk428();
    virtual void unk430();
    virtual void unk438();
    virtual void unk440();
    virtual void unk448();
    virtual void unk450();
    virtual void unk458();
    virtual void unk460();
    virtual void unk468();
    virtual void unk470();
    virtual void unk478();
    virtual void unk480();
    virtual void unk488();
    virtual void unk490();
    virtual void unk498();
    virtual void unk4a0();
    virtual void unk4a8();
    virtual void unk4b0();
    virtual void unk4b8();
    virtual void unk4c0();
    virtual void unk4c8();
    virtual void unk4d0();
    virtual void unk4d8();
    virtual void unk4e0();
    virtual void unk4e8();
    virtual void unk4f0();
    virtual void unk4f8();
    virtual void unk500();
    virtual void unk508();
    virtual void unk510();
    virtual void unk518();
    virtual void unk520();
    virtual void unk528();
    virtual void unk530();
    virtual void unk538();
    virtual void unk540();
    virtual void unk548();
    virtual void unk550();
    virtual void unk558();
    virtual void unk560();
    virtual void unk568();
    virtual void unk570();
    virtual void unk578();
    virtual void unk580();
    virtual void unk588();
    virtual void unk590();
    virtual void unk598();
    virtual void unk5a0();
    virtual void unk5a8();
    virtual void unk5b0();
    virtual void unk5b8();
    virtual void unk5c0();
    virtual void unk5c8();
    virtual void unk5d0();
    virtual void unk5d8();
    virtual void unk5e0();
    virtual void unk5e8();
    virtual void unk5f0();
    virtual bool unk5f8(void *node);
    virtual bool unk600(bool flag);
};

void ValueModifierEffect_Update(Node *node);
Resolver *MagicTarget_GetTargetAsActor(void *context);
void ActiveEffect_Dispel(Node *node, bool flag);

struct Node {
    uint8_t unk00[0x58];
    void *resolverSource;
};

void ParalysisEffect_Update(Node *node)
{
    ValueModifierEffect_Update(node);
    if (node->resolverSource)
    {
        Resolver *resolver = MagicTarget_GetTargetAsActor(node->resolverSource);
        if (resolver && resolver->unk600(true))
        {
            ActiveEffect_Dispel(node, true);
            return;
        }
    }
}
}   // namespace ns_ParalysisEffect_Update

// @f4 0x140c79190
namespace ns_ParalysisEffect_Finish {
struct Process
{
    char pad000[0x328];
    float paralysisTime[2];     // 0x328
};

struct Actor;
struct Target;

Actor* MagicTarget_GetTargetAsActor(Target* target);
Process* Actor_GetCharController(Actor* actor);

// src: RTTI (ParalysisEffect, virtual function slot 23)
class LocalParalysisEffect
{
public:
    void ParalysisEffect_Finish();

    char pad00[0x58];
    Target* target;   // 0x58
};

// The base ActiveEffect implementation of the same slot.
void ValueModifierEffect_Finish(LocalParalysisEffect* effect);

// Clears the target's paralysis timers, then runs the base finish.
void LocalParalysisEffect::ParalysisEffect_Finish()
{
    if (target)
    {
        Actor* actor = MagicTarget_GetTargetAsActor(target);
        if (actor)
        {
            Process* process = Actor_GetCharController(actor);
            if (process)
                process->paralysisTime[0] = process->paralysisTime[1] = 0.0f;
        }
    }
    ValueModifierEffect_Finish(this);
}
}   // namespace ns_ParalysisEffect_Finish

// @f4 0x140c791f0
namespace ns_ParalysisEffect_lambda_7a4f3a0f_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int ParalysisEffect_lambda_7a4f3a0f_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_ParalysisEffect_lambda_7a4f3a0f_operator_call

// @f4 0x140c79220
namespace ns_ParalysisEffect_lambda_555e120d_operator_call {
struct ScrapArray;
struct ScrapRecord;
struct AppendVisitor
{
    ScrapArray* records;
};

uint32_t BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(ScrapArray* records, const ScrapRecord& record);

uint32_t ParalysisEffect_lambda_555e120d_operator_call(const AppendVisitor* visitor, const ScrapRecord& record)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(visitor->records, record);
    return 1;
}
}   // namespace ns_ParalysisEffect_lambda_555e120d_operator_call

// @f4 0x140c79240
namespace ns_CheckTarget {
class Actor;
class MagicTarget {public:Actor* GetTargetAsActor();};
class EffectSetting;class MagicItem;
class ActiveEffectFactory {
public:struct CheckTargetArgs {
 enum FailReason { NONE=0 };
 MagicTarget* pTarget;Actor* pCaster;float fMagnitude;EffectSetting* pEffectSetting;MagicItem* pSpell;bool bDualCast;FailReason eFailReason;
};
};
class ValueModifierEffect {public:static bool CheckTarget(ActiveEffectFactory::CheckTargetArgs&);};
class ActorState {
public:
 void* movementStateVTable;
 unsigned int nMoveMode:14,nFlyState:3,nLifeState:4,nKnockState:4,nMeleeAttackState:3,bTalkingToPlayer:1,bForceRun:1,bForceSneak:1,bHeadTracking:1;
 unsigned int secondaryState;
};
template<class T,class Owner>class NiTFlags {public:T value;bool IsSet(unsigned int bit)const{return (value>>bit)&1;}};
class Actor {
public:
 unsigned char unknown00[296];ActorState state;unsigned char unknown138[408];NiTFlags<unsigned int,Actor> m_uFlags;
 bool IsDeferredKill();bool CanKnockDown(bool);bool ShouldBeRagdolled()const;
};
namespace {
// src: PC_PDB_2019 0x140c79240
bool CheckTarget(ActiveEffectFactory::CheckTargetArgs& arArgs) {
 bool baseValid=ValueModifierEffect::CheckTarget(arArgs);
 if(baseValid) {
 if(arArgs.pTarget) {
  Actor* actor=arArgs.pTarget->GetTargetAsActor();
  if(actor && !actor->IsDeferredKill() && actor->state.nLifeState!=1 && actor->CanKnockDown(false)) {
   if(!actor->ShouldBeRagdolled() || actor->m_uFlags.IsSet(31))return true;
  }
 }
 baseValid=false;
 }
 return baseValid;
}
}
}   // namespace ns_CheckTarget

// @f4 0x140c792e0
namespace ns_ParalysisEffect_lambda_8aefb812_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_8aefb812_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_8aefb812_operator_call

// @f4 0x140c79360
namespace ns_ParalysisEffect_lambda_ba50722b_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_ba50722b_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_ba50722b_operator_call

// @f4 0x140c793e0
namespace ns_ParalysisEffect_lambda_12861291_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool ParalysisEffect_lambda_12861291_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_ParalysisEffect_lambda_12861291_operator_call

// @f4 0x140c79470
namespace ns_ParalysisEffect_lambda_325ba77e_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_325ba77e_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ParalysisEffect_lambda_325ba77e_operator_call

// @f4 0x140c794c0
namespace ns_ParalysisEffect_lambda_325ba77e_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_325ba77e_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ParalysisEffect_lambda_325ba77e_helper_func_cdecl

// @f4 0x140c79540
namespace ns_ParalysisEffect_lambda_38f5016f_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool ParalysisEffect_lambda_38f5016f_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_38f5016f_operator_call

// @f4 0x140c79560
namespace ns_ParalysisEffect_lambda_38f5016f_helper_func_cdecl {
struct EventSource;
struct EventSink;

extern EventSource* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool ParalysisEffect_lambda_38f5016f_helper_func_cdecl(EventSink* sink)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, sink);
    return true;
}
}   // namespace ns_ParalysisEffect_lambda_38f5016f_helper_func_cdecl

// @f4 0x140c79590
namespace ns_ParalysisEffect_lambda_14721343_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_14721343_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_ParalysisEffect_lambda_14721343_operator_call

// @f4 0x140c795e0
namespace ns_ParalysisEffect_lambda_14721343_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool ParalysisEffect_lambda_14721343_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_ParalysisEffect_lambda_14721343_helper_func_cdecl

// @f4 0x140c79680
namespace ns_ParalysisEffect_lambda_f06f2f05_operator_call {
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
int ParalysisEffect_lambda_f06f2f05_operator_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*matcher->target, slot);
    return 1;
}
}   // namespace ns_ParalysisEffect_lambda_f06f2f05_operator_call

// @f4 0x140c796c0
namespace ns_ParalysisEffect_lambda_f3c635ff_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int ParalysisEffect_lambda_f3c635ff_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_ParalysisEffect_lambda_f3c635ff_operator_call

// @f4 0x140c79700
namespace ns_ParalysisEffect_lambda_846d2b4c_operator_call {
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

uint32_t ParalysisEffect_lambda_846d2b4c_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_ParalysisEffect_lambda_846d2b4c_operator_call

// @f4 0x140c79740
namespace ns_ParalysisEffect_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class ParalysisEffect;

void ActiveEffect_dtor(ParalysisEffect* object);  // ParalysisEffect's destructor

// src: RTTI (slot 0 of ParalysisEffect's vtable, .?AVParalysisEffect@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(ParalysisEffect* object, unsigned int flags)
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
}   // namespace ns_ParalysisEffect_scalar_deleting_dtor

// @f4 0x142a977e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect

// @f4 0x142a97810
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ParalysisEffect {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ParalysisEffect()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_ParalysisEffect

// @f4 0x142a97820
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect

// @f4 0x142a97830
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect

// @f4 0x142a97840
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect

// @f4 0x142a97850
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect

// @f4 0x142a97860
namespace ns_init_DEG_15_ParalysisEffect {
extern float DEG_1_ParalysisEffect;
extern float real_41700000;
extern float DEG_15_ParalysisEffect;

void init_DEG_15_ParalysisEffect()
{
	DEG_15_ParalysisEffect = real_41700000 * DEG_1_ParalysisEffect;
}
}   // namespace ns_init_DEG_15_ParalysisEffect

// @f4 0x142a97880
namespace ns_init_DEG_1_ParalysisEffect {
extern float DEG_TO_RAD_ParalysisEffect;
extern float DEG_1_ParalysisEffect;

void init_DEG_1_ParalysisEffect()
{
    DEG_1_ParalysisEffect = DEG_TO_RAD_ParalysisEffect;
}
}   // namespace ns_init_DEG_1_ParalysisEffect

// @f4 0x142a978a0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ParalysisEffect {
extern unsigned char EmptyIdentifierSC_ParalysisEffect[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_ParalysisEffect()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_ParalysisEffect, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_ParalysisEffect

// @f4 0x142a978b0
namespace ns_init_bhkConvert_fBS2HkScaleSC_ParalysisEffect {
extern float fHk2BSScaleSC_ParalysisEffect;
extern float fBS2HkScaleSC_ParalysisEffect;

float init_bhkConvert_fBS2HkScaleSC_ParalysisEffect()
{
    fBS2HkScaleSC_ParalysisEffect = 1.0f / fHk2BSScaleSC_ParalysisEffect;
    return 1.0f / fHk2BSScaleSC_ParalysisEffect;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_ParalysisEffect

// @f4 0x142a978d0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ParalysisEffect {
extern float DEG_15_ParalysisEffect;
extern float fMaxAngleToConsiderForwardC_ParalysisEffect;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_ParalysisEffect()
{
    fMaxAngleToConsiderForwardC_ParalysisEffect = DEG_15_ParalysisEffect;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_ParalysisEffect

// @f4 0x142a978f0
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect {
extern float DEG_15_ParalysisEffect;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect = DEG_15_ParalysisEffect;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_ParalysisEffect

// @f4 0x142a97910
namespace ns_init_Movement_Constants_fSmallAngleS_ParalysisEffect {
extern float DEG_1_ParalysisEffect;
extern float fSmallAngleS_ParalysisEffect;

void init_Movement_Constants_fSmallAngleS_ParalysisEffect()
{
    fSmallAngleS_ParalysisEffect = DEG_1_ParalysisEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_ParalysisEffect

// @f4 0x142a97930
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ParalysisEffect {
extern float DEG_1_ParalysisEffect;
extern float fSmallAngleSpeedS_ParalysisEffect;

void init_Movement_Constants_fSmallAngleSpeedS_ParalysisEffect()
{
    fSmallAngleSpeedS_ParalysisEffect = DEG_1_ParalysisEffect;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_ParalysisEffect

// @f4 0x142a97950
namespace ns_init_paralyzeRegistrar {
extern unsigned char paralyzeRegistrar[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ParalysisEffect_Instantiate();
void CheckTarget();

void init_paralyzeRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(paralyzeRegistrar, 21, ParalysisEffect_Instantiate, 0, CheckTarget);
}
}   // namespace ns_init_paralyzeRegistrar

// @f4 0x142a97980
namespace ns_init_bhkConvert_vBS2HkScaleSC_ParalysisEffect {
extern float fBS2HkScaleSC_ParalysisEffect;
extern float vBS2HkScaleSC_ParalysisEffect;
extern float vBS2HkScaleSC_m128_f32_1_ParalysisEffect;
extern float vBS2HkScaleSC_m128_f32_2_ParalysisEffect;

void init_bhkConvert_vBS2HkScaleSC_ParalysisEffect()
{
	vBS2HkScaleSC_ParalysisEffect = fBS2HkScaleSC_ParalysisEffect;
	vBS2HkScaleSC_m128_f32_1_ParalysisEffect = fBS2HkScaleSC_ParalysisEffect;
	vBS2HkScaleSC_m128_f32_2_ParalysisEffect = fBS2HkScaleSC_ParalysisEffect;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_ParalysisEffect

// @f4 0x142a979b0
namespace ns_init_bhkConvert_vHk2BSScaleSC_ParalysisEffect {
extern float fHk2BSScaleSC_ParalysisEffect;
extern float vHk2BSScaleSC_ParalysisEffect;
extern float vHk2BSScaleSC_m128_f32_1_ParalysisEffect;
extern float vHk2BSScaleSC_m128_f32_2_ParalysisEffect;

void init_bhkConvert_vHk2BSScaleSC_ParalysisEffect()
{
	vHk2BSScaleSC_ParalysisEffect = fHk2BSScaleSC_ParalysisEffect;
	vHk2BSScaleSC_m128_f32_1_ParalysisEffect = fHk2BSScaleSC_ParalysisEffect;
	vHk2BSScaleSC_m128_f32_2_ParalysisEffect = fHk2BSScaleSC_ParalysisEffect;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_ParalysisEffect

// @f4 0x142bd5b10
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_ParalysisEffect

// @f4 0x142bd5b70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_ParalysisEffect

// @f4 0x142bd5b80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_ParalysisEffect

// @f4 0x142bd5b90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_ParalysisEffect

// @f4 0x142bd5ba0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_ParalysisEffect
