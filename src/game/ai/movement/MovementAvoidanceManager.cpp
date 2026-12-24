// Functions of game/ai/movement/MovementAvoidanceManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <intrin.h>
#include <emmintrin.h>
#include <new>
#include <stdint.h>
#include "BSScrapArray.h"
#include "Actor.h"

// @f4 0x140f24c70
namespace ns_lambda_3917b636_operator_call_MovementAvoidanceManager {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_MovementAvoidanceManager(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_MovementAvoidanceManager

// @f4 0x140f24cc0
namespace ns_lambda_4b841932_operator_call_MovementAvoidanceManager {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_MovementAvoidanceManager(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_MovementAvoidanceManager

// @f4 0x140f24d10
namespace ns_MovementAvoidanceManager_ctor {
class IMovementAvoidanceManager;
class MovementAvoidanceManager;

extern IMovementAvoidanceManager* BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;    // IMovementAvoidanceManager* pInstanceS
extern MovementAvoidanceManager* BSTSingletonSDMBase_pinstanceS_265;     // MovementAvoidanceManager* pinstanceS

template <class T>
class BSTSingletonSDM
{
public:
    BSTSingletonSDM() throw();
};

struct AvoidanceLock : BSSpinLock
{
    AvoidanceLock() throw() { owningThread = 0; lockCount = 0; }
};

class BSTArrayHeapAllocator_ctor_ : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_ctor_() throw();
};

struct BSTArrayBase_ctor_ : public BSTArrayBase
{
    BSTArrayBase_ctor_() throw();
};

class IMovementAvoidanceManager : public BSTSingletonSDM<IMovementAvoidanceManager>
{
public:
    IMovementAvoidanceManager() throw() {}
    virtual ~IMovementAvoidanceManager();
};

class MovementAvoidanceManager : public IMovementAvoidanceManager, public BSTSingletonSDM<MovementAvoidanceManager>
{
public:
    MovementAvoidanceManager();
    virtual ~MovementAvoidanceManager();

    struct AvoidanceData { char pad[0x10]; };
    struct Actors : public BSTArrayHeapAllocator_ctor_, public BSTArrayBase_ctor_
    {
        Actors() throw() {}
    };

    AvoidanceLock Lock;   // 0x0c
    Actors HighActors;      // 0x18
};

template <>
inline BSTSingletonSDM<IMovementAvoidanceManager>::BSTSingletonSDM() throw()
{
    BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS = static_cast<IMovementAvoidanceManager*>(this);
}

template <>
inline BSTSingletonSDM<MovementAvoidanceManager>::BSTSingletonSDM() throw()
{
    BSTSingletonSDMBase_pinstanceS_265 = static_cast<MovementAvoidanceManager*>(this);
}

// src: PC_PDB_2019 0x140f24d10
MovementAvoidanceManager::MovementAvoidanceManager()
{
}
}   // namespace ns_MovementAvoidanceManager_ctor

// @f4 0x140f24da0
namespace ns_MovementAvoidanceManager_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_265;
extern void* BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;

class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class Array : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    ~Array() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager() throw()
    {
        BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS = 0;
    }
};

class MovementAvoidanceBase : public IMovementAvoidanceManager
{
public:
    virtual ~MovementAvoidanceBase() throw()
    {
        BSTSingletonSDMBase_pinstanceS_265 = 0;
    }
};

class MovementAvoidanceManager : public MovementAvoidanceBase
{
public:
    virtual ~MovementAvoidanceManager() throw();

    char pad08[0x10];
    Array items;      // 0x18
};

MovementAvoidanceManager::~MovementAvoidanceManager() throw()
{
}
}   // namespace ns_MovementAvoidanceManager_dtor

// @f4 0x140f24e20
namespace ns_MovementAvoidanceManager_Update {
extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_15[];
extern unsigned char hPlayer_2[];
void BSSpinLock_Lock(__int64, int);
void BSTArray_CopyTo_MovementAvoidanceManager(__int64, __int64);
unsigned char CollectHighActorsAvoidanceData_operator_call(__int64, __int64);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_InitialReserve(__int64, __int64, int, int);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);

void MovementAvoidanceManager_Update(__int64 a0)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1005;
    __int64 v1006;
    __int64 v1007;
    unsigned int v1008;
    __int64 v1009;
    __int64 v1023;
    unsigned int v1024;
    unsigned int v1025;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1042;
    __int64 v1043;
    unsigned int v1044;
    __int64 v_lh2;
    unsigned char v1045;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    unsigned int v1049;
    int v_lh0;
    __int64 v1050;
    unsigned int v1063;
    __int64 v1064;
    __int64 v1065;
    int v_lh1;
    __int64 v1079;
    __int64 v1080;
    unsigned int v1081;
    __int64 v1095;
    __int64 v1096;
    unsigned int v1110;
    unsigned int v1111;
    __int64 v1112;
    __int64 v1126;
    __int64 t19;
    int v_w_rax;
    __int64 t23;
    int t25;
    v1005 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_15));
    v1006 = (unsigned int)((unsigned int)0);
    v1007 = (__int64)((__int64)(a0));
    v1008 = (unsigned int)(*(int*)((char*)(v1005) + 32));
    v1009 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1006);
    *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1006);
    *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1006));
    BSTArrayBase_ctor((__int64)(v1009));
    v1023 = (__int64)((__int64)BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable);
    v1024 = (unsigned int)(v1008 + (unsigned int)1);
    v1025 = (unsigned int)((unsigned int)(v1006) + (unsigned int)44);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1023);
    v1026 = (__int64)((__int64)&lframe + (__int64)16);
    v1027 = (__int64)((__int64)&lframe);
    v1028 = (__int64)((__int64)&lframe + (__int64)40);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1026);
    BSTArrayBase_InitialReserve((__int64)(v1028), (__int64)(v1027), (int)((int)(v1024)), (int)((int)(v1025)));
    v1042 = (__int64)((__int64)(*(__int64*)BSTSingletonSDMBase_pinstanceS_15));
    v1043 = (__int64)((__int64)&lframe + (__int64)16);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    v1044 = (unsigned int)((unsigned int)(v1006));
    v_lh2 = (__int64)(v1043);
    v1045 = (unsigned char)((unsigned char)1);
    if ((unsigned int)*(int*)((char*)(v1042) + 80) > v1044) {
        L140f24ea0:;
        if (v1045 != (unsigned char)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1042) + 64));
            v1047 = (unsigned int)(v1044);
            v1048 = (__int64)((__int64)&v_lh0);
            v1049 = (unsigned int)(*(int*)((char*)(v1046) + (v1047)*4));
            v_lh0 = (int)(v1049);
            v1050 = (__int64)((__int64)&v_lh2);
            v1045 = (unsigned char)CollectHighActorsAvoidanceData_operator_call((__int64)(v1050), (__int64)(v1048));
            v1044 = (unsigned int)(v1044 + (unsigned int)1);
            if (v1044 < (unsigned int)*(int*)((char*)(v1042) + 80)) goto L140f24ea0;
        }
    }
    v1063 = (unsigned int)((int)(*(int*)hPlayer_2));
    v1064 = (__int64)((__int64)&v_lh1);
    v1065 = (__int64)((__int64)&v_lh2);
    v_lh1 = (int)(v1063);
    CollectHighActorsAvoidanceData_operator_call((__int64)(v1065), (__int64)(v1064));
    v1079 = (__int64)(v1007 + (__int64)12);
    v1080 = (__int64)(v1079);
    v1081 = (unsigned int)((unsigned int)0);
    BSSpinLock_Lock((__int64)(v1080), (int)((int)(v1081)));
    v1095 = (__int64)(v1007 + (__int64)24);
    v1096 = (__int64)((__int64)&lframe + (__int64)16);
    BSTArray_CopyTo_MovementAvoidanceManager((__int64)(v1096), (__int64)(v1095));
    if (v1079 != (__int64)0) {
        v1110 = (unsigned int)(*(int*)((char*)(v1079) + 4));
        v1111 = (unsigned int)(v1110 + (unsigned int)(-1));
        if (v1111 == (unsigned int)0) {
            *(int*)((char*)(v1079)) = (int)((unsigned int)(v1006));
            _mm_mfence();
            t19 = (__int64)((__int64)&*(int*)((char*)(v1079) + 4));
            v_w_rax = (int)_InterlockedCompareExchange((long*)(t19), (long)((int)(v1006)), (long)((int)(v1110)));
            goto L140f24f21;
        }
        t23 = (__int64)((__int64)&*(int*)((char*)(v1079) + 4));
        t25 = (int)_InterlockedDecrement((long*)(t23));
    }
    L140f24f21:;
    if ((__int64)*(__int64*)((char*)((__int64)&lframe) + 24) != v1006) {
        v1112 = (__int64)((__int64)&lframe + (__int64)16);
        BSScrapArrayAllocator_Deallocate((__int64)(v1112));
        *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1006));
    }
    v1126 = (__int64)((__int64)&lframe + (__int64)40);
    BSTArrayBase_dtor((__int64)(v1126));
    return;
}
}   // namespace ns_MovementAvoidanceManager_Update

// @f4 0x140f253a0
namespace ns_MovementAvoidanceManager_GetAvoidancePriority_u_int_MovementAvoidancePriority {
class MovementAvoidanceManager;

// src: reasoned layout: the two-part result (both parts -2 when there is nothing to report)
struct AvoidanceResult {
    int32_t first;
    int32_t second;
};

extern AvoidanceResult MovementAvoidancePriority_MaxPrioritySC;  // the empty result (-2, -2)

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x41 is the type this needs)
struct AvoidanceForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned layout from this function: the actor's value interface at +0x128 of the form (slots 5 and 14)
class AvoidanceActorValues {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual float v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual float v14();
};

AvoidanceForm* TESForm_GetFormByNumericID(uint32_t formID);  // TESForm::GetFormByID (modding-community name)
void MovementAvoidanceManager_GetAvoidancePriorityHelper(MovementAvoidanceManager* manager, AvoidanceForm* form, uint32_t formID, float a, float b,
                   AvoidanceResult* result);  // the avoidance computation for the form

// src: RTTI (slot 3 of MovementAvoidanceManager's vtable); the function's name is not known. Clears the result,
// then fills it for the form with that ID (type 0x41) from the two values its interface at +0x128 gives.
void MovementAvoidanceManager_GetAvoidancePriority_u_int_MovementAvoidancePriority(MovementAvoidanceManager* manager, uint32_t formID, AvoidanceResult* result)
{
    result->first = MovementAvoidancePriority_MaxPrioritySC.first;
    result->second = MovementAvoidancePriority_MaxPrioritySC.second;
    AvoidanceForm* form = TESForm_GetFormByNumericID(formID);
    if (form && form->formType == 0x41) {
        AvoidanceActorValues* values = reinterpret_cast<AvoidanceActorValues*>(reinterpret_cast<char*>(form) + 0x128);
        MovementAvoidanceManager_GetAvoidancePriorityHelper(manager, form, formID, values->v14(), values->v05(), result);
    }
}
}   // namespace ns_MovementAvoidanceManager_GetAvoidancePriority_u_int_MovementAvoidancePriority

// @f4 0x140f25460
namespace ns_MovementAvoidanceManager_GetAvoidancePriority_u_int_float_float_MovementAvoidancePriority {
class MovementAvoidanceManager;

// src: reasoned layout: the two-part result (both parts -2 when there is nothing to report)
struct AvoidanceResult {
    int32_t first;
    int32_t second;
};

extern AvoidanceResult MovementAvoidancePriority_MaxPrioritySC;  // the empty result (-2, -2)

// src: reasoned layout from this function: a form (its type byte at +0x1A; 0x41 is the type this needs)
struct AvoidanceForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

AvoidanceForm* TESForm_GetFormByNumericID(uint32_t formID);  // TESForm::GetFormByID (modding-community name)
void MovementAvoidanceManager_GetAvoidancePriorityHelper(MovementAvoidanceManager* manager, AvoidanceForm* form, uint32_t formID, float a, float b,
                   AvoidanceResult* result);  // the avoidance computation for the form

// src: RTTI (slot 2 of MovementAvoidanceManager's vtable); the function's name is not known. Clears the result,
// then fills it for the form with that ID when the form has type 0x41.
void MovementAvoidanceManager_GetAvoidancePriority_u_int_float_float_MovementAvoidancePriority(MovementAvoidanceManager* manager, uint32_t formID, float a, float b, AvoidanceResult* result)
{
    result->first = MovementAvoidancePriority_MaxPrioritySC.first;
    result->second = MovementAvoidancePriority_MaxPrioritySC.second;
    AvoidanceForm* form = TESForm_GetFormByNumericID(formID);
    if (form && form->formType == 0x41) {
        MovementAvoidanceManager_GetAvoidancePriorityHelper(manager, form, formID, a, b, result);
    }
}
}   // namespace ns_MovementAvoidanceManager_GetAvoidancePriority_u_int_float_float_MovementAvoidancePriority

// @f4 0x140f254f0
namespace ns_MovementAvoidanceManager_CanActorDetectActorForAvoidance {
class TESWorldSpace;

class TESForm
{
public:
    virtual void V000();
    virtual void V001();
    virtual void V002();
    virtual void V003();
    virtual void V004();
    virtual void V005();
    virtual void V006();
    virtual void V007();
    virtual void V008();
    virtual void V009();
    virtual void V010();
    virtual void V011();
    virtual void V012();
    virtual void V013();
    virtual void V014();
    virtual void V015();
    virtual void V016();
    virtual void V017();
    virtual void V018();
    virtual void V019();
    virtual void V020();
    virtual void V021();
    virtual void V022();
    virtual void V023();
    virtual void V024();
    virtual void V025();
    virtual void V026();
    virtual void V027();
    virtual void V028();
    virtual void V029();
    virtual void V030();
    virtual void V031();
    virtual void V032();
    virtual void V033();
    virtual void V034();
    virtual void V035();
    virtual void V036();
    virtual void V037();
    virtual void V038();
    virtual void V039();
    virtual void V040();
    virtual void V041();
    virtual void V042();
    virtual void V043();
    virtual void V044();
    virtual void V045();
    virtual void V046();
    virtual void V047();
    virtual void V048();
    virtual void V049();
    virtual void V050();
    virtual void V051();
    virtual void V052();
    virtual void V053();
    virtual void V054();
    virtual void V055();
    virtual void V056();
    virtual void V057();
    virtual void V058();
    virtual void V059();
    virtual void V060();
    virtual void V061();
    virtual void V062();
    virtual void V063();
    virtual void V064();
    virtual void V065();
    virtual void V066();
    virtual void V067();
    virtual void V068();
    virtual void V069();
    virtual void V070();
    virtual void V071();
    virtual void V072();
    virtual void V073();
    virtual void V074();
    virtual void V075();
    virtual void V076();
    virtual void V077();
    virtual void V078();
    virtual void V079();
    virtual void V080();
    virtual void V081();
    virtual void V082();
    virtual void V083();
    virtual void V084();
    virtual void V085();
    virtual void V086();
    virtual void V087();
    virtual void V088();
    virtual void V089();
    virtual void V090();
    virtual void V091();
    virtual void V092();
    virtual void V093();
    virtual void V094();
    virtual void V095();
    virtual void V096();
    virtual void V097();
    virtual void V098();
    virtual void V099();
    virtual void V100();
    virtual void V101();
    virtual void V102();
    virtual void V103();
    virtual void V104();
    virtual void V105();
    virtual void V106();
    virtual void V107();
    virtual void V108();
    virtual void V109();
    virtual void V110();
    virtual void V111();
    virtual void V112();
    virtual void V113();
    virtual void V114();
    virtual void V115();
    virtual void V116();
    virtual void V117();
    virtual void V118();
    virtual void V119();
    virtual void V120();
    virtual void V121();
    virtual void V122();
    virtual void V123();
    virtual void V124();
    virtual void V125();
    virtual void V126();
    virtual void V127();
    virtual void V128();
    virtual void V129();
    virtual void V130();
    virtual void V131();
    virtual void V132();
    virtual void V133();
    virtual void V134();
    virtual void V135();
    virtual void V136();
    virtual void V137();
    virtual void V138();
    virtual void V139();
    virtual void V140();
    virtual void V141();
    virtual void V142();
    virtual void V143();
    virtual void V144();
    virtual void V145();
    virtual void V146();
    virtual void V147();
    virtual void V148();
    virtual void V149();
    virtual void V150();
    virtual void V151();
    virtual void V152();
    virtual void V153();
    virtual void V154();
    virtual void V155();
    virtual void V156();
    virtual void V157();
    virtual void V158();
    virtual void V159();
    virtual void V160();
    virtual void V161();
    virtual void V162();
    virtual void V163();
    virtual void V164();
    virtual void V165();
    virtual void V166();
    virtual void V167();
    virtual void V168();
    virtual void V169();
    virtual void V170();
    virtual void V171();
    virtual void V172();
    virtual void V173();
    virtual void V174();
    virtual void V175();
    virtual void V176();
    virtual void V177();
    virtual void V178();
    virtual void V179();
    virtual void V180();
    virtual void V181();
    virtual void V182();
    virtual void V183();
    virtual void V184();
    virtual void V185();
    virtual void V186();
    virtual void V187();
    virtual void V188();
    virtual void V189();
    virtual void V190();
    virtual void V191();
    virtual void V192();
    virtual void V193();
    virtual void V194();
    virtual void V195();
    virtual void V196();
    virtual void V197();
    virtual void V198();
    virtual void V199();
    virtual void V200();
    virtual void V201();
    virtual void V202();
    virtual void V203();
    virtual void V204();
    virtual void V205();
    virtual void V206();
    virtual void V207();
    virtual void V208();
    virtual void V209();
    virtual void V210();
    virtual void V211();
    virtual void V212();
    virtual void V213();
    virtual void V214();
    virtual void V215();
    virtual void V216();
    virtual void V217();
    virtual void V218();
    virtual void V219();
    virtual void V220();
    virtual void V221();
    virtual void V222();
    virtual void V223();
    virtual void V224();
    virtual void V225();
    virtual void V226();
    virtual void V227();
    virtual void V228();
    virtual void V229();
    virtual void V230();
    virtual void V231();
    virtual void V232();
    virtual void V233();
    virtual void V234();
    virtual void V235();
    virtual void V236();
    virtual void V237();
    virtual void V238();
    virtual void V239();
    virtual void V240();
    virtual void V241();
    virtual TESWorldSpace* GetWorldspace() const;     // slot 242 (+0x790)
    static TESForm* GetFormByNumericID(unsigned int auiFormID);
    char pad08[0xc];
    unsigned int iFormID;       // +0x14
    char pad18[2];
    unsigned char cFormType;    // +0x1a
};

class Actor : public TESForm
{
public:
    bool CanDetectActor(Actor* apTarget);
    bool QFlag26() const { return (uiActorFlags >> 26) & 1; }
    char pad20[0x2d0 - 0x20];
    unsigned int uiActorFlags;  // +0x2d0
};

extern Actor* pPlayer_2;   // the player

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const = 0;
};

class MovementAvoidanceManager : public IMovementAvoidanceManager
{
public:
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const;
};


static inline bool CanDetectPlayerInWorld(Actor* apActor)
{
    if (pPlayer_2->GetWorldspace())
    {
        Actor* pPlayer = pPlayer_2;
        if (apActor->GetWorldspace() == pPlayer->GetWorldspace())
            return true;
    }
    return apActor->CanDetectActor(pPlayer_2);
}

// src: PC_PDB_2019 0x140f254f0
bool MovementAvoidanceManager::CanActorDetectActorForAvoidance(unsigned int aiThisActor, unsigned int aiOtherActor) const
{
    bool bResult = true;
    if (aiOtherActor == pPlayer_2->iFormID)
    {
        TESForm* pForm = TESForm::GetFormByNumericID(aiThisActor);
        if (pForm && pForm->cFormType == 0x41)
        {
            Actor* pActor = static_cast<Actor*>(pForm);
            bResult = pActor->QFlag26() ? true : CanDetectPlayerInWorld(pActor);
        }
    }
    return bResult;
}
}   // namespace ns_MovementAvoidanceManager_CanActorDetectActorForAvoidance

// @f4 0x140f255b0
namespace ns_MovementAvoidanceManager_GetAvoidancePriorityHelper {
extern "C" bool Actor_ShouldBeAvoided(void* self);
extern "C" void* Actor_QMovementControllerNPC(void* self);
extern "C" bool MovementControllerNPC_GetAIDriven(void* self);
extern "C" float real_40a00000;
extern "C" uint32_t MovementAvoidancePriority_MaxPrioritySC;
extern "C" uint32_t MovementAvoidancePriority_MaxPrioritySC_iTieBreaker;
extern "C" uint32_t MovementAvoidancePriority_StaticPrioritySC;
extern "C" uint32_t MovementAvoidancePriority_StaticPrioritySC_iTieBreaker;
extern "C" uint32_t MovementAvoidancePriority_MinPrioritySC;
extern "C" uint32_t MovementAvoidancePriority_MinPrioritySC_iTieBreaker;

struct OutPair {
    uint32_t a;
    uint32_t b;
};

extern "C" void MovementAvoidanceManager_GetAvoidancePriorityHelper(void* self, void* obj, uint32_t arg3, float arg4, float arg5, OutPair* out)
{
    void** vtbl = *reinterpret_cast<void***>(obj);
    bool r = reinterpret_cast<bool(*)(void*, uint32_t)>(vtbl[0xc0])(obj, 0);
    if (!r) {
        if (Actor_ShouldBeAvoided(obj)) {
            void* p = Actor_QMovementControllerNPC(obj);
            if (*reinterpret_cast<void**>(p) != nullptr) {
                void* q = Actor_QMovementControllerNPC(obj);
                if (MovementControllerNPC_GetAIDriven(*reinterpret_cast<void**>(q))) {
                    void* r2 = Actor_QMovementControllerNPC(obj);
                    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(r2)) + 0x128;
                    void** vtbl2 = *reinterpret_cast<void***>(base);
                    bool r3 = reinterpret_cast<bool(*)(uint8_t*)>(vtbl2[4])(base);
                    if (r3 && arg5 >= real_40a00000) {
                        out->a = static_cast<uint32_t>(static_cast<int64_t>(arg4));
                        out->b = arg3;
                        return;
                    }
                    out->a = MovementAvoidancePriority_MaxPrioritySC;
                    out->b = MovementAvoidancePriority_MaxPrioritySC_iTieBreaker;
                    return;
                }
            }
            out->a = MovementAvoidancePriority_StaticPrioritySC;
            out->b = MovementAvoidancePriority_StaticPrioritySC_iTieBreaker;
            return;
        }
    }
    out->a = MovementAvoidancePriority_MinPrioritySC;
    out->b = MovementAvoidancePriority_MinPrioritySC_iTieBreaker;
}
}   // namespace ns_MovementAvoidanceManager_GetAvoidancePriorityHelper

// @f4 0x140f256f0
namespace ns_lambda_a8010a47_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a8010a47_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_a8010a47_operator_call

// @f4 0x140f25770
namespace ns_lambda_48a3ad93_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_48a3ad93_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_48a3ad93_operator_call

// @f4 0x140f25800
namespace ns_lambda_50f6dee2_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_50f6dee2_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_50f6dee2_operator_call

// @f4 0x140f25820
namespace ns_lambda_50f6dee2_helper_func_cdecl {
struct ResourceRegistry;
struct ResourceHandle;

extern ResourceRegistry* BSTSingletonSDMBase_pinstanceS_2;

bool BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(ResourceRegistry* registry, const ResourceHandle& handle);

bool lambda_50f6dee2_helper_func_cdecl(const ResourceHandle& handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_50f6dee2_helper_func_cdecl

// @f4 0x140f25870
namespace ns_lambda_17be0609_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_17be0609_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_17be0609_operator_call

// @f4 0x140f258c0
namespace ns_lambda_17be0609_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_17be0609_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_17be0609_helper_func_cdecl

// @f4 0x140f25920
namespace ns_BSTArray_Add_IMovementAvoidanceManager_AvoidanceData_float {
// The allocator a scrap array hands to BSTArrayBase.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    uint32_t m_uiUnused00;  // +0x00
    uint32_t m_uiUnused04;  // +0x04
};

// One avoidance record: six floats, three integer fields and two more floats.
// src: reasoned name
struct AvoidanceRecord
{
    float m_f00;    // +0x00
    float m_f04;    // +0x04
    float m_f08;    // +0x08
    float m_f0c;    // +0x0c
    float m_f10;    // +0x10
    float m_f14;    // +0x14
    int32_t m_i18;  // +0x18
    int32_t m_i1c;  // +0x1c
    int32_t m_i20;  // +0x20
    float m_f24;    // +0x24
    float m_f28;    // +0x28
};

// The avoidance storage: a scrap array of 0x30-byte records.  src: reasoned name
struct AvoidanceStorage : public BSScrapArrayAllocator
{
public:
    void* m_pItems;          // +0x08
    uint32_t m_uiCapacity;   // +0x10
    uint32_t m_uiUnused14;   // +0x14
    BSTArrayBase m_base;     // +0x18
};

void ConstructWeightedAvoidanceRecords(AvoidanceStorage* self, uint32_t index,
                                       uint32_t count, const AvoidanceRecord& record,
                                       float weight);

// Appends one avoidance record and fills it in, returning its index or -1.
// src: reasoned name
uint32_t BSTArray_Add_IMovementAvoidanceManager_AvoidanceData_float(AvoidanceStorage* self, const AvoidanceRecord* record, float weight)
{
    uint32_t capacity = self->m_uiCapacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(self);
    uint32_t index = self->m_base.AddUninitialized(allocator, capacity, 0x30);
    if (index != 0xFFFFFFFF)
    {
        AvoidanceRecord copy;
        copy.m_f00 = record->m_f00;
        copy.m_f04 = record->m_f04;
        copy.m_f08 = record->m_f08;
        copy.m_f0c = record->m_f0c;
        copy.m_f10 = record->m_f10;
        copy.m_f14 = record->m_f14;
        copy.m_i18 = record->m_i18;
        copy.m_i1c = record->m_i1c;
        copy.m_i20 = record->m_i20;
        copy.m_f24 = record->m_f24;
        copy.m_f28 = record->m_f28;
        ConstructWeightedAvoidanceRecords(self, index, 1, copy, weight);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_IMovementAvoidanceManager_AvoidanceData_float

// @f4 0x140f25b90
namespace ns_ArrayQuickSortRecursive_MovementAvoidanceManager {
struct Sorter {
    uint32_t field_00[6];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_MovementAvoidanceManager(Sorter* sorter, void* data, uint32_t low, uint32_t high);

// Recursive quicksort over the range [low, high): partitions, recurses on the left, loops on the right.
void ArrayQuickSortRecursive_MovementAvoidanceManager(Sorter* sorter, void* data, uint32_t low, uint32_t high)
{
    if (low < high) {
        do {
            uint32_t pivot = ArrayPartitionRecursive_MovementAvoidanceManager(sorter, data, low, high);
            if (pivot != 0)
                ArrayQuickSortRecursive_MovementAvoidanceManager(sorter, data, low, pivot - 1);
            if (pivot >= sorter->count - 1)
                break;
            low = pivot + 1;
        } while (low < high);
    }
}
}   // namespace ns_ArrayQuickSortRecursive_MovementAvoidanceManager

// @f4 0x140f25c20
namespace ns_BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData {
struct AvoidancePoint {
    float x, y, z;
    AvoidancePoint(const AvoidancePoint &p) : x(p.x), y(p.y), z(p.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &key) : index(key.index), detail(key.detail) {}
};

struct AvoidanceRecord {
    AvoidancePoint position;
    AvoidancePoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameterA, parameterB;
};

void BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData(AvoidanceRecord **storage, unsigned first, unsigned count, const AvoidanceRecord &value) {
    AvoidanceRecord *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) AvoidanceRecord(value);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData

// @f4 0x140f25e30
namespace ns_BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData_float {
struct AvoidancePoint {
    float x, y, z;
    AvoidancePoint(const AvoidancePoint &p) : x(p.x), y(p.y), z(p.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &key) : index(key.index), detail(key.detail) {}
};

struct AvoidanceRecord {
    AvoidancePoint position;
    AvoidancePoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameterA, parameterB;
};

struct WeightedAvoidanceRecord {
    AvoidanceRecord obstacle;
    float weight;

    WeightedAvoidanceRecord(const AvoidanceRecord& value, float weight)
        : obstacle(value), weight(weight) {}
};

class ScrapHeap;
struct AvoidanceStorage {
    ScrapHeap* heap;
    WeightedAvoidanceRecord* entries;
};

// src: reasoned from the neighboring avoidance record constructor
void ConstructWeightedAvoidanceRecords(AvoidanceStorage* storage, unsigned first, unsigned count,
                                      const AvoidanceRecord& value, float weight)
{
    WeightedAvoidanceRecord* next = storage->entries + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) WeightedAvoidanceRecord(value, weight);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData_float

// @f4 0x140f26060
namespace ns_BSTArray_CopyTo_MovementAvoidanceManager {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A point.  src: PC_PDB_2019 (NiPoint3)
struct Unknown_Point {
    Unknown_Point& operator=(const Unknown_Point& other)
    {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }

    float x;
    float y;
    float z;
};

// The priority of an avoiding actor.  src: PC_PDB_2019 (MovementAvoidancePriority layout)
struct Unknown_Priority {
    Unknown_Priority& operator=(const Unknown_Priority& other)
    {
        iPriority = other.iPriority;
        iTieBreaker = other.iTieBreaker;
        return *this;
    }

    uint32_t iPriority;
    uint32_t iTieBreaker;
};

// One actor to avoid.  src: PC_PDB_2019 (IMovementAvoidanceManager::AvoidanceData layout)
struct Unknown_AvoidanceData {
    Unknown_Point Location;
    Unknown_Point MovementDirection;
    Unknown_Priority Priority;
    uint32_t ActorID;
    float ActorRadius;
    float MovementSpeed;
};

// A position in an array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(const Unknown_AvoidanceData* item) : item(item) {}
    const Unknown_AvoidanceData*& Get() { return item; }
    const Unknown_AvoidanceData& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    const Unknown_AvoidanceData* item;
};

class Unknown_HeapArray;

// BSTArray<AvoidanceData, BSTArrayHeapAllocator>::SetSize and ::ConstructItems.  src: f4decomp_symbols.json
bool BSTArray_SetSize_MovementAvoidanceManager(Unknown_HeapArray* array, uint32_t size);
void BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData(Unknown_HeapArray* array, uint32_t index, uint32_t count, const Unknown_AvoidanceData& item);

// A BSTArray<AvoidanceData> on the heap allocator.
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown_AvoidanceData& operator[](uint32_t index) { return static_cast<Unknown_AvoidanceData*>(data)[index]; }
};

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown_ScrapAllocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArray<AvoidanceData> on the scrap allocator.
class Unknown_ScrapArray {
public:
    Unknown_Iterator begin() const
    {
        const Unknown_AvoidanceData* first = nullptr;
        if (base.size) {
            first = static_cast<const Unknown_AvoidanceData*>(allocator.data);
        }
        return Unknown_Iterator(first);
    }
    Unknown_Iterator end() const
    {
        const Unknown_AvoidanceData* last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const Unknown_AvoidanceData*>(allocator.data) + base.size;
        }
        return Unknown_Iterator(last);
    }

    // CopyTo: copies every entry of this array into arDestArray; false when arDestArray cannot grow.
    bool BSTArray_CopyTo_MovementAvoidanceManager(Unknown_HeapArray& arDestArray) const;

    Unknown_ScrapAllocator allocator;
    BSTArrayBase base;
};

// src: PC_PDB_2019 0x140f26060
bool Unknown_ScrapArray::BSTArray_CopyTo_MovementAvoidanceManager(Unknown_HeapArray& arDestArray) const
{
    if (arDestArray.size >= base.size) {
        uint32_t index = 0;
        for (auto& item : *this) {
            arDestArray[index++] = item;
        }
        BSTArray_SetSize_MovementAvoidanceManager(&arDestArray, base.size);
        return true;
    } else {
        if (arDestArray.capacity < base.size) {
            Unknown_Functor functor;
            functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
            functor.allocator = &arDestArray;
            if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.capacity, base.size, sizeof(Unknown_AvoidanceData))) {
                return false;
            }
        }
        uint32_t index = 0;
        uint32_t oldSize = arDestArray.size;
        for (auto& item : *this) {
            if (index < oldSize) {
                arDestArray[index++] = item;
            } else {
                Unknown_Functor functor;
                functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
                functor.allocator = &arDestArray;
                uint32_t added = arDestArray.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), arDestArray.capacity, sizeof(Unknown_AvoidanceData));
                functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
                if (added != 0xffffffff) {
                    BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData(&arDestArray, added, 1, item);
                }
            }
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_MovementAvoidanceManager

// @f4 0x140f26280
namespace ns_ProcessLists_ForHighProcessArray_CollectHighActorsAvoidanceData {
extern "C" bool CollectHighActorsAvoidanceData_operator_call(void* self, uint32_t* value);

struct Cls {
    uint8_t unk00[0x40];
    uint32_t* data;
    uint8_t unk48[0x8];
    uint32_t count;
};

extern "C" void ProcessLists_ForHighProcessArray_CollectHighActorsAvoidanceData(Cls* self, void* arg)
{
    uint32_t i = 0;
    bool ok = true;
    if (self->count > 0) {
        do {
            if (!ok) {
                break;
            }
            uint32_t value = self->data[i];
            ok = CollectHighActorsAvoidanceData_operator_call(arg, &value);
            ++i;
        } while (i < self->count);
    }
}
}   // namespace ns_ProcessLists_ForHighProcessArray_CollectHighActorsAvoidanceData

// @f4 0x140f262e0
namespace ns_QuickSort_MovementAvoidanceManager {
// The array whose elements are being sorted: the element buffer sits at +0x08 and
// the element count at +0x18.  A partition/search context is threaded through the
// helper calls in the second argument.
struct SortableArray {
    void*       reserved0;
    void*       elements;
    void*       reserved10;
    uint32_t    count;
};

struct SortContext;

uint32_t ArrayPartitionRecursive_MovementAvoidanceManager(SortableArray* array, SortContext* context, uint32_t begin, uint32_t end);
void ArrayQuickSortRecursive_MovementAvoidanceManager(SortableArray* array, SortContext* context, uint32_t begin, uint32_t end);

// Top level sort driver: partition the whole range, then sort the two sides.
void QuickSort_MovementAvoidanceManager(SortableArray* array, SortContext* context)
{
    uint32_t n = array->count;
    if (n <= 1)
        return;

    uint32_t last = n - 1;
    if (last == 0)
        return;

    uint32_t pivot = ArrayPartitionRecursive_MovementAvoidanceManager(array, context, 0, last);
    if (pivot != 0)
        ArrayQuickSortRecursive_MovementAvoidanceManager(array, context, 0, pivot - 1);
    if (pivot < array->count - 1)
        ArrayQuickSortRecursive_MovementAvoidanceManager(array, context, pivot + 1, last);
}
}   // namespace ns_QuickSort_MovementAvoidanceManager

// @f4 0x140f26360
namespace ns_BSScrapArray_BSTTuple_IMovementAvoidanceManager_AvoidanceData_float_ctor {
struct InitializedOwner { void* first; void* second; uint32_t count; uintptr_t childStorage; };
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BSTTuple_IMovementAvoidanceManager_AvoidanceData_float_ctor(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BSTTuple_IMovementAvoidanceManager_AvoidanceData_float_ctor

// @f4 0x140f26390
namespace ns_BSScrapArray_IMovementAvoidanceManager_AvoidanceData_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<IMovementAvoidanceManager::AvoidanceData>: a BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>.
class IMovementAvoidanceManager_AvoidanceDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    IMovementAvoidanceManager_AvoidanceDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IMovementAvoidanceManager_AvoidanceDataScrapArray* IMovementAvoidanceManager_AvoidanceDataScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
    return this;
}
}   // namespace ns_BSScrapArray_IMovementAvoidanceManager_AvoidanceData_ctor

// @f4 0x140f26400
namespace ns_BSTArray_ctor_MovementAvoidanceManager {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_MovementAvoidanceManager(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_MovementAvoidanceManager

// @f4 0x140f26430
namespace ns_BSTArray_ctor_u_int_MovementAvoidanceManager {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
class IMovementAvoidanceManager_AvoidanceDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    IMovementAvoidanceManager_AvoidanceDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
IMovementAvoidanceManager_AvoidanceDataScrapBSTArray* IMovementAvoidanceManager_AvoidanceDataScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
    return this;
}
}   // namespace ns_BSTArray_ctor_u_int_MovementAvoidanceManager

// @f4 0x140f264a0
namespace ns_BSTArray_ctor_MovementAvoidanceManager_2 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_MovementAvoidanceManager_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_MovementAvoidanceManager_2

// @f4 0x140f266c0
namespace ns_BSScrapArray_BSTTuple_IMovementAvoidanceManager_AvoidanceData_float_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BSTTuple_IMovementAvoidanceManager_AvoidanceData_float_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BSTTuple_IMovementAvoidanceManager_AvoidanceData_float_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BSTTuple_IMovementAvoidanceManager_AvoidanceData_float_dtor

// @f4 0x140f266f0
namespace ns_BSScrapArray_IMovementAvoidanceManager_AvoidanceData_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_IMovementAvoidanceManager_AvoidanceData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_IMovementAvoidanceManager_AvoidanceData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_IMovementAvoidanceManager_AvoidanceData_dtor

// @f4 0x140f26720
namespace ns_BSTArray_dtor_MovementAvoidanceManager {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_MovementAvoidanceManager();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_MovementAvoidanceManager()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_MovementAvoidanceManager

// @f4 0x140f26750
namespace ns_BSTArray_dtor_MovementAvoidanceManager_2 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_MovementAvoidanceManager_2();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_MovementAvoidanceManager_2()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_MovementAvoidanceManager_2

// @f4 0x140f26780
namespace ns_BSTArray_dtor_MovementAvoidanceManager_3 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_MovementAvoidanceManager_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IMovementAvoidanceManager_AvoidanceDataArray::BSTArray_dtor_MovementAvoidanceManager_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_MovementAvoidanceManager_3

// @f4 0x140f26d20
namespace ns_BSTTuple_scalar_deleting_dtor_MovementAvoidanceManager {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTTuple_scalar_deleting_dtor_MovementAvoidanceManager(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_BSTTuple_scalar_deleting_dtor_MovementAvoidanceManager

// @f4 0x140f26d70
namespace ns_IMovementAvoidanceManager_AvoidanceData_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IMovementAvoidanceManager_AvoidanceData_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
{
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
}   // namespace ns_IMovementAvoidanceManager_AvoidanceData_scalar_deleting_dtor

// @f4 0x140f26dc0
namespace ns_IMovementAvoidanceManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

extern char IMovementAvoidanceManager_vftable[];
extern char* BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* IMovementAvoidanceManager_scalar_deleting_dtor(char* arg0, uint8_t arg1)
{
    *reinterpret_cast<char**>(arg0) = IMovementAvoidanceManager_vftable;
    BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS = 0;
    if ((arg1 & 1) != 0) {
        int value1 = MemoryManager_Instance_uiinitFence;
        if (value1 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(arg0, false);
    }
    return arg0;
}
}   // namespace ns_IMovementAvoidanceManager_scalar_deleting_dtor

// @f4 0x140f26e20
namespace ns_MovementAvoidanceManager_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAvoidanceManager;

void MovementAvoidanceManager_dtor(MovementAvoidanceManager* object);  // MovementAvoidanceManager's destructor

// src: RTTI (slot 0 of MovementAvoidanceManager's vtable, .?AVMovementAvoidanceManager@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(MovementAvoidanceManager* object, unsigned int flags)
{
    MovementAvoidanceManager_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_MovementAvoidanceManager_scalar_deleting_dtor

// @f4 0x140f26e80
namespace ns_BSTArray_Add_MovementAvoidanceManager {
class ScrapHeap;

// IMovementAvoidanceManager::AvoidanceData  src: modding community (Buffout 4 PDB, name); layout src: reasoned (from the default constructor)
struct AvoidanceData {
    AvoidanceData() : index(0xFFFFFFFF), count(0) {}

    uint8_t unset00[0x18];  // src: reasoned (not set by the constructor)
    uint32_t index;  // src: reasoned (-1: none)
    uint32_t count;  // src: reasoned (0)
    uint8_t unset20[0xC];  // src: reasoned (not set by the constructor)
};

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
struct AvoidanceDataArray : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t Add();  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Adds a default item at the end; returns its index, or -1 when the block could not grow.
uint32_t AvoidanceDataArray::Add()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(AvoidanceData));
    if (index != (uint32_t)-1) {
        new (&static_cast<AvoidanceData*>(data)[index]) AvoidanceData;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_MovementAvoidanceManager

// @f4 0x140f26ee0
namespace ns_BSTArray_Add_IMovementAvoidanceManager_AvoidanceData {
extern void BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData(uint8_t*, uint32_t, uint32_t, const void*);

// src: REASONED adds a slot, copies one entry into it on success, and returns the index.
uint32_t InsertHeapArrayValueOfSize2C(uint8_t* fields, const void* value) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t index = entries->AddUninitialized(callback, heap->capacity, 0x2c);
    if (index != UINT32_MAX) {
        BSTArray_ConstructItems_u_int_u_int_IMovementAvoidanceManager_AvoidanceData(fields, index, 1, value);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_IMovementAvoidanceManager_AvoidanceData

// @f4 0x140f26f50
namespace ns_BSTArray_AddUninitialized_MovementAvoidanceManager {
struct BSTTupleIMovementAvoidanceManager_AvoidanceDataFloat;  // BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>
class ScrapHeap;

// BSTArray<BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>, BSScrapArrayAllocator>
struct BSTTupleIMovementAvoidanceManager_AvoidanceDataFloatArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTTupleIMovementAvoidanceManager_AvoidanceDataFloatArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(BSTTuple<IMovementAvoidanceManager::AvoidanceData,float>) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementAvoidanceManager

// @f4 0x140f26f90
namespace ns_BSTArray_AddUninitialized_MovementAvoidanceManager_2 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData
class ScrapHeap;

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSScrapArrayAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementAvoidanceManager_AvoidanceDataArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementAvoidanceManager_2

// @f4 0x140f26fd0
namespace ns_BSTArray_AddUninitialized_MovementAvoidanceManager_3 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t IMovementAvoidanceManager_AvoidanceDataArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 44  /* sizeof(IMovementAvoidanceManager::AvoidanceData) */);
}
}   // namespace ns_BSTArray_AddUninitialized_MovementAvoidanceManager_3

// @f4 0x140f27010
namespace ns_BSTArray_Clear_MovementAvoidanceManager {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_MovementAvoidanceManager(bool enable);
};

void NiCamera::BSTArray_Clear_MovementAvoidanceManager(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementAvoidanceManager

// @f4 0x140f27040
namespace ns_BSTArray_Clear_MovementAvoidanceManager_2 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear_MovementAvoidanceManager_2(bool enable);
};

void NiCamera::BSTArray_Clear_MovementAvoidanceManager_2(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementAvoidanceManager_2

// @f4 0x140f27070
namespace ns_BSTArray_Clear_MovementAvoidanceManager_3 {
struct IMovementAvoidanceManager_AvoidanceData;  // IMovementAvoidanceManager::AvoidanceData

// BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>
struct IMovementAvoidanceManager_AvoidanceDataArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IMovementAvoidanceManager_AvoidanceDataArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_MovementAvoidanceManager_3

// @f4 0x140f27140
namespace ns_BSTArray_InitialReserve_MovementAvoidanceManager {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_MovementAvoidanceManager(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_MovementAvoidanceManager(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 44);
}
}   // namespace ns_BSTArray_InitialReserve_MovementAvoidanceManager

// @f4 0x140f271c0
namespace ns_BSTArray_SetAllocSize_MovementAvoidanceManager {
// The scrap-heap block of an array.  src: RTTI (class key); layout: modding community
class BSScrapArrayAllocator {
public:
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
};

// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_MovementAvoidanceManager(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_MovementAvoidanceManager(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 48);
}
}   // namespace ns_BSTArray_SetAllocSize_MovementAvoidanceManager

// @f4 0x140f27200
namespace ns_BSTArray_SetAllocSize_MovementAvoidanceManager_2 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_MovementAvoidanceManager_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_MovementAvoidanceManager_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 44);
}
}   // namespace ns_BSTArray_SetAllocSize_MovementAvoidanceManager_2

// @f4 0x140f27240
namespace ns_BSTArray_SetSize_MovementAvoidanceManager {
// BSTArrayHeapAllocator::Allocate / Reallocate (bound members; the shared header does not declare them yet).
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiCount, uint32_t auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, uint32_t auiMinCount, uint32_t auiFrontCount,
    uint32_t auiShiftCount, uint32_t auiBackCount, uint32_t auiItemSize);

// src: PC_PDB_2019 (IMovementAvoidanceManager::AvoidanceData, 0x2c bytes; only its constructor is used here)
class IMovementAvoidanceManager
{
public:
    struct AvoidanceData
    {
        AvoidanceData() : uiAvoidanceID(0xFFFFFFFF), uiFlags(0) {}

        float fData[6];             // 00
        uint32_t uiAvoidanceID;     // 18
        uint32_t uiFlags;           // 1c
        float fExtra[3];            // 20
    };
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>, the members used here)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);   // SetSize (not bound in the symbol map yet)

    T* GetData() const { return (T*)this->data; }
    uint32_t GetCapacity() const { return this->capacity; }

private:
    __forceinline void ConstructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = GetData() + auiStart;
        for (uint32_t i = 0; i < auiCount; ++i)
        {
            new (pItem) T();
            ++pItem;
        }
    }
    __forceinline void DestructItems(uint32_t auiStart, uint32_t auiCount)
    {
        T* pItem = GetData() + auiStart;
        for (uint32_t i = auiCount; i != 0; --i)
        {
            pItem->~T();
            ++pItem;
        }
    }
};

// src: PC_PDB_2019 0x140f27240
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0)
    {
        if (GetData())
        {
            DestructItems(0, size);
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bResult = true;
    }
    else
    {
        uint32_t uiCapacity = GetCapacity();
        if (aiNewSize > uiCapacity)
        {
            if (uiCapacity == 0)
                bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
            else
                bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bResult)
                ConstructItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructItems(size, aiNewSize - size);
        }
    }
    if (bResult)
        size = aiNewSize;
    return bResult;
}

template bool BSTArray<IMovementAvoidanceManager::AvoidanceData, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace ns_BSTArray_SetSize_MovementAvoidanceManager

// @f4 0x140f27340
namespace ns_BSTArray_Swap_MovementAvoidanceManager {
extern "C" void BSTArrayInternal_SwapElements(void* dest, void* src, void* out, uint32_t size);

struct BSTArray_Swap_MovementAvoidanceManager_Struct {
    uint64_t unk00;
    uint8_t* data;
};

extern "C" void BSTArray_Swap_MovementAvoidanceManager(BSTArray_Swap_MovementAvoidanceManager_Struct* self, uint32_t srcIndex, uint32_t destIndex)
{
    uint8_t* base = self->data;
    uint32_t destIdx = destIndex;
    uint8_t* src = base + static_cast<uint64_t>(destIdx) * 0x30;
    uint32_t srcIdx = srcIndex;
    uint8_t* dest = base + static_cast<uint64_t>(srcIdx) * 0x30;
    uint8_t out[0x30];
    BSTArrayInternal_SwapElements(dest, src, out, 0x30);
}
}   // namespace ns_BSTArray_Swap_MovementAvoidanceManager

// @f4 0x140f27380
namespace ns_BSTArrayInternal_SwapItems_Swap_MovementAvoidanceManager {
void BSTArrayInternal_SwapElements(void* first, void* second, void* temporary, uint32_t itemSize);  // swaps two items through the temporary

// src: reasoned name (one instance of a BSTArray template). Swaps two 0x30-byte items, using a temporary on the
// stack.
void BSTArrayInternal_SwapItems_Swap_MovementAvoidanceManager(void* first, void* second)
{
    char temporary[0x30];
    BSTArrayInternal_SwapElements(first, second, temporary, 0x30);
}
}   // namespace ns_BSTArrayInternal_SwapItems_Swap_MovementAvoidanceManager

// @f4 0x142aae5c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementAvoidanceManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementAvoidanceManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementAvoidanceManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementAvoidanceManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementAvoidanceManager

// @f4 0x142aae5f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementAvoidanceManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementAvoidanceManager()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_MovementAvoidanceManager

// @f4 0x142aae600
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager();

void init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager

// @f4 0x142aae610
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2();

void init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2

// @f4 0x142aae620
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3();

void init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3

// @f4 0x142aae630
namespace ns_init_DEG_15_MovementAvoidanceManager {
extern float DEG_1_MovementAvoidanceManager;
extern float real_41700000;
extern float DEG_15_MovementAvoidanceManager;

void init_DEG_15_MovementAvoidanceManager()
{
	DEG_15_MovementAvoidanceManager = real_41700000 * DEG_1_MovementAvoidanceManager;
}
}   // namespace ns_init_DEG_15_MovementAvoidanceManager

// @f4 0x142aae650
namespace ns_init_DEG_1_MovementAvoidanceManager {
extern float DEG_TO_RAD_MovementAvoidanceManager;
extern float DEG_1_MovementAvoidanceManager;

void init_DEG_1_MovementAvoidanceManager()
{
    DEG_1_MovementAvoidanceManager = DEG_TO_RAD_MovementAvoidanceManager;
}
}   // namespace ns_init_DEG_1_MovementAvoidanceManager

// @f4 0x142aae670
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementAvoidanceManager {
extern unsigned char EmptyIdentifierSC_MovementAvoidanceManager[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_MovementAvoidanceManager()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_MovementAvoidanceManager, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_MovementAvoidanceManager

// @f4 0x142aae6f0
namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementAvoidanceManager {
extern float fHk2BSScaleSC_MovementAvoidanceManager;
extern float fBS2HkScaleSC_MovementAvoidanceManager;

float init_bhkConvert_fBS2HkScaleSC_MovementAvoidanceManager()
{
    fBS2HkScaleSC_MovementAvoidanceManager = 1.0f / fHk2BSScaleSC_MovementAvoidanceManager;
    return 1.0f / fHk2BSScaleSC_MovementAvoidanceManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_MovementAvoidanceManager

// @f4 0x142aae710
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAvoidanceManager {
extern float DEG_15_MovementAvoidanceManager;
extern float fMaxAngleToConsiderForwardC_MovementAvoidanceManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAvoidanceManager()
{
    fMaxAngleToConsiderForwardC_MovementAvoidanceManager = DEG_15_MovementAvoidanceManager;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAvoidanceManager

// @f4 0x142aae730
namespace ns_init_Movement_Constants_fSmallAngleS_MovementAvoidanceManager {
extern float DEG_1_MovementAvoidanceManager;
extern float fSmallAngleS_MovementAvoidanceManager;

void init_Movement_Constants_fSmallAngleS_MovementAvoidanceManager()
{
    fSmallAngleS_MovementAvoidanceManager = DEG_1_MovementAvoidanceManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementAvoidanceManager

// @f4 0x142aae750
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAvoidanceManager {
extern float DEG_1_MovementAvoidanceManager;
extern float fSmallAngleSpeedS_MovementAvoidanceManager;

void init_Movement_Constants_fSmallAngleSpeedS_MovementAvoidanceManager()
{
    fSmallAngleSpeedS_MovementAvoidanceManager = DEG_1_MovementAvoidanceManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAvoidanceManager

// @f4 0x142aae770
namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementAvoidanceManager {
extern float fBS2HkScaleSC_MovementAvoidanceManager;
extern float vBS2HkScaleSC_MovementAvoidanceManager;
extern float vBS2HkScaleSC_m128_f32_1_MovementAvoidanceManager;
extern float vBS2HkScaleSC_m128_f32_2_MovementAvoidanceManager;

void init_bhkConvert_vBS2HkScaleSC_MovementAvoidanceManager()
{
	vBS2HkScaleSC_MovementAvoidanceManager = fBS2HkScaleSC_MovementAvoidanceManager;
	vBS2HkScaleSC_m128_f32_1_MovementAvoidanceManager = fBS2HkScaleSC_MovementAvoidanceManager;
	vBS2HkScaleSC_m128_f32_2_MovementAvoidanceManager = fBS2HkScaleSC_MovementAvoidanceManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_MovementAvoidanceManager

// @f4 0x142aae7a0
namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementAvoidanceManager {
extern float fHk2BSScaleSC_MovementAvoidanceManager;
extern float vHk2BSScaleSC_MovementAvoidanceManager;
extern float vHk2BSScaleSC_m128_f32_1_MovementAvoidanceManager;
extern float vHk2BSScaleSC_m128_f32_2_MovementAvoidanceManager;

void init_bhkConvert_vHk2BSScaleSC_MovementAvoidanceManager()
{
	vHk2BSScaleSC_MovementAvoidanceManager = fHk2BSScaleSC_MovementAvoidanceManager;
	vHk2BSScaleSC_m128_f32_1_MovementAvoidanceManager = fHk2BSScaleSC_MovementAvoidanceManager;
	vHk2BSScaleSC_m128_f32_2_MovementAvoidanceManager = fHk2BSScaleSC_MovementAvoidanceManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_MovementAvoidanceManager

// @f4 0x142be4fc0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementAvoidanceManager {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_MovementAvoidanceManager

// @f4 0x142be5020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager

// @f4 0x142be5030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_2

// @f4 0x142be5040
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_MovementAvoidanceManager_3
