// Functions of game/ai/combat/CombatBehaviorUsePotion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "NiRefObject.h"
#include "BSTArray.h"
#include "MemoryManager.h"

// @f4 0x1411d7140
namespace ns_CombatBehaviorUsePotion_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorUsePotion_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_3763db3e_ctor

// @f4 0x1411d7160
namespace ns_CombatBehaviorUsePotion_lambda_3763db3e_operator_call {
void BSTSmartPointerPrivate_IfHelperDummy();

typedef void (*BoolType)();

static inline BoolType ToBool(void* const* handle)
{
    return *handle == 0 ? 0 : &BSTSmartPointerPrivate_IfHelperDummy;
}

bool CombatBehaviorUsePotion_lambda_3763db3e_operator_call(void*** self, void** other)
{
    if (ToBool(other) == ToBool(self[0])) {
        *self[1] = other;
    }
    return *self[1] == 0;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_3763db3e_operator_call

// @f4 0x1411d71a0
namespace ns_CombatBehaviorUsePotion_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorUsePotion_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_3917b636_ctor

// @f4 0x1411d71b0
namespace ns_CombatBehaviorUsePotion_lambda_3917b636_operator_call {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatBehaviorUsePotion_lambda_3917b636_operator_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_3917b636_operator_call

// @f4 0x1411d7200
namespace ns_CombatBehaviorUsePotion_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorUsePotion_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorUsePotion_lambda_4b841932_operator_call

// @f4 0x1411d7250
namespace ns_CombatBehaviorContextUsePotion_ctor_CombatInventoryItem {
extern "C" void CombatBehaviorContextMagic_ctor_CombatInventoryItem(void* self);
extern "C" void BGSObjectInstance_ctor(void* result, void* src);

struct Cls {
    uint8_t unk00[0x20];
    void* ptr20;
};

struct Ref {
    void** vtable;
    volatile long refCount;
};

extern "C" Cls* CombatBehaviorContextUsePotion_ctor_CombatInventoryItem(Cls* self, uint8_t* src)
{
    CombatBehaviorContextMagic_ctor_CombatInventoryItem(self);
    void* result[2];
    BGSObjectInstance_ctor(result, src + 0x10);
    Ref* ref = static_cast<Ref*>(result[1]);
    self->ptr20 = result[0];
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = ref->vtable;
            typedef void (*Fn)(Ref*, int);
            reinterpret_cast<Fn>(vt[0])(ref, 1);
        }
    }
    return self;
}
}   // namespace ns_CombatBehaviorContextUsePotion_ctor_CombatInventoryItem

// @f4 0x1411d7400
namespace ns_CombatBehaviorContextUsePotion_CheckUsePotion {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, BSPointerHandle)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiBits(arHandle.uiBits) {}

    unsigned int uiBits;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle kHandle;
};

// A reference-counted object that can be reached through a handle (the low 10 bits of the count are references).
// src: PC_PDB_2019 (BSHandleRefObject)
class BSHandleRefObject : public NiRefObject
{
public:
    void DecRefCount()
    {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
};

// src: Gamebryo (NiPointer)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

class HandleManager;
class Actor;

// src: PC_PDB_2019 (BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    __declspec(noalias) static bool GetSmartPointer(const BSPointerHandle<T>& arHandle, NiPointer<T>& arSmartPointer) throw();
};

// src: PC_PDB_2019 (Actor: its BSHandleRefObject at 0x20)
class Actor
{
public:
    bool IsStartingAction() throw();
    bool IsMovementAnimationDriven() const throw();
    void DecRefCount() { kHandleRefObject.DecRefCount(); }

    char cFormData[0x20];
    BSHandleRefObject kHandleRefObject;   // 0x20
};

extern const BSPointerHandle<Actor> BSUntypedPointerHandle_21_5_hNull;   // the invalid actor handle

// A combat actor given either directly or by its handle (the handle only when there is no pointer).
struct CombatTargetPtrProxy
{
    CombatTargetPtrProxy(Actor* apActor, BSPointerHandle<Actor> ahActor) : pActor(apActor), hActor(apActor ? BSUntypedPointerHandle_21_5_hNull : ahActor) {}

    Actor* pActor;
    BSPointerHandle<Actor> hActor;
};

// The actor of a proxy, held for the scope.
class CombatTargetPtr
{
public:
    explicit CombatTargetPtr(const CombatTargetPtrProxy& arProxy)
    {
        if (arProxy.hActor.kHandle.uiBits)
        {
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(arProxy.hActor, spActor);
            pActor = spActor;
        }
        else
            pActor = arProxy.pActor;
    }
    Actor* operator->() const { return pActor; }

    NiPointer<Actor> spActor;
    Actor* pActor;
};

// src: PC_PDB_2019 (CombatController: the attacker handle at 0x68, the cached attacker at 0x178)
class CombatController
{
public:
    CombatTargetPtrProxy GetAttacker() const { return CombatTargetPtrProxy(pCachedAttacker, hAttacker); }

    char cControllerData[0x68];
    BSPointerHandle<Actor> hAttacker;       // 0x68
    char cControllerData2[0x178 - 0x6c];
    Actor* pCachedAttacker;                 // 0x178
};

// src: PC_PDB_2019 (the behavior tree's current context; its controller at 0x68)
struct CombatBehaviorTreeContext
{
    char cData[0x68];
    CombatController* pController;          // 0x68
};

// src: PC_PDB_2019 (CombatBehaviorThread: the tree context at 0x158)
struct CombatBehaviorThread
{
    char cData[0x158];
    CombatBehaviorTreeContext* pContext;    // 0x158
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;   // the thread's current combat behavior thread

class AlchemyItem;

// src: PC_PDB_2019 (CombatBehaviorContextUsePotion, 40 bytes: pPotion at 0x20)
class CombatBehaviorContextUsePotion
{
public:
    bool CheckUsePotion() const;

    char cContextData[0x20];
    AlchemyItem* pPotion;   // 0x20
};

// Whether the actor can drink a potion now: not starting an action and not driven by its movement animation.
// src: PC_PDB_2019 0x1411d7400
bool CombatBehaviorContextUsePotion::CheckUsePotion() const
{
    CombatTargetPtr spattacker(CombatBehaviorController_pCurrentThread->pContext->pController->GetAttacker());
    return !spattacker->IsStartingAction() && !spattacker->IsMovementAnimationDriven();
}
}   // namespace ns_CombatBehaviorContextUsePotion_CheckUsePotion

// @f4 0x1411d74e0
namespace ns_CombatBehaviorContextUsePotion_SaveGame {
struct Object;

struct Object
{
	char pad00[0x20];
	unsigned __int64 u20;
};

void CombatBehaviorContextMagic_SaveGame();
void BGSSaveGameBuffer_SaveFormID_TESForm(unsigned __int64, unsigned __int64, unsigned int);

void CombatBehaviorContextUsePotion_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	CombatBehaviorContextMagic_SaveGame();
	BGSSaveGameBuffer_SaveFormID_TESForm(auiArg1, apThis->u20, 0);
}
}   // namespace ns_CombatBehaviorContextUsePotion_SaveGame

// @f4 0x1411d7520
namespace ns_CombatBehaviorContextUsePotion_LoadGame {
// The object whose +0x20 slot receives the cast form.  src: reasoned name
struct Owner {
    char pad00[0x20];
    void* item;          // +0x20
};

// RTTI descriptors for the cast.  src: RTTI
extern "C" char AlchemyItem_RTTI_Type_Descriptor[];   // AlchemyItem
extern "C" char TESForm_RTTI_Type_Descriptor[];   // TESForm

extern "C" void CombatBehaviorContextMagic_LoadGame(Owner* self);
extern "C" void BGSLoadGameBuffer_LoadFormID(void* reader, uint32_t* id);
extern "C" void* TESForm_GetFormByNumericID(uint32_t id);
extern "C" void* RTDynamicCast(void* object, int32_t offset, void* sourceType, void* targetType, int32_t isReference);

// Reads the form id, resolves it and stores the alchemy item cast.
// src: RTTI
void CombatBehaviorContextUsePotion_LoadGame(Owner* self, void* reader)
{
    CombatBehaviorContextMagic_LoadGame(self);

    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    void* form = TESForm_GetFormByNumericID(id);
    void* item = RTDynamicCast(form, 0, TESForm_RTTI_Type_Descriptor, AlchemyItem_RTTI_Type_Descriptor, 0);

    self->item = item;
}
}   // namespace ns_CombatBehaviorContextUsePotion_LoadGame

// @f4 0x1411d7590
namespace ns_CombatBehaviorUsePotion_Enter {
// One frame of a behaviour thread's stack: where the frame's context lives in the stack buffer.
struct CombatBehaviorStackFrame {
    void* node;
    uint32_t contextOffset;
};

// The stack of a behaviour thread: a byte buffer for the contexts and the frames, kept inline while they fit.
struct CombatBehaviorStack {
    char* buffer;
    uint64_t bufferSize;
    uint32_t frameCapacity;
    uint32_t frameCount;

    CombatBehaviorStackFrame* GetFrames()
    {
        return (frameCapacity & 0x80000000) ? reinterpret_cast<CombatBehaviorStackFrame*>(&frames) : frames;
    }

    CombatBehaviorStackFrame* frames;
};

struct CombatBehaviorThread {
    void SetFailed(bool failed);
    void Ascend();

    char unknown000[0x128];
    CombatBehaviorStack* stack;
    uint32_t frameIndex;

    void* GetContext()
    {
        return stack->buffer + stack->GetFrames()[frameIndex].contextOffset;
    }
};

// The thread the behaviour tree is running on this thread.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehaviorContextUsePotion {
public:
    bool CheckUsePotion() const;
    bool UsePotion() const;
};

template <class Context>
class CombatBehaviorContextAction {
public:
    static Context* GetContext() { return static_cast<Context*>(CombatBehaviorController_pCurrentThread->GetContext()); }
};

class CombatBehaviorUsePotion : public CombatBehaviorContextAction<CombatBehaviorContextUsePotion> {
public:
    void Enter();
};

// src: PC_PDB_2019 0x1411d7590
void CombatBehaviorUsePotion::Enter()
{
    bool used = false;
    CombatBehaviorContextUsePotion* context = GetContext();
    if (context->CheckUsePotion() && context->UsePotion())
        used = true;
    CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
    thread->SetFailed(!used);
    thread->Ascend();
}
}   // namespace ns_CombatBehaviorUsePotion_Enter

// @f4 0x1411d7650
namespace ns_CombatBehaviorUsePotion_lambda_b646cb83_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorUsePotion_lambda_b646cb83_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_b646cb83_operator_call

// @f4 0x1411d7680
namespace ns_CombatBehaviorUsePotion_lambda_47e16576_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int CombatBehaviorUsePotion_lambda_47e16576_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_47e16576_operator_call

// @f4 0x1411d76a0
namespace ns_CombatBehaviorTreeUsePotion_Initialize {
struct BehaviorTree;
struct MemoryManager;
struct FixedString { const char* text; };
struct TreeNode {
    const void* dispatch;
    FixedString name;
    TreeNode* parent;
    TreeNode** children;
    uint32_t count, capacity;
};
struct TreeBranch : BSTArrayHeapAllocator, BSTArrayBase {
    void Release();
};
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
void BSTArrayBase_dtor(BSTArrayBase*);
inline void TreeBranch::Release() {
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
void* MemoryManager_Allocate(MemoryManager*, size_t, uint32_t, bool);
void CombatBehaviorTreeNode_ctor(TreeNode*);
TreeBranch* CombatBehaviorTree_AddNode(TreeBranch*, const char*, TreeNode*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_comma(TreeBranch*, TreeBranch*);
TreeBranch* CombatBehaviorTree_TreeBuilder_operator_index(TreeBranch*, TreeBranch*);
TreeNode* CombatBehaviorTree_TreeBuilder_GetNode(TreeBranch*);
void CombatBehaviorTreeNode_AddChild(TreeNode*, TreeNode*);
void CombatBehaviorTree_CreateTree(BehaviorTree*, TreeNode*);
FixedString* BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_operator_assign_2(FixedString*, const FixedString*);
void BSFixedString_dtor(FixedString*);
int FormatTextBuffer(char*, size_t, const char*, ...);

template<class T>
inline T* AllocateNode() {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return static_cast<T*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(T), 0, false));
}


struct IdleNode : TreeNode { float duration; };
struct EquipContext;
struct InventoryItem;
struct ContextNode : TreeNode { const InventoryItem* (*item)(EquipContext*); };
const InventoryItem* CombatBehaviorEquipContext_QEquippedItem(EquipContext*);
extern float fCombatMagicUsePotionWaitTime_uValue_str;
extern const char CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorUsePotion_vftable;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
extern const char CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
extern const char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextUsePotion;

void CombatBehaviorTreeUsePotion_Initialize(BehaviorTree* tree)
{
    float waitDuration = fCombatMagicUsePotionWaitTime_uValue_str;
    IdleNode* idle;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration = 0.25f;
        idle = storage;
    } else {
        idle = 0;
    }
    IdleNode* wait;
    if (IdleNode* storage = AllocateNode<IdleNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_vftable;
        storage->duration = waitDuration;
        wait = storage;
    } else {
        wait = 0;
    }
    TreeNode* usePotion;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorUsePotion_vftable;
        usePotion = storage;
    } else {
        usePotion = 0;
    }
    TreeNode* sequence;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorSequence_vftable;
        sequence = storage;
    } else {
        sequence = 0;
    }
    TreeNode* selector;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_vftable_CombatBehaviorFallbackSelector_NextChildSelector;
        selector = storage;
    } else {
        selector = 0;
    }
    TreeNode* repeat;
    if (TreeNode* storage = AllocateNode<TreeNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_vftable;
        repeat = storage;
    } else {
        repeat = 0;
    }
    ContextNode* context;
    if (ContextNode* storage = AllocateNode<ContextNode>()) {
        CombatBehaviorTreeNode_ctor(storage);
        storage->dispatch = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextUsePotion;
        storage->item = CombatBehaviorEquipContext_QEquippedItem;
        context = storage;
    } else {
        context = 0;
    }
    TreeBranch idleBranch;
    TreeBranch* idleResult = CombatBehaviorTree_AddNode(&idleBranch, "Use Potion Idle", idle);
    TreeBranch waitBranch;
    TreeBranch* waitResult = CombatBehaviorTree_AddNode(&waitBranch, "Use Potion Wait", wait);
    TreeBranch usePotionBranch;
    TreeBranch* usePotionResult = CombatBehaviorTree_AddNode(&usePotionBranch, "Use Potion", usePotion);
    TreeBranch* children1 = CombatBehaviorTree_TreeBuilder_operator_comma(usePotionResult, waitResult);
    TreeBranch sequenceBranch;
    TreeBranch* sequenceResult = CombatBehaviorTree_AddNode(&sequenceBranch, "Use Potion Sequence", sequence);
    TreeBranch* subtree2 = CombatBehaviorTree_TreeBuilder_operator_index(sequenceResult, children1);
    TreeBranch* children3 = CombatBehaviorTree_TreeBuilder_operator_comma(subtree2, idleResult);
    TreeBranch selectorBranch;
    TreeBranch* selectorResult = CombatBehaviorTree_AddNode(&selectorBranch, "Use Potion Selector", selector);
    TreeBranch* subtree4 = CombatBehaviorTree_TreeBuilder_operator_index(selectorResult, children3);
    TreeBranch repeatBranch;
    TreeBranch* repeatResult = CombatBehaviorTree_AddNode(&repeatBranch, "Use Potion Repeat", repeat);
    TreeBranch* subtree5 = CombatBehaviorTree_TreeBuilder_operator_index(repeatResult, subtree4);
    TreeBranch contextBranch;
    TreeBranch* contextResult = CombatBehaviorTree_AddNode(&contextBranch, "Use Potion Context", context);
    TreeBranch* subtree6 = CombatBehaviorTree_TreeBuilder_operator_index(contextResult, subtree5);
    TreeNode* root = CombatBehaviorTree_TreeBuilder_GetNode(subtree6);
    CombatBehaviorTree_CreateTree(tree, root);
    contextBranch.Release();
    repeatBranch.Release();
    selectorBranch.Release();
    sequenceBranch.Release();
    usePotionBranch.Release();
    waitBranch.Release();
    idleBranch.Release();
}
}   // namespace ns_CombatBehaviorTreeUsePotion_Initialize

// @f4 0x1411d7b50
namespace ns_CombatBehaviorUsePotion_lambda_1069aeac_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorUsePotion_lambda_1069aeac_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_1069aeac_operator_call

// @f4 0x1411d7bd0
namespace ns_CombatBehaviorUsePotion_lambda_d483b787_operator_call {
struct Manager
{
    uint8_t unk000[0x200];
    uint8_t queue[1]; // 0x200
};

extern Manager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, void* item, uint32_t id);

struct Visitor
{
    bool CombatBehaviorUsePotion_lambda_d483b787_operator_call(void* const& item);

    uint32_t id; // 0x00
};

// Queues the item under this visitor's id, when there is one; always asks to continue.
bool Visitor::CombatBehaviorUsePotion_lambda_d483b787_operator_call(void* const& item)
{
    if (item)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->queue, item, id);
    }
    return false;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_d483b787_operator_call

// @f4 0x1411d7c50
namespace ns_CombatBehaviorUsePotion_lambda_853ffc55_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorUsePotion_lambda_853ffc55_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_853ffc55_operator_call

// @f4 0x1411d7ce0
namespace ns_CombatBehaviorUsePotion_lambda_76e146c1_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorUsePotion_lambda_76e146c1_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_76e146c1_operator_call

// @f4 0x1411d7d00
namespace ns_CombatBehaviorUsePotion_lambda_76e146c1_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorUsePotion_lambda_76e146c1_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_76e146c1_helper_func_cdecl

// @f4 0x1411d7d50
namespace ns_CombatBehaviorUsePotion_lambda_e5d12aeb_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorUsePotion_lambda_e5d12aeb_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorUsePotion_lambda_e5d12aeb_operator_call

// @f4 0x1411d7da0
namespace ns_CombatBehaviorUsePotion_lambda_e5d12aeb_helper_func_cdecl {
struct FormRecord
{
    void* dispatch;
    uint32_t formId;
    volatile uint32_t stateFlags;
};

struct FormUpdates;
struct FormRegistry
{
    unsigned char registryState[0x100];

    FormUpdates* GetUpdates()
    {
        return reinterpret_cast<FormUpdates*>(this + 1);
    }
};
struct FormEvent
{
    FormRecord* form;
};

extern FormRegistry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(FormUpdates* updates, FormRecord* form);

inline void ProcessFormState(FormRecord* form, FormRegistry* registry)
{
    const uint32_t state = form->stateFlags & 0x70000000u;
    if (state == 0x10000000u || state == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(registry->GetUpdates(), form);
        (void)form->stateFlags;
    }
}

bool CombatBehaviorUsePotion_lambda_e5d12aeb_helper_func_cdecl(const FormEvent& event)
{
    ProcessFormState(event.form, BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    return true;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_e5d12aeb_helper_func_cdecl

// @f4 0x1411d7e20
namespace ns_CombatBehaviorUsePotion_lambda_8fb0ef9d_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorUsePotion_lambda_8fb0ef9d_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorUsePotion_lambda_8fb0ef9d_operator_call

// @f4 0x1411d7e70
namespace ns_CombatBehaviorUsePotion_lambda_8fb0ef9d_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorUsePotion_lambda_8fb0ef9d_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorUsePotion_lambda_8fb0ef9d_helper_func_cdecl

// @f4 0x1411d7ef0
namespace ns_CombatBehaviorUsePotion_lambda_b2865dc8_operator_call {
struct EntryFilter { const uint8_t* acceptedType; void** receiver; };
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(void* receiver, const void* const* entry);

int CombatBehaviorUsePotion_lambda_b2865dc8_operator_call(const EntryFilter* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_b2865dc8_operator_call

// @f4 0x1411d7f30
namespace ns_CombatBehaviorUsePotion_lambda_a349c38f_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int CombatBehaviorUsePotion_lambda_a349c38f_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return 1;
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_a349c38f_operator_call

// @f4 0x1411d7f70
namespace ns_CombatBehaviorUsePotion_lambda_c27b6f7b_operator_call {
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

uint32_t CombatBehaviorUsePotion_lambda_c27b6f7b_operator_call(Functor* self, Form** form)
{
    return (*self)(form);
}
}   // namespace ns_CombatBehaviorUsePotion_lambda_c27b6f7b_operator_call

// @f4 0x1411d8010
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion_CombatInventoryItem {
// A reference-counted object released through its deleting destructor.
struct RefCounted {
    virtual ~RefCounted();

    long refCount;
};

// A pointer together with the reference that keeps it alive.
struct Handle {
    void* pointer;
    RefCounted* reference;

    ~Handle()
    {
        RefCounted* held = reference;
        if (held && _InterlockedDecrement(&held->refCount) == 0)
            delete held;
    }
};

Handle BGSObjectInstance_ctor(void* source);

// One slot of the per-thread table: an offset from the table base.
struct Slot {
    uint64_t unk00;
    uint32_t offset;
};

// A table of slots with inline storage when the top bit of the size is set.
struct SlotTable {
    char* base;
    uint64_t unk08;
    uint32_t sizeFlags;
    uint32_t unk14;
    union {
        Slot* heap;
        Slot local[1];
    } slots;

    Slot* Slots() { return (sizeFlags & 0x80000000) ? slots.local : slots.heap; }

    // The address the slot at index points to.
    void* SlotData(uint32_t index) { return base + Slots()[index].offset; }
};

// The per-thread context: the slot table and the current slot index.
struct ThreadContext {
    char pad000[0x128];
    SlotTable* table;
    uint64_t index;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

// What the getter hands back: an object whose +0x10 member gives the handle.
struct Source {
    char pad00[0x10];
    char handleSource[8];
};

typedef Source** (*Getter)(void* slotData);

struct Header {
    uint32_t unk00;
    char pad04[0x18 - 4];
    uint32_t extraSize;
};

// A record written at the reserved place.
struct Record {
    char pad00[0x20];
    void* handlePointer;

    void CombatBehaviorContextMagic_ctor_CombatInventoryItem(Source* source);
};

struct Buffer;

// Where a reserved record lives: the buffer and the offset inside it.
struct Placement {
    Buffer* buffer;
    uint32_t offset;
};

// A growable byte buffer: data, capacity and the used size.
struct Buffer {
    Header* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    void CombatBehaviorStack_CheckBuffer(uint32_t size);
    Placement CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion(Getter* getter);

    char* data;
    uint32_t capacity;
    uint32_t used;
};

// Reserves room for a record (header plus extra bytes, 4-byte aligned) and fills it from the current thread's slot.
Placement Buffer::CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion(Getter* getter)
{
    uint32_t size = ((((BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic()->extraSize + 3) & ~3u) + 0x28) & ~3u) + used;
    CombatBehaviorStack_CheckBuffer(size);
    Placement placement;
    uint32_t offset = used;
    placement.buffer = this;
    placement.offset = offset;
    used = size;
    Record* record = (Record*)(data + offset);
    if (record) {
        ThreadContext* context = CombatBehaviorController_pCurrentThread;
        SlotTable* table = context->table;
        uint64_t index = context->index;
        Source* source = *(*getter)(table->SlotData((uint32_t)index));
        record->CombatBehaviorContextMagic_ctor_CombatInventoryItem(source);
        Handle handle = BGSObjectInstance_ctor(source->handleSource);
        record->handlePointer = handle.pointer;
    }
    return placement;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion_CombatInventoryItem

// @f4 0x1411d8120
namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorUsePotion {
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
Cursor* CombatBehaviorStack_Allocate_CombatBehaviorUsePotion(Buffer* buffer, Cursor* out)
{
    uint32_t newSize = buffer->size + 4;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->size;
    out->buffer = buffer;
    out->offset = offset;
    buffer->size = newSize;
    return out;
}
}   // namespace ns_CombatBehaviorStack_Allocate_CombatBehaviorUsePotion

// @f4 0x1411d8170
namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextUsePotion {
struct Node {
    void* vtable;
    uint8_t field_08[0x20];
    uint64_t field_28;
};

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern char CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextUsePotion;

extern void* MemoryManager_Allocate(void* heap, size_t size, int alignment, bool flag);
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void CombatBehaviorTreeNode_ctor(Node* node);

// Allocates and constructs a node holding a copy of the source value.
Node* CombatBehaviorTree_CreateContext_CombatBehaviorContextUsePotion(uint64_t* source)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Node* node = static_cast<Node*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x30, 0, false));
    if (node != 0) {
        CombatBehaviorTreeNode_ctor(node);
        node->vtable = &CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextUsePotion;
        node->field_28 = *source;
        return node;
    }
    return 0;
}
}   // namespace ns_CombatBehaviorTree_CreateContext_CombatBehaviorContextUsePotion

// @f4 0x1411d81f0
namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorUsePotion {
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

class CombatBehaviorUsePotion;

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

template CombatBehaviorTreeNode* CombatBehaviorTreeNodeObject<CombatBehaviorUsePotion>::Create();
}   // namespace ns_CombatBehaviorTree_CreateObject_CombatBehaviorUsePotion

// @f4 0x1411d8260
namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextUsePotion {
struct Buffer
{
    uint64_t data;
    uint8_t unknown008[4];
    uint32_t used;
};

struct AllocationInfo
{
    uint8_t unknown000[0x18];
    uint32_t blockSize;
};

const AllocationInfo* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

void CombatBehaviorContextMagic_dtor(uint64_t destination);

void CombatBehaviorStack_Deallocate_CombatBehaviorContextUsePotion(Buffer* object)
{
    const AllocationInfo* info = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    uint32_t block = (info->blockSize + 3) & 0xfffffffc;
    block += 0x28;
    uint64_t destination = object->data + (object->used - block);
    CombatBehaviorContextMagic_dtor(destination);
    uint32_t shrink = (block + 3) & 0xfffffffc;
    object->used -= shrink;
}
}   // namespace ns_CombatBehaviorStack_Deallocate_CombatBehaviorContextUsePotion

// @f4 0x1411d8320
namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextUsePotion {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

extern "C" uint32_t CombatBehaviorStack_GetObjectSize_CombatBehaviorContextUsePotion()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x28;
    return val;
}
}   // namespace ns_CombatBehaviorStack_GetObjectSize_CombatBehaviorContextUsePotion

// @f4 0x1411d8340
namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextUsePotion {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();

extern "C" uint32_t CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextUsePotion()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    val += 0x28;
    return val;
}
}   // namespace ns_CombatBehaviorStackUtilities_GetObjectSize_CombatBehaviorContextUsePotion

// @f4 0x1411d8380
namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextUsePotion {
extern void* CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextUsePotion[];
void CombatBehaviorTreeNode_ctor(void* apThis);

void** CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextUsePotion(void** apThis, void* const* apFunc)
{
	CombatBehaviorTreeNode_ctor(apThis);
	*apThis = CombatBehaviorTreeCreateContextNode1_vftable_CombatBehaviorContextUsePotion;
	apThis[5] = *apFunc;
	return apThis;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_ctor_CombatBehaviorContextUsePotion

// @f4 0x1411d83c0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_ctor {
// The object under construction: its vtable pointer comes first.
struct ConstructedObject
{
    const void* vtable;  // 0x00
};

// Base constructor of the object.
void CombatBehaviorTreeNode_ctor(ConstructedObject* object);

extern const char CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextUsePotion;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_ctor(ConstructedObject* object)
{
    CombatBehaviorTreeNode_ctor(object);
    object->vtable = &CombatBehaviorTreeCreateContextNode_vftable_CombatBehaviorContextUsePotion;
    return object;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_ctor

// @f4 0x1411d83f0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUsePotion_ctor {
struct DispatchObject { const void* dispatch; };
extern const char CombatBehaviorTreeNodeObject_CombatBehaviorUsePotion_vftable[];
void CombatBehaviorTreeNode_ctor(DispatchObject* self);

DispatchObject* CombatBehaviorTreeNodeObject_CombatBehaviorUsePotion_ctor(DispatchObject* self)
{
    CombatBehaviorTreeNode_ctor(self);
    self->dispatch = CombatBehaviorTreeNodeObject_CombatBehaviorUsePotion_vftable;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorUsePotion_ctor

// @f4 0x1411d8420
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_ctor {
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_ctor();
};
// Base class constructor.
void CombatBehaviorTreeNode_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_ctor()
{
    CombatBehaviorTreeNode_ctor(this);
    vftable = CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_vftable;
    return this;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_ctor

// @f4 0x1411d8450
namespace ns_CombatBehaviorContextUsePotion_ctor_CombatBehaviorUsePotion {
void CombatBehaviorContextMagic_ctor_CombatBehaviorMagic(void* apThis);

void* CombatBehaviorContextUsePotion_ctor_CombatBehaviorUsePotion(void* apThis)
{
	CombatBehaviorContextMagic_ctor_CombatBehaviorMagic(apThis);
	return apThis;
}
}   // namespace ns_CombatBehaviorContextUsePotion_ctor_CombatBehaviorUsePotion

// @f4 0x1411d8470
namespace ns_CombatBehaviorTreeUsePotion_ctor {
// The behavior tree object constructed here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUsePotion {
    const void* const* vtable;
};

// vtable of CombatBehaviorTreeUsePotion (src: RTTI)
extern const void* const CombatBehaviorTreeUsePotion_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);

// src: RTTI + STRING "UsePotion": constructor of CombatBehaviorTreeUsePotion
CombatBehaviorTreeUsePotion* ConstructCombatBehaviorTreeUsePotion(CombatBehaviorTreeUsePotion* tree)
{
    CombatBehaviorTree_ctor(tree, "UsePotion");
    tree->vtable = CombatBehaviorTreeUsePotion_vftable;
    return tree;
}
}   // namespace ns_CombatBehaviorTreeUsePotion_ctor

// @f4 0x1411d8500
namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextUsePotion {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorContextUsePotion;

class CombatBehaviorEquipContext;

class CombatInventoryItem;

template <class T> class CombatBehaviorExpression;

template <class T0, class T1> class CombatBehaviorMemberFunc;

template <class T0, class T1> class CombatBehaviorTreeCreateContextNode1;

template <class T> class NiPointer;

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object);  // CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s destructor

// src: RTTI (slot 0 of CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>'s vtable, .?AV?$CombatBehaviorTreeCreateContextNode1@VCombatBehaviorContextUsePotion@@V?$CombatBehaviorExpression@V?$CombatBehaviorMemberFunc@VCombatBehaviorEquipContext@@P81@EBAAEBV?$NiPointer@VCombatInventoryItem@@@@XZ@@@@@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CombatBehaviorTreeCreateContextNode1<CombatBehaviorContextUsePotion, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const>>>* object, unsigned int flags)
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
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_scalar_deleting_dtor_CombatBehaviorContextUsePotion

// @f4 0x1411d8560
namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextUsePotion {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct CombatBehaviorTreeNode
{
    CombatBehaviorTreeNode* CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextUsePotion(uint32_t deleteFlags);
};

void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* node);

CombatBehaviorTreeNode* CombatBehaviorTreeNode::CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextUsePotion(uint32_t deleteFlags)
{
    CombatBehaviorTreeNode_dtor(this);
    if (deleteFlags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_scalar_deleting_dtor_CombatBehaviorContextUsePotion

// @f4 0x1411d85c0
namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorUsePotion {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorUsePotion(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObject_scalar_deleting_dtor_CombatBehaviorUsePotion

// @f4 0x1411d8620
namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorUsePotion {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorTreeNode_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorUsePotion(void* apArg1, int apArg2)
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
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_scalar_deleting_dtor_CombatBehaviorUsePotion

// @f4 0x1411d8680
namespace ns_CombatBehaviorContextUsePotion_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CombatBehaviorContextMagic_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CombatBehaviorContextUsePotion_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    CombatBehaviorContextMagic_dtor(apArg1, apArg2);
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
}   // namespace ns_CombatBehaviorContextUsePotion_scalar_deleting_dtor

// @f4 0x1411d86e0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Abort {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorContext_CombatBehaviorContextMagic_Abort(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Abort(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Abort(BehaviorThread* thread)
{
    CombatBehaviorContext_CombatBehaviorContextMagic_Abort(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Abort

// @f4 0x1411d86f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Abort {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class CombatBehaviorUsePotion;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running, in .tls (offset 0x8f0).
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 5 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>'s vtable) and a reasoned name: the node is done, so the running behavior
// thread goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Abort

// @f4 0x1411d8720
namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextUsePotion {
// The key of an entry: an index and its padding to eight bytes.  src: reasoned name
struct EntryKey {
    uint32_t index;  // 0x00
    uint32_t pad;    // 0x04
};

// A chain node: the owning object and its key.  src: reasoned name
struct ChainNode {
    void* owner;     // 0x00
    EntryKey key;    // 0x08
};

// The insertion slot returned by the lookup step.  src: reasoned name
struct Insertion {
    void* table;     // 0x00
    EntryKey key;    // 0x08
};

// The growable table that owns the chain.  src: reasoned name
struct ChainTable {
    void* data;                    // 0x000
    unsigned char unknown08[4];    // 0x008
    uint32_t size;                 // 0x00c
    unsigned char unknown10[0x108];// 0x010
    uint32_t field118;             // 0x118
    unsigned char unknown11c[0x0c];// 0x11c
    ChainNode node;                // 0x128
    unsigned char unknown138[0x10];// 0x138
    uint32_t field148;             // 0x148
};

extern "C" void CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion(ChainTable* table, Insertion* insertion, const void* key);
extern "C" void CombatBehaviorStack_CheckBuffer(ChainTable* table, uint32_t size);
extern "C" void CombatBehaviorThread_Descend_uint(ChainTable* table, uint32_t value);

// Appends the table's current chain node to its storage and restarts the chain.
// src: reasoned name
void AppendChainNode(const void* key, ChainTable* table)
{
    Insertion insertion;
    CombatBehaviorStack_Allocate_CombatBehaviorContextUsePotion(table, &insertion, (const char*)key + 0x28);
    uint32_t newSize = table->size + 0x10;
    CombatBehaviorStack_CheckBuffer(table, newSize);
    uint32_t* pSize = &table->size;
    uint32_t oldSize = *pSize;
    *pSize = newSize;
    void** pp = &table->data;
    char* slot = (char*)*pp;
    ChainNode* out = (ChainNode*)(slot + oldSize);
    out->owner = table->node.owner;
    out->key = table->node.key;
    table->node.owner = table;
    insertion.key.index = table->field118 - 1;
    table->node.key = insertion.key;
    if (table->field148 != 1)
        CombatBehaviorThread_Descend_uint(table, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode1_Enter_CombatBehaviorContextUsePotion

// @f4 0x1411d88a0
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextUsePotion {
struct Index
{
    Index() {}
    explicit Index(uint32_t v) : value(v) {}
    uint32_t value;
    uint32_t extra;
};

struct Frame
{
    Frame() {}
    Frame(void* o, uint32_t i) : owner(o), index(i) {}
    void* owner;
    Index index;
};

struct Stack
{
    char* data;                 // 0x00
    uint32_t capacity;          // 0x08
    uint32_t top;               // 0x0C

    void* Allocate(uint32_t size)
    {
        uint32_t newTop = top + size;
        CombatBehaviorStack_CheckBuffer(this, newTop);
        char* result = data + top;
        top = newTop;
        return result;
    }
    static void CombatBehaviorStack_CheckBuffer(Stack* stack, uint32_t size);
};

struct Ctx
{
    Stack stack;      // 0x000
    char pad10[0x118 - 0x10];
    uint32_t count;             // 0x118
    char pad11c[0x128 - 0x11c];
    Frame current;    // 0x128
    char pad138[0x148 - 0x138];
    int state;                  // 0x148
};

void CombatBehaviorThread_Descend_uint(Ctx* ctx, int arg);

void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextUsePotion(void* node, Ctx* ctx)
{
    Frame* saved = (Frame*)ctx->stack.Allocate(sizeof(Frame));
    *saved = ctx->current;
    ctx->current = Frame(ctx, ctx->count - 1);
    if (ctx->state != 1)
        CombatBehaviorThread_Descend_uint(ctx, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorContextUsePotion

// @f4 0x1411d8920
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Exit {
// The context a node replaces while it runs.
struct BehaviorContextRef
{
    void* context;
    void* owner;
};

// Type information of a behavior context.
struct BehaviorContextType
{
    uint8_t pad00[0x18];
    uint32_t size;  // 0x18
};

struct UsePotionContext;

BehaviorContextType* BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic();
void CombatBehaviorContextMagic_dtor(UsePotionContext* context);

// Behavior tree execution stack: frames live at base + offset, growing upwards.
struct BehaviorTreeStack
{
    uint8_t* base;
    uint32_t unk08;
    volatile uint32_t top;  // 0x0c
    uint8_t pad10[0x118];
    BehaviorContextRef currentContext;  // 0x128

    // Removes the most recently pushed value of type T and returns it.
    template <class T>
    T Pop()
    {
        uint32_t offset = top;
        offset += (uint32_t)-(int32_t)sizeof(T);
        T* slot = (T*)(base + offset);
        T value = *slot;
        top = offset;
        return value;
    }

    // Drops size bytes (rounded up to four) from the top.
    void Discard(uint32_t size)
    {
        top -= (size + 3) & ~3u;
    }
};

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>.
struct CreateUsePotionContextNode
{
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Exit(BehaviorTreeStack* stack);
};

// Leaves the node: pops the saved context reference, destroys the context it created, and restores the saved one.
// Real name: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextUsePotion>::Exit  // src: PDB 1.10.155
void CreateUsePotionContextNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Exit(BehaviorTreeStack* stack)
{
    BehaviorContextRef saved = stack->Pop<BehaviorContextRef>();
    uint32_t size = ((BSTSingletonImplicit_QInstance_CombatBehaviorContextMagic()->size + 3) & ~3u) + 0x28;
    CombatBehaviorContextMagic_dtor((UsePotionContext*)(stack->base + (stack->top - size)));
    stack->Discard(size);
    stack->currentContext = saved;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextUsePotion_Exit

// @f4 0x1411d89a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Exit {
// CombatBehaviorUsePotion, virtual function slot 3 of its
// CombatBehaviorTreeNodeObjectBase part (RTTI): adjusts the child counter
// at +0x0C of the node it is given, by a fixed amount.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(void* node);
};

void CombatBehaviorTreeNodeObjectBase::Exit(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Exit

// @f4 0x1411d89b0
namespace ns_CombatBehaviorContext_CombatBehaviorContextUsePotion_GetClass {
// src: reasoned layout from this function: a 16-byte table entry (an offset at +8)
struct OffsetTableEntry {
    uint64_t unk00;    // 00
    uint32_t offset;   // 08
    uint32_t unk0C;    // 0C
};

// src: reasoned layout from this function: the table (a base, flags with 0x80000000 = entries stored in place at
// +0x18, else a pointer to them there)
struct OffsetTable {
    uint8_t* base;              // 00
    uint64_t unk08;             // 08
    uint32_t flags;             // 10
    uint32_t unk14;             // 14
    OffsetTableEntry* entries;  // 18
};

// src: reasoned layout from this function: the owner (the table at +0x128, the index at +0x130)
struct OffsetTableOwner {
    uint8_t unk000[0x128];
    OffsetTable* table;   // 128
    uint64_t index;       // 130
};

// src: the function's name is not known. Returns the table's base plus the offset of the owner's entry.
uint8_t* CombatBehaviorContext_CombatBehaviorContextUsePotion_GetClass(OffsetTableOwner* owner)
{
    OffsetTable* table = owner->table;
    uint64_t index = owner->index;
    OffsetTableEntry* entries = (table->flags & 0x80000000) ? reinterpret_cast<OffsetTableEntry*>(&table->entries)
                                                            : table->entries;
    return table->base + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextUsePotion_GetClass

// @f4 0x1411d89e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_GetClassType

// @f4 0x1411d8ae0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion = CombatBehaviorTreeNodeObjectBase_local_static_guard_CombatBehaviorUsePotion | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion);
    }
    return CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_GetType

// @f4 0x1411d8c40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_LoadGame

// @f4 0x1411d8c70
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextUsePotion {
extern "C" void CombatBehaviorContextMagic_SaveGame(void* self, void* arg);
extern "C" void BGSSaveGameBuffer_SaveFormID_TESForm(void* self, void* arg, uint32_t flags);

extern "C" void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextUsePotion(void* self, void* param2, void* param3)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(param2);
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<uint64_t*>(obj)) + *reinterpret_cast<uint32_t*>(obj + 0x120);
    CombatBehaviorContextMagic_SaveGame(base, param3);
    void* field = *reinterpret_cast<void**>(base + 0x20);
    BGSSaveGameBuffer_SaveFormID_TESForm(param3, field, 0);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorContextUsePotion

// @f4 0x1411d8cb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_SaveGame

// @f4 0x1411d8cc0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Update {
struct CombatBehaviorThread;

// src: reasoned name. The behavior-tree thread this OS thread is running.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// Makes the current node's parent the running thread's current node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Update(void* node)
{
    CombatBehaviorThread_Ascend(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Update

// @f4 0x1411d8cf0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextUsePotion {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_UsePotion_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextUsePotion

// @f4 0x1411d8d20
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextUsePotion {
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextUsePotion(void *, const void *object) {
  const char *bytes = static_cast<const char *>(object);
  return *reinterpret_cast<const uint32_t *>(bytes + 0x20) == 1;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextUsePotion

// @f4 0x1411d8d30
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Validate {
class CombatBehaviorUsePotion;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorUsePotion>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUsePotion_Validate

// @f4 0x142abff40
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion

// @f4 0x142abff70
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorUsePotion {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorUsePotion()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorUsePotion

// @f4 0x142abff80
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion

// @f4 0x142abff90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion

// @f4 0x142abffa0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion();

void init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion

// @f4 0x142abffb0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion {
extern char atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion;
void atexit_atonexit(void *object);

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion() { atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion); }
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion

// @f4 0x142abffc0
namespace ns_init_DEG_15_CombatBehaviorUsePotion {
extern float DEG_1_CombatBehaviorUsePotion;
extern float DEG_15_CombatBehaviorUsePotion;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorUsePotion()
{
    DEG_15_CombatBehaviorUsePotion = DEG_1_CombatBehaviorUsePotion * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorUsePotion

// @f4 0x142abffe0
namespace ns_init_DEG_1_CombatBehaviorUsePotion {
extern float DEG_TO_RAD_CombatBehaviorUsePotion;
extern float DEG_1_CombatBehaviorUsePotion;

void init_DEG_1_CombatBehaviorUsePotion()
{
    DEG_1_CombatBehaviorUsePotion = DEG_TO_RAD_CombatBehaviorUsePotion;
}
}   // namespace ns_init_DEG_1_CombatBehaviorUsePotion

// @f4 0x142ac0000
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorUsePotion {
extern unsigned char EmptyIdentifierSC_CombatBehaviorUsePotion[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorUsePotion()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorUsePotion, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorUsePotion

// @f4 0x142ac0010
namespace ns_init_UsePotionTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeUsePotion {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeUsePotion UsePotionTree;
// vtable of CombatBehaviorTreeUsePotion (src: RTTI)
extern const void* const CombatBehaviorTreeUsePotion_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_UsePotionTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "UsePotion": dynamic initializer of the global CombatBehaviorTreeUsePotion
void InitCombatBehaviorTreeUsePotion()
{
    CombatBehaviorTree_ctor(&UsePotionTree, "UsePotion");
    UsePotionTree.vtable = CombatBehaviorTreeUsePotion_vftable;
    atexit_atonexit(atexit_UsePotionTree);
}
}   // namespace ns_init_UsePotionTree

// @f4 0x142ac0050
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorUsePotion {
extern float fHk2BSScaleSC_CombatBehaviorUsePotion;
extern float fBS2HkScaleSC_CombatBehaviorUsePotion;

float init_bhkConvert_fBS2HkScaleSC_CombatBehaviorUsePotion()
{
    fBS2HkScaleSC_CombatBehaviorUsePotion = 1.0f / fHk2BSScaleSC_CombatBehaviorUsePotion;
    return 1.0f / fHk2BSScaleSC_CombatBehaviorUsePotion;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorUsePotion

// @f4 0x142ac0070
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorUsePotion {
extern float DEG_15_CombatBehaviorUsePotion;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorUsePotion;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorUsePotion()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorUsePotion = DEG_15_CombatBehaviorUsePotion;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorUsePotion

// @f4 0x142ac0090
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUsePotion {
extern float DEG_15_CombatBehaviorUsePotion;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUsePotion;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUsePotion()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUsePotion = DEG_15_CombatBehaviorUsePotion;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_CombatBehaviorUsePotion

// @f4 0x142ac00b0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorUsePotion {
extern float DEG_1_CombatBehaviorUsePotion;
extern float fSmallAngleS_CombatBehaviorUsePotion;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorUsePotion()
{
    fSmallAngleS_CombatBehaviorUsePotion = DEG_1_CombatBehaviorUsePotion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorUsePotion

// @f4 0x142ac00d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorUsePotion {
extern float DEG_1_CombatBehaviorUsePotion;
extern float fSmallAngleSpeedS_CombatBehaviorUsePotion;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorUsePotion()
{
    fSmallAngleSpeedS_CombatBehaviorUsePotion = DEG_1_CombatBehaviorUsePotion;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorUsePotion

// @f4 0x142ac00f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorUsePotion {
extern float fBS2HkScaleSC_CombatBehaviorUsePotion;
extern float vBS2HkScaleSC_CombatBehaviorUsePotion;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorUsePotion;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorUsePotion;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorUsePotion()
{
	vBS2HkScaleSC_CombatBehaviorUsePotion = fBS2HkScaleSC_CombatBehaviorUsePotion;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorUsePotion = fBS2HkScaleSC_CombatBehaviorUsePotion;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorUsePotion = fBS2HkScaleSC_CombatBehaviorUsePotion;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorUsePotion

// @f4 0x142ac0120
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorUsePotion {
extern float fHk2BSScaleSC_CombatBehaviorUsePotion;
extern float vHk2BSScaleSC_CombatBehaviorUsePotion;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorUsePotion;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorUsePotion;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorUsePotion()
{
	vHk2BSScaleSC_CombatBehaviorUsePotion = fHk2BSScaleSC_CombatBehaviorUsePotion;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorUsePotion = fHk2BSScaleSC_CombatBehaviorUsePotion;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorUsePotion = fHk2BSScaleSC_CombatBehaviorUsePotion;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorUsePotion

// @f4 0x142bed6d0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion {
extern char BSTSingletonSDMBase_pinstanceS_Pathing;

// Stand-in for the refcounted objects the table holds (Q5 flagged until include/ has the class).
class Handle {
public:
    virtual void Slot0();
    virtual void Slot1();

    long m_count;   // +0x08
};

void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion()
{
    int i = 0x1fffff;
    char* end = &BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; i--) {
        end -= 0x10;
        Handle* node = *(Handle**)end;
        if (node) {
            long count = _InterlockedDecrement(&node->m_count);
            if ((count & 0x3ff) == 0) {
                node->Slot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorUsePotion

// @f4 0x142bed730
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorUsePotion

// @f4 0x142bed740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorUsePotion

// @f4 0x142bed750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_CombatBehaviorUsePotion

// @f4 0x142bed760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorUsePotion

// @f4 0x142bed770
namespace ns_atexit_UsePotionTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char UsePotionTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_UsePotionTree() { CombatBehaviorTree_dtor(&UsePotionTree); }
}   // namespace ns_atexit_UsePotionTree

// @f4 0x142bed780
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorUsePotion
