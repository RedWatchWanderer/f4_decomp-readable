// Functions of game/ai/combat/CombatBehaviorTreeNode in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <atomic>
#include <new>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1410cb7f0
namespace ns_CombatBehaviorTreeNode_lambda_3763db3e_ctor {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* CombatBehaviorTreeNode_lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_3763db3e_ctor

// @f4 0x1410cb810
namespace ns_CombatBehaviorTreeNode_lambda_3763db3e_operator_call {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool CombatBehaviorTreeNode_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::CombatBehaviorTreeNode_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_3763db3e_operator_call

// @f4 0x1410cb850
namespace ns_CombatBehaviorTreeNode_lambda_3917b636_ctor {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* CombatBehaviorTreeNode_lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_3917b636_ctor

// @f4 0x1410cb860
namespace ns_CombatBehaviorTreeNode_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeNode_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_3917b636_operator_call

// @f4 0x1410cb8b0
namespace ns_CombatBehaviorTreeNode_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTreeNode_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorTreeNode_lambda_4b841932_operator_call

// @f4 0x1410cb900
namespace ns_CombatBehaviorTreeNode_ctor {
struct FixedString {
  const char *data;
};
void BSFixedString_ctor(FixedString *);

// src: RTTI identifies the CombatBehaviorTreeNode vtable installed by this constructor.
class CombatBehaviorTreeNode {
public:
  CombatBehaviorTreeNode();
  virtual ~CombatBehaviorTreeNode();

  FixedString name;
  CombatBehaviorTreeNode *parent;
  CombatBehaviorTreeNode **children;
  uint32_t count;
};

CombatBehaviorTreeNode::CombatBehaviorTreeNode() {
  BSFixedString_ctor(&name);
  parent = 0;
  children = 0;
  count = 0;
}
}   // namespace ns_CombatBehaviorTreeNode_ctor

// @f4 0x1410cb940
namespace ns_CombatBehaviorTreeNode_dtor {
extern "C" void* CombatBehaviorTreeNode_vftable;
extern "C" void BSFixedString_dtor(void* self);

struct CombatBehaviorTreeNode {
    void* vtable;
    uint8_t unk08[0x10];
    void** items;
    uint32_t count;
};

extern "C" void CombatBehaviorTreeNode_dtor(CombatBehaviorTreeNode* self)
{
    self->vtable = &CombatBehaviorTreeNode_vftable;
    uint32_t i = 0;
    if (self->count > 0) {
        do {
            void* item = self->items[i];
            if (item != nullptr) {
                void** vt = *reinterpret_cast<void***>(item);
                reinterpret_cast<void(*)(void*, int)>(vt[0])(item, 1);
            }
            ++i;
        } while (i < self->count);
    }
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(self) + 8);
}
}   // namespace ns_CombatBehaviorTreeNode_dtor

// @f4 0x1410cb9a0
namespace ns_CombatBehaviorTreeNode_GetName {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* CombatBehaviorTreeNode_GetName(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_CombatBehaviorTreeNode_GetName

// @f4 0x1410cb9b0
namespace ns_CombatBehaviorTreeNode_GetDisplayName {
class DispatchInterface_7 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BSFixedString_QString(uint64_t);

uint64_t CombatBehaviorTreeNode_GetDisplayName(uint64_t arg1)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_7*>(arg1)->Invoke();
    const uint64_t callResult2 = BSFixedString_QString(callResult1);
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(callResult2);
    if (value4 != 0x21) {
        return callResult2;
    }
    return (callResult2 + 1);
}
}   // namespace ns_CombatBehaviorTreeNode_GetDisplayName

// @f4 0x1410cbb40
namespace ns_CombatBehaviorTreeNode_FindChild {
struct CombatBehaviorTreeNode_FindChild_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t* unk18;
    uint32_t unk20;
    uint32_t unk24;
};

extern "C" void* CombatBehaviorTreeNode_FindChild(CombatBehaviorTreeNode_FindChild_Struct* self, uint64_t* keyPtr)
{
    uint32_t count = self->unk20;
    uint32_t index = 0;
    if (count != 0) {
        uint64_t* items = self->unk18;
        uint64_t key = *keyPtr;
        uint64_t* item = items;
        do {
            if (*(uint64_t*)(*(uint64_t*)item + 8) == key) {
                if (index != 0xFFFFFFFF) {
                    return (void*)items[index];
                }
                return nullptr;
            }
            ++index;
            ++item;
        } while (index < count);
    }
    return nullptr;
}
}   // namespace ns_CombatBehaviorTreeNode_FindChild

// @f4 0x1410cbb80
namespace ns_CombatBehaviorTreeNode_FindChildIndex {
struct Cls {
    uint8_t unk00[0x18];
    void** unk18;
    uint32_t unk20;
};

extern "C" int CombatBehaviorTreeNode_FindChildIndex(Cls* self, void** key)
{
    uint32_t count = self->unk20;
    uint32_t idx = 0;
    if (count != 0) {
        void* k = *key;
        void** p = self->unk18;
        do {
            void* entry = *p;
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(entry) + 8) == k) {
                return static_cast<int>(idx);
            }
            ++idx;
            ++p;
        } while (idx < count);
    }
    return -1;
}
}   // namespace ns_CombatBehaviorTreeNode_FindChildIndex

// @f4 0x1410cbbc0
namespace ns_CombatBehaviorTreeNode_Enter {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_Enter()
{
}
}   // namespace ns_CombatBehaviorTreeNode_Enter

// @f4 0x1410cbbd0
namespace ns_CombatBehaviorTreeNode_Exit {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_Exit()
{
}
}   // namespace ns_CombatBehaviorTreeNode_Exit

// @f4 0x1410cbbe0
namespace ns_CombatBehaviorTreeNode_Update {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);  // makes the current node's parent the current node

// src: RTTI (slot 4 of CombatBehaviorTreeCreateContextNodeBase's vtable) and a reasoned name: the node is done, so the behavior thread it
// was given goes back to its parent node.
void ReturnToParent(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* thread)
{
    CombatBehaviorThread_Ascend(thread);
}
}   // namespace ns_CombatBehaviorTreeNode_Update

// @f4 0x1410cbbf0
namespace ns_CombatBehaviorTreeNode_Abort {
class CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorThread;

// Moves a behavior thread to the current node's parent node.
void CombatBehaviorThread_Ascend(CombatBehaviorThread* thread);

// Ends this node: the behavior thread it was given goes back to the parent node.
void CombatBehaviorTreeNode_Abort(CombatBehaviorTreeCreateContextNodeBase* node, CombatBehaviorThread* thread)
{
    CombatBehaviorThread_Ascend(thread);
}
}   // namespace ns_CombatBehaviorTreeNode_Abort

// @f4 0x1410cbc00
namespace ns_CombatBehaviorTreeNode_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNode_SaveGame

// @f4 0x1410cbc10
namespace ns_CombatBehaviorTreeNode_LoadGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNode_LoadGame()
{
}
}   // namespace ns_CombatBehaviorTreeNode_LoadGame

// @f4 0x1410cbc20
namespace ns_CombatBehaviorTreeNode_Validate {
class CombatBehaviorTreeCreateContextNodeBase;

bool CombatBehaviorTreeNode_Validate(const CombatBehaviorTreeCreateContextNodeBase*)
{
    return true;
}
}   // namespace ns_CombatBehaviorTreeNode_Validate

// @f4 0x1410cbc30
namespace ns_CombatBehaviorTreeNode_SetParent {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void CombatBehaviorTreeNode_SetParent(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace ns_CombatBehaviorTreeNode_SetParent

// @f4 0x1410cbc40
namespace ns_CombatBehaviorTreeWrapperNode_GetName {
// CombatBehaviorTreeWrapperNode_GetName: calls virtual function 1 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();  // 08
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_GetName();
};

void Object::CombatBehaviorTreeWrapperNode_GetName()
{
    inner->Unk01();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_GetName

// @f4 0x1410cbc60
namespace ns_CombatBehaviorTreeWrapperNode_Enter {
// CombatBehaviorTreeWrapperNode_Enter: calls virtual function 2 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();  // 10
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Enter();
};

void Object::CombatBehaviorTreeWrapperNode_Enter()
{
    inner->Unk02();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Enter

// @f4 0x1410cbc80
namespace ns_CombatBehaviorTreeWrapperNode_Exit {
// CombatBehaviorTreeWrapperNode_Exit: calls virtual function 3 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();  // 18
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Exit();
};

void Object::CombatBehaviorTreeWrapperNode_Exit()
{
    inner->Unk03();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Exit

// @f4 0x1410cbca0
namespace ns_CombatBehaviorTreeWrapperNode_Update {
// CombatBehaviorTreeWrapperNode_Update: calls virtual function 4 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();  // 20
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Update();
};

void Object::CombatBehaviorTreeWrapperNode_Update()
{
    inner->Unk04();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Update

// @f4 0x1410cbcc0
namespace ns_CombatBehaviorTreeWrapperNode_Abort {
// CombatBehaviorTreeWrapperNode_Abort: calls virtual function 5 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();  // 28
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Abort();
};

void Object::CombatBehaviorTreeWrapperNode_Abort()
{
    inner->Unk05();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Abort

// @f4 0x1410cbce0
namespace ns_CombatBehaviorTreeWrapperNode_SaveGame {
// CombatBehaviorTreeWrapperNode_SaveGame: calls virtual function 6 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();  // 30
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_SaveGame();
};

void Object::CombatBehaviorTreeWrapperNode_SaveGame()
{
    inner->Unk06();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_SaveGame

// @f4 0x1410cbd00
namespace ns_CombatBehaviorTreeWrapperNode_LoadGame {
// CombatBehaviorTreeWrapperNode_LoadGame: calls virtual function 7 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();  // 38
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_LoadGame();
};

void Object::CombatBehaviorTreeWrapperNode_LoadGame()
{
    inner->Unk07();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_LoadGame

// @f4 0x1410cbd20
namespace ns_CombatBehaviorTreeWrapperNode_Validate {
// CombatBehaviorTreeWrapperNode_Validate: calls virtual function 8 of the object held at +0x28.
// src: reasoned (name unknown)
class Inner {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();  // 40
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    Inner* inner;  // 28

    void CombatBehaviorTreeWrapperNode_Validate();
};

void Object::CombatBehaviorTreeWrapperNode_Validate()
{
    inner->Unk08();
}
}   // namespace ns_CombatBehaviorTreeWrapperNode_Validate

// @f4 0x1410cbd40
namespace ns_CombatBehaviorTreeRootNode_Enter {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int32_t mc; // +0xc
    uint8_t pad10[0x130];
    void* m140; // +0x140
};

struct Object2
{
    void* __restrict m0; // +0x0
};

void CombatBehaviorStack_CheckBuffer(Object*, unsigned int);
void CombatBehaviorThread_Descend_uint(Object*, unsigned int);

void CombatBehaviorTreeRootNode_Enter(void* apArg1, Object* apArg2)
{
    int value = apArg2->mc + 8;
    void* __restrict value2 = apArg2->m140;
    CombatBehaviorStack_CheckBuffer(apArg2, 8 + (&apArg2->mc)[0]);
    int value3;
    value3 = (&apArg2->mc)[0];
    apArg2->mc = value;
    Object2* __restrict sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)value3));
    sub->m0 = value2;
    CombatBehaviorThread_Descend_uint(apArg2, 0);
}
}   // namespace ns_CombatBehaviorTreeRootNode_Enter

// @f4 0x1410cbda0
namespace ns_CombatBehaviorTreeRootNode_Update {
uint64_t CombatBehaviorThread_Ascend_CombatBehaviorTreeNode(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeRootNode_Update(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    const uint64_t value41 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value171 = *reinterpret_cast<const uint64_t*>(static_cast<uint64_t>((value1 + 0xfffffff8u)) + value41);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (value1 + 0xfffffff8u);
    return CombatBehaviorThread_Ascend_CombatBehaviorTreeNode(arg2, value171);
}
}   // namespace ns_CombatBehaviorTreeRootNode_Update

// @f4 0x1410cbdd0
namespace ns_CombatBehaviorTreeRootNode_Abort {
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
};


void CombatBehaviorTreeRootNode_Abort(__int64 a0)
{
    (*(__int64*)((char*)((__int64)(a0))));
    ((vc0*)((__int64)(a0)))->s4();
    return;
}
}   // namespace ns_CombatBehaviorTreeRootNode_Abort

// @f4 0x1410cbde0
namespace ns_CombatBehaviorTreeRootNode_Validate {
// Whether a node can be the root of a combat behavior tree: it has exactly one child (the count at +0x20) and no parent (+0x10).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (CombatBehaviorTreeNode); the fields are named by their offset
class CombatBehaviorTreeNode
{
public:
    virtual ~CombatBehaviorTreeNode();

    unsigned char unknown008[0x8];
    CombatBehaviorTreeNode* unknown010;   // 010
    unsigned char unknown018[0x8];
    uint32_t unknown020;                  // 020
};

// src: RTTI (CombatBehaviorTreeRootNode)
class CombatBehaviorTreeRootNode : public CombatBehaviorTreeNode
{
public:
    bool Validate(const CombatBehaviorTreeNode* node);
};

bool CombatBehaviorTreeRootNode::Validate(const CombatBehaviorTreeNode* node)
{
    return node->unknown020 == 1 && !node->unknown010;
}
}   // namespace ns_CombatBehaviorTreeRootNode_Validate

// @f4 0x1410cbe00
namespace ns_CombatBehaviorTreeRootNode_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeRootNode_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeRootNode_SaveGame

// @f4 0x1410cbe10
namespace ns_CombatBehaviorTreeRootNode_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);

struct CombatBehaviorTreeRootNode_LoadGame_Struct {
    uint8_t* data;
    uint32_t unk08;
    uint32_t offset;
    uint8_t unk10[0x130];
    uint64_t value;
};

extern "C" void CombatBehaviorTreeRootNode_LoadGame(CombatBehaviorTreeRootNode_LoadGame_Struct* self, CombatBehaviorTreeRootNode_LoadGame_Struct* src)
{
    uint32_t newOffset = src->offset + 8;
    uint64_t value = src->value;
    CombatBehaviorStack_CheckBuffer(src, newOffset);
    uint32_t oldOffset = src->offset;
    src->offset = newOffset;
    uint64_t* slot = reinterpret_cast<uint64_t*>(src->data + oldOffset);
    std::atomic_signal_fence(std::memory_order_seq_cst);
    *slot = value;
}
}   // namespace ns_CombatBehaviorTreeRootNode_LoadGame

// @f4 0x1410cbe60
namespace ns_CombatBehaviorTreeRootNode_GetType {
struct FixedString;
void BSFixedString_ctor_char(FixedString* string, const char* text);

struct FixedString
{
    const char* text;

    explicit FixedString(const char* name) throw()
    {
        BSFixedString_ctor_char(this, name);
    }
};

extern FixedString CombatBehaviorTreeRootNode_GetClassType_type;
extern uint32_t CombatBehaviorTreeRootNode_GetClassType_local_static_guard;
void atexit_CombatBehaviorTreeRootNode_GetClassType_type();

int atexit_atonexit(void (*cleanup)());

FixedString* CombatBehaviorTreeRootNode_GetType()
{
    const uint32_t initialized = 1;
    if (!(CombatBehaviorTreeRootNode_GetClassType_local_static_guard & initialized))
    {
        CombatBehaviorTreeRootNode_GetClassType_local_static_guard |= initialized;
        FixedString* name = new (&CombatBehaviorTreeRootNode_GetClassType_type) FixedString("CombatBehaviorTreeRootNode");
        atexit_atonexit(atexit_CombatBehaviorTreeRootNode_GetClassType_type);
    }
    return &CombatBehaviorTreeRootNode_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeRootNode_GetType

// @f4 0x1410cbec0
namespace ns_CombatBehaviorTreeLinkNode_Enter {
extern uint8_t *CombatController_GetBehaviorTree(void *table, const void *key);
extern uint32_t CombatBehaviorThread_Descend_CombatBehaviorTreeNode(void *state, void *linkedNode);
extern uint32_t CombatBehaviorThread_Ascend(void *state);

// src: RTTI CombatBehaviorTreeLinkNode; reasoned resolution of a linked node.
uint32_t ResolveCombatBehaviorLink(const void *node, void *state) {
  uint8_t *data = static_cast<uint8_t *>(state);
  uint8_t *context = *reinterpret_cast<uint8_t **>(data + 0x158);
  void *table = *reinterpret_cast<void **>(context + 0x68);
  uint8_t *entry = CombatController_GetBehaviorTree(
      table, static_cast<const uint8_t *>(node) + 0x28);
  if (entry) {
    void *linkedNode = *reinterpret_cast<void **>(entry + 0x10);
    if (linkedNode)
      return CombatBehaviorThread_Descend_CombatBehaviorTreeNode(state, linkedNode);
  }
  *reinterpret_cast<uint32_t *>(data + 0x148) = 1;
  return CombatBehaviorThread_Ascend(state);
}
}   // namespace ns_CombatBehaviorTreeLinkNode_Enter

// @f4 0x1410cbf20
namespace ns_CombatBehaviorTreeLinkNode_Validate {
// src: RTTI (CombatBehaviorTreeLinkNode). Virtual slot 8: valid when the argument has no pending entries (+0x20)
// and the linked tree named at +0x28 exists in the tree registry (BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance, looked up by CombatBehaviorTreeManager_FindTree).
// Real names unknown.

struct TreeRegistry;
TreeRegistry* BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance();
void* CombatBehaviorTreeManager_FindTree(TreeRegistry* registry, const void* name);

struct Argument
{
    char unk00[0x20];
    uint32_t pendingCount;   // 20
};

// src: RTTI (CombatBehaviorTreeLinkNode)
class CombatBehaviorTreeLinkNode
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual bool Validate(Argument* argument);   // slot 8

    char unk08[0x28 - 0x08];
    char treeName[8];   // 28
};

bool CombatBehaviorTreeLinkNode::Validate(Argument* argument)
{
    bool valid = true;
    if (argument->pendingCount != 0)
        valid = false;
    if (!CombatBehaviorTreeManager_FindTree(BSTSingletonImplicit_CombatBehaviorTreeManager_QInstance(), treeName))
        valid = false;
    return valid;
}
}   // namespace ns_CombatBehaviorTreeLinkNode_Validate

// @f4 0x1410cbf80
namespace ns_CombatBehaviorTreeLinkNode_GetType {
extern int CombatBehaviorTreeLinkNode_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeLinkNode_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeLinkNode_GetClassType_type();

void* CombatBehaviorTreeLinkNode_GetType()
{
    if ((CombatBehaviorTreeLinkNode_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeLinkNode_GetClassType_local_static_guard = CombatBehaviorTreeLinkNode_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeLinkNode_GetClassType_type, "CombatBehaviorTreeLinkNode");
        atexit_atonexit(atexit_CombatBehaviorTreeLinkNode_GetClassType_type);
    }
    return CombatBehaviorTreeLinkNode_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeLinkNode_GetType

// @f4 0x1410cbff0
namespace ns_CombatBehaviorTreeNode_lambda_2660f225_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeNode_lambda_2660f225_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_2660f225_operator_call

// @f4 0x1410cc070
namespace ns_CombatBehaviorTreeNode_lambda_aad59316_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatBehaviorTreeNode_lambda_aad59316_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_aad59316_operator_call

// @f4 0x1410cc100
namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatBehaviorTreeNode_lambda_c8794a27_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_operator_call

// @f4 0x1410cc120
namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatBehaviorTreeNode_lambda_c8794a27_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_c8794a27_helper_func_cdecl

// @f4 0x1410cc170
namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_operator_call {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, Entry* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool CombatBehaviorTreeNode_lambda_96a1ecbf_operator_call(void* context, Entry** item)
{
    EntryManager* manager = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    Entry* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_operator_call

// @f4 0x1410cc1c0
namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatBehaviorTreeNode_lambda_96a1ecbf_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_CombatBehaviorTreeNode_lambda_96a1ecbf_helper_func_cdecl

// @f4 0x1410cc2c0
namespace ns_CombatBehaviorStack_StoreData_CombatBehaviorTreeNode {
struct CombatBehaviorTreeNode;

typedef const CombatBehaviorTreeNode* NodePtr;

class CombatBehaviorStack {
public:
    void CheckBuffer(uint32_t size);
    void StoreData(const NodePtr* data);

    void* m_buffer;
    uint32_t m_capacity;
    uint32_t m_size;
};

void CombatBehaviorStack::StoreData(const NodePtr* data)
{
    uint32_t newSize = m_size + sizeof(NodePtr);
    CheckBuffer(newSize);
    uint32_t pos = m_size;
    m_size = newSize;
    NodePtr* __restrict dest = (NodePtr*)((char*)m_buffer + pos);
    *dest = *data;
}
}   // namespace ns_CombatBehaviorStack_StoreData_CombatBehaviorTreeNode

// @f4 0x1410cc310
namespace ns_CombatBehaviorTreeNode_scalar_deleting_dtor {
extern "C" const void* const CombatBehaviorTreeNode_vftable[];

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

struct DeletingMember
{
    virtual ~DeletingMember();
};

// src: RTTI
class BSFixedString
{
public:
    uint64_t unk00;
    ~BSFixedString();
};

struct Object
{
    const void* const* vtable;
    BSFixedString name;
    uint64_t unk10;
    DeletingMember** children;
    uint32_t childCount;
};
void MemoryManager_UpdateInitState(void*,int*);
void MemoryManager_Deallocate(uint64_t* heap, Object* object, int mode);

Object* CombatBehaviorTreeNode_scalar_deleting_dtor(Object* object, uint32_t flags)
{
    object->vtable = CombatBehaviorTreeNode_vftable;

    for (uint32_t index = 0; index < object->childCount; ++index)
    {
        DeletingMember* child = object->children[index];
        if (child)
            delete child;
    }

    object->name.~BSFixedString();

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((void*)reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer), object, 0);
    }
    return object;
}
}   // namespace ns_CombatBehaviorTreeNode_scalar_deleting_dtor

// @f4 0x1410cc3b0
namespace ns_CombatBehaviorTreeLinkNode_GetClassType {
extern int CombatBehaviorTreeLinkNode_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeLinkNode_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeLinkNode_GetClassType_type();

void* CombatBehaviorTreeLinkNode_GetClassType()
{
    if ((CombatBehaviorTreeLinkNode_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeLinkNode_GetClassType_local_static_guard = CombatBehaviorTreeLinkNode_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeLinkNode_GetClassType_type, "CombatBehaviorTreeLinkNode");
        atexit_atonexit(atexit_CombatBehaviorTreeLinkNode_GetClassType_type);
    }
    return CombatBehaviorTreeLinkNode_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeLinkNode_GetClassType

// @f4 0x1410cc410
namespace ns_CombatBehaviorTreeRootNode_GetClassType {
extern int CombatBehaviorTreeRootNode_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeRootNode_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeRootNode_GetClassType_type();

void* CombatBehaviorTreeRootNode_GetClassType()
{
    if ((CombatBehaviorTreeRootNode_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeRootNode_GetClassType_local_static_guard = CombatBehaviorTreeRootNode_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeRootNode_GetClassType_type, "CombatBehaviorTreeRootNode");
        atexit_atonexit(atexit_CombatBehaviorTreeRootNode_GetClassType_type);
    }
    return CombatBehaviorTreeRootNode_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeRootNode_GetClassType

// @f4 0x142abc3b0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode

// @f4 0x142abc3e0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorTreeNode {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorTreeNode()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorTreeNode

// @f4 0x142abc3f0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode

// @f4 0x142abc400
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode

// @f4 0x142abc410
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode

// @f4 0x142abc420
namespace ns_init_DEG_15_CombatBehaviorTreeNode {
extern float DEG_1_CombatBehaviorTreeNode;
extern float DEG_15_CombatBehaviorTreeNode;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorTreeNode()
{
    DEG_15_CombatBehaviorTreeNode = DEG_1_CombatBehaviorTreeNode * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorTreeNode

// @f4 0x142abc440
namespace ns_init_DEG_1_CombatBehaviorTreeNode {
extern float DEG_TO_RAD_CombatBehaviorTreeNode;
extern float DEG_1_CombatBehaviorTreeNode;

void init_DEG_1_CombatBehaviorTreeNode()
{
    DEG_1_CombatBehaviorTreeNode = DEG_TO_RAD_CombatBehaviorTreeNode;
}
}   // namespace ns_init_DEG_1_CombatBehaviorTreeNode

// @f4 0x142abc460
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorTreeNode {
extern unsigned char EmptyIdentifierSC_CombatBehaviorTreeNode[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorTreeNode()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorTreeNode, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorTreeNode

// @f4 0x142abc470
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTreeNode {
extern float fHk2BSScaleSC_CombatBehaviorTreeNode;
extern float fBS2HkScaleSC_CombatBehaviorTreeNode;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTreeNode()
{
    fBS2HkScaleSC_CombatBehaviorTreeNode = 1.0f / fHk2BSScaleSC_CombatBehaviorTreeNode;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorTreeNode

// @f4 0x142abc490
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode {
extern float DEG_15_CombatBehaviorTreeNode;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode = DEG_15_CombatBehaviorTreeNode;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorTreeNode

// @f4 0x142abc4b0
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorTreeNode {
extern float DEG_1_CombatBehaviorTreeNode;
extern float fSmallAngleS_CombatBehaviorTreeNode;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorTreeNode()
{
    fSmallAngleS_CombatBehaviorTreeNode = DEG_1_CombatBehaviorTreeNode;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorTreeNode

// @f4 0x142abc4d0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeNode {
extern float DEG_1_CombatBehaviorTreeNode;
extern float fSmallAngleSpeedS_CombatBehaviorTreeNode;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeNode()
{
    fSmallAngleSpeedS_CombatBehaviorTreeNode = DEG_1_CombatBehaviorTreeNode;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorTreeNode

// @f4 0x142abc4f0
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeNode {
extern float fBS2HkScaleSC_CombatBehaviorTreeNode;
extern float vBS2HkScaleSC_CombatBehaviorTreeNode;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorTreeNode;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorTreeNode;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeNode()
{
	vBS2HkScaleSC_CombatBehaviorTreeNode = fBS2HkScaleSC_CombatBehaviorTreeNode;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorTreeNode = fBS2HkScaleSC_CombatBehaviorTreeNode;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorTreeNode = fBS2HkScaleSC_CombatBehaviorTreeNode;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorTreeNode

// @f4 0x142abc520
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeNode {
extern float fHk2BSScaleSC_CombatBehaviorTreeNode;
extern float vHk2BSScaleSC_CombatBehaviorTreeNode;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorTreeNode;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorTreeNode;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeNode()
{
	vHk2BSScaleSC_CombatBehaviorTreeNode = fHk2BSScaleSC_CombatBehaviorTreeNode;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorTreeNode = fHk2BSScaleSC_CombatBehaviorTreeNode;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorTreeNode = fHk2BSScaleSC_CombatBehaviorTreeNode;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorTreeNode

// @f4 0x142beb6e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode {
// Handle-referenced object: the low 10 bits of the count are the reference count; slot 1 deletes it.
class HandleObject
{
public:
    virtual ~HandleObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 0x08
};

// One slot of the global handle table: the object and its handle bookkeeping.
struct HandleEntry
{
    HandleObject* object;
    uint64_t bits;  // 0x08

    ~HandleEntry()
    {
        HandleObject* held = object;
        if (held && (_InterlockedDecrement(&held->handleRefCount) & 0x3ff) == 0)
            held->DeleteThis();
    }
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Exit-time destructor of the global handle table, last entry first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode()
{
    int remaining = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; remaining >= 0; --remaining)
    {
        --entry;
        entry->~HandleEntry();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorTreeNode

// @f4 0x142beb740
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorTreeNode

// @f4 0x142beb750
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorTreeNode

// @f4 0x142beb760
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorTreeNode

// @f4 0x142beb770
namespace ns_atexit_CombatBehaviorTreeLinkNode_GetClassType_type {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeLinkNode_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeLinkNode_GetClassType_type() { BSFixedString_dtor(&CombatBehaviorTreeLinkNode_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeLinkNode_GetClassType_type

// @f4 0x142beb780
namespace ns_atexit_CombatBehaviorTreeRootNode_GetClassType_type {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeRootNode_GetClassType_type;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeRootNode_GetClassType_type() { BSFixedString_dtor(&CombatBehaviorTreeRootNode_GetClassType_type); }
}   // namespace ns_atexit_CombatBehaviorTreeRootNode_GetClassType_type
