// Functions of shared/tempeffects/BSTempEffectParticle in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>
#include "TESForm.h"
#include "NiPoint3.h"

// @f4 0x140736240
namespace ns_BSTBTreePolicy_InsertEntry_BSTempEffectParticle_2 {
// Stand-ins (Q5 flagged until include/ has these).
struct Node {
    void* f00;            // +0x00
    char pad08[0x28];     // +0x08 .. +0x2f (Q4 debt)
    Node* f30;    // +0x30
    void* f38;            // +0x38
    char pad40[0x28];     // +0x40 .. +0x67 (Q4 debt)
    int f68;              // +0x68
};

struct Cls {
    char pad00[0x08];     // Q4 debt
    int f8;               // +0x08
    int fc;               // +0x0c
    char pad10[0x08];     // Q4 debt
    Node* f18;   // +0x18
};

struct A140736240 {
    void* f0;
    void* f8;
};

struct S140736240 {
    uint64_t f0;
    int f8;
};

extern bool BSTBTreePolicy_InsertEntry_BSTempEffectParticle(Cls*, Node*, int*, A140736240*, void*, void*, S140736240*, bool);
extern void* BSTObjectArenaScrapAlloc_Allocate(Cls*, int);

bool BSTBTreePolicy_InsertEntry_BSTempEffectParticle_2(Cls* self, Node** pp, void* p3, void* p4, uint64_t p5, bool p6)
{
    Node* cur = *pp;
    A140736240 a;
    a.f8 = 0;
    int status = 0;
    S140736240 s;
    s.f0 = p5;
    s.f8 = 1;
    bool ok = BSTBTreePolicy_InsertEntry_BSTempEffectParticle(self, cur, &status, &a, p3, p4, &s, p6);
    if (status != 0) {
        Node* n = self->f18;
        if (n != 0) {
            self->f18 = n->f30;
        } else {
            n = (Node*)BSTObjectArenaScrapAlloc_Allocate(self, 0x80);
            self->fc += 6;
        }
        n->f68 = 1;
        n->f30 = cur;
        n->f00 = a.f0;
        n->f38 = a.f8;
        *pp = n;
    }
    self->f8 += s.f8;
    return ok;
}
}   // namespace ns_BSTBTreePolicy_InsertEntry_BSTempEffectParticle_2

// @f4 0x140736320
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSTempEffectParticle {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSTempEffectParticle_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSTempEffectParticle(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSTempEffectParticle_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSTempEffectParticle

// @f4 0x1407363c0
namespace ns_BSTBTreePolicy_IterateNode_BSTempEffectParticle {
struct Visitor;

int lambda_1b931a86_operator_call(Visitor* v, void* key);

struct Node
{
    void* keys[6];
    Node* children[7];
    uint32_t count;

    int BSTBTreePolicy_IterateNode_BSTempEffectParticle(Visitor** v);
};

int Node::BSTBTreePolicy_IterateNode_BSTempEffectParticle(Visitor** v)
{
    uint32_t n = count;
    int result;
    if (n != 0)
    {
    void** k = keys;
    Node** c = children;
    do
    {
        if (*c)
        {
            result = (*c)->BSTBTreePolicy_IterateNode_BSTempEffectParticle(v);
            if (result != 1) return result;
        }
        result = lambda_1b931a86_operator_call(*v, *k);
        if (result != 1) return result;
        ++c; ++k;
    } while (--n);
    if (*c)
        result = (*c)->BSTBTreePolicy_IterateNode_BSTempEffectParticle(v);
    return result;
    }
    return 1;
}
}   // namespace ns_BSTBTreePolicy_IterateNode_BSTempEffectParticle

// @f4 0x140736550
namespace ns_BSTBTreePolicy_SetAtImpl_BSTempEffectParticle {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSTempEffectParticle(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BSTempEffectParticle(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSTempEffectParticle(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSTempEffectParticle

// @f4 0x140736570
namespace ns_BSTBTree_ctor_BSTempEffectParticle {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSTempEffectParticle(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSTempEffectParticle

// @f4 0x1407365c0
namespace ns_BSTBTreePolicy_ctor_BSTempEffectParticle {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSTempEffectParticle(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSTempEffectParticle

// @f4 0x140736610
namespace ns_BSTHashMapBase_ctor_BSTempEffectParticle {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSTempEffectParticle(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSTempEffectParticle

// @f4 0x140736660
namespace ns_BSTScrapSet_NiAVObject_ctor {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_NiAVObject_ctor(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_NiAVObject_ctor

// @f4 0x1407366e0
namespace ns_BGSParticleObjectCloneTask_ctor {
extern uint8_t BGSParticleObjectCloneTask_vftable[];
void IOTask_ctor(uint64_t, uint64_t, uint8_t);

uint64_t * BGSParticleObjectCloneTask_ctor(uint64_t *argument1,uint64_t *argument2,uint32_t argument3)

{
  uint64_t value1;

  IOTask_ctor((uint64_t)(argument1),(uint64_t)(1),(uint8_t)(1));
  *argument1 = (uint64_t)BGSParticleObjectCloneTask_vftable;
  value1 = *argument2;
  *argument2 = 0;
  argument1[8] = value1;
  *(uint32_t *)(argument1 + 9) = argument3;
  argument1[10] = 0;
  *(uint32_t *)(argument1 + 0xb) = 0;
  return argument1;
}
}   // namespace ns_BGSParticleObjectCloneTask_ctor

// @f4 0x1407367e0
namespace ns_BSTBTreePolicy_dtor_BSTempEffectParticle {
struct TreeNode {
    uint64_t keys[6];
    TreeNode* children[7];
    uint32_t count;
};

struct ReleaseVisitor {
};

struct NodeTree {
    void* unk00;
    uint32_t size;
    int32_t nodeBudget;
    TreeNode* root;
    TreeNode* freeNodes;

    void BSTBTreePolicy_ClearNode_BSTempEffectParticle(TreeNode** slot, ReleaseVisitor& visitor, bool release);
    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTObjectArenaScrapAllocBase_dtor();
    void BSTBTreePolicy_dtor_BSTempEffectParticle();
};

// Releases every node of the tree and of the free list, then resets the tree.
void NodeTree::BSTBTreePolicy_dtor_BSTempEffectParticle()
{
    TreeNode* node = root;
    if (node) {
        ReleaseVisitor visitor;
        uint32_t count = node->count;
        if (count) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_BSTempEffectParticle(child, visitor, true);
                ++child;
            } while (--count);
            BSTBTreePolicy_ClearNode_BSTempEffectParticle(child, visitor, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(node);
        nodeBudget -= 6;
    }
    TreeNode** slot = &root;
    *slot = 0;
    TreeNode* entry = freeNodes;
    while (entry) {
        TreeNode* current = entry;
        entry = entry->children[0];
        BSTObjectArenaScrapAlloc_Deallocate(current);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor();
}
}   // namespace ns_BSTBTreePolicy_dtor_BSTempEffectParticle

// @f4 0x140736990
namespace ns_NiPointer_BGSParticleObjectCloneTask_operator_assign {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_BGSParticleObjectCloneTask_operator_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace ns_NiPointer_BGSParticleObjectCloneTask_operator_assign

// @f4 0x140736a60
namespace ns_BGSParticleObjectCloneTask_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BGSParticleObjectCloneTask_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSParticleObjectCloneTask_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BGSParticleObjectCloneTask_dtor(apArg1, apArg2);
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
}   // namespace ns_BGSParticleObjectCloneTask_scalar_deleting_dtor

// @f4 0x140736ac0
namespace ns_BSTempEffectParticle_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTempEffectParticle_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectParticle_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSTempEffectParticle_dtor(apArg1, apArg2);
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
}   // namespace ns_BSTempEffectParticle_scalar_deleting_dtor

// @f4 0x140736b20
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSTempEffectParticle {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BSTempEffectParticle(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSTempEffectParticle

// @f4 0x140736b90
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTempEffectParticle {
extern "C" __declspec(dllimport) int __stdcall memcpy_s(void* destination, uint64_t destinationSize, const void* source, uint64_t byteCount);

struct Output
{
    uint64_t unknown000;
    uint64_t unknown008;
};

struct SourceTable
{
    uint64_t unknown000[6];
    uint64_t unknown030[2];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTempEffectParticle(Output* output, SourceTable* table, uint32_t index)
{
    memcpy_s(output, 8, &table->unknown000[index], 8);
    output->unknown008 = table->unknown030[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSTempEffectParticle

// @f4 0x140736be0
namespace ns_BSTBTreePolicy_ClearImpl_BSTempEffectParticle {
extern void BSTBTreePolicy_ClearNode_BSTempEffectParticle(void* self, void* a2, uint32_t* a3, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearImpl_BSTempEffectParticle(void* self, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t dummy;
    BSTBTreePolicy_ClearNode_BSTempEffectParticle(self, base + 0x10, &dummy, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSTempEffectParticle

// @f4 0x140736c40
namespace ns_BSTBTreePolicy_DeleteNode_BSTempEffectParticle {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSTempEffectParticle(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSTempEffectParticle

// @f4 0x140736c80
namespace ns_BGSParticleObjectCloneTask_Finish {
// src: RTTI .?AVBGSParticleObjectCloneTask@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSParticleObjectCloneTask {
public:
    virtual void Run();  // vtable slot 2
    virtual void Finish();  // vtable slot 3
};

// Does nothing in this class.
void BGSParticleObjectCloneTask::Finish()
{
}
}   // namespace ns_BGSParticleObjectCloneTask_Finish

// @f4 0x140736c90
namespace ns_NiTimeController_GetBeginKeyTime {
// src: reasoned name - the owner of the float this accessor returns.
class RateHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    float unk18;
    float unk1C;
};

float NiTimeController_GetBeginKeyTime(RateHolder* object)
{
    return object->unk1C;
}
}   // namespace ns_NiTimeController_GetBeginKeyTime

// @f4 0x140736ca0
namespace ns_NiTimeController_GetEndKeyTime {
// Returns the float at offset 0x20 of the object, the ninth float slot.
float NiTimeController_GetEndKeyTime(float* fields)
{
    return fields[8];
}
}   // namespace ns_NiTimeController_GetEndKeyTime

// @f4 0x140736cb0
namespace ns_NiPSysGravityModifier_GetGravityObj {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* NiPSysGravityModifier_GetGravityObj(UnkObject* self) {
    return self->unk30;
}
}   // namespace ns_NiPSysGravityModifier_GetGravityObj

// @f4 0x140736cc0
namespace ns_NiParticleSystem_GetModifierAt {
struct Node {
    Node* next;
    void* prev;
    void* item;
};

struct Owner {
    char unk000[0x170];
    Node* head;
    Node* tail;
    uint32_t count;
};

// Returns the item at the given position in the owner's list, or null.
void* NiParticleSystem_GetModifierAt(Owner* owner, uint32_t index)
{
    if (index >= owner->count) {
        return 0;
    }
    uint32_t i = 0;
    for (Node* node = owner->head; node;) {
        void* const& item = (&node->item)[0];
        node = node->next;
        void* value = item;
        if (i++ == index) {
            return value;
        }
    }
    return 0;
}
}   // namespace ns_NiParticleSystem_GetModifierAt

// @f4 0x140736d00
namespace ns_NiParticleSystem_GetModifierCount {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    unsigned int unk180;
};

unsigned int NiParticleSystem_GetModifierCount(C* self)
{
    return self->unk180;
}
}   // namespace ns_NiParticleSystem_GetModifierCount

// @f4 0x140736d10
namespace ns_BSTempEffectParticle_GetRTTI {
struct NiRTTI;
extern const NiRTTI BSTempEffectParticle_ms_RTTI;

class BSTempEffectParticle {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectParticle::GetRTTI() const
{
    return &BSTempEffectParticle_ms_RTTI;
}
}   // namespace ns_BSTempEffectParticle_GetRTTI

// @f4 0x140736d20
namespace ns_NiTListBase_GetSize {
struct Object
{
    uint8_t unk00[0x10];
    uint32_t value; // 0x10
};

// Returns the 32-bit field at offset 0x10.
uint32_t NiTListBase_GetSize(const Object* object)
{
    return object->value;
}
}   // namespace ns_NiTListBase_GetSize

// @f4 0x140736d30
namespace ns_BSTempEffectParticle_GetType {
// src: RTTI .?AVBSTempEffectParticle@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectParticle {
public:
    virtual uint32_t GetType();  // vtable slot 47
};

// Returns the constant 4 for this class.
uint32_t BSTempEffectParticle::GetType()
{
    return 4;
}
}   // namespace ns_BSTempEffectParticle_GetType

// @f4 0x140736d40
namespace ns_BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess {
struct Object
{
    void BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess();

    uint8_t unk00[0x58];
    uint32_t value; // 0x58
};

// Sets the field at 0x58 to 1.
void Object::BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess()
{
    value = 1;
}
}   // namespace ns_BGSParticleObjectCloneTask_MarkAsAddedToBackgroundProcess

// @f4 0x140736d50
namespace ns_BSTBTreePolicy_MoveToNode_BSTempEffectParticle {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSTempEffectParticle(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSTempEffectParticle

// @f4 0x140736dd0
namespace ns_BSTBTreePolicy_NewNode_BSTempEffectParticle {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSTempEffectParticle(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSTempEffectParticle

// @f4 0x140736e20
namespace ns_BGSParticleObjectCloneTask_Process {
// src: reasoned name
struct Source {
    char unknown000[1];
};

struct Target {
    char unknown000[1];
};

struct Object {
    char unknown000[0x40];
    Source source;
    char unknown041[7];
    uint32_t count;
    char unknown04c[4];
    Target target;

    bool BGSParticleObjectCloneTask_Process();
};

void CloneFromModelHandle_BSTempEffectParticle(Target* target, Source* source, uint32_t count);

// Copies the source into the target; reports false.
bool Object::BGSParticleObjectCloneTask_Process()
{
    CloneFromModelHandle_BSTempEffectParticle(&target, &source, count);
    return false;
}
}   // namespace ns_BGSParticleObjectCloneTask_Process

// @f4 0x140736ef0
namespace ns_BGSParticleObjectCloneTask_Run {
// src: RTTI .?AVBGSParticleObjectCloneTask@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSParticleObjectCloneTask {
public:
    virtual void Run();  // vtable slot 2
    virtual void Finish();  // vtable slot 3
};

// Does nothing in this class.
void BGSParticleObjectCloneTask::Run()
{
}
}   // namespace ns_BGSParticleObjectCloneTask_Run

// @f4 0x140736f00
namespace ns_BSTScrapSet_Entry_Set_NiAVObject_NiAVObject {
// Copies the leading pointer-sized value from src into dst.
void BSTScrapSet_Entry_Set_NiAVObject_NiAVObject(void** dst, void** src) {
    *dst = *src;
}
}   // namespace ns_BSTScrapSet_Entry_Set_NiAVObject_NiAVObject

// @f4 0x140736f10
namespace ns_BSTHashMapBase_SetAt_NiAVObject_NiAVObject {
void BSTBTreePolicy_SetAtImpl_NiAVObject_NiAVObject();

void BSTHashMapBase_SetAt_NiAVObject_NiAVObject(void)
{
    BSTBTreePolicy_SetAtImpl_NiAVObject_NiAVObject();
    return;
}
}   // namespace ns_BSTHashMapBase_SetAt_NiAVObject_NiAVObject

// @f4 0x140736f20
namespace ns_BSTBTreePolicy_SetAtImpl_NiAVObject_NiAVObject {
struct BTreeNode {
    uint64_t keys[6];
    BTreeNode* children[7];
    uint32_t count;
};

struct BTree {
    void* field_0;
    uint32_t size;
    uint32_t nodeCount;
    BTreeNode* root;
    BTreeNode* freeList;
};

struct BTreeSplit {
    uint64_t key;
    BTreeNode* right;
};

struct BTreeInsertState {
    bool* owner;
    uint32_t added;
};

BTreeNode* BSTObjectArenaScrapAlloc_Allocate(BTree* tree, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSTempEffectParticle(BTree* tree, BTreeNode* node, int* split, BTreeSplit* result, const uint64_t* key, void* value,
                   BTreeInsertState* state, bool replace);

bool BSTBTreePolicy_SetAtImpl_NiAVObject_NiAVObject(BTree* tree, const uint64_t* key, void* value)
{
    if (!tree->root) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 0;
        tree->root = node;
        node->children[0] = 0;
    }
    BTreeNode* root = tree->root;
    bool seen;
    BTreeSplit result;
    result.right = 0;
    int split = 0;
    BTreeInsertState state = { &seen, 1 };
    bool added = BSTBTreePolicy_InsertEntry_BSTempEffectParticle(tree, root, &split, &result, key, value, &state, false);
    if (split) {
        BTreeNode* node = tree->freeList;
        if (node) {
            tree->freeList = node->children[0];
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
            tree->nodeCount += 6;
        }
        node->count = 1;
        node->children[0] = root;
        node->keys[0] = result.key;
        node->children[1] = result.right;
        tree->root = node;
    }
    tree->size += state.added;
    return added;
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_NiAVObject_NiAVObject

// @f4 0x140737090
namespace ns_BSTBTreePolicy_ShiftRight_BSTempEffectParticle {
struct Slot;

void BSTBTreePolicy_ShiftRight_BSTempEffectParticle(Slot** slots, uint32_t first, uint32_t last)
{
    const uint32_t count = last - first;
    if (count != 0)
    {
        const size_t index = first;
        const size_t bytes = count * sizeof(*slots);
        Slot** source = slots + index;
        memmove_s(source + 1, bytes, source, bytes);
        memmove_s(slots + (index + 8), bytes, slots + (index + 7), bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSTempEffectParticle

// @f4 0x142a64070
namespace ns_init_BSTempEffectParticle_ms_RTTI {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectParticle_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectParticle type by name.  src: STRING "BSTempEffectParticle"
void init_BSTempEffectParticle_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectParticle_ms_RTTI, "BSTempEffectParticle", &BSTempEffect_ms_RTTI);
}
}   // namespace ns_init_BSTempEffectParticle_ms_RTTI

// @f4 0x142a64090
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectParticle {
extern unsigned char EmptyIdentifierSC_BSTempEffectParticle[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectParticle()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BSTempEffectParticle, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BSTempEffectParticle
