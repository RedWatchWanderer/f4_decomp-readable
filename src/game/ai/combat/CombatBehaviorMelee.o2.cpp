// Functions of game/ai/combat/CombatBehaviorMelee in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <float.h>
#include <new>
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1411646d0
namespace ns_lambda_3763db3e_ctor_CombatBehaviorMelee {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorMelee(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorMelee

// @f4 0x1411646f0
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorMelee {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorMelee(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorMelee(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorMelee

// @f4 0x141164730
namespace ns_lambda_3917b636_ctor_CombatBehaviorMelee {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_CombatBehaviorMelee(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorMelee

// @f4 0x141164740
namespace ns_lambda_3917b636_operator_call_CombatBehaviorMelee {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatBehaviorMelee(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorMelee

// @f4 0x141164790
namespace ns_lambda_4b841932_operator_call_CombatBehaviorMelee {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_CombatBehaviorMelee(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorMelee

// @f4 0x141164950
namespace ns_CombatBehaviorContextMelee_ctor_void {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
class ArrayAllocatorConstructor:public BSTArrayHeapAllocator {public:ArrayAllocatorConstructor(){BSTArrayHeapAllocator_ctor(this);}};
class ArrayBaseConstructor:public BSTArrayBase {public:ArrayBaseConstructor(){BSTArrayBase_ctor(this);}};
template<class T> class BSTArray:public ArrayAllocatorConstructor,public ArrayBaseConstructor {};
class CombatBehaviorContextBase;
template<class T,class B> class CombatBehaviorStaticBlackboardBase;
template<class B> class CombatStaticBlackboard {public:CombatStaticBlackboard();};
template<class T,class B> class CombatBehaviorStaticBlackboard:public CombatStaticBlackboard<CombatBehaviorStaticBlackboardBase<T,B> > {};
template<class T> class CombatBehaviorContext:public CombatBehaviorStaticBlackboard<T,CombatBehaviorContextBase> {};
struct SubgraphIdentifier;
extern "C" void SubgraphIdentifier_ctor_void(SubgraphIdentifier*);
struct SubgraphIdentifier {
    unsigned __int64 ulIdentifier;
    SubgraphIdentifier(){SubgraphIdentifier_ctor_void(this);}
};
class TESForm;
class TBO_InstanceData;
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Policy> class BSTSmartPointer {T* ptr;};
class BGSObjectInstance {
public:
    TESForm* pObject;
    BSTSmartPointer<TBO_InstanceData,BSTSmartPointerIntrusiveRefCount> spInstanceData;
    BGSObjectInstance(TESForm* object=0,TBO_InstanceData* data=0);
};
class BGSEquipIndex {public:unsigned int uiIndex;BGSEquipIndex():uiIndex(~0u) {}};
template<class T> class NiPointer {T* ptr;public:NiPointer():ptr(0) {}};
class CombatAttackData;
class CombatMeleeAimController;
class CombatBehaviorContextMelee:public CombatBehaviorContext<CombatBehaviorContextMelee> {
public:
    BSTArray<CombatAttackData> AttackDataArray;
    BSTArray<CombatAttackData> ChargeAttackDataArray;
    enum ATTACK_TYPE {DEFAULT_ATTACK=0};
    ATTACK_TYPE eType;
    float fReach,fMinAttackDistance,fMaxAttackDistance,fSpeedMult;
    SubgraphIdentifier CurrentEquipmentSet;
    BGSObjectInstance Item;
    BGSEquipIndex EquipIndex;
    NiPointer<CombatMeleeAimController> spAimController;
    CombatBehaviorContextMelee();
};
// src: PC_PDB_2019 0x141164950
CombatBehaviorContextMelee::CombatBehaviorContextMelee()
    :eType(DEFAULT_ATTACK),fReach(-1.0f),fMinAttackDistance(-FLT_MAX),fMaxAttackDistance(-FLT_MAX),fSpeedMult(1.0f) {}
}   // namespace ns_CombatBehaviorContextMelee_ctor_void
