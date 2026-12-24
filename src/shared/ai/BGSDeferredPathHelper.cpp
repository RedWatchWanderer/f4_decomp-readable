// Functions of shared/ai/BGSDeferredPathHelper in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include <new>
#include "BSScrapArray.h"

// @f4 0x14000c490
namespace ns_lambda_3763db3e_ctor_BGSDeferredPathHelper {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor_BGSDeferredPathHelper(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_lambda_3763db3e_ctor_BGSDeferredPathHelper

// @f4 0x14000c4b0
namespace ns_lambda_3763db3e_operator_call_BGSDeferredPathHelper {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_operator_call_BGSDeferredPathHelper(void **item);
};

bool HolderStub::lambda_3763db3e_operator_call_BGSDeferredPathHelper(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_lambda_3763db3e_operator_call_BGSDeferredPathHelper

// @f4 0x14000c4f0
namespace ns_lambda_3917b636_ctor_BGSDeferredPathHelper {
// Copies a 32-bit value into the destination and returns the destination.
uint32_t* lambda_3917b636_ctor_BGSDeferredPathHelper(uint32_t* dest, const uint32_t* src)
{
    *dest = *src;
    return dest;
}
}   // namespace ns_lambda_3917b636_ctor_BGSDeferredPathHelper

// @f4 0x14000c500
namespace ns_lambda_3917b636_operator_call_BGSDeferredPathHelper {
extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_operator_call_BGSDeferredPathHelper(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSDeferredPathHelper

// @f4 0x14000c550
namespace ns_lambda_4b841932_operator_call_BGSDeferredPathHelper {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSDeferredPathHelper(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_4b841932_operator_call_BGSDeferredPathHelper

// @f4 0x14000c7b0
namespace ns_BGSDeferredPathHelper_CheckAndSetDeferredPath {
extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct OwnedObject;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);
void BSPathingSolution_dtor(void* request);

struct Ref {
    virtual void unk00(uint32_t flags);
    uint32_t unk08;
};

struct Req {
    uint32_t unk00;
};

struct Res {
    uint32_t unk00;
    uint32_t unk04;
    Ref* unk08;
    Req* request;
};

struct Own {
    void* unk00;
    Ref* shared;
    uint8_t active;
};

void BSActorPathingMessage_ctor_void(Res* result);
bool BSActorPathingMessageQueue_TryPop(void* source, Res* result);
void Actor_SetPathfindingRequestAndPath(void* target, Ref** slot, Req** request, bool flag);

static inline void ReleaseRef(Ref* ref)
{
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&ref->unk08)) == 0)
        ref->unk00(1);
}

bool BGSDeferredPathHelper_CheckAndSetDeferredPath(Own* owner, void* target)
{
    bool changed = false;

    if (owner->active)
    {
        Res res;
        BSActorPathingMessage_ctor_void(&res);

        if (BSActorPathingMessageQueue_TryPop(owner->unk00, &res))
        {
            if (res.unk00 == 0 && res.unk08 == owner->shared)
            {
                Actor_SetPathfindingRequestAndPath(target, &owner->shared, &res.request, true);

                Ref* old = owner->shared;
                if (old != nullptr)
                {
                    owner->shared = nullptr;
                    if (_InterlockedDecrement(reinterpret_cast<long*>(&old->unk08)) == 0)
                        old->unk00(1);
                }
                owner->active = 0;
                changed = true;
            }
        }

        Req* req = res.request;
        if (req != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(&req->unk00)) == 0)
        {
            BSPathingSolution_dtor(req);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, (void*)(reinterpret_cast<OwnedObject*>(req)), 0);
        }

        ReleaseRef(res.unk08);
    }

    return changed;
}
}   // namespace ns_BGSDeferredPathHelper_CheckAndSetDeferredPath

// @f4 0x14000c8f0
namespace ns_BGSDeferredPathHelper_CheckAndReturnDeferredPath {
struct Res;

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

struct OwnedObject;
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(void*,void*,bool);
void BSPathingSolution_dtor(void* request);

class Shared {
public:
    virtual void Unk00(uint32_t flags);

    void DecRef()
    {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&unk08)) == 0)
            Unk00(1);
    }

    uint32_t unk08;
};

struct Request {
    uint32_t unk00;
};

struct Result {
    uint32_t unk00;
    uint32_t unk04;
    Shared* unk08;
    Request* unk10;
};

struct Holder {
    void* unk00;
    Shared* shared;
    uint8_t active;
};
void BSActorPathingMessage_ctor_void(Res*);
bool BSActorPathingMessageQueue_TryPop(void*,Res*);
void BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(void* argument, Request** request);

bool BGSDeferredPathHelper_CheckAndReturnDeferredPath(Holder* holder, void* argument)
{
    bool changed = holder->active == 0;
    if (holder->active)
    {
        Result result;
        BSActorPathingMessage_ctor_void((Res*)&result);
        if (BSActorPathingMessageQueue_TryPop(holder->unk00, (Res*)&result) && result.unk00 == 0 && result.unk08 == holder->shared)
        {
            BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(argument, &result.unk10);

            Shared* shared = holder->shared;
            if (shared)
            {
                holder->shared = 0;
                if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->unk08)) == 0)
                    shared->Unk00(1);
            }
            holder->active = 0;
            changed = true;
        }

        Request* request = result.unk10;
        if (request)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&request->unk00)) == 0)
            {
                BSPathingSolution_dtor(request);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState((void*)&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate((void*)&MemoryManager_Instance_cbuffer, (void*)(reinterpret_cast<OwnedObject*>(request)), 0);
            }
        }

        Shared* shared = result.unk08;
        if (shared)
        {
            if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->unk08)) == 0)
                shared->Unk00(1);
        }
    }
    return changed;
}
}   // namespace ns_BGSDeferredPathHelper_CheckAndReturnDeferredPath

// @f4 0x14000ca30
namespace ns_lambda_1414d023_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1414d023_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_1414d023_operator_call

// @f4 0x14000cab0
namespace ns_lambda_4bc94722_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_4bc94722_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_4bc94722_operator_call

// @f4 0x14000cb40
namespace ns_lambda_30a44fcf_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_30a44fcf_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_30a44fcf_operator_call

// @f4 0x14000cb60
namespace ns_lambda_30a44fcf_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_30a44fcf_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_30a44fcf_helper_func_cdecl

// @f4 0x14000cbb0
namespace ns_lambda_96d1c8de_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96d1c8de_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_96d1c8de_operator_call

// @f4 0x14000cc00
namespace ns_lambda_96d1c8de_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_96d1c8de_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_96d1c8de_helper_func_cdecl

// @f4 0x14000cc80
namespace ns_BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper {
struct NodeCC {
    void* pad0;
    void* pad8;
    NodeCC* p10;
    NodeCC* p18;
    void* pad20;
    size_t p28;
};

NodeCC* BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper(NodeCC* self)
{
    NodeCC* result = nullptr;
    if (self) {
        NodeCC* c = self->p18;
        if (c) {
            NodeCC* n = c->p10;
            if (n) {
                for (;;) {
                    self = n;
                    n = n->p10;
                    if (!n)
                        break;
                }
                return self;
            }
            return c;
        }

        NodeCC* prev = self;
        NodeCC* p = (NodeCC*)(self->p28 & ~(size_t)1);
        while (p) {
            if (result)
                break;
            if (p->p10 == prev)
                result = p;
            else {
                prev = p;
                p = (NodeCC*)(p->p28 & ~(size_t)1);
            }
        }
    }
    return result;
}
}   // namespace ns_BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper

// @f4 0x14000ccf0
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper_2(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper(TreeNode** root, TreeNode* node);

inline void RotateLeft(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->right;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->left;
    pivot->left = node;
    node->SetParent(pivot);
    node->right = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->left == node)
        above->left = pivot;
    else
        above->right = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a left child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->right;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateLeft(root, *parent);
        sibling = (*parent)->right;
    }
    TreeNode* outer = sibling->right;
    TreeNode* inner = sibling->left;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper_2(root, sibling);
            sibling = (*parent)->right;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->right)
            sibling->right->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper

// @f4 0x14000ce30
namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper_2 {
struct TreeNode {
    void* field_00;
    void* field_08;
    TreeNode* left;
    TreeNode* right;
    TreeNode** root;
    uint64_t parentAndColor;

    TreeNode* GetParent() const { return reinterpret_cast<TreeNode*>(parentAndColor & ~1ULL); }
    bool IsBlack() const { return (parentAndColor & 1) != 0; }
    bool IsRed() const { return (~parentAndColor & 1) != 0; }
    void SetBlack() { parentAndColor |= 1; }
    void SetRed() { parentAndColor &= ~1ULL; }
    void SetColor(bool black) { parentAndColor = black ? parentAndColor | 1 : parentAndColor & ~1ULL; }
    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uint64_t>(parent);
    }
};

extern void BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper(TreeNode** root, TreeNode* node);
extern void BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper_2(TreeNode** root, TreeNode* node);

inline void RotateRight(TreeNode** root, TreeNode* node)
{
    TreeNode* pivot = node->left;
    TreeNode* above = node->GetParent();
    TreeNode* inner = pivot->right;
    pivot->right = node;
    node->SetParent(pivot);
    node->left = inner;
    if (inner)
        inner->SetParent(node);
    if (!above)
        *root = pivot;
    else if (above->right == node)
        above->right = pivot;
    else
        above->left = pivot;
    pivot->SetParent(above);
}

// Rebalances a red-black tree after an erase when the doubly-black node is a right child.
bool BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper_2(TreeNode** root, TreeNode** node, TreeNode** parent)
{
    bool done = false;
    TreeNode* sibling = (*parent)->left;
    if (sibling->IsRed()) {
        sibling->SetBlack();
        (*parent)->SetRed();
        RotateRight(root, *parent);
        sibling = (*parent)->left;
    }
    TreeNode* outer = sibling->left;
    TreeNode* inner = sibling->right;
    if ((!inner || inner->IsBlack()) && (!outer || outer->IsBlack())) {
        sibling->SetRed();
        *node = *parent;
        *parent = (*parent)->GetParent();
    } else {
        if (!outer || outer->IsBlack()) {
            inner->SetBlack();
            sibling->SetRed();
            BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper(root, sibling);
            sibling = (*parent)->left;
        }
        sibling->SetColor((*parent)->IsBlack());
        (*parent)->SetBlack();
        if (sibling->left)
            sibling->left->SetBlack();
        BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper_2(root, *parent);
        done = true;
    }
    return done;
}
}   // namespace ns_BSTIntrusiveRBTree_RebalanceAfterRemove_BGSDeferredPathHelper_2

// @f4 0x14000cf70
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDeferredPathHelper {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDeferredPathHelper(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_right;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_right) {
        RbNode* y = n->m_right;
        RbNode* middle = y->m_left;
        unsigned __int64 parent = n->m_parentColor;
        y->m_left = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_right = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_left == n)
            ((RbNode*)parent)->m_left = y;
        else
            ((RbNode*)parent)->m_right = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_left;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_right;
    l->m_right = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_left = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_right == node)
        ((RbNode*)parent2)->m_right = l;
    else
        ((RbNode*)parent2)->m_left = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDeferredPathHelper

// @f4 0x14000d0c0
namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDeferredPathHelper_2 {
struct RbNode {
    void* m_key;            // 0x00
    void* m_value;          // 0x08
    RbNode* m_left;         // 0x10
    RbNode* m_right;        // 0x18
    void* m_extra;          // 0x20
    union {
        unsigned __int64 m_parentColor;  // 0x28, parent pointer | colour
        RbNode* m_parent;
        unsigned char m_colorByte;
        struct {
            unsigned char m_color : 1;
        };
    };
};

struct RbTree {
    RbNode* m_root;         // 0x00
};

bool BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDeferredPathHelper_2(RbTree* self, RbNode** a, RbNode** b, RbNode* node) {
    RbNode* uncle = node->m_left;
    if (uncle != 0 && (unsigned char)(uncle->m_colorByte ^ 1) & 1) {
        (*b)->m_parentColor |= 1;
        uncle->m_parentColor |= 1;
        RbNode* grand = (RbNode*)(node->m_parentColor & ~(unsigned __int64)1);
        *b = grand;
        if (grand == 0)
            return true;
        *a = node;
        node->m_parentColor &= ~(unsigned __int64)1;
        return (*b)->m_color;
    }

    RbNode* n = *b;
    if (*a == n->m_left) {
        RbNode* y = n->m_left;
        RbNode* middle = y->m_right;
        unsigned __int64 parent = n->m_parentColor;
        y->m_right = n;
        n->m_parentColor &= 1;
        n->m_parentColor |= (unsigned __int64)y;
        parent &= ~(unsigned __int64)1;
        n->m_left = middle;
        if (middle != 0) {
            middle->m_parentColor &= 1;
            middle->m_parentColor |= (unsigned __int64)n;
        }
        if (parent == 0)
            self->m_root = y;
        else if (((RbNode*)parent)->m_right == n)
            ((RbNode*)parent)->m_right = y;
        else
            ((RbNode*)parent)->m_left = y;
        y->m_parentColor &= 1;
        y->m_parentColor |= parent;
        RbNode* oldA = *a;
        RbNode* oldB = *b;
        *b = oldA;
        *a = oldB;
    }

    RbNode* top = *b;
    top->m_parentColor |= 1;
    unsigned __int64 parent2 = node->m_parentColor;
    RbNode* l = node->m_right;
    parent2 &= ~(unsigned __int64)1;
    node->m_parentColor = parent2;
    RbNode* lr = l->m_left;
    l->m_left = node;
    node->m_parentColor &= 1;
    node->m_parentColor |= (unsigned __int64)l;
    parent2 &= ~(unsigned __int64)1;
    node->m_right = lr;
    if (lr != 0) {
        lr->m_parentColor &= 1;
        lr->m_parentColor |= (unsigned __int64)node;
    }
    if (parent2 == 0)
        self->m_root = l;
    else if (((RbNode*)parent2)->m_left == node)
        ((RbNode*)parent2)->m_left = l;
    else
        ((RbNode*)parent2)->m_right = l;
    l->m_parentColor &= 1;
    l->m_parentColor |= (unsigned __int64)(RbNode*)parent2;
    return true;
}
}   // namespace ns_BSTIntrusiveRBTree_ResolveInsertUpwards_BGSDeferredPathHelper_2

// @f4 0x14000d210
namespace ns_BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper {
struct NodeD {
    void* pad0;
    void* pad8;
    NodeD* p10;
    NodeD* p18;
    void* pad20;
    size_t link;
};

void BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper(NodeD** out, NodeD* node)
{
    NodeD* a = node->p18;
    size_t link = node->link;
    NodeD* parent = a->p10;

    a->p10 = node;
    node->link = (node->link & 1) | (size_t)a;
    link &= ~(size_t)1;
    node->p18 = parent;

    if (parent)
        parent->link = (parent->link & 1) | (size_t)node;

    if (!link)
        *out = a;
    else if (((NodeD*)link)->p10 == node)
        ((NodeD*)link)->p10 = a;
    else
        ((NodeD*)link)->p18 = a;

    a->link = (a->link & 1) | link;
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper

// @f4 0x14000d280
namespace ns_BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper_2 {
struct TreeNode
{
    uintptr_t key;
    uintptr_t value;
    TreeNode* left;
    TreeNode* right;
    uintptr_t subtreeData;
    uintptr_t parentAndColor;

    TreeNode* Parent() const
    {
        return reinterpret_cast<TreeNode*>(parentAndColor & ~uintptr_t(1));
    }

    void SetParent(TreeNode* parent)
    {
        parentAndColor &= 1;
        parentAndColor |= reinterpret_cast<uintptr_t>(parent);
    }
};

struct Tree
{
    TreeNode* root;
};

void BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper_2(Tree* tree, TreeNode* pivot)
{
    TreeNode* replacement = pivot->left;
    TreeNode* parent = pivot->Parent();
    TreeNode* transferred = replacement->right;

    replacement->right = pivot;
    pivot->SetParent(replacement);
    pivot->left = transferred;
    if (transferred)
        transferred->SetParent(pivot);

    if (!parent)
        tree->root = replacement;
    else if (parent->right == pivot)
        parent->right = replacement;
    else
        parent->left = replacement;

    replacement->SetParent(parent);
}
}   // namespace ns_BSTIntrusiveRBTree_Rotate_BGSDeferredPathHelper_2

// @f4 0x14000d2f0
namespace ns_std_move_BGSDeferredPathHelper {
void* std_move_BGSDeferredPathHelper(void* value)
{
    return value;
}
}   // namespace ns_std_move_BGSDeferredPathHelper

// @f4 0x14000d300
namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_ctor {
extern "C" void BSTArrayBase_ctor(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor(&self->arr);
    return self;
}
}   // namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_ctor

// @f4 0x14000d330
namespace ns_BSTSmallArray_BSActorPathingMessage_1_ctor {
extern "C" void BSTArrayBase_ctor(void*);

struct S {
    uint32_t f0;
    char pad[0x1c];
    uintptr_t arr; // 0x20
};

S* BSTSmallArray_BSActorPathingMessage_1_ctor(S* self)
{
    self->f0 = 0x80000000;
    BSTArrayBase_ctor(&self->arr);
    return self;
}
}   // namespace ns_BSTSmallArray_BSActorPathingMessage_1_ctor

// @f4 0x14000d3a0
namespace ns_BSActorPathingMessageQueue_ctor {
// addr: 0x14000d3a0
// src: reasoned name

union U14000d3a0
{
    struct { volatile int32_t c; volatile int32_t d; } pair;
    volatile uint64_t q;
};

struct S14000d3a0
{
    volatile int32_t a;                // +0x00
    char pad0[4];
    int32_t b;                 // +0x08
    char pad1[0x1c];
    char sub[8];               // +0x28
    U14000d3a0 u;              // +0x30
};

extern "C" void BSTArrayBase_ctor(void*);

S14000d3a0* BSActorPathingMessageQueue_ctor(S14000d3a0* self)
{
    self->a = 0;
    self->b = 0x80000000;
    BSTArrayBase_ctor(&self->sub);
    self->u.pair.c = 0;
    self->u.pair.d = 0;
    self->u.q;
    return self;
}
}   // namespace ns_BSActorPathingMessageQueue_ctor

// @f4 0x14000d400
namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSDeferredPathHelper {
extern "C" void BSFixedString_ctor_void(void*);

struct S {
    uint64_t f0;
    uint8_t flag8;
    char pad9[7];
    uintptr_t obj10;
};

S* BSResource_EntryDBTraits_CArgs_ctor_BGSDeferredPathHelper(S* self)
{
    memset(self, 0, 8);
    uint32_t f = *(uint32_t*)((char*)self + 8);
    self->flag8 = (uint8_t)((f & 0xed) | 0x2d);
    BSFixedString_ctor_void(&self->obj10);
    return self;
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_ctor_BGSDeferredPathHelper

// @f4 0x14000d480
namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_dtor {
struct ArrayStorage {
    uint32_t capacityAndFlags;
    union {
        void* heapData;
        uint8_t inlineData[24];
    };
    BSTArrayBase base;
};

extern "C" {
void BSTArray_DestructItems_BGSDeferredPathHelper(ArrayStorage* self, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(ArrayStorage* self);
void BSTArrayBase_dtor(BSTArrayBase* base);
}

void BSTArray_DestructItems_BGSDeferredPathHelper_cleanup(ArrayStorage* self);

void BSTArray_DestructItems_BGSDeferredPathHelper_cleanup(ArrayStorage* self)
{
    if ((self->capacityAndFlags & 0x80000000u)
            ? static_cast<void*>(self->inlineData)
            : self->heapData) {
        BSTArray_DestructItems_BGSDeferredPathHelper(self, 0, self->base.size);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->base.size = 0;
    }

    BSTArrayBase_dtor(&self->base);
}
}   // namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_dtor

// @f4 0x14000d4d0
namespace ns_BSTSmallArray_BSActorPathingMessage_1_dtor {
extern "C" void BSTArray_DestructItems_BGSDeferredPathHelper(void* self, uint32_t a, uint32_t b);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);
extern "C" void BSTArrayBase_dtor(void* self);

struct Cls {
    uint32_t flags;
    uint32_t unk04;
    void* data;
    uint8_t unk10[0x10];
    uint32_t unk20;
};

extern "C" void BSTSmallArray_BSActorPathingMessage_1_dtor(Cls* self)
{
    void* rax;
    if (self->flags & 0x80000000U) {
        rax = &self->data;
    } else {
        rax = self->data;
    }
    if (rax != nullptr) {
        BSTArray_DestructItems_BGSDeferredPathHelper(self, 0, self->unk20);
        BSTSmallArrayHeapAllocatorCore_Deallocate(self);
        self->unk20 = 0;
    }
    BSTArrayBase_dtor(&self->unk20);
}
}   // namespace ns_BSTSmallArray_BSActorPathingMessage_1_dtor

// @f4 0x14000d540
namespace ns_BSTSmartPointer_BSPathingSolution_BSTSmartPointerIntrusiveRefCount_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct S { long* ptr; };

void BSTSmartPointer_BSPathingSolution_BSTSmartPointerIntrusiveRefCount_dtor(S* self)
{
    long* rc = self->ptr;
    if (!rc) return;
    if (_InterlockedDecrement(rc) == 0) {
        BSPathingSolution_dtor(rc);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rc, 0);
    }
}
}   // namespace ns_BSTSmartPointer_BSPathingSolution_BSTSmartPointerIntrusiveRefCount_dtor

// @f4 0x14000d5a0
namespace ns_BSResource_RHandleType_dtor_BGSDeferredPathHelper {
class NiNode;
template <class T> class NiPointer { public: T* m_pObject; };
namespace BSModelDB {
    struct DBTraits {};
}

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};

    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* head;
        void* tail;
        uint32_t count;
        void Push(T* apEntry);
    };

    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType();
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> NodeEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<NodeEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_4;

// src: PC_PDB_2019 0x14000d5a0
template <>
BSResource::RHandleType<NodeEntry, BSResource::EntryDB<BSModelDB::DBTraits> >::~RHandleType() {
    NodeEntry* pEntry = this->pEntry;
    if (pEntry) {
        BSResource::EntryDB<BSModelDB::DBTraits>* pDB = BSTSingletonSDMBase_pinstanceS_4;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction((BSResource::EntryBase*)pEntry)) {
            // The ring slot before the current one; kept as add/and like the shipped code.
            const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
            pDB->aQueues[ruiPrev & 511].Push(pEntry);
        }
    }
}
}   // namespace ns_BSResource_RHandleType_dtor_BGSDeferredPathHelper

// @f4 0x14000d610
namespace ns_BSActorPathingMessage_dtor {
extern "C" long _InterlockedDecrement(volatile long* value);

void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* manager, BSSpinLock* lock);
void MemoryManager_Deallocate(void* manager, void* block, bool aligned);

extern char MemoryManager_Instance_cbuffer[];
extern BSSpinLock MemoryManager_Instance_uiinitFence;

struct CountedAtZero {
    volatile long refCount;
};

struct CountedVtable {
    void (*destructor)(void* object, int mode);
};

struct CountedAtEight {
    CountedVtable* vtable;
    volatile long refCount;
};

struct Holder {
    void* field0;
    CountedAtEight* object;
    CountedAtZero* counted;
};

void BSActorPathingMessage_dtor(Holder* holder)
{
    CountedAtZero* counted = holder->counted;
    if (counted && !_InterlockedDecrement(&counted->refCount)) {
        BSPathingSolution_dtor(counted);
        if (MemoryManager_Instance_uiinitFence.owningThread != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, counted, false);
    }

    CountedAtEight* object = holder->object;
    if (object && !_InterlockedDecrement(&object->refCount))
        object->vtable->destructor(object, 1);
}
}   // namespace ns_BSActorPathingMessage_dtor

// @f4 0x14000d690
namespace ns_BSActorPathingMessageQueue_dtor {
struct SmallArrayStorage
{
    uint32_t capacityAndFlags;
    union
    {
        void* heapData;
        uint64_t inlineData[3];
    };
    BSTArrayBase count;
};

struct SmallArrayOwner
{
    uint64_t header;
    SmallArrayStorage storage;
};

extern "C" {
void BSTArray_DestructItems_BGSDeferredPathHelper(SmallArrayStorage* storage, uint32_t first, uint32_t count);
void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArrayStorage* storage);
void BSTArrayBase_dtor(BSTArrayBase* count);
}

// src: Fallout 4 1.10.163 small-array cleanup routine.
void DestroySmallArrayStorage(SmallArrayOwner* self)
{
    SmallArrayStorage* storage = &self->storage;
    void* data = (storage->capacityAndFlags & 0x80000000u)
        ? storage->inlineData
        : storage->heapData;

    if (data)
    {
        BSTArray_DestructItems_BGSDeferredPathHelper(storage, 0, storage->count.size);
        BSTSmallArrayHeapAllocatorCore_Deallocate(storage);
        storage->count.size = 0;
    }

    BSTArrayBase_dtor(&storage->count);
}
}   // namespace ns_BSActorPathingMessageQueue_dtor

// @f4 0x14000d6e0
namespace ns_BSIntrusiveRefCounted_dtor {
// Does nothing (an empty override or callback).
void BSIntrusiveRefCounted_dtor()
{
}
}   // namespace ns_BSIntrusiveRefCounted_dtor

// @f4 0x14000d700
namespace ns_BSResource_StreamerTraits_StreamRequest_dtor {
// Does nothing (an empty override or callback).
void BSResource_StreamerTraits_StreamRequest_dtor()
{
}
}   // namespace ns_BSResource_StreamerTraits_StreamRequest_dtor

// @f4 0x14000d710
namespace ns_BSTSmartPointer_operator_assign_BSActorPathingMessageQueue {
void BSActorPathingMessageQueue_scalar_deleting_dtor(void* obj, int mode);

struct RefPtr {
    void* target;
};

RefPtr* BSTSmartPointer_operator_assign_BSActorPathingMessageQueue(RefPtr* self, void* rdx)
{
    void* rcx = self->target;
    if (rdx != rcx) {
        if (rdx != 0) {
            _InterlockedIncrement((long*)rdx);
        }
        self->target = rdx;
        if (rcx != 0) {
            if (_InterlockedDecrement((long*)rcx) == 0) {
                BSActorPathingMessageQueue_scalar_deleting_dtor(rcx, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSActorPathingMessageQueue

// @f4 0x14000d750
namespace ns_BSTSmartPointer_operator_assign_BGSDeferredPathHelper {
struct RefObject
{
    virtual void unknown000(uint32_t decrement) = 0;
    long refCount;
};

struct RefPointerSlot
{
    RefObject* pointer;
};

RefPointerSlot* BSTSmartPointer_operator_assign_BGSDeferredPathHelper(RefPointerSlot* target, RefPointerSlot* source)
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
                oldPointer->unknown000(1);
        }
    }
    return target;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSDeferredPathHelper

// @f4 0x14000d790
namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest {
struct RefCounted
{
    virtual void unknown000(int mode) = 0;
    long refCount;
};

struct PointerHolder
{
    RefCounted* value;
};

PointerHolder* BSTSmartPointer_operator_assign_BSPathingRequest(PointerHolder* holder, RefCounted* newValue)
{
    RefCounted* oldValue = holder->value;
    if (newValue != oldValue)
    {
        if (newValue != NULL)
            _InterlockedIncrement(&newValue->refCount);
        holder->value = newValue;
        if (oldValue != NULL && _InterlockedDecrement(&oldValue->refCount) == 0)
            oldValue->unknown000(1);
    }
    return holder;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSPathingRequest

// @f4 0x14000d7d0
namespace ns_BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2 {
extern int MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
void BSPathingSolution_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

struct Ref { long count; };
struct S { Ref* ptr; };

S* BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2(S* self, Ref** src)
{
    Ref* nu = *src;
    Ref* old = self->ptr;
    if (nu != old) {
        if (nu) _InterlockedIncrement(&nu->count);
        self->ptr = nu;
        if (old) {
            if (_InterlockedDecrement(&old->count) == 0) {
                BSPathingSolution_dtor(old);
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, old, 0);
            }
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BGSDeferredPathHelper_2

// @f4 0x14000d8c0
namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

void BSFixedString_operator_assign_BSFixedString(void*, void*);

namespace BSModelDB
{
struct DBTraits
{
    struct ArgsType
    {
        uint32_t eLODFadeMult;
        uint32_t uiLoadLevel;
        bool bPrepareAfterLoad : 1;
        bool bFaceGenModel : 1;
        bool bUseErrorMarker : 1;
        bool bPerformProcess : 1;
        bool bCreateFadeNode : 1;
        bool bLoadTextures : 1;

        ArgsType(const ArgsType& other)
            : eLODFadeMult(other.eLODFadeMult)
            , uiLoadLevel(other.uiLoadLevel)
            , bPrepareAfterLoad(other.bPrepareAfterLoad)
            , bFaceGenModel(other.bFaceGenModel)
            , bUseErrorMarker(other.bUseErrorMarker)
            , bPerformProcess(other.bPerformProcess)
            , bCreateFadeNode(other.bCreateFadeNode)
            , bLoadTextures(other.bLoadTextures)
        {
        }
    };
};
}

namespace BSResource
{
template <class T>
class EntryDB
{
};

template <class TDBTraits, class TEntryDB>
class EntryDBTraits
{
public:
    struct CArgs
    {
        CArgs(const CArgs& arRhs);

        BSModelDB::DBTraits::ArgsType UserArgs;
        BSFixedString NameText;
    };
};
}

// src: PC_PDB_2019 0x14000d8c0
BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs::CArgs(const CArgs& arRhs)
    : UserArgs(arRhs.UserArgs)
{
    BSFixedString_operator_assign_BSFixedString(&NameText, (void*)&arRhs.NameText);
}
}   // namespace ns_BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper

// @f4 0x14000d9d0
namespace ns_BSActorPathingMessage_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSActorPathingMessage_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSActorPathingMessage_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSActorPathingMessage_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSActorPathingMessage_scalar_deleting_dtor

// @f4 0x14000da30
namespace ns_BSActorPathingMessageQueue_scalar_deleting_dtor {
// src: PC_PDB_2019 0x14000da30
// Shared/AI/BGSDeferredPathHelper.cpp

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

// BSTArrayBase::~BSTArrayBase (protected in BSTArray.h; called through its placeholder)
void BSTArrayBase_dtor(BSTArrayBase* pBase);

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacityAndLocalFlag;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() { return (uiCapacityAndLocalFlag & 0x80000000) ? static_cast<void*>(acLocal) : pHeap; }

    union
    {
        void* pHeap;
        char acLocal[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer())
        {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }

private:
    void DestructItems(uint32_t uiStart, uint32_t uiCount);
};

template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

class BSIntrusiveRefCounted
{
public:
    volatile unsigned int uiRefCount;
};

class NiRefObject;
class BSPathingSolution;
struct BSTSmartPointerIntrusiveRefCount;

// Only the layout is needed here (the destructor is called out of line).
template <class T>
class NiPointer
{
public:
    T* m_pObject;
};

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    T* pPtr;
};

// Reasoned from its constructor, destructor and operator= (0x1424a4430, 0x14000d610, 0x1424a44d0); member names are not known.
class BSActorPathingMessage
{
public:
    ~BSActorPathingMessage();

    unsigned int uiType;                                                         // 0xFFFFFFFF when constructed
    NiPointer<NiRefObject> spObject;
    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPathingSolution;
};

class BSActorPathingMessageQueue : public BSIntrusiveRefCounted
{
public:
    BSTSmallArray<BSActorPathingMessage, 1> MessagesA;
    BSSpinLock MessagesALock;
};

// BSActorPathingMessageQueue::`scalar deleting destructor'
void* BSActorPathingMessageQueue_scalar_deleting_dtor(BSActorPathingMessageQueue* p, unsigned int uiFlags)
{
    p->BSActorPathingMessageQueue::~BSActorPathingMessageQueue();
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(p, false);
    return p;
}
}   // namespace ns_BSActorPathingMessageQueue_scalar_deleting_dtor

// @f4 0x14000dad0
namespace ns_BSPathingSolution_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSPathingSolution_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSPathingSolution_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSPathingSolution_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSPathingSolution_scalar_deleting_dtor

// @f4 0x14000db30
namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDeferredPathHelper {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDeferredPathHelper(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x10);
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
}   // namespace ns_BSResource_EntryDBTraits_CArgs_scalar_deleting_dtor_BGSDeferredPathHelper

// @f4 0x14000dbd0
namespace ns_BSResource_Streamer_AcquireEntry_BGSDeferredPathHelper {
extern "C" void BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper(void* context, void* entry);

void* BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper_owner(void* base, void* slot, void* context); // src: slot release

void* BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper_owner(void* base, void* slot, void* context)
{
    void*& value = *reinterpret_cast<void**>(static_cast<char*>(slot) + 0x38);
    void* result = value;
    const uint32_t index = static_cast<uint32_t>(
        (static_cast<char*>(slot) - static_cast<char*>(base) - 0x10000) >> 6);
    BSResource_EntryDBTraits_CArgs_operator_assign_BGSDeferredPathHelper(context, static_cast<char*>(base) +
        (static_cast<size_t>(index) * 3 + 0xe080) * 8);
    value = 0;
    return result;
}
}   // namespace ns_BSResource_Streamer_AcquireEntry_BGSDeferredPathHelper

// @f4 0x14000dc20
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDeferredPathHelper {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

namespace BSResource {
struct StreamRequest {
    uint64_t KeyHigh;
    uint64_t KeyLow;
    StreamRequest* pLeft;
    StreamRequest* pRight;
    StreamRequest** ppRoot;
    uint64_t ParentAndBlack;
    StreamRequest** ppTableSlot;
    void* pEntry;
};
}

namespace BSTLocklessQueue {
template <class T, unsigned long N, unsigned long M>
class PtrMultiProdCons {
public:
    T* QueueA[8192];
    char pad10000[0x80];
    volatile long uiQueueStart;
    char pad10084[0x7c];
    volatile long uiQueueFetched;
    char pad10104[0x7c];
    volatile long uiQueueEnd;
    char pad10184[0x7c];
    volatile long uiQueueAlloced;

    void Add(T* apElement);
};
}

// src: PC_PDB_2019 0x14000dc20
void BSTLocklessQueue::PtrMultiProdCons<BSResource::StreamRequest, 8192, 0>::Add(BSResource::StreamRequest* apElement)
{
    long allocated = uiQueueEnd;
    for (;;) {
        if (((uiQueueStart ^ (allocated + 1)) & 0x1fff) == 0) {
            Sleep(0);
            allocated = uiQueueEnd;
            continue;
        }
        if (_InterlockedCompareExchange(&uiQueueEnd, allocated + 1, allocated) == allocated) {
            break;
        }
        allocated = uiQueueEnd;
    }
    QueueA[allocated & 0x1fff] = apElement;
    long fetched = uiQueueFetched;
    while (QueueA[fetched & 0x1fff]) {
        if (uiQueueFetched == uiQueueEnd) {
            break;
        }
        if (_InterlockedCompareExchange(&uiQueueFetched, fetched + 1, fetched) != fetched) {
            break;
        }
        fetched = uiQueueFetched;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BGSDeferredPathHelper

// @f4 0x14000dcf0
namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSDeferredPathHelper {
// addr: 0x14000dcf0
// src: reasoned name

extern "C" void BSModelDB_DBTraits_Create(void*, void*, void*, void*, void*);

void BSResource_EntryDBBase_CallFactoryCreate_BGSDeferredPathHelper(void* a, void* b, void* c, void* d, char* e)
{
    BSModelDB_DBTraits_Create(b, c, d, e + 0x20, e + 0x28);
    goto done;
done:;
}
}   // namespace ns_BSResource_EntryDBBase_CallFactoryCreate_BGSDeferredPathHelper

// @f4 0x14000dd30
namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Clear {
extern void BSTArray_DestructItems_BGSDeferredPathHelper(void*, int, uint32_t);
extern void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Clear(uint32_t* self, uint8_t flag)
{
    void* p = (*self & 0x80000000u) ? (void*)(self + 2) : *(void**)(self + 2);
    if (!p) return;
    BSTArray_DestructItems_BGSDeferredPathHelper(self, 0, *(uint32_t*)((char*)self + 0x20));
    if (flag) BSTSmallArrayHeapAllocatorCore_Deallocate(self);
    *(uint32_t*)((char*)self + 0x20) = 0;
}
}   // namespace ns_BSTArray_BSActorPathingMessage_BSTSmallArrayHeapAllocator_24_Clear

// @f4 0x14000dfe0
namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Force {
// Handle whose state lives in the top three bits of its word at +0x0c.
struct HandleStateWord
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t state0c;
};

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* arena, HandleStateWord* object);

// Moves the handle out of its pending state; non-zero when it ends up free.
uint32_t BSResource_EntryDB_BSModelDB_DBTraits_Force(uint8_t* arena, HandleStateWord** slot)
{
    HandleStateWord* object = *slot;
    uint32_t result = 0;

    uint32_t state = object->state0c & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(arena + 0x100, object);

        state = object->state0c & 0x70000000;
        if (state != 0x30000000 && state != 0x40000000)
            result = 1;
    }

    return result;
}
}   // namespace ns_BSResource_EntryDB_BSModelDB_DBTraits_Force

// @f4 0x14000f080
namespace ns_BSResource_Streamer_ScheduleRequest_BGSDeferredPathHelper {
// addr: 0x1400f31f0
// src: PC_PDB_2019 0x1400f31f0
// src: public symbol name, PC_PDB_2019 0x1400f31f0

struct StreamRequest
{
    uint64_t uiKeyHigh;
    uint64_t uiKeyLow;
};

// request used as the key when a null request is compared
extern StreamRequest BSResource_StreamerTraits_MaxKeyValue_5;

// key wrapper built from a request pointer
struct StreamRequestKey
{
    StreamRequest* pReq;

    StreamRequestKey(StreamRequest* apReq) : pReq(apReq) {}

    bool operator<(const StreamRequestKey& arRHS) const
    {
        return ((pReq->uiKeyLow < arRHS.pReq->uiKeyLow) & (pReq->uiKeyHigh == arRHS.pReq->uiKeyHigh)) | (pReq->uiKeyHigh < arRHS.pReq->uiKeyHigh);
    }
};

// BSTIntrusiveRBTree::Insert
void BSTIntrusiveRBTree_Insert_BGSDeferredPathHelper(StreamRequest*& aprRoot, StreamRequest* apNode, StreamRequest*& aprCurr);

// resource streamer with 1024 request slots
struct Streamer
{
    uint8_t pad00000[0x88488];
    StreamRequest* pRoot;
    StreamRequest* pFirst;

    static const StreamRequestKey& GetKey(StreamRequest* apReq)
    {
        const StreamRequestKey& kKey = apReq ? StreamRequestKey(apReq) : StreamRequestKey(&BSResource_StreamerTraits_MaxKeyValue_5);
        const StreamRequestKey* pKey = &kKey;
        return *pKey;
    }

    // ScheduleRequest
    void BSResource_Streamer_ScheduleRequest_BGSDeferredPathHelper(StreamRequest* apReq);
};

void Streamer::BSResource_Streamer_ScheduleRequest_BGSDeferredPathHelper(StreamRequest* apReq)
{
    StreamRequest* pcurr;
    if (GetKey(apReq) < GetKey(pFirst))
        pFirst = apReq;
    BSTIntrusiveRBTree_Insert_BGSDeferredPathHelper(pRoot, apReq, pcurr);
}
}   // namespace ns_BSResource_Streamer_ScheduleRequest_BGSDeferredPathHelper

// @f4 0x14000f140
namespace ns_BSPathingStart_SetLocation {
struct S140 { uint8_t pad[0x2b]; uint8_t flag; };
void BSPathingLocation_operator_assign(void*);
void BSPathingStart_SetLocation(S140* self)
{
    uint8_t saved = self->flag;
    BSPathingLocation_operator_assign(self);
    self->flag = saved;
}
}   // namespace ns_BSPathingStart_SetLocation

// @f4 0x14000f170
namespace ns_BSPathingRequest_SetOrigin {
struct S170 { uint8_t pad[0x2b]; uint8_t flag; };
void BSPathingLocation_operator_assign(void*);
void BSPathingRequest_SetOrigin(void* p)
{
    S170* self = (S170*)((char*)p + 0x10);
    uint8_t saved = self->flag;
    BSPathingLocation_operator_assign(self);
    self->flag = saved;
}
}   // namespace ns_BSPathingRequest_SetOrigin

// @f4 0x14000f250
namespace ns_BSResource_Streamer_TableFind_BGSDeferredPathHelper {
void* BSResource_Streamer_TableFind_BGSDeferredPathHelper(const uint8_t* table, uint64_t key)
{
    uint32_t remaining = *reinterpret_cast<const uint32_t*>(table + 0x884a0);
    uint32_t index = static_cast<uint32_t>(key >> 4) & 0x1fff;
    void* result = 0;
    uint32_t probes = 0x2000;

    while (remaining != 0) {
        if (probes == 0)
            break;

        void* entry = reinterpret_cast<void* const*>(table)[index];
        if (entry == 0) {
            remaining = 0;
        } else if (entry != *reinterpret_cast<void* const*>(table + 0x88498)) {
            if (*reinterpret_cast<const uint64_t*>(static_cast<const uint8_t*>(entry) + 0x38) == key) {
                result = entry;
                remaining = 0;
            } else {
                --remaining;
            }
        }

        index = (index * 5 + 1) & 0x1fff;
        --probes;
    }

    return result;
}
}   // namespace ns_BSResource_Streamer_TableFind_BGSDeferredPathHelper

// @f4 0x14000f2d0
namespace ns_BSResource_Streamer_TableInsert_BGSDeferredPathHelper {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableInsert_BGSDeferredPathHelper(Table* table, Node* node) {
    uint32_t index = (uint32_t)((node->hash >> 4) & 0x1fff);
    uint32_t found = 0x2000;
    for (uint32_t i = 0x2000; found == 0x2000 && i; --i) {
        Node* b = table->buckets[index];
        if (!b || b == table->sentinel)
            found = index;
        index = (index * 5 + 1) & 0x1fff;
    }
    Node** slot = &table->buckets[found];
    node->slot = slot;
    *slot = node;
    ++table->count;
}
}   // namespace ns_BSResource_Streamer_TableInsert_BGSDeferredPathHelper

// @f4 0x14000f340
namespace ns_BSResource_Streamer_TableRemove_BGSDeferredPathHelper {
struct Node {
    char pad0[0x30];
    Node** slot;
    uint64_t hash;
};

struct Table {
    Node* buckets[8192];
    char pad[0x88498 - 0x10000];
    Node* sentinel;
    uint32_t count;
};

void BSResource_Streamer_TableRemove_BGSDeferredPathHelper(Table* table, Node* node) {
    *node->slot = table->sentinel;
    node->slot = nullptr;
    --table->count;
}
}   // namespace ns_BSResource_Streamer_TableRemove_BGSDeferredPathHelper

// @f4 0x14000f360
namespace ns_BSResource_Streamer_UnscheduleRequest_BGSDeferredPathHelper {
struct Sf360 { char pad[0x88490]; void* p; };
void* BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper(void*);
void BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper(void*);
void BSResource_Streamer_UnscheduleRequest_BGSDeferredPathHelper(Sf360* self, void* p)
{
    if (p == self->p) self->p = BSTIntrusiveRBTree_Iterate_BGSDeferredPathHelper(p);
    BSTIntrusiveRBTree_Remove_BGSDeferredPathHelper(p);
}
}   // namespace ns_BSResource_Streamer_UnscheduleRequest_BGSDeferredPathHelper

// @f4 0x1429a0010
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper

// @f4 0x1429a0040
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDeferredPathHelper {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDeferredPathHelper(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSDeferredPathHelper

// @f4 0x1429a0050
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper

// @f4 0x1429a0060
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2

// @f4 0x1429a0070
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3 {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3();
int atexit_atonexit(void (*fn)());

// Registers an exit-time cleanup routine.
int init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3()
{
    return atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3

// @f4 0x1429a0080
namespace ns_init_DEG_15_BGSDeferredPathHelper {
extern float DEG_1_BGSDeferredPathHelper;
extern float DEG_15_BGSDeferredPathHelper;

// Derives one global setting from another at startup.
void init_DEG_15_BGSDeferredPathHelper()
{
    DEG_15_BGSDeferredPathHelper = DEG_1_BGSDeferredPathHelper * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSDeferredPathHelper

// @f4 0x1429a00a0
namespace ns_init_DEG_1_BGSDeferredPathHelper {
extern float DEG_TO_RAD_BGSDeferredPathHelper;
extern float DEG_1_BGSDeferredPathHelper;

void init_DEG_1_BGSDeferredPathHelper()
{
    DEG_1_BGSDeferredPathHelper = DEG_TO_RAD_BGSDeferredPathHelper;
}
}   // namespace ns_init_DEG_1_BGSDeferredPathHelper

// @f4 0x1429a00c0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDeferredPathHelper {
extern unsigned char EmptyIdentifierSC_BGSDeferredPathHelper[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSDeferredPathHelper()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSDeferredPathHelper, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSDeferredPathHelper

// @f4 0x1429a00d0
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDeferredPathHelper {
extern float fHk2BSScaleSC_BGSDeferredPathHelper;
extern float fBS2HkScaleSC_BGSDeferredPathHelper;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSDeferredPathHelper()
{
    fBS2HkScaleSC_BGSDeferredPathHelper = 1.0f / fHk2BSScaleSC_BGSDeferredPathHelper;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSDeferredPathHelper

// @f4 0x1429a00f0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDeferredPathHelper {
extern float DEG_15_BGSDeferredPathHelper;
extern float fMaxAngleToConsiderForwardC_BGSDeferredPathHelper;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDeferredPathHelper()
{
    fMaxAngleToConsiderForwardC_BGSDeferredPathHelper = DEG_15_BGSDeferredPathHelper;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSDeferredPathHelper

// @f4 0x1429a0110
namespace ns_init_Movement_Constants_fSmallAngleS_BGSDeferredPathHelper {
extern float DEG_1_BGSDeferredPathHelper;
extern float fSmallAngleS_BGSDeferredPathHelper;

void init_Movement_Constants_fSmallAngleS_BGSDeferredPathHelper()
{
    fSmallAngleS_BGSDeferredPathHelper = DEG_1_BGSDeferredPathHelper;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSDeferredPathHelper

// @f4 0x1429a0130
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDeferredPathHelper {
extern float DEG_1_BGSDeferredPathHelper;
extern float fSmallAngleSpeedS_BGSDeferredPathHelper;

void init_Movement_Constants_fSmallAngleSpeedS_BGSDeferredPathHelper()
{
    fSmallAngleSpeedS_BGSDeferredPathHelper = DEG_1_BGSDeferredPathHelper;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSDeferredPathHelper

// @f4 0x1429a0150
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDeferredPathHelper {
extern "C" float fBS2HkScaleSC_BGSDeferredPathHelper;
extern "C" float vBS2HkScaleSC_BGSDeferredPathHelper;
extern "C" float vBS2HkScaleSC_m128_f32_1_BGSDeferredPathHelper;
extern "C" float vBS2HkScaleSC_m128_f32_2_BGSDeferredPathHelper;

// src: reasoned name - copies the source float into the three component globals.
void init_bhkConvert_vBS2HkScaleSC_BGSDeferredPathHelper()
{
    float v = fBS2HkScaleSC_BGSDeferredPathHelper;
    vBS2HkScaleSC_BGSDeferredPathHelper = v;
    vBS2HkScaleSC_m128_f32_1_BGSDeferredPathHelper = v;
    vBS2HkScaleSC_m128_f32_2_BGSDeferredPathHelper = v;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSDeferredPathHelper

// @f4 0x1429a0180
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDeferredPathHelper {
extern float fHk2BSScaleSC_BGSDeferredPathHelper;
extern float vHk2BSScaleSC_BGSDeferredPathHelper;
extern float vHk2BSScaleSC_m128_f32_1_BGSDeferredPathHelper;
extern float vHk2BSScaleSC_m128_f32_2_BGSDeferredPathHelper;

void init_bhkConvert_vHk2BSScaleSC_BGSDeferredPathHelper()
{
    const float defaultComponent = fHk2BSScaleSC_BGSDeferredPathHelper;
    vHk2BSScaleSC_BGSDeferredPathHelper = defaultComponent;
    vHk2BSScaleSC_m128_f32_1_BGSDeferredPathHelper = defaultComponent;
    vHk2BSScaleSC_m128_f32_2_BGSDeferredPathHelper = defaultComponent;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSDeferredPathHelper

// @f4 0x142b517c0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper {
// Reference-counted object: virtual slots, then a 32-bit count.
struct CountedObject {
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    long refCount;
};

// One table entry: an object pointer and an unused 64-bit field.
struct CountedEntry {
    CountedObject* object;
    uint64_t field_8;
};

extern CountedEntry BSTSingletonSDMBase_pinstanceS_3;

// Walks the table backwards from its end, releasing each object reference.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper() {
    int index = 0x1fffff;
    CountedEntry* cursor = &BSTSingletonSDMBase_pinstanceS_3;
    for (; index >= 0; --index) {
        --cursor;
        CountedObject* object = cursor->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCount) & 0x3ff) == 0) {
                object->VirtualSlot1();
            }
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSDeferredPathHelper

// @f4 0x142b51820
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper

// @f4 0x142b51830
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_2

// @f4 0x142b51840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSDeferredPathHelper_3

// @f4 0x142b51850
namespace ns_atexit_BSPathManager_QInstance_instance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSPathManager_QInstance_instance;
void BSPathManager_dtor(void *object);

void atexit_BSPathManager_QInstance_instance() { BSPathManager_dtor(&BSPathManager_QInstance_instance); }
}   // namespace ns_atexit_BSPathManager_QInstance_instance
