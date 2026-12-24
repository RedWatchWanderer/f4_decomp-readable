// Functions of game/ai/combat/CombatBehaviorLowCombat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <float.h>
#include <string.h>
#include <stdint.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x14115bbb0
namespace ns_lambda_3763db3e_ctor_CombatBehaviorLowCombat {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_CombatBehaviorLowCombat(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_CombatBehaviorLowCombat

// @f4 0x14115bbd0
namespace ns_lambda_3763db3e_operator_call_CombatBehaviorLowCombat {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_CombatBehaviorLowCombat(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_CombatBehaviorLowCombat(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_CombatBehaviorLowCombat

// @f4 0x14115bc10
namespace ns_lambda_3917b636_ctor_CombatBehaviorLowCombat {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor_CombatBehaviorLowCombat(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_lambda_3917b636_ctor_CombatBehaviorLowCombat

// @f4 0x14115bc20
namespace ns_lambda_3917b636_operator_call_CombatBehaviorLowCombat {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_operator_call_CombatBehaviorLowCombat(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_3917b636_operator_call_CombatBehaviorLowCombat

// @f4 0x14115bc70
namespace ns_lambda_4b841932_operator_call_CombatBehaviorLowCombat {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_4;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_operator_call_CombatBehaviorLowCombat(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_4;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_CombatBehaviorLowCombat

// @f4 0x14115c040
namespace ns_CombatBehaviorPursueTarget_Update {
struct CombatBehaviorThread;

// src: PDB 1.10.155 (CombatBehaviorThread::Ascend)
void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

struct CombatPath
{
	virtual void VFunc00();
	virtual void VFunc08();
	virtual void VFunc10();
	virtual void VFunc18();
	virtual void VFunc20();
	virtual void Update(); // 0x28
	char pad08[0x0C];
	int eState; // 0x14
};

struct CombatBehaviorPursueTarget
{
	CombatPath* path; // NiPointer<CombatPath> spPath, src: PDB 1.10.155
};

// src: PDB 1.10.155 (CombatBehaviorPursueTarget::Update)
void CombatBehaviorPursueTarget_Update(CombatBehaviorPursueTarget* self)
{
	self->path->Update();
	if ((unsigned int)(self->path->eState - 1) > 3)
	{
		extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
		CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
	}
}
}   // namespace ns_CombatBehaviorPursueTarget_Update

// @f4 0x14115c0c0
namespace ns_CombatBehaviorPursueTarget_LoadGame {
// src: reasoned — BSAutoQueuedResource-style shared-pointer assignment (lock inc/dec + virtual release slot 1)
struct Res {
    virtual void slot0() {}
    virtual void slot1() {}
    volatile long ref;   // +0x08
};

struct Holder {
    Res* ptr;       // +0x00
};

extern "C" Res* CombatObjectT_Load_CombatObject(Res*);

void CombatBehaviorPursueTarget_LoadGame(Holder* self, Res* p)
{
    Res* np = CombatObjectT_Load_CombatObject(p);
    Res* old = self->ptr;
    if (old == np) return;
    if (np) _InterlockedIncrement(&np->ref);
    self->ptr = np;
    if (old) {
        if (_InterlockedDecrement(&old->ref) == 0)
            old->slot1();
    }
}
}   // namespace ns_CombatBehaviorPursueTarget_LoadGame

// @f4 0x14115c150
namespace ns_lambda_e0e23801_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_e0e23801_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_e0e23801_operator_call

// @f4 0x14115c1c0
namespace ns_lambda_c48594d8_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_c48594d8_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_c48594d8_operator_call

// @f4 0x14115c230
namespace ns_lambda_9bdb7ca2_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int lambda_9bdb7ca2_operator_call(Node** a, Node* b) {
    if ((b->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[b->type][n->type](b, n) != ((b->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_lambda_9bdb7ca2_operator_call

// @f4 0x14115c9e0
namespace ns_lambda_c7c79430_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* apList, void* apObject, unsigned int auiValue);

bool lambda_c7c79430_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_c7c79430_operator_call

// @f4 0x14115ca60
namespace ns_lambda_6e8edd80_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS;
void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6e8edd80_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_lambda_6e8edd80_operator_call

// @f4 0x14115caf0
namespace ns_lambda_5ae8a7b0_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_5ae8a7b0_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_5ae8a7b0_operator_call

// @f4 0x14115cb10
namespace ns_lambda_5ae8a7b0_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool lambda_5ae8a7b0_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_5ae8a7b0_helper_func_cdecl

// @f4 0x14115cb60
namespace ns_lambda_1a5629dd_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a5629dd_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_1a5629dd_operator_call

// @f4 0x14115cbb0
namespace ns_lambda_1a5629dd_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_1a5629dd_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_1a5629dd_helper_func_cdecl

// @f4 0x14115cce0
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* aSub);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* aSub);

struct Self
{
    float (*m_pfn0)(void* a1, void* a2);
    char m_sub8[0x08];
    float m_f10;
};

int CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat(Self* self)
{
    void* a = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor((char*)self + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor((char*)self + 8);
    float r = self->m_pfn0(b, a);
    return !(r >= self->m_f10);
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat

// @f4 0x14115cd80
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_3 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatGroup(owner).
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_3(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatGroup(owner));
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_3

// @f4 0x14115cda0
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_4 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatState(owner).
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_4(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner));
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_4

// @f4 0x14115cdc0
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_5 {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);
typedef uint64_t (*MemberCallback_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_5(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_5

// @f4 0x14115ce00
namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_6 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct NegatedCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(NegatedCallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentCombatState(owner), else 0.
uint32_t CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_6(NegatedCallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner)) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_6

// @f4 0x14115ce30
namespace ns_CombatBehaviorMemberFunc1_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);
typedef uint64_t (*MemberCallback_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorMemberFunc1_operator_cast_unsigned_int_unsigned_int(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(callResult361));
}
}   // namespace ns_CombatBehaviorMemberFunc1_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat

// @f4 0x14115ce70
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatGroup(owner).
uint32_t CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatGroup(owner));
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat

// @f4 0x14115ce90
namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_2 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct OwnerCallbackHolder {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(OwnerCallbackHolder* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's callback applied to CombatBehaviorController_GetCurrentCombatState(owner).
uint32_t CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_2(OwnerCallbackHolder* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner));
}
}   // namespace ns_CombatBehaviorMemberFunc_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_2

// @f4 0x14115ceb0
namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);
typedef uint64_t (*MemberCallback_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(arg1 + 0x8);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback_24*>(arg1))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat

// @f4 0x14115cef0
namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_2 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback first
struct NegatedCallbackOwner {
    bool (*test)(CallbackInput* input);   // 00
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(NegatedCallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns 1 when the owner's callback fails for CombatBehaviorController_GetCurrentCombatState(owner), else 0.
uint32_t CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_2(NegatedCallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner)) ? 0 : 1;
}
}   // namespace ns_CombatBehaviorUnaryExpression_operator_cast_unsigned_int_unsigned_int_CombatBehaviorLowCombat_2

// @f4 0x14115cf20
namespace ns_CombatBehaviorFunc2_operator_cast_float_float_CombatBehaviorLowCombat {
extern "C" void* CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(void* self);
extern "C" void* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* self);

extern "C" void CombatBehaviorFunc2_operator_cast_float_float_CombatBehaviorLowCombat(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* a = CombatBehaviorTree_CombatBehaviorTarget_operator_cast_Actor(p + 9);
    void* b = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(p + 8);
    void (*fn)(void*, void*) = reinterpret_cast<void (*)(void*, void*)>(*reinterpret_cast<void**>(self));
    fn(b, a);
}
}   // namespace ns_CombatBehaviorFunc2_operator_cast_float_float_CombatBehaviorLowCombat

// @f4 0x14115cf60
namespace ns_CombatBehaviorExpression_operator_cast_float_CombatBehaviorLowCombat {
class Actor;
class TESObjectREFR;

class CombatBehaviorTree {
public:
    class CombatBehaviorAttacker {};
    class CombatBehaviorTarget {};
};

struct OpLessThan;

template <class Function, class First, class Second>
class CombatBehaviorFunc2 {
    Function function;
    First first;
    Second second;
};

template <class Left, class Right, class Operation>
class CombatBehaviorBinaryExpression {
public:
    CombatBehaviorBinaryExpression(const Left& left, const Right& right) : left(left), right(right) {}

private:
    Left left;
    Right right;
};

template <class Value>
class CombatBehaviorExpression {
public:
    explicit CombatBehaviorExpression(const Value& value) : value(value) {}

    template <class Right>
    CombatBehaviorExpression<CombatBehaviorBinaryExpression<Value, Right, OpLessThan> >
    operator<(const Right& arValue1);

private:
    Value value;
};

typedef float (*ReferenceDistance)(const TESObjectREFR*, const TESObjectREFR*);
typedef CombatBehaviorFunc2<ReferenceDistance, CombatBehaviorTree::CombatBehaviorAttacker,
                            CombatBehaviorTree::CombatBehaviorTarget> DistanceFunction;
typedef CombatBehaviorBinaryExpression<DistanceFunction, float, OpLessThan> DistanceComparison;

// src: PC_PDB_2019 0x14115cf60
template <>
template <>
CombatBehaviorExpression<DistanceComparison>
CombatBehaviorExpression<DistanceFunction>::operator< <float>(const float& arValue1)
{
    return CombatBehaviorExpression<DistanceComparison>(DistanceComparison(value, arValue1));
}
}   // namespace ns_CombatBehaviorExpression_operator_cast_float_CombatBehaviorLowCombat

// @f4 0x14115cfc0
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat

// @f4 0x14115cfe0
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_2 {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_2(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_2(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_2(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_2

// @f4 0x14115d000
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_3 {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_3(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_3(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_3(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_3

// @f4 0x14115d020
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_4 {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_4(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_4(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_4(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_4

// @f4 0x14115d040
namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_5 {
void CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_5(void* apThis);

void* CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_5(void* apThis)
{
	CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_5(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorTree_AddValueNode_CombatBehaviorLowCombat_5

// @f4 0x14115d170
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_2 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_21;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_BSFixedString_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_2(void* result, const char* name, void** value, Owner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_21;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_BSFixedString_2(&owner->field_08, BSFixedString_ctor_char(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf_char_u_int64_char(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_2

// @f4 0x14115d260
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_3 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_17;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_BSFixedString_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_3(void* result, const char* name, void** value, Owner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_17;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_BSFixedString_2(&owner->field_08, BSFixedString_ctor_char(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf_char_u_int64_char(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_3

// @f4 0x14115d450
namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_5 {
struct Allocator {
    uint32_t state;
};

struct FixedString {
    const char* data;
};

struct Node {
    void* vtable;
    char field_08[0x20];
    void* field_28;
    void* field_30;
};

struct Owner {
    char field_00[8];
    FixedString field_08;
};

extern Allocator MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeValueNodeT_vftable_20;

void MemoryManager_UpdateInitState(Allocator* allocator, int* guard);
void* MemoryManager_Allocate(Allocator* allocator, size_t size, uint32_t alignment, bool flag);
void CombatBehaviorTreeNode_ctor(Node* node);
FixedString* BSFixedString_ctor_char(FixedString* string, const char* text);
void BSFixedString_operator_assign_BSFixedString_2(FixedString* target, FixedString* source);
void BSFixedString_dtor(FixedString* string);
int BSsprintf_char_u_int64_char(char* buffer, size_t size, const char* format, ...);
void CombatBehaviorTree_AddNode(void* result, const char* text, Node* node);

// Builds a node, registers the name on the owner and hands the node to the result.
void* CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_5(void* result, const char* name, void** value, Owner* owner)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Node* memory = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x38, 0, false));
    Node* node;
    if (memory) {
        CombatBehaviorTreeNode_ctor(memory);
        memory->vtable = &CombatBehaviorTreeValueNodeT_vftable_20;
        memory->field_28 = owner;
        memory->field_30 = *value;
        node = memory;
    } else {
        node = 0;
    }
    FixedString string;
    BSFixedString_operator_assign_BSFixedString_2(&owner->field_08, BSFixedString_ctor_char(&string, name));
    BSFixedString_dtor(&string);
    char buffer[0x104];
    BSsprintf_char_u_int64_char(buffer, 0x104, "ValueNode - %s", name);
    CombatBehaviorTree_AddNode(result, buffer, node);
    return result;
}
}   // namespace ns_CombatBehaviorTree_AddValueNodeT_CombatBehaviorLowCombat_5

// @f4 0x14115d540
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAttackLow {
// A growable buffer with its used size at +0x0c.  src: reasoned name
struct Buffer {
    char unknown000[0xc];
    uint32_t size;
};

// Where a reserved field lives.  src: reasoned name
struct Cursor {
    Buffer* buffer;
    uint32_t offset;
};

void CombatBehaviorStack_CheckBuffer(Buffer* buffer, uint32_t size);

// Reserves four bytes at the end and returns where they are.
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorAttackLow(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorAttackLow

// @f4 0x14115d590
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPursueTarget {
struct Elem8 { uint64_t unk00_64; };

struct Iter {
    void* arr;
    uint32_t off;
    Iter(void* a, uint32_t o) : arr(a), off(o) {}
};

struct Arr {
    uint8_t* data;
    uint32_t cap;
    uint32_t sizeBytes;

    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);
    Iter CombatBehaviorStack_Allocate_CombatBehaviorPursueTarget();
};

// src: reasoned name (reserve 8 bytes, append element, return iterator)
Iter Arr::CombatBehaviorStack_Allocate_CombatBehaviorPursueTarget() {
    uint32_t newSize = sizeBytes + 8;
    CombatBehaviorStack_CheckBuffer(newSize);
    uint32_t oldSize = sizeBytes;
    Iter it(this, oldSize);
    sizeBytes = newSize;
    Elem8* p = reinterpret_cast<Elem8*>(data + oldSize);
    if (p) {
        p->unk00_64 = 0;
    }
    return it;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorPursueTarget

// @f4 0x14115d690
namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorLowCombat {
struct Pair {
    void* first;
    uint64_t second;
};

// CombatBehaviorTree_CreateExpression_CombatBehaviorLowCombat: returns a pair holding the given pointer, copied from a local.  src: reasoned name (placeholder kept)
Pair* CombatBehaviorTree_CreateExpression_CombatBehaviorLowCombat(Pair* result, void* first)
{
    Pair local;
    local.first = first;
    *result = local;
    return result;
}
}   // namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorLowCombat

// @f4 0x14115d6b0
namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorLowCombat_2 {
// A saved pair of 64-bit values copied around by the engine.  src: reasoned name
// (the two-word payload and the "return the destination" convention identify it).
struct SavedPair {
    uint64_t first;
    uint64_t second;

    SavedPair(uint64_t initialFirst) : first(initialFirst) {}
};

// Copies the saved pair into the destination object and returns that object.
SavedPair* CopySavedPair(SavedPair* self, uint64_t value) {
    SavedPair saved(value);
    self->first = saved.first;
    self->second = saved.second;
    return self;
}
}   // namespace ns_CombatBehaviorTree_CreateExpression_CombatBehaviorLowCombat_2

// @f4 0x14115d6f0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAttackLow {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorAttackLow;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorAttackLow

// @f4 0x14115d760
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPursueTarget {
extern int MemoryManager_Instance_uiinitFence;   // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;  // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state) throw();
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned) throw();
void* CombatBehaviorTreeNode_ctor(void* node) throw();  // CombatBehaviorTreeNode::CombatBehaviorTreeNode()

// src: RTTI. Fields are set up by its out-of-line constructor.
class __declspec(novtable) CombatBehaviorTreeNode {
public:
    CombatBehaviorTreeNode() { CombatBehaviorTreeNode_ctor(this); }
    virtual ~CombatBehaviorTreeNode();

    static void* operator new(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    }
    static void operator delete(void* block);

    const char* name;              // 08 (BSFixedString)
    CombatBehaviorTreeNode* parent; // 10
    void* children;                 // 18
    uint32_t childCount;            // 20
};

// src: RTTI
template <class Behavior>
class __declspec(novtable) CombatBehaviorTreeNodeObjectBase : public CombatBehaviorTreeNode {
};

class CombatBehaviorPursueTarget;

// src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject : public CombatBehaviorTreeNodeObjectBase<Behavior> {
public:
    virtual ~CombatBehaviorTreeNodeObject();

    static CombatBehaviorTreeNode* Create();
};

// src: reasoned name (allocates a new tree node running the behavior)
template <class Behavior>
CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<Behavior>::Create()
{
    return new CombatBehaviorTreeNodeObject<Behavior>();
}

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorPursueTarget>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorPursueTarget

// @f4 0x14115d7e0
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorPursueTarget {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorStack_Deallocate_CombatBehaviorPursueTarget(PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorPursueTarget

// @f4 0x14115da00
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_ctor

// @f4 0x14115da30
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_ctor

// @f4 0x14115da60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_ctor

// @f4 0x14115da90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_ctor

// @f4 0x14115dac0
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x20];
	unsigned __int64 u28;
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned __int64 u40;
	unsigned __int64 u48;
};

struct Arg1
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	unsigned __int64 u18;
};

extern void* CombatBehaviorTreeValueNodeT_vftable_19[];
void CombatBehaviorTreeNode_ctor();

Object* CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat(Object* apThis, Arg1* apArg1, unsigned __int64 auiArg2)
{
	CombatBehaviorTreeNode_ctor();
	apThis->u28 = auiArg2;
	apThis->pVtable = CombatBehaviorTreeValueNodeT_vftable_19;
	apThis->u30 = apArg1->u0;
	apThis->u38 = apArg1->u8;
	apThis->u40 = apArg1->u10;
	apThis->u48 = apArg1->u18;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat

// @f4 0x14115db20
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_2 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115db20 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_21[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatGroup@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115db20* ConstructCombatBehaviorTreeValueNodeT(CombatBehaviorTreeValueNodeT_14115db20* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_21;
    object->expression = expression;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_2

// @f4 0x14115db70
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_3 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115db70 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_17[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115db70* ConstructCombatBehaviorTreeValueNodeT(CombatBehaviorTreeValueNodeT_14115db70* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_17;
    object->expression = expression;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_3

// @f4 0x14115dbc0
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_4 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc16 {
    void* function;
    uintptr_t adjustor;
};
struct CombatBehaviorTreeValueNodeT_14115dbc0 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc16 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_18[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc1@VCombatController@@P81@EBA_NPEAVActor@@@ZVCombatBehaviorAttacker@CombatBehaviorTree@@@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115dbc0* ConstructCombatBehaviorTreeValueNodeT(CombatBehaviorTreeValueNodeT_14115dbc0* object, const CombatBehaviorExpressionMemberFunc16& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_18;
    object->expression = expression;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_4

// @f4 0x14115dc10
namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_5 {
// CombatBehaviorTreeValueNodeT<I, CombatBehaviorExpression<...>>: a behavior tree node that evaluates a bound
// member-function expression.  src: RTTI
struct CombatBehaviorExpressionMemberFunc8 {
    void* function;
};
struct CombatBehaviorTreeValueNodeT_14115dc10 {
    const void* const* vtable;
    uint8_t node[0x20];
    void* value;
    CombatBehaviorExpressionMemberFunc8 expression;
};

// vtable of this CombatBehaviorTreeValueNodeT instantiation (src: RTTI)
extern const void* const CombatBehaviorTreeValueNodeT_vftable_20[];
// CombatBehaviorTreeNode base constructor
void CombatBehaviorTreeNode_ctor(void* node);

// src: RTTI: constructor of
// ??_7?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@@@@@6B@
CombatBehaviorTreeValueNodeT_14115dc10* ConstructCombatBehaviorTreeValueNodeT(CombatBehaviorTreeValueNodeT_14115dc10* object, const CombatBehaviorExpressionMemberFunc8& expression, void* value)
{
    CombatBehaviorTreeNode_ctor(object);
    object->value = value;
    object->vtable = CombatBehaviorTreeValueNodeT_vftable_20;
    object->expression = expression;
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_ctor_CombatBehaviorLowCombat_5

// @f4 0x14115dca0
namespace ns_CombatBehaviorTreeLowCombat_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeLowCombat {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeLowCombat (src: RTTI)
extern const void* const CombatBehaviorTreeLowCombat_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "LowCombat": constructor of CombatBehaviorTreeLowCombat
CombatBehaviorTreeLowCombat* ConstructCombatBehaviorTreeLowCombat(CombatBehaviorTreeLowCombat* tree)
{
    CombatBehaviorTree_ctor(tree, "LowCombat");
    tree->vtable = CombatBehaviorTreeLowCombat_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeLowCombat_ctor

// @f4 0x14115ddc0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLowCombat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObject;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>* object);  // CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>'s vtable, .?AV?$CombatBehaviorTreeNodeObject@VCombatBehaviorAttackLow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObject<CombatBehaviorAttackLow>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLowCombat

// @f4 0x14115de20
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLowCombat_2 {
struct MemoryManager;
struct CombatPursueTargetNode;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatPursueTargetNode* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct CombatPursueTargetNode
{
    CombatPursueTargetNode* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLowCombat(uint32_t flags);
};

CombatPursueTargetNode* CombatPursueTargetNode::CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLowCombat(uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorLowCombat_2

// @f4 0x14115de80
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLowCombat {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttackLow@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLowCombat

// @f4 0x14115dee0
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLowCombat_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* object);  // CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable, .?AV?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorPursueTarget@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorLowCombat_2

// @f4 0x14115df40
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat {
struct CombatObject;
struct MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void CombatBehaviorTreeNode_dtor(CombatObject* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* object, bool aligned);

CombatObject* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat(CombatObject* object, uint32_t flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat

// @f4 0x14115dfa0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_2 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatGroup;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatGroup@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatGroup, bool (CombatGroup::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_2

// @f4 0x14115e000
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_3 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatState;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_3

// @f4 0x14115e060
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_4 {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_2(void* apArg1, int apArg2)
{
    CombatBehaviorTreeNode_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_4

// @f4 0x14115e0c0
namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_5 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatState;

struct OpNot;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeValueNodeT;

template <class T0, class T1> class CombatBehaviorUnaryExpression;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>* object);  // CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>'s vtable, .?AV?$CombatBehaviorTreeValueNodeT@IV?$CombatBehaviorExpression@V?$CombatBehaviorUnaryExpression@V?$CombatBehaviorMemberFunc@VCombatState@@P81@EBA_NXZ@@UOpNot@@@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatState, bool (CombatState::*)() const>, OpNot>>>* object, unsigned int flags)
{
    CombatBehaviorTreeNode_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_scalar_deleting_dtor_CombatBehaviorLowCombat_5

// @f4 0x14115e120
namespace ns_CombatBehaviorPursueTarget_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* CombatBehaviorPursueTarget_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_CombatBehaviorPursueTarget_scalar_deleting_dtor

// @f4 0x14115e190
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Abort

// @f4 0x14115e1c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* node)
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Abort

// @f4 0x14115e1f0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_Enter {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_Enter(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAttackLow_Enter

// @f4 0x14115e220
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_Enter {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorPursueTarget_Enter(void* self);

struct Target {
    uint8_t* data;
    uint32_t unk08;
    uint32_t size;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

extern "C" void CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_Enter(void* unused_rcx, Target* self)
{
    uint32_t newSize = self->size + 8;
    CombatBehaviorStack_CheckBuffer(self, newSize);
    uint32_t oldSize = self->size;
    self->size = newSize;
    uint8_t* slot = self->data + oldSize;
    if (slot != nullptr) {
        *reinterpret_cast<uint64_t*>(slot) = 0;
    }
    void* tail = self->data + self->unk120;
    CombatBehaviorPursueTarget_Enter(tail);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorPursueTarget_Enter

// @f4 0x14115e270
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Exit {
// Virtual function slot 3 of ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorAttackLow
// (RTTI): lowers the signed counter at +0x0C of the node it is given by four.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Exit

// @f4 0x14115e280
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Exit {
// src: modding community (NiRefObject: the reference count at +8; DeleteThis is vtable slot 1)
class PopStackObject {
public:
    virtual ~PopStackObject();
    virtual void DeleteThis();

    volatile long refCount;  // 08
};

// src: reasoned layout from this function: a 8-byte stack element, a reference-counted pointer first
struct PopStackElement8 {
    PopStackObject* object;  // 00

    ~PopStackElement8() throw()
    {
        PopStackObject* released = object;
        if (released && _InterlockedDecrement(&released->refCount) == 0) {
            released->DeleteThis();
        }
    }
};

// src: reasoned layout from this function: a byte stack (data, capacity, used size)
struct PopStack8 {
    uint8_t* data;       // 00
    uint32_t capacity;   // 08
    uint32_t size;       // 0C
};

// src: the function's name is not known. Pops the stack's last 8-byte element: releases its pointer and shrinks the
// size.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Exit(void* owner, PopStack8* stack)
{
    reinterpret_cast<PopStackElement8*>(stack->data + static_cast<uint32_t>(stack->size - static_cast<uint32_t>(sizeof(PopStackElement8))))->~PopStackElement8();
    stack->size -= sizeof(PopStackElement8);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Exit

// @f4 0x14115e2c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_101;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_79[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_101 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_101 = CombatBehaviorTreeNodeObjectBase_local_static_guard_101 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_79, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_79;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_GetClassType

// @f4 0x14115e320
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_102;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_80[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_102 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_102 = CombatBehaviorTreeNodeObjectBase_local_static_guard_102 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_80, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_80;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_GetClassType

// @f4 0x14115e380
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_101;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_79[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_101 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_101 = CombatBehaviorTreeNodeObjectBase_local_static_guard_101 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_79, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat);
    }
    return CombatBehaviorTreeNodeObjectBase_type_79;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_GetType

// @f4 0x14115e3e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_102;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_80[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_102 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_102 = CombatBehaviorTreeNodeObjectBase_local_static_guard_102 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_80, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_80;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_GetType

// @f4 0x14115e440
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat {
// src: RTTI
class Actor;

namespace CombatBehaviorTree
{
	// src: PC_PDB_2019 0x1410c97a0
	class CombatBehaviorAttacker
	{
	public:
		operator Actor*() const;  // src: PC_PDB_2019 0x1410c97a0
	};

	// src: PC_PDB_2019 0x1410c9860
	class CombatBehaviorTarget
	{
	public:
		operator Actor*() const;  // src: PC_PDB_2019 0x1410c9860
	};
}

// src: PC_PDB_2019 0x14115e440
class CombatState
{
public:
	bool IsFlagSet() const;
};

CombatState* CombatBehaviorController_GetCurrentCombatState();

struct Func2
{
	float (*m_func)(const Actor*, const Actor*);
	CombatBehaviorTree::CombatBehaviorAttacker m_attacker;
	CombatBehaviorTree::CombatBehaviorTarget m_target;
};

struct Node
{
	void* m_vtable;
	unsigned char m_base[0x28];
	bool (CombatState::*m_stateFunc)() const;
	Func2 m_measure;
	float m_value;
};

// Behaviour node value: true when the combat state check fails and the
// attacker-to-target measure is below the node's threshold.
static bool Evaluate(const Node* node)
{
	return !(CombatBehaviorController_GetCurrentCombatState()->*node->m_stateFunc)() && !(node->m_measure.m_func(node->m_measure.m_attacker, node->m_measure.m_target) >= node->m_value);
}

unsigned int CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat(const Node* node)
{
	return Evaluate(node);
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat

// @f4 0x14115e4a0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_2 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback at +0x30
struct CallbackOwner {
    uint8_t unk00[0x30];
    bool (*test)(CallbackInput* input);   // 30
};

CallbackInput* CombatBehaviorController_GetCurrentCombatGroup(CallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's +0x30 callback applied to CombatBehaviorController_GetCurrentCombatGroup(owner).
uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_2(CallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatGroup(owner));
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_2

// @f4 0x14115e4c0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_3 {
class CallbackInput;

// src: reasoned layout from this function: an object holding a test callback at +0x30
struct CallbackOwner {
    uint8_t unk00[0x30];
    bool (*test)(CallbackInput* input);   // 30
};

CallbackInput* CombatBehaviorController_GetCurrentCombatState(CallbackOwner* owner);   // the input for the test

// src: the function's name is not known. Returns the owner's +0x30 callback applied to CombatBehaviorController_GetCurrentCombatState(owner).
uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_3(CallbackOwner* owner)
{
    return owner->test(CombatBehaviorController_GetCurrentCombatState(owner));
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_3

// @f4 0x14115e4e0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_4 {
uint64_t CombatBehaviorController_GetCurrentCombatController();
uint64_t CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(uint64_t);
typedef uint64_t (*MemberCallback_24)(uint64_t, uint64_t);

uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_4(uint64_t arg1)
{
    const uint64_t callResult131 = CombatBehaviorController_GetCurrentCombatController();
    const uint64_t callResult251 = CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(arg1 + 0x38);
    const uint64_t callResult361 = (*reinterpret_cast<const MemberCallback_24*>(arg1 + 0x30))(callResult131, callResult251);
    return static_cast<uint32_t>(static_cast<uint8_t>(static_cast<uint8_t>(callResult361) == 0));
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_4

// @f4 0x14115e520
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5 {
class __single_inheritance CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Target;
typedef bool (CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Target::*CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Method)();

struct CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Call;
CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Target* CombatBehaviorController_GetCurrentCombatState(CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Call* call);

// Reasoned: a negated bound member call (method at 0x30).
struct CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Call
{
    uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5();

    uint8_t              unk00[0x30];
    CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Method method; // 0x30
};

uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5_Call::CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5()
{
    return !(CombatBehaviorController_GetCurrentCombatState(this)->*method)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorLowCombat_5

// @f4 0x14115e550
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_LoadGame

// @f4 0x14115e580
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void* CombatObjectT_Load_CombatObject(void* self);

struct Cls {
    void* unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x110];
    uint32_t unk120;
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_LoadGame(Cls* self, Cls* obj, void* arg)
{
    uint32_t ebx = obj->unk0c + 8;
    CombatBehaviorStack_CheckBuffer(obj, ebx);
    uint32_t old = obj->unk0c;
    obj->unk0c = ebx;
    uint8_t* rcx = static_cast<uint8_t*>(obj->unk00) + old;
    if (rcx != nullptr) {
        *reinterpret_cast<void**>(rcx) = nullptr;
    }
    uint8_t* rbx = static_cast<uint8_t*>(obj->unk00) + obj->unk120;
    void* rax = CombatObjectT_Load_CombatObject(arg);
    void* rcx2 = *reinterpret_cast<void**>(rbx);
    if (rcx2 != rax) {
        if (rax != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(rax)->refCount);
        }
        *reinterpret_cast<void**>(rbx) = rax;
        if (rcx2 != nullptr) {
            long v = _InterlockedDecrement(&reinterpret_cast<RefCounted*>(rcx2)->refCount);
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(rcx2);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(rcx2);
            }
        }
    }
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_LoadGame

// @f4 0x14115e600
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_SaveGame

// @f4 0x14115e610
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_SaveGame {
void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* apA, void* apB);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_SaveGame(void* apUnused, char* apThis, void* apArg)
{
	CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apArg, *reinterpret_cast<void**>(*reinterpret_cast<char**>(apThis) + *reinterpret_cast<unsigned int*>(apThis + 0x120)));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_SaveGame

// @f4 0x14115e630
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAttackLow_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Update(BehaviorThread* thread)
{
    CombatBehaviorAttackLow_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Update

// @f4 0x14115e640
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Update {
class CombatBehaviorPursueTarget {
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Update();

    uint8_t unknown08[0xc];
    uint32_t state;
};

// The behavior thread's node-object storage: each running node's object lives at an offset from the base.
struct CombatBehaviorThread {
    char* objectBase;
    uint8_t unknown008[0x118];
    uint32_t objectOffset;
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread; // current combat behavior thread

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

class CombatBehaviorPursueTargetNode {
public:
    void UpdateObject(CombatBehaviorThread* thread);
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget> vtable slot 4); reasoned name
void CombatBehaviorPursueTargetNode::UpdateObject(CombatBehaviorThread* thread)
{
    CombatBehaviorPursueTarget** slot =
        reinterpret_cast<CombatBehaviorPursueTarget**>(thread->objectBase + thread->objectOffset);
    (*slot)->Update();
    if ((*slot)->state - 1 > 3)
        CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Update

// @f4 0x14115e6a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Validate {
class CombatBehaviorAttackLow;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAttackLow>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackLow_Validate

// @f4 0x14115e6b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Validate {
class CombatBehaviorPursueTarget;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPursueTarget>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPursueTarget_Validate

// @f4 0x142abe060
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorLowCombat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorLowCombat();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorLowCombat() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorLowCombat);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorLowCombat

// @f4 0x142abe090
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorLowCombat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorLowCombat()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorLowCombat

// @f4 0x142abe0a0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat

// @f4 0x142abe0b0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2

// @f4 0x142abe0c0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3 {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3();

void init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3

// @f4 0x142abe0d0
namespace ns_init_DEG_15_CombatBehaviorLowCombat {
extern float DEG_1_CombatBehaviorLowCombat;
extern float DEG_15_CombatBehaviorLowCombat;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorLowCombat()
{
    DEG_15_CombatBehaviorLowCombat = DEG_1_CombatBehaviorLowCombat * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorLowCombat

// @f4 0x142abe0f0
namespace ns_init_DEG_1_CombatBehaviorLowCombat {
extern float DEG_TO_RAD_CombatBehaviorLowCombat;
extern float DEG_1_CombatBehaviorLowCombat;

void init_DEG_1_CombatBehaviorLowCombat()
{
    DEG_1_CombatBehaviorLowCombat = DEG_TO_RAD_CombatBehaviorLowCombat;
}
}   // namespace ns_init_DEG_1_CombatBehaviorLowCombat

// @f4 0x142abe110
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorLowCombat {
extern unsigned char EmptyIdentifierSC_CombatBehaviorLowCombat[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorLowCombat()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_CombatBehaviorLowCombat, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorLowCombat

// @f4 0x142abe120
namespace ns_init_LowCombatTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeLowCombat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeLowCombat LowCombatTree;
// vtable of CombatBehaviorTreeLowCombat (src: RTTI)
extern const void* const CombatBehaviorTreeLowCombat_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_LowCombatTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "LowCombat": dynamic initializer of the global CombatBehaviorTreeLowCombat
void InitCombatBehaviorTreeLowCombat()
{
    CombatBehaviorTree_ctor(&LowCombatTree, "LowCombat");
    LowCombatTree.vtable = CombatBehaviorTreeLowCombat_vftable;
    atexit_atonexit(atexit_LowCombatTree);
}
}   // namespace ns_init_LowCombatTree

// @f4 0x142abe160
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorLowCombat {
extern float fHk2BSScaleSC_CombatBehaviorLowCombat;
extern float fBS2HkScaleSC_CombatBehaviorLowCombat;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorLowCombat()
{
    fBS2HkScaleSC_CombatBehaviorLowCombat = 1.0f / fHk2BSScaleSC_CombatBehaviorLowCombat;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorLowCombat

// @f4 0x142abe180
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorLowCombat {
extern float DEG_15_CombatBehaviorLowCombat;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorLowCombat;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorLowCombat()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorLowCombat = DEG_15_CombatBehaviorLowCombat;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorLowCombat

// @f4 0x142abe1a0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorLowCombat {
extern float DEG_1_CombatBehaviorLowCombat;
extern float fSmallAngleS_CombatBehaviorLowCombat;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorLowCombat()
{
    fSmallAngleS_CombatBehaviorLowCombat = DEG_1_CombatBehaviorLowCombat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorLowCombat

// @f4 0x142abe1c0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorLowCombat {
extern float DEG_1_CombatBehaviorLowCombat;
extern float fSmallAngleSpeedS_CombatBehaviorLowCombat;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorLowCombat()
{
    fSmallAngleSpeedS_CombatBehaviorLowCombat = DEG_1_CombatBehaviorLowCombat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorLowCombat

// @f4 0x142abe1e0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorLowCombat {
extern float fBS2HkScaleSC_CombatBehaviorLowCombat;
extern float vBS2HkScaleSC_CombatBehaviorLowCombat;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorLowCombat;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorLowCombat;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorLowCombat()
{
	vBS2HkScaleSC_CombatBehaviorLowCombat = fBS2HkScaleSC_CombatBehaviorLowCombat;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorLowCombat = fBS2HkScaleSC_CombatBehaviorLowCombat;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorLowCombat = fBS2HkScaleSC_CombatBehaviorLowCombat;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorLowCombat

// @f4 0x142abe210
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorLowCombat {
extern float fHk2BSScaleSC_CombatBehaviorLowCombat;
extern float vHk2BSScaleSC_CombatBehaviorLowCombat;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorLowCombat;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorLowCombat;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorLowCombat()
{
	vHk2BSScaleSC_CombatBehaviorLowCombat = fHk2BSScaleSC_CombatBehaviorLowCombat;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorLowCombat = fHk2BSScaleSC_CombatBehaviorLowCombat;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorLowCombat = fHk2BSScaleSC_CombatBehaviorLowCombat;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorLowCombat

// @f4 0x142bec840
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorLowCombat {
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorLowCombat

// @f4 0x142bec8a0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat

// @f4 0x142bec8b0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_2

// @f4 0x142bec8c0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_CombatBehaviorLowCombat_3

// @f4 0x142bec8d0
namespace ns_atexit_LowCombatTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LowCombatTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_LowCombatTree() { CombatBehaviorTree_dtor(&LowCombatTree); }
}   // namespace ns_atexit_LowCombatTree

// @f4 0x142bec8e0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_79;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_79); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat

// @f4 0x142bec8f0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat_2 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_80;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat_2() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_80); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorLowCombat_2
