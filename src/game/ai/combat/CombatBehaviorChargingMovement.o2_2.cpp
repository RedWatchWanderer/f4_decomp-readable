// Functions of game/ai/combat/CombatBehaviorChargingMovement in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <float.h>
#include <new>
#include <type_traits>
#include "NiPoint3.h"
#include "BSScrapArray.h"
#include <cstdint>
#include <string.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include <cstring>

// @f4 0x14086ea30
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_4 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_4(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_4(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_4

// @f4 0x14086ea50
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_5 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_5(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_5(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_5

// @f4 0x14086ea70
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_6 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_6(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_6(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_6

// @f4 0x14086ea90
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_7 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_7(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_7(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_7

// @f4 0x14086eab0
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_8 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_8(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_8(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_8

// @f4 0x14086ead0
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_9 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_9(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_9(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_9

// @f4 0x14086eaf0
namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_10 {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_10(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_10(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_Destroy_CombatBehaviorChargingMovement_10

// @f4 0x14086eb10
namespace ns_BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy {
// src: reasoned name. Any object deleted through its virtual destructor.
class DeletableObject {
public:
    virtual ~DeletableObject();
};

// src: reasoned name (one instance of a deleter functor template). Deletes the object, if any.
struct ObjectDeleter {
    void BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy(DeletableObject* object) const;
};

void ObjectDeleter::BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy(DeletableObject* object) const
{
    delete object;
}
}   // namespace ns_BSTDerivedCreator_CombatChargingSearchData_CombatObjectBase_Destroy

// @f4 0x14086eb30
namespace ns_BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement {
void BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement

// @f4 0x14086eb40
namespace ns_BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement_2 {
void BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement_2(void* rcx)
{
    *(void**)((char*)rcx + 0x10) = nullptr;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement_2

// @f4 0x14086eb50
namespace ns_BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement_3 {
void BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement_3(void *object) {
  char *bytes = static_cast<char *>(object);
  *reinterpret_cast<uint64_t *>(bytes + 8) = 0;
}
}   // namespace ns_BSTScatterTableKernel_DestructEntry_CombatBehaviorChargingMovement_3

// @f4 0x14086eb60
namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatBehaviorChargingMovement()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement

// @f4 0x14086eb70
namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_CombatBehaviorTreeNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x14086eb80
namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_2 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatBehaviorChargingMovement_2()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_2

// @f4 0x14086eb90
namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_3 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatBehaviorChargingMovement_3()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_3

// @f4 0x14086eba0
namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_4 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatBehaviorChargingMovement_4()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_4

// @f4 0x14086ebb0
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_DestructItems()
{
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_DestructItems

// @f4 0x14086ebc0
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_DestructItems

// @f4 0x14086ebd0
namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_5 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_CombatBehaviorChargingMovement_5()
{
}
}   // namespace ns_BSTArray_DestructItems_CombatBehaviorChargingMovement_5

// @f4 0x14086ebe0
namespace ns_BSTScatterTableBase_EndImpl_CombatBehaviorChargingMovement {
// src: modding community (BSTScatterTable entry, 0x10 bytes).
struct ScatterEntry10 {
    char bytes[0x10];
};

// src: reasoned name. A BSTScatterTable iterator: the current entry and the end of the entries.
struct ScatterIterator10 {
    ScatterIterator10(ScatterEntry10* entry, ScatterEntry10* end) : entry(entry), end(end) {}

    ScatterEntry10* entry;  // 00
    ScatterEntry10* end;    // 08
};

// src: modding community (BSTScatterTable with 0x10-byte entries).
struct ScatterTable10 {
    uint32_t unk00;            // 00
    uint32_t capacity;         // 04
    char unk08[0x18];          // 08
    ScatterEntry10* entries;   // 20
};

class ScatterTable10Ends : public ScatterTable10 {
public:
    ScatterIterator10 BSTScatterTableBase_EndImpl_CombatBehaviorChargingMovement();
};

// src: reasoned name (BSTScatterTable::end, one instance of the template; the class exists only to make it a
// member). The past-the-end iterator, or a null one when no entries are allocated.
ScatterIterator10 ScatterTable10Ends::BSTScatterTableBase_EndImpl_CombatBehaviorChargingMovement()
{
    if (entries) {
        ScatterEntry10* end = entries + capacity;
        return ScatterIterator10(end, end);
    }
    return ScatterIterator10(0, 0);
}
}   // namespace ns_BSTScatterTableBase_EndImpl_CombatBehaviorChargingMovement

// @f4 0x14086ec10
namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Enter {
// src: PC_PDB_2019 0x14086ec10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
uint32_t RandomChanceChildSelector_SelectChild(uint8_t*, uint8_t*, uint32_t);
void CombatBehaviorThread_Ascend_void(uint8_t*);
void CombatBehaviorThread_Descend_u_int(uint8_t*, uint32_t);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

void CombatBehaviorChildSelector_RandomChanceChildSelector_Enter(uint8_t* self)
{
    uint64_t t0;
    uint64_t t1;
    uint32_t r2;
    uint64_t t3;
    t0 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x138);
    r2 = RandomChanceChildSelector_SelectChild((self + 0x4), (uint8_t*)t1, 0xffffffffu);
    t3 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    if ((r2 != 0xffffffffu)) {
        CombatBehaviorThread_Descend_u_int((uint8_t*)t3, r2);
        return;
    } else {
        CombatBehaviorThread_SetFailed((uint8_t*)t3, true);
        CombatBehaviorThread_Ascend_void((uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
        return;
    }
}
}   // namespace ns_CombatBehaviorChildSelector_RandomChanceChildSelector_Enter

// @f4 0x14086ec80
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter {
class CombatBehaviorTreeNode;

class CombatBehaviorThread
{
public:
    void Ascend();
    void SetFailed(bool abFailed);

    CombatBehaviorTreeNode* GetNode() const { return pNode; }
    char pad00[0x138];
    CombatBehaviorTreeNode* pNode;      // 0x138
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

class CombatBehavior
{
protected:
    CombatBehaviorThread* CreateChildThread(unsigned int auiChild, bool abFlag) const;
};

class CombatBehaviorNode : public CombatBehavior
{
public:
    char node;
};

class ConditionalChildSelector
{
public:
    unsigned int SelectChild(const CombatBehaviorTreeNode* apNode, unsigned int auiPrev) const;
    char sel;
};

template <class Selector>
class CombatBehaviorDynamicSelector : public CombatBehaviorNode, public Selector
{
public:
    void Enter();

    CombatBehaviorThread* pChildThread;     // 0x08
    unsigned int uiCurrentChild;            // 0x10
};

// src: PC_PDB_2019 0x14086ec80
template <>
void CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter()
{
    uiCurrentChild = SelectChild(CombatBehaviorController_pCurrentThread->GetNode(), 0xffffffff);
    if (uiCurrentChild != 0xffffffff)
    {
        pChildThread = CreateChildThread(uiCurrentChild, true);
    }
    else
    {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    }
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter

// @f4 0x14086ed10
namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Enter {
// src: PC_PDB_2019 0x14086ed10 (declaration types; members are read and written at byte offsets)

extern __declspec(thread) uint8_t CombatBehaviorController_pCurrentThread[];
uint32_t NextChildSelector_SelectChild(uint8_t*, uint8_t*, uint32_t);
void CombatBehaviorThread_Ascend_void(uint8_t*);
void CombatBehaviorThread_Descend_u_int(uint8_t*, uint32_t);
void CombatBehaviorThread_SetFailed(uint8_t*, bool);

void CombatBehaviorFallbackSelector_NextChildSelector_Enter(uint8_t* self)
{
    uint32_t t0;
    uint64_t t1;
    uint64_t t2;
    uint32_t r3;
    uint64_t t4;
    t0 = *(uint32_t*)(self + 0x4);
    t1 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    t2 = *(uint64_t*)((uint8_t*)(uint8_t*)t1 + 0x138);
    r3 = NextChildSelector_SelectChild((self + 0x1), (uint8_t*)t2, t0);
    *(uint32_t*)(self + 0x4) = r3;
    t4 = *(uint64_t*)(CombatBehaviorController_pCurrentThread);
    if ((r3 != 0xffffffffu)) {
        CombatBehaviorThread_Descend_u_int((uint8_t*)t4, r3);
        return;
    } else {
        CombatBehaviorThread_SetFailed((uint8_t*)t4, true);
        CombatBehaviorThread_Ascend_void((uint8_t*)*(uint64_t*)(CombatBehaviorController_pCurrentThread));
        return;
    }
}
}   // namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_Enter

// @f4 0x14086ed90
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement {
typedef uint64_t (*Callback0R)(void);
typedef void (*Callback0V)(void);
extern void CombatBehaviorThread_Ascend_void(uint64_t);
extern void CombatBehaviorThread_Descend_u_int(uint64_t, uint64_t);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement(int64_t argument1,int64_t argument2)
{
  char value1;

  ((Callback0V)(*(uint64_t *)(argument1 + 0x30)))();
  value1 = (char)(((Callback0R)(*(uint64_t *)(argument1 + 0x28)))());
  if (value1 != '\0') {
    CombatBehaviorThread_Descend_u_int((uint64_t)(argument2), (uint64_t)(0));
    return;
  }
  if (*(char *)(argument1 + 0x38) != '\0') {
    *(uint32_t *)(argument2 + 0x148) = 1;
  }
  CombatBehaviorThread_Ascend_void((uint64_t)(argument2));
  return;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement

// @f4 0x14086ede0
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_2 {
struct Object;
struct Arg1;

struct Member28_Object
{
	char data[0x20];
};

struct Object
{
	char pad00[0x28];
	Member28_Object k28;
	unsigned char u48;
};

struct Arg1
{
	char pad00[0x148];
	unsigned int u148;
};

unsigned char CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement_2(void*);
void CombatBehaviorThread_Descend_u_int(Arg1*, unsigned int);
void CombatBehaviorThread_Ascend_void(Arg1*);

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_2(Object* apThis, Arg1* apArg1)
{
	unsigned char r0 = CombatBehaviorFunc1_operator_cast_bool_bool_CombatBehaviorChargingMovement_2(&apThis->k28);
	if ((unsigned char)r0)
	{
	CombatBehaviorThread_Descend_u_int(apArg1, 0);
	return;
	}
	if (apThis->u48)
	{
	apArg1->u148 = 1;
	}
	CombatBehaviorThread_Ascend_void(apArg1);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_2

// @f4 0x14086ee40
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_3 {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct CombatBehaviorThread14088c6a0
{
    char pad000[0x128];
    ValueHandle handle;
    char pad138[0x148 - 0x138];
    int eState;
};

// CombatBehaviorThread::Ascend
void CombatBehaviorThread_Ascend_void(CombatBehaviorThread14088c6a0* apThread);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend_u_int(CombatBehaviorThread14088c6a0* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread14088c6a0* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA, ContextBaseB
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread14088c6a0* pThread = CombatBehaviorController_pCurrentThread;
        ValueHandle handle = pThread->handle;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode
{
    char pad00[0x28];
    Expression expression;
    bool bFailState;
};

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_3(const ConditionalNode* node, CombatBehaviorThread14088c6a0* apThread)
{
    if (node->expression)
    {
        CombatBehaviorThread_Descend_u_int(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eState = 1;
    CombatBehaviorThread_Ascend_void(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_3

// @f4 0x14086eee0
namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_4 {
// addr: 0x14088c6a0
// src: reasoned from PC_PDB_2019 0x14088c6a0 (CombatBehaviorTreeConditionalNode grenade expression Enter)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct CombatBehaviorThread14088c6a0
{
    char pad000[0x128];
    ValueHandle handle;
    char pad138[0x148 - 0x138];
    int eState;
};

// CombatBehaviorThread::Ascend
void CombatBehaviorThread_Ascend_void(CombatBehaviorThread14088c6a0* apThread);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend_u_int(CombatBehaviorThread14088c6a0* apThread, unsigned int aChild);

extern __declspec(thread) CombatBehaviorThread14088c6a0* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextGrenade : ContextBaseA, ContextBaseB
{
    float Test() const;
};

typedef float (CombatBehaviorContextGrenade::*MemberFunc)() const;

struct Expression
{
    bool (*func)(float);
    MemberFunc member;

    operator bool() const // inlined accessor
    {
        CombatBehaviorThread14088c6a0* pThread = CombatBehaviorController_pCurrentThread;
        ValueHandle handle = pThread->handle;
        return func((((CombatBehaviorContextGrenade*)GetValuePointer(handle.values, handle.index))->*member)());
    }
};

struct ConditionalNode
{
    char pad00[0x28];
    Expression expression;
    bool bFailState;
};

void CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_4(const ConditionalNode* node, CombatBehaviorThread14088c6a0* apThread)
{
    if (node->expression)
    {
        CombatBehaviorThread_Descend_u_int(apThread, 0);
        return;
    }
    if (node->bFailState)
        apThread->eState = 1;
    CombatBehaviorThread_Ascend_void(apThread);
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_Enter_CombatBehaviorChargingMovement_4

// @f4 0x14086ef80
namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorChargingMovement {
struct CombatBehaviorContextChargingMovement
{
    void CombatBehaviorContextChargingMovement_ctor();
};

struct CombatBehaviorStack;

struct CombatBehaviorStackObjectPtr
{
    CombatBehaviorStack* stack;
    uint32_t offset;
};

struct CombatBehaviorStack
{
    char* data;
    uint32_t capacity;
    uint32_t size;
    void CheckBuffer(uint32_t newSize);
    CombatBehaviorStackObjectPtr Push(uint32_t size);
};

struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;
    char pad10[278];
};

struct CombatStaticBlackboardMemberArrayCloseMovement
{
    char pad00[24];
    uint32_t count;
};

struct CombatBehaviorTreeCreateContextNodeBase;

struct CombatBehaviorTreeCreateContextNodeCombatBehaviorContextChargingMovement
{
    CombatBehaviorTreeCreateContextNodeBase* base;
    void CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorChargingMovement(CombatBehaviorThread* thread, CombatBehaviorStackObjectPtr contextPtr) const;
    void Enter(CombatBehaviorThread* apThread) const;
};

CombatStaticBlackboardMemberArrayCloseMovement* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();

CombatBehaviorStackObjectPtr CombatBehaviorStack::Push(uint32_t size)
{
    uint32_t newSize = size + this->size;
    CheckBuffer(newSize);
    CombatBehaviorStackObjectPtr result;
    result.stack = this;
    result.offset = this->size;
    this->size = newSize;
    if (this->data + result.offset)
        ((CombatBehaviorContextChargingMovement*)(this->data + result.offset))->CombatBehaviorContextChargingMovement_ctor();
    return result;
}

// src: PC_PDB_2019 0x14086ef80
void CombatBehaviorTreeCreateContextNodeCombatBehaviorContextChargingMovement::Enter(CombatBehaviorThread* apThread) const
{
    uint32_t contextSize = (BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2()->count + 3) & 0xfffffffc;
    CombatBehaviorStackObjectPtr pcontextPtr = apThread->Stack.Push((contextSize + 0x70) & 0xfffffffc);
    this->CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorChargingMovement(apThread, pcontextPtr);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Enter_CombatBehaviorChargingMovement

// @f4 0x14086f000
namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorChargingMovement {
// src: PDB 1.10.155
struct AITimer
{
	float fStartTime;
	float fTargetTime;
};

// src: PDB 1.10.155
struct CombatBehaviorStack
{
	unsigned __int8* pBuffer;
	unsigned int uiBufferSize;
	unsigned int uiSize;
};

// src: PDB 1.10.155 (only the members this function touches; StackFrameArray and the tail are padding here)
struct CombatBehaviorThread
{
	CombatBehaviorStack Stack;
	unsigned __int8 gap0010[0x110]; // BSTSmallArray<BSTTuple<CombatBehaviorTreeNode const*, unsigned int>, 16> StackFrameArray
	unsigned int uiStackPosition;
};

// src: PDB 1.10.155
struct ConditionalChildSelector
{
};

// src: PDB 1.10.155 (CombatBehaviorDynamicSelector<Selector>: CombatBehaviorNode, Selector; both bases empty)
template <class Selector>
struct CombatBehaviorDynamicSelector
{
	unsigned __int8 gap0;
	CombatBehaviorThread* pChildThread;
	unsigned int uiCurrentChild;
	float fInterval;
	AITimer UpdateTimer;
};

// src: PDB 1.10.155
struct CombatBehaviorTreeNode
{
	void* pvfTable; // CombatBehaviorTreeNode_vtbl*
	unsigned __int8 padName[8]; // BSFixedString Name
	CombatBehaviorTreeNode* pParent;
	CombatBehaviorTreeNode** pChildArray;
	unsigned int uiChildCount;
};

// src: PDB 1.10.155 (CombatBehaviorTreeNodeObjectBase<NodeT> is an empty base between the two)
template <class NodeT, class DataT>
struct CombatBehaviorTreeNodeObject1 : CombatBehaviorTreeNode
{
	DataT Data1;
};

// AITimer::fTimer (src: PDB 1.10.155)
extern float AITimer_fTimer;

// CombatBehaviorStack::CheckBuffer (src: PDB 1.10.155)
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* pStack, unsigned int uiSize);

// CombatBehaviorDynamicSelector<ConditionalChildSelector>::Enter (src: PDB 1.10.155)
void CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter(CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector);

// CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>::Enter
// (src: PDB 1.10.155; RTTI virtual slot 2 of the node object class)
void CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorChargingMovement(
	CombatBehaviorTreeNodeObject1<CombatBehaviorDynamicSelector<ConditionalChildSelector>, float>* pThis,
	CombatBehaviorThread* apThread)
{
	unsigned int uiNewSize =
		apThread->Stack.uiSize + sizeof(CombatBehaviorDynamicSelector<ConditionalChildSelector>);
	CombatBehaviorStack_CheckBuffer(&apThread->Stack, uiNewSize);

	unsigned int uiOldSize = apThread->Stack.uiSize;
	apThread->Stack.uiSize = uiNewSize;

	CombatBehaviorDynamicSelector<ConditionalChildSelector>* pSelector =
		(CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(apThread->Stack.pBuffer + uiOldSize);
	if (pSelector != nullptr)
	{
		float fTimer;
		float Data1 = pThis->Data1;
		pSelector->pChildThread = nullptr;
		pSelector->uiCurrentChild = -1;
		pSelector->fInterval = Data1;
		AITimer* pUpdateTimer = &pSelector->UpdateTimer;
		pUpdateTimer->fStartTime = -FLT_MAX;
		pUpdateTimer->fTargetTime = -FLT_MAX;
		fTimer = AITimer_fTimer;
		pUpdateTimer->fTargetTime = Data1;
		pUpdateTimer->fStartTime = fTimer;
	}

	CombatBehaviorDynamicSelector_ConditionalChildSelector_Enter((CombatBehaviorDynamicSelector<ConditionalChildSelector>*)(
		apThread->Stack.pBuffer + apThread->uiStackPosition));
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_Enter_CombatBehaviorChargingMovement

// @f4 0x14086f110
namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_Enter {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorIdle_ctor(uint64_t, float);

uint64_t CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_Enter(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    const uint64_t callResult1 = CombatBehaviorStack_CheckBuffer(arg2, (value1 + 8));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (value1 + 8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((static_cast<uint64_t>(value3) + value5) == 0) {
        return callResult1;
    }
    const float value6 = *reinterpret_cast<const float*>(arg1 + 0x28);
    const uint64_t callResult2 = CombatBehaviorIdle_ctor((static_cast<uint64_t>(value3) + value5), value6);
    return callResult2;
}
}   // namespace ns_CombatBehaviorTreeNodeObject1_CombatBehaviorIdle_float_Enter

// @f4 0x14086f160
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChargingMovement {
uint64_t CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);
uint64_t CombatBehaviorSetBlackboardFlag_ctor(uint64_t, uint64_t, uint32_t);

uint64_t CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChargingMovement(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    const uint64_t callResult1 = CombatBehaviorStack_CheckBuffer(arg2, (value1 + 4));
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg2 + 0xc) = (value1 + 4);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((static_cast<uint64_t>(value3) + value5) == 0) {
        return callResult1;
    }
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(arg1 + 0x30);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    const uint64_t callResult2 = CombatBehaviorSetBlackboardFlag_ctor((static_cast<uint64_t>(value3) + value5), value7, static_cast<uint32_t>(value6));
    return callResult2;
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChargingMovement

// @f4 0x14086f1b0
namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChargingMovement_2 {
struct Source_14086f1b0 {
    uint8_t unk00[0x28];
    uint32_t firstValue;
    uint32_t secondValue;
};

struct Object_14086f1b0 {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset;
    uint8_t unk10[0x110];
    uint32_t tailOffset;
};

struct Record_14086f1b0 {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t unk02[2];
    uint32_t firstValue;
    uint32_t secondValue;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint8_t unk28;
};

void CombatBehaviorStack_CheckBuffer(Object_14086f1b0* buffer, uint32_t size);
void CombatBehaviorEventSink_ctor_CombatBehaviorChargingMovement_6(void* target);
void CombatBehaviorWithdraw_Enter(uint8_t* data);

void CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChargingMovement_2(Source_14086f1b0* source, Object_14086f1b0* buffer)
{
    uint32_t end = buffer->offset + 0x30;
    CombatBehaviorStack_CheckBuffer(buffer, end);
    uint32_t start = buffer->offset;
    buffer->offset = end;
    Record_14086f1b0* record = (Record_14086f1b0*)(buffer->data + start);

    if (record != 0)
    {
        uint32_t second = source->secondValue;
        uint32_t first = source->firstValue;
        CombatBehaviorEventSink_ctor_CombatBehaviorChargingMovement_6(&record->unk01);
        record->firstValue = first;
        record->secondValue = second;
        (&record->unk10)[0] = 0;
        record->unk18 = 0;
        record->unk20 = 0;
        record->unk28 = 0;
    }

    CombatBehaviorWithdraw_Enter(buffer->data + buffer->tailOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject2_Enter_CombatBehaviorChargingMovement_2

// @f4 0x14086f240
namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorChargingMovement {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0;
    uint8_t pad8[0x4];
    int mc;
    int8_t pad10[0x110];
    int m120;
};

struct Object2
{
    uint8_t pad0[0x28];
    int m28;
    volatile int m2c;
    void CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorChargingMovement(Object* apArg2);
    uint8_t m30;

};

struct Object3
{
    void* __restrict m0;
    void* m8;
    uint32_t m10;
    unsigned int m14;
    uint32_t m18;
    int m1c;
    unsigned char m20;
};

void CombatBehaviorAnimate_Enter(void*);
void CombatBehaviorStack_CheckBuffer(Object*, int) throw();
void Object2::CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorChargingMovement(Object* apArg2)
{
    auto t1 = apArg2->mc;
    int value = t1 + 0x28;
    CombatBehaviorStack_CheckBuffer(apArg2, value);
    int value2 = apArg2->mc;
    apArg2->mc = value;
    auto t3 = (uint8_t*)apArg2->m0;
    Object3* sub = (Object3*)(((unsigned __int64)(uint32_t)value2) + (t3));
    if (sub)
    {
        unsigned char value4 = this->m30;
        int value3 = this->m2c;
        int value5 = (&this->m28)[0];
        auto t4 = (uint64_t*)sub;
        sub->m10 = 0xff7fffff;
        (&sub->m14)[0] = 0xff7fffff;

        (t4)[0] = 0;
        ((uint64_t*)sub)[1] = 0;
        sub->m1c = value3;
        sub->m18 = value5;
        sub->m20 = value4;
    }
    auto t2 = (uint8_t*)apArg2->m0;
    auto t5 = apArg2->m120;
    CombatBehaviorAnimate_Enter(t2 + ((unsigned __int64)(unsigned int)(t5)));
}
}   // namespace ns_CombatBehaviorTreeNodeObject3_Enter_CombatBehaviorChargingMovement

// @f4 0x14086f350
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChargingMovement {
struct BehaviorChildArray;

struct SelectorSaveBuffer {
    unsigned char* records;
    uint32_t capacity;
    uint32_t usedBytes;
    unsigned char recordState[0x110];
    uint32_t selectorOffset;
};

struct SelectorRecord {
    uint32_t kind;
    uint32_t triedChildren;

    SelectorRecord() : triedChildren(0) {}
};

struct BehaviorSaveRegistry {
    unsigned char registryState[0x138];
    BehaviorChildArray* children;
};

extern __declspec(thread) BehaviorSaveRegistry* CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorStack_CheckBuffer(SelectorSaveBuffer*, uint32_t);
extern int RandomChanceChildSelector_SelectChild(uint32_t*, BehaviorChildArray*, int);
extern void CombatBehaviorThread_Descend_u_int(BehaviorSaveRegistry*, int);
extern void CombatBehaviorThread_SetFailed(BehaviorSaveRegistry*, bool);
extern void CombatBehaviorThread_Ascend_void(BehaviorSaveRegistry*);

struct RandomChanceNode {
    void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChargingMovement(SelectorSaveBuffer& buffer);
};

void RandomChanceNode::CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChargingMovement(SelectorSaveBuffer& buffer)
{
    const uint32_t nextSize = buffer.usedBytes + sizeof(SelectorRecord);
    CombatBehaviorStack_CheckBuffer(&buffer, nextSize);
    const uint32_t offset = buffer.usedBytes;
    buffer.usedBytes = nextSize;
    new (buffer.records + offset) SelectorRecord;

    SelectorRecord* selector = reinterpret_cast<SelectorRecord*>(buffer.records + buffer.selectorOffset);
    BehaviorSaveRegistry*& registry = CombatBehaviorController_pCurrentThread;
    BehaviorChildArray* children = CombatBehaviorController_pCurrentThread->children;
    const int index = RandomChanceChildSelector_SelectChild(&selector->triedChildren, children, -1);
    if (index != -1)
        return CombatBehaviorThread_Descend_u_int(registry, index);
    CombatBehaviorThread_SetFailed(registry, true);
    return CombatBehaviorThread_Ascend_void(registry);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChargingMovement

// @f4 0x14086f3f0
namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChargingMovement_2 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorFallbackSelector_NextChildSelector_Enter(void* pointer);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChargingMovement_2(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    CombatBehaviorFallbackSelector_NextChildSelector_Enter(object->base + object->unknown120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_Enter_CombatBehaviorChargingMovement_2

// @f4 0x14086f440
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_Enter {
struct CombatBehaviorNode;

// Per-node frame: two cleared handles and two scores starting at the lowest float.
struct AttackFrame
{
    uint64_t target;
    uint64_t timer;    // 0x08
    float bestScore;   // 0x10
    float lastScore;   // 0x14

    AttackFrame() : target(0), timer(0), bestScore(-FLT_MAX), lastScore(-FLT_MAX) {}
};

// Execution stack: a byte buffer, its used size, and the offset of the current frame.
struct ExecutionStack
{
    uint8_t* buffer;
    uint32_t capacity;     // 0x08
    uint32_t used;         // 0x0c
    uint8_t pad10[0x110];
    uint32_t frameOffset;  // 0x120
};

void CombatBehaviorStack_CheckBuffer(ExecutionStack* stack, uint32_t size);
void CombatBehaviorAOEAttack_Enter(void* frame);

// Enter: pushes a fresh frame, then starts the current one.
void CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_Enter(CombatBehaviorNode* node, ExecutionStack* stack)
{
    uint32_t newUsed = stack->used + sizeof(AttackFrame);
    CombatBehaviorStack_CheckBuffer(stack, newUsed);
    uint32_t offset = stack->used;
    stack->used = newUsed;
    void* memory = stack->buffer + offset;
    if (memory)
        new (memory) AttackFrame;
    CombatBehaviorAOEAttack_Enter(stack->buffer + stack->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAOEAttack_Enter

// @f4 0x14086f4a0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorAdvance {
public:
    // The data it keeps on the behavior stack (32 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = 0;
            value10 = 0;
            value18 = 0;
        }

        uint64_t value00;
        uint64_t value08;
        uint64_t value10;
        uint64_t value18;
    };

    // CombatBehaviorAdvance::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorAdvance_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorAdvance>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorAdvance::Context>();
    thread->GetObject<CombatBehaviorAdvance>()->CombatBehaviorAdvance_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorAdvance_Enter

// @f4 0x14086f500
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_Enter {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorBackoff_Enter(void* pointer);

struct Element
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_Enter(void* context, Object* object)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    CombatBehaviorBackoff_Enter(object->base + object->unknown120);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorBackoff_Enter

// @f4 0x14086f5c0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCircle {
public:
    // The data it keeps on the behavior stack (16 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
    };

    // CombatBehaviorCircle::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorCircle_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorCircle>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorCircle::Context>();
    thread->GetObject<CombatBehaviorCircle>()->CombatBehaviorCircle_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorCircle_Enter

// @f4 0x14086f620
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorFallback {
public:
    // The data it keeps on the behavior stack (24 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value08 = -3.402823466e+38f;
            value0C = -3.402823466e+38f;
            value00 = 0;
            value10 = -3.402823466e+38f;
            value14 = -3.402823466e+38f;
        }

        uint64_t value00;
        float value08;
        float value0C;
        float value10;
        float value14;
    };

    // CombatBehaviorFallback::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorFallback_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorFallback>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorFallback::Context>();
    thread->GetObject<CombatBehaviorFallback>()->CombatBehaviorFallback_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorFallback_Enter

// @f4 0x14086f700
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_Enter {
struct Arg1;

struct Arg1
{
	char pad00[0xc];
	unsigned int uc;
};

extern __declspec(thread) unsigned __int64 CombatBehaviorController_pCurrentThread;
void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorThread_SetFailed(unsigned __int64, unsigned char);
void CombatBehaviorThread_Ascend_void(unsigned __int64);

void CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_Enter(void*, Arg1* apArg1)
{
	unsigned int v0 = apArg1->uc + 4;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	apArg1->uc = v0;
	unsigned __int64 v1 = CombatBehaviorController_pCurrentThread;
	CombatBehaviorThread_SetFailed(v1, 1);
	CombatBehaviorThread_Ascend_void(v1);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorForceFail_Enter

// @f4 0x14086f760
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_Enter {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Makes room for bytes (rounded up to 4) on top of the stack; returns where they start.  src: reasoned
    void* Allocate(uint32_t bytes)
    {
        uint32_t newSize = size + ((bytes + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return buffer + offset;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::SetFailed(bool)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_SetFailed(bool failed);
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);
    // CombatBehaviorThread::Ascend(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Ascend_void();

    // The running node's object.  src: reasoned
    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }

    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    uint32_t objectOffset;  // src: reasoned (where the running node's object starts)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// A behavior that repeats its child.  src: RTTI (name); layout src: reasoned
class CombatBehaviorRepeat {
public:
    CombatBehaviorRepeat() : count(3), delay(0.001f), startTime(-FLT_MAX), endTime(-FLT_MAX) {}

    // Starts the behavior.  src: reasoned
    void Enter()
    {
        CombatBehaviorController_pCurrentThread->CombatBehaviorThread_Descend_u_int(0);
    }

    uint32_t count;
    float delay;
    float startTime;
    float endTime;
};

// A tree node that keeps a behavior object on the thread's stack.  src: RTTI
template <class Behavior>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Enters the node: makes its behavior object on top of the thread's stack and starts it.  src: modding community
// (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorRepeat>::Enter(CombatBehaviorThread* thread)
{
    new (thread->stack.Allocate(sizeof(CombatBehaviorRepeat))) CombatBehaviorRepeat;
    thread->GetObject<CombatBehaviorRepeat>()->Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorRepeat_Enter

// @f4 0x14086f7e0
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter {
// CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter: appends a zeroed 32-byte record to a growable buffer, then hands the header to a callee.
struct Record_14086f7e0 {
    Record_14086f7e0() : a(0), b(0), c(0), d(0) {}
    void* a;
    void* b;
    void* c;
    void* d;
};

struct Buffer_14086f7e0 {
    char* data;             // 0x00
    char pad08[4];
    uint32_t used;          // 0x0c
    char pad10[0x110];
    uint32_t headerOffset;  // 0x120
};

void CombatBehaviorStack_CheckBuffer(Buffer_14086f7e0* buffer, uint32_t size);
void* CombatBehaviorReposition_Enter(void* header);

class Node_14086f7e0 {
public:
    void* CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter(Buffer_14086f7e0* buffer);
};

void* Node_14086f7e0::CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter(Buffer_14086f7e0* buffer)
{
    uint32_t newSize = buffer->used + 0x20;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    uint32_t offset = buffer->used;
    buffer->used = newSize;
    new (buffer->data + offset) Record_14086f7e0();
    return CombatBehaviorReposition_Enter(buffer->data + buffer->headerOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorReposition_Enter

// @f4 0x14086f840
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_Enter {
// src: reasoned name. A byte stack of entries: the block, the byte offset past the top entry, and the offset of a
// marked entry.
struct MarkedByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

// src: reasoned name. The 0x4-byte entry pushed here; it starts zeroed.
struct PushedEntry4 {
    PushedEntry4() : value(0) {}

    uint32_t value;  // 00
};

void CombatBehaviorStack_CheckBuffer(MarkedByteStack* stack, uint32_t size);  // makes room for the given byte size
void CombatBehaviorSequence_Enter(void* entry);  // handles the marked entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Pushes a zeroed
// 0x4-byte entry, then hands the marked entry to 0x1410c3680.
void CombatBehaviorTreeNodeObject_CombatBehaviorSequence_Enter(void* owner, MarkedByteStack* stack)
{
    uint32_t top = stack->top + 0x4;
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) PushedEntry4;
    CombatBehaviorSequence_Enter(stack->data + stack->markOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSequence_Enter

// @f4 0x14086f960
namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_Enter {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorSurround {
public:
    // The data it keeps on the behavior stack (8 bytes).  src: reasoned
    struct Context {
        // src: reasoned (the values the game stores, in its order)
        Context()
        {
            value00 = 0;
        }

        uint64_t value00;
    };

    // CombatBehaviorSurround::Enter  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorSurround_Enter();
};

// A behavior tree node that runs a T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObject {
public:
    void Enter(CombatBehaviorThread* thread);
};

// Pushes T's data and enters the current T.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObject<CombatBehaviorSurround>::Enter(CombatBehaviorThread* thread)
{
    thread->stack.Allocate<CombatBehaviorSurround::Context>();
    thread->GetObject<CombatBehaviorSurround>()->CombatBehaviorSurround_Enter();
}
}   // namespace ns_CombatBehaviorTreeNodeObject_CombatBehaviorSurround_Enter

// @f4 0x14086fa30
namespace ns_CombatBehaviorForceFail_Enter {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend_void(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object.
void CombatBehaviorForceFail_Enter()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, true);
    CombatBehaviorThread_Ascend_void(state);
}
}   // namespace ns_CombatBehaviorForceFail_Enter

// @f4 0x14086fab0
namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorChargingMovement {
// The stack of objects a combat behavior thread works on.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // Where an object is: the stack that holds it and its offset in the stack's buffer.  src: modding community
    // (Buffout 4 PDB, name); layout src: reasoned (16 bytes, the stack at +0, the offset at +8)
    class ObjectPtr {
    public:
        // The object, or none when the pointer has no stack.  src: reasoned
        template <class T>
        T* Get() const { return stack ? reinterpret_cast<T*>(stack->buffer + offset) : 0; }

        CombatBehaviorStack* stack;
        uint32_t offset;
    };

    // CombatBehaviorStack::CheckBuffer(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t needed);

    // Puts a copy of value on top of the stack.  src: reasoned
    template <class T>
    void Push(const T& value)
    {
        uint32_t newSize = size + sizeof(T);
        CombatBehaviorStack_CheckBuffer(newSize);
        T* slot = reinterpret_cast<T*>(buffer + size);
        size = newSize;
        *slot = value;
    }

    char* buffer;
    uint32_t capacity;
    uint32_t size;
};

// src: RTTI (class key)
class Actor;

// The combat state of an actor.  src: RTTI
class CombatState {
public:
    // CombatState::GetUnreachableTargetDistance(Actor*)  // src: modding community (Buffout 4 PDB)
    float CombatState_GetUnreachableTargetDistance(Actor* target);

    uint8_t pad000[0x6D];
    bool fleeing;  // src: reasoned (set when a flee context starts)
};

// The items an actor uses in combat.  src: RTTI
class CombatInventory {
public:
    // CombatInventory::ForceEquipmentUpdate(void)  // src: modding community (Buffout 4 PDB)
    void CombatInventory_ForceEquipmentUpdate();
};

// Runs an actor's combat.  src: RTTI
class CombatController {
public:
    // CombatController::ForceUpdateCombatArea(void)  // src: modding community (Buffout 4 PDB)
    void CombatController_ForceUpdateCombatArea();

    uint8_t pad000[0x48];
    CombatState* state;
    CombatInventory* inventory;
};

// What a behavior thread belongs to.  src: reasoned (the combat controller at +0x68)
struct CombatBehaviorOwner {
    uint8_t pad000[0x68];
    CombatController* controller;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    // CombatBehaviorThread::Descend(uint)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorThread_Descend_u_int(uint32_t child);

    CombatBehaviorStack stack;
    uint8_t pad010[0x108];
    uint32_t lastObjectOffset;  // src: reasoned (the new context is the object at this offset minus one)
    uint8_t pad11c[0xC];
    CombatBehaviorStack::ObjectPtr context;
    void* activeNode;  // src: reasoned (compared before and after the context's Enter)
    uint8_t pad140[0x8];
    uint32_t state;  // src: reasoned (1: do not descend)
    uint8_t pad14c[0xC];
    CombatBehaviorOwner* owner;  // src: reasoned (leads to the combat controller)
};

// The behavior thread this game thread is running.  src: reasoned (thread-local)
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

// The game time.  src: reasoned (a .data float read as "now" by several contexts)
extern float AITimer_fTimer;
// The values of two game settings (30 and 60).  src: reasoned (.data, a setting's value at +8)
extern float fCombatChargingFlipThrowRechargeMinTime_uValue_str;
extern float fCombatChargingFlipThrowRechargeMaxTime_uValue_str;

// src: modding community (Buffout 4 PDB)
namespace BSRandom {
// BSRandom::Float(float,float)  // src: modding community (Buffout 4 PDB)
float BSRandom_Float(float low, float high);
}

// The context CombatBehaviorContextChargingMovement behaviors run in.  src: RTTI
class CombatBehaviorContextChargingMovement {
public:
    // CombatBehaviorContextCloseMovement::Enter(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextCloseMovement_Enter();

    // Starts like close movement, then picks a random time to charge.  src: reasoned
    void Enter()
    {
        CombatBehaviorContextCloseMovement_Enter();
        float delay = BSRandom::BSRandom_Float(0.0f, BSRandom::BSRandom_Float(fCombatChargingFlipThrowRechargeMinTime_uValue_str, fCombatChargingFlipThrowRechargeMaxTime_uValue_str));
        chargeTime = AITimer_fTimer + delay;
    }

    // CombatBehaviorContextChargingMovement::Update(void)  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorContextChargingMovement_Update();
    void Update() { CombatBehaviorContextChargingMovement_Update(); }

    uint8_t pad000[0x30];
    float chargeTime;
};

// A tree node that makes a new context for its children.  src: RTTI
template <class Context>
class CombatBehaviorTreeCreateContextNode {
public:
    void EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object);
};

// Saves the thread's context and makes the newest stack object the context. The context starts; unless that changed
// the thread's node, it updates once and the thread enters the first child.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::EnterContext(CombatBehaviorThread* thread, CombatBehaviorStack::ObjectPtr object)
{
    thread->stack.Push(thread->context);
    CombatBehaviorStack::ObjectPtr newContext = { &thread->stack, thread->lastObjectOffset - 1 };
    thread->context = newContext;
    void* node = thread->activeNode;
    CombatBehaviorContextChargingMovement* context = object.Get<CombatBehaviorContextChargingMovement>();
    context->Enter();
    if (node == thread->activeNode) {
        context->Update();
        if (thread->state != 1) {
            thread->CombatBehaviorThread_Descend_u_int(0);
        }
    }
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_EnterContext_CombatBehaviorChargingMovement

// @f4 0x14086fbb0
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorChargePast_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorChargePast_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement

// @f4 0x14086fc00
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatActorHitEvent_CombatBehaviorChargingMovement {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorContextChargingMovement_ProcessEvent_CombatActorHitEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatActorHitEvent_CombatBehaviorChargingMovement(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorContextChargingMovement_ProcessEvent_CombatActorHitEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatActorHitEvent_CombatBehaviorChargingMovement

// @f4 0x14086fc50
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMeleeAttackEvent {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorContextChargingMovement_ProcessEvent_CombatMeleeAttackEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMeleeAttackEvent(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorContextChargingMovement_ProcessEvent_CombatMeleeAttackEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatPtr_CombatMeleeAttackEvent

// @f4 0x14086fca0
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_2 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorFlipDynamicObject_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_2(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorFlipDynamicObject_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_2

// @f4 0x14086fcf0
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_3 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorSideswipe_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_3(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorSideswipe_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_3

// @f4 0x14086fd40
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_4 {
// src: reasoned name. A guard taken on the object's first word for the duration of a call (constructed by
// 0x1409b3c40, released by 0x1409b3c70).
struct ObjectCallGuard {
    void* unk00;
};

void AutoSetCurrentCombatBehaviorThread_ctor(ObjectCallGuard* guard, void* target);  // takes the guard
void AutoSetCurrentCombatBehaviorThread_dtor(ObjectCallGuard* guard);                // releases the guard
void* CombatPtr_GetObjectA(void* owner);                          // the object to call
void CombatBehaviorSprintAway_ProcessEvent(void* object, void* argument);                // the call made under the guard

// src: reasoned name. An owner whose first word is guarded during the call.
struct GuardedCallOwner {
    void* target;  // 00
};

// src: reasoned name (one instance of a guarded-call template). Takes the guard on the owner's target, makes the
// call on the owner's object with the argument, then releases the guard.
void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_4(GuardedCallOwner* owner, void* argument)
{
    ObjectCallGuard guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, owner->target);
    CombatBehaviorSprintAway_ProcessEvent(CombatPtr_GetObjectA(owner), argument);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_4

// @f4 0x14086fd90
namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_5 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls14086fd90 {
public:
    void* f00;        // +0x00

    void CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_5(void* a2);
};

extern void AutoSetCurrentCombatBehaviorThread_ctor(void**, void*);
extern void* CombatPtr_GetObjectA(Cls14086fd90*);
extern void CombatBehaviorWithdraw_ProcessEvent(void*, void*);
extern void AutoSetCurrentCombatBehaviorThread_dtor(void**);

void Cls14086fd90::CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_5(void* a2)
{
    void* guard;
    AutoSetCurrentCombatBehaviorThread_ctor(&guard, f00);
    CombatBehaviorWithdraw_ProcessEvent(CombatPtr_GetObjectA(this), a2);
    AutoSetCurrentCombatBehaviorThread_dtor(&guard);
}
}   // namespace ns_CombatBehaviorEventSink_EvalBehaviorFunction_CombatBehaviorChargingMovement_5

// @f4 0x14086fdf0
namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorChargingMovement {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// src: PC_PDB_2019 0x1410f63c0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextBlock>::Exit(CombatBehaviorThread* apThread)

extern "C" void* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
extern "C" void CombatBehaviorContextChargingMovement_dtor(void* apObject);

struct ObjectPtr {
    void* p0;
    void* p1;
};

struct CombatBehaviorStackLayout {
    char*    pBase;     // +0
    char     gap08[4];  // +8
    uint32_t uiPos;     // +0xC
};

struct CombatBehaviorThreadLayout {
    CombatBehaviorStackLayout Stack;   // +0  (16 bytes)
    char  gap10[0x128 - 0x10];
    ObjectPtr ContextPtr;              // +0x128
};

// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Exit in the 2019 PC symbols; placeholder name kept (template: CombatBehaviorTreeCreateContextNode<CombatBehaviorContextChargingMovement>::Exit)
void CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorChargingMovement(void* /*aThis*/, CombatBehaviorThreadLayout* apThread)
{
    CombatBehaviorStackLayout* stack = &apThread->Stack;

    uint32_t uiPos = stack->uiPos;
    uint32_t uiNewPos = uiPos - 0x10u;
    char* pEntry = stack->pBase + (uiPos - 0x10u);
    void* pFirst = *reinterpret_cast<void**>(pEntry);
    void* pSecond = *reinterpret_cast<void**>(pEntry + 8);
    stack->uiPos = uiNewPos;

    void* pMembers = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
    uint32_t uiCount = *reinterpret_cast<uint32_t*>(static_cast<char*>(pMembers) + 0x18);
    uint32_t uiObjectSize = ((uiCount + 3u) & ~3u) + 0x70u;

    uint32_t uiTargetPos = stack->uiPos - uiObjectSize;
    void* pObject = stack->pBase + uiTargetPos;
    CombatBehaviorContextChargingMovement_dtor(pObject);

    uint32_t uiAlign = (uiObjectSize + 3u) & ~3u;
    stack->uiPos -= uiAlign;

    ObjectPtr ctx;
    ctx.p0 = pFirst;
    ctx.p1 = pSecond;
    apThread->ContextPtr = ctx;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Exit_CombatBehaviorChargingMovement

// @f4 0x14086fe70
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement {
// Virtual function slot 3 of ?$CombatBehaviorTreeNodeObjectBase@V?$CombatBehaviorChildSelector@VRandomChanceChildSelector@@
// (RTTI). Shrinks a signed counter at +0x0C of the given node by 8.
// src: RTTI

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void slot00();
    virtual void slot01();
    virtual void slot02();
    virtual void ShrinkChildCount(void* node);
};

void CombatBehaviorTreeNodeObjectBase::ShrinkChildCount(void* node)
{
    int* counter = static_cast<int*>(node);
    counter[3] += -8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement

// @f4 0x14086fe80
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement_2 {
extern void CombatBehaviorStack_Deallocate_CombatBehaviorChargingMovement(void* value);

void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement(void*, void* value)
{
    CombatBehaviorStack_Deallocate_CombatBehaviorChargingMovement(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement_2

// @f4 0x14086fe90
namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement_3 {
// stand-in for the per-thread data stack the combat behaviour nodes push their state on; only the size is known
struct CombatBehaviorDataStack {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t size;
};

class NextChildSelector;

template <class Selector>
class CombatBehaviorFallbackSelector;

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >, vtable slot 3)
template <class Node>
class CombatBehaviorTreeNodeObjectBase {
public:
    // pops this node's 8 bytes of state off the thread's data stack
    virtual void CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement_2(CombatBehaviorDataStack* stack)
    {
        stack->size -= 8;
    }
};

template void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallbackSelector<NextChildSelector> >::CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement_2(CombatBehaviorDataStack* stack);
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Exit_CombatBehaviorChargingMovement_3

// @f4 0x14086ff00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorAdvance_Exit(void* entry);  // called on the marked entry
void CombatBehaviorAdvance_dtor(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Exit(void* owner, EntryByteStack* stack)
{
    CombatBehaviorAdvance_Exit(stack->data + stack->markOffset);
    CombatBehaviorAdvance_dtor(stack->data + (stack->top - 0x20));
    stack->top -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_Exit

// @f4 0x14086ff30
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Exit {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x4];
    int mc; // +0xc
};

struct Object2
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
};

struct Object3
{
    virtual void vf0();
    virtual void vf1(Object*);
    int m8; // +0x8
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Exit(void* apArg1, Object* apArg2)
{
    Object2* sub = (Object2*)((uint8_t*)apArg2->m0 + ((unsigned __int64)(unsigned int)(apArg2->mc - 0x28)));
    if (sub->m8 != 0)
    {
        Object3* value2 = sub->m8;
        long count0 = _InterlockedDecrement((long*)&sub->m8->m8);
        if (count0 == 0)
        {
            value2->vf1(apArg2);
        }
    }
    if (sub->m0 != 0)
    {
        Object4* value3 = sub->m0;
        if (_InterlockedDecrement((long*)&sub->m0->m8) == 0)
        {
            value3->vf1();
        }
    }
    apArg2->mc += -0x28;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_Exit

// @f4 0x14086ff90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x10-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Exit(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x10))->~ObjectStackEntry();
    stack->top -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_Exit

// @f4 0x14086ffd0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Exit {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x1408634b0 destroys one.
struct StackElement_1408634b0 {
    char bytes[0x40];

    void CombatBehaviorChargePast_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Exit(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement_1408634b0*>(stack->block + (stack->used - 0x40))->CombatBehaviorChargePast_dtor();
    stack->used -= 0x40;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_Exit

// @f4 0x140870000
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x10-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Exit(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x10))->~ObjectStackEntry();
    stack->top -= 0x10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_Exit

// @f4 0x140870040
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x18-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Exit(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x18))->~ObjectStackEntry();
    stack->top -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_Exit

// @f4 0x140870080
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Exit {
// src: reasoned name. A 0x40-byte element of a byte stack; 0x140863590 destroys one.
struct StackElement {
    char bytes[0x40];

    void CombatBehaviorFlipDynamicObject_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x40-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Exit(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement*>(stack->block + (stack->used - 0x40))->CombatBehaviorFlipDynamicObject_dtor();
    stack->used -= 0x40;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_Exit

// @f4 0x1408700b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Exit {
// src: RTTI — vtable of CombatBehaviorTreeNodeObjectBase<CombatBehaviorForceFail>, virtual function slot 3.

struct CombatBehaviorTreeNodeObjectPool
{
    // src: reasoned — a block of node objects the pool hands out
    void* unk00;
    int unk08;
    int unk0C; // next free offset within the block
};

class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(CombatBehaviorTreeNodeObjectPool* pool);
};

// Returns a four-byte slot from the pool.
void CombatBehaviorTreeNodeObjectBase::Exit(CombatBehaviorTreeNodeObjectPool* pool)
{
    pool->unk0C -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_Exit

// @f4 0x1408700c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Exit {
// Virtual slot 3 of the combat idle behavior node
// (?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorIdle, from the game's own type information).
// Lowers the 32-bit state word at offset 0xC of the node's state by 8.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Exit(void* a, int* b)
{
    b[3] -= 8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_Exit

// @f4 0x1408700d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Exit {
// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorRepeat
class CombatBehaviorRepeat;

// Execution state handed to the node; the dword at 0x0C tracks allocated bytes.
struct CombatBehaviorNodeState
{
    void* unk00;
    int   unk08;
    int   unk0C;
};
static_assert(offsetof(CombatBehaviorNodeState, unk0C) == 0x0C, "");

template <typename T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(CombatBehaviorNodeState* state);
};

template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::Exit(CombatBehaviorNodeState* state)
{
    state->unk0C += -16;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_Exit

// @f4 0x1408700e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Exit {
// src: reasoned name. A byte stack of fixed-size entries: the block, the byte offset past the top entry, and the
// offset of a marked entry.
struct EntryByteStack {
    char* data;           // 000
    uint32_t unk08;       // 008
    uint32_t top;         // 00C  byte offset past the top entry
    char pad010[0x110];   // 010
    uint32_t markOffset;  // 120  byte offset of the marked entry
};

void CombatBehaviorAdvance_Exit(void* entry);  // called on the marked entry
void CombatBehaviorAdvance_dtor(void* entry);  // destroys one 0x20-byte entry

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Handles the marked
// entry, then destroys the top 0x20-byte entry and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Exit(void* owner, EntryByteStack* stack)
{
    CombatBehaviorAdvance_Exit(stack->data + stack->markOffset);
    CombatBehaviorAdvance_dtor(stack->data + (stack->top - 0x20));
    stack->top -= 0x20;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_Exit

// @f4 0x140870110
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Exit {
// Memory block the combat behavior tree nodes allocate from.
struct CombatBehaviorTreeMemory
{
    void* base;   // 0x00
    int unk08;    // 0x08
    int offset;   // 0x0C
};

class CombatBehaviorSequence;

// src: RTTI ?$CombatBehaviorTreeNodeObjectBase@VCombatBehaviorSequence
template <class T>
class CombatBehaviorTreeNodeObjectBase
{
public:
    virtual void Exit(CombatBehaviorTreeMemory* memory);
};

// Rewinds the block's offset by four bytes.
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::Exit(CombatBehaviorTreeMemory* memory)
{
    memory->offset -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_Exit

// @f4 0x140870120
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Exit {
// src: RTTI — virtual function slot 3 of the class
// CombatBehaviorTreeNodeObjectBase<VCombatBehaviorSetBlackboardFlag>.
// Removes a 4-byte payload node from the node chain by moving the chain's
// offset past it; the first parameter is the node set, the second the node.
struct BehaviorTreeNode
{
    void* unk00;
    int   unk08;
    int   unk0c;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Exit(void* a1, BehaviorTreeNode* a2)
{
    a2->unk0c -= 4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_Exit

// @f4 0x140870130
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Exit {
// src: reasoned name. A 0x38-byte element of a byte stack; 0x140863640 destroys one.
struct StackElement {
    char bytes[0x38];

    void CombatBehaviorSideswipe_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x38-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Exit(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement*>(stack->block + (stack->used - 0x38))->CombatBehaviorSideswipe_dtor();
    stack->used -= 0x38;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_Exit

// @f4 0x140870160
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Exit {
// src: reasoned name. A 0x18-byte element of a byte stack; 0x140863720 destroys one.
struct StackElement {
    char bytes[0x18];

    void CombatBehaviorSprintAway_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size in bytes at +0xc.
struct ByteStack {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x18-byte element and pops it; the
// first argument is unused.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Exit(void* unused, ByteStack* stack)
{
    reinterpret_cast<StackElement*>(stack->block + (stack->used - 0x18))->CombatBehaviorSprintAway_dtor();
    stack->used -= 0x18;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_Exit

// @f4 0x140870190
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Exit {
// src: reasoned name. A reference-counted object (NiRefObject-style: count at +8, vtable slot 1 frees it).
class RefCountedStackObject {
public:
    virtual ~RefCountedStackObject();
    virtual void DeleteThis();

    long refCount;  // 08
};

// src: reasoned name. A byte stack of fixed-size entries: the block and the byte offset past the top entry.
struct EntryByteStackTop {
    char* data;      // 00
    uint32_t unk08;  // 08
    uint32_t top;    // 0C  byte offset past the top entry
};

// src: reasoned name. A stack entry whose first field holds a reference to an object; destroying it releases that
// reference.
struct ObjectStackEntry {
    ~ObjectStackEntry()
    {
        RefCountedStackObject* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            held->DeleteThis();
        }
    }

    RefCountedStackObject* object;  // 00
};

// src: reasoned name (one instance of a template; the first parameter is the unused owner). Destroys the top
// 0x8-byte entry, which releases the object it holds, then pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Exit(void* owner, EntryByteStackTop* stack)
{
    reinterpret_cast<ObjectStackEntry*>(stack->data + (stack->top - 0x8))->~ObjectStackEntry();
    stack->top -= 0x8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_Exit

// @f4 0x1408701d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Exit {
// src: reasoned name. A 0x30-byte element of the stack; 0x140863820 destroys one.
struct StackElement30 {
    char bytes[0x30];

    void CombatBehaviorWithdraw_dtor();
};

// src: reasoned name. A byte stack: the block at +0 and the used size at +0xc.
struct ByteStack30 {
    char* block;     // 00
    uint32_t unk08;  // 08
    uint32_t used;   // 0c
};

// src: reasoned name (one instance of a stack pop template). Destroys the top 0x30-byte element and pops it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Exit(void* unused, ByteStack30* stack)
{
    reinterpret_cast<StackElement30*>(stack->block + (stack->used - 0x30))->CombatBehaviorWithdraw_dtor();
    stack->used -= 0x30;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_Exit

// @f4 0x140870210
namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_Fail {
struct ScrapStackEntry
{
    void* data;            // 00
    unsigned int offset;   // 08
    unsigned int pad0C;    // 0C
};

struct ScrapStackEntryArray
{
    unsigned int capacity;        // 00, high bit set while the entries are stored locally
    unsigned int pad04;           // 04
    union
    {
        ScrapStackEntry* heap;
        ScrapStackEntry local[16];
    } storage;                    // 08
    unsigned int size;            // 108

    ScrapStackEntry* GetData() { return (capacity & 0x80000000) ? storage.local : storage.heap; }
    ScrapStackEntry& operator[](unsigned int i) { return GetData()[i]; }
};

struct ScrapStack
{
    char* base;                   // 000
    unsigned long long unk08;     // 008
    ScrapStackEntryArray entries; // 010
};

__declspec(thread) extern ScrapStack* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_SetFailed(ScrapStack* stack, bool flag);
void CombatBehaviorThread_Ascend_void(ScrapStack* stack);
void CombatBehaviorThread_Abort(ScrapStack* stack);

void CombatBehaviorContext_CombatBehaviorContextCloseMovement_Fail(void* address)
{
    ScrapStack* stack = CombatBehaviorController_pCurrentThread;
    unsigned int index = stack->entries.size - 1;
    if (stack->base + stack->entries[index].offset == address)
    {
        CombatBehaviorThread_SetFailed(stack, true);
        CombatBehaviorThread_Ascend_void(stack);
    }
    else
    {
        CombatBehaviorThread_Abort(stack);
    }
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorContextCloseMovement_Fail

// @f4 0x140870280
namespace ns_CombatBehaviorAccessors_Fail {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

void CombatBehaviorThread_SetFailed(ThreadState* state, bool flag);  // the first step
void CombatBehaviorThread_Ascend_void(ThreadState* state);  // the second step

// src: reasoned name (one instance of a template). Runs both steps on this thread's state object.
void CombatBehaviorAccessors_Fail()
{
    ThreadState* state = CombatBehaviorController_pCurrentThread;
    CombatBehaviorThread_SetFailed(state, true);
    CombatBehaviorThread_Ascend_void(state);
}
}   // namespace ns_CombatBehaviorAccessors_Fail

// @f4 0x140870310
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement {
struct Handler
{
    virtual bool unk00();
    virtual bool unk08();
    virtual bool unk10();
    virtual bool unk18();
    virtual bool unk20();
    virtual bool unk28();
    virtual bool unk30();
    virtual bool unk38();
    virtual bool unk40();
    virtual bool unk48();
    virtual bool Check(void* owner);
};

struct State
{
    char unk00[0x170];
    Handler* handler;
    char unk178[0x50];
    int status;
};

void CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement(State* self)
{
    if (!self->handler->Check(self))
        self->status = 2;
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement

// @f4 0x140870340
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_2 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_2(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_2

// @f4 0x140870370
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_3 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_3(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_3

// @f4 0x1408703a0
namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_4 {
class StateCheckOwner;

// src: reasoned name. The checker asked about the owner (virtual slot 10).
class StateCheckChecker {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual bool Check(StateCheckOwner* owner);  // 0A (reasoned name)
};

// src: reasoned name. An owner with a checker at +0x170 and a state word at +0x1c8.
class StateCheckOwner {
public:
    char unk000[0x170];
    StateCheckChecker* checker;  // 170
    char unk178[0x50];
    uint32_t state;              // 1C8
};

// src: reasoned name (one instance of a template). Sets the owner's state to 2 unless its checker accepts it.
void CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_4(StateCheckOwner* owner)
{
    if (!owner->checker->Check(owner)) {
        owner->state = 2;
    }
}
}   // namespace ns_CombatNavmeshSearchT_FinishSearch_CombatBehaviorChargingMovement_4

// @f4 0x1408703f0
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorChargingMovement {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorChargingMovement(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorChargingMovement

// @f4 0x140870400
namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorChargingMovement_2 {
void CombatPathingRequest_FinishedBuilding();

void CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorChargingMovement_2(void)
{
    CombatPathingRequest_FinishedBuilding();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_FinishedBuilding_CombatBehaviorChargingMovement_2

// @f4 0x140870410
namespace ns_CombatPathingGoalPolicy_GenerateClassType {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatPathingGoalPolicy_GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&id, name, 0, 0);
    return id;
}
}   // namespace ns_CombatPathingGoalPolicy_GenerateClassType

// @f4 0x140870440
namespace ns_CombatPathingRequest_GenerateClassType {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatPathingRequest_GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&id, name, 0, 0);
    return id;
}
}   // namespace ns_CombatPathingRequest_GenerateClassType

// @f4 0x140870470
namespace ns_CombatPathingSearchPolicy_GenerateClassType {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

// src: reasoned name (one instance of a lookup template). Looks the name up and returns the id it gives (0 when
// there is none).
uint32_t CombatPathingSearchPolicy_GenerateClassType(const char* name)
{
    uint32_t id = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&id, name, 0, 0);
    return id;
}
}   // namespace ns_CombatPathingSearchPolicy_GenerateClassType

// @f4 0x1408704f0
namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2 {
// One entry of the hash map: key, value, chain link.
struct Entry {
    uint32_t key;            // 00
    void* value;             // 08
    Entry* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry* sentinel;   // 10 (end of chain)

    Entry* BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2(Entry* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry* ScatterTable::BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2(Entry* entries, uint32_t hash, const uint32_t& key)
{
    Entry* result = NULL;
    if (entries != NULL)
    {
        Entry* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_CombatBehaviorChargingMovement_2

// @f4 0x1408705a0
namespace ns_BSTBTreePolicy_GetAtImpl_CombatBehaviorChargingMovement {
struct BTreeEntry
{
    uint64_t key;    // 00
    uint64_t value;  // 08
};

struct BTreeNode
{
    BTreeEntry entries[84];   // 000
    BTreeNode* children[85];  // 540
    uint32_t count;           // 7E8
};

struct BTreeMap
{
    uint64_t unk00;   // 00
    BTreeNode* root;  // 08
};

// Looks up key in a B-tree map (84 sorted entries and 85 children per node).
// On a hit, stores the entry's value and returns true.
bool BSTBTreePolicy_GetAtImpl_CombatBehaviorChargingMovement(const BTreeMap* map, const uint64_t& key, uint64_t& value)
{
    if (map->root)
    {
        BTreeNode* node = map->root;
        bool found = false;
        do
        {
            uint32_t count = node->count;
            uint32_t lo = 0;
            uint32_t hi = count;
            while (lo < hi)
            {
                uint32_t mid = (lo + hi) >> 1;
                if (key <= node->entries[mid].key)
                    hi = mid;
                else
                    lo = mid + 1;
            }
            if (hi < count && node->entries[hi].key == key)
            {
                value = node->entries[hi].value;
                found = true;
                break;
            }
            node = node->children[hi];
        } while (node);
        return found;
    }
    return false;
}
}   // namespace ns_BSTBTreePolicy_GetAtImpl_CombatBehaviorChargingMovement

// @f4 0x140870670
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSTSmallArray_CombatDelegateBase_2 {
// One 24-byte slot of the table's bucket array, also used as the node of a
// collision chain.
struct TableBucket
{
    uint32_t key;       // 0x00
    uint32_t unk04;     // 0x04
    uint64_t value;     // 0x08
    TableBucket* next;  // 0x10
};

struct HashTable
{
    uint32_t unk00;        // 0x00
    uint32_t mask;         // 0x04
    uint64_t unk08;        // 0x08
    TableBucket* end;      // 0x10
    uint64_t unk18;        // 0x18
    TableBucket* buckets;  // 0x20
};

// Hashes a key into the table's bucket index space.
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

// Looks a key up in the hash table and reports its stored value.
bool BSTScatterTableBase_GetAtImpl_u_int_BSTSmallArray_CombatDelegateBase_2(HashTable* table, const uint32_t* key, uint64_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    TableBucket* found = nullptr;
    if (table->buckets != nullptr)
    {
        TableBucket* bucket = &table->buckets[hash & (table->mask - 1)];
        if (bucket != nullptr && bucket->next != nullptr)
        {
            do
            {
                if (bucket->key == *key)
                {
                    found = bucket;
                    break;
                }
                bucket = bucket->next;
            } while (bucket != nullptr && bucket != table->end);
        }
    }

    bool any = found != nullptr;
    if (any)
        *out = found->value;
    return any;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSTSmallArray_CombatDelegateBase_2

// @f4 0x140870700
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSTTuple_u_char_bool {
void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct SmallHashEntry {
    uint32_t key;
    uint8_t flagA;
    uint8_t flagB;
    uint8_t pad06[2];
    uint64_t unk08;
};

struct SmallHashTable {
    uint32_t unk00;
    uint32_t mask;
    uint64_t unk08;
    SmallHashEntry* end;
    uint64_t unk18;
    SmallHashEntry* buckets;
};

bool BSTScatterTableBase_GetAtImpl_u_int_BSTTuple_u_char_bool(SmallHashTable* table, const uint32_t* key, uint8_t* out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);

    SmallHashEntry* found = 0;
    SmallHashEntry* buckets = table->buckets;
    if (buckets) {
        uint64_t index = (uint64_t)(table->mask - 1) & (uint64_t)hash;
        SmallHashEntry* entry = &buckets[index];
        if (entry && entry->unk08) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = (SmallHashEntry*)entry->unk08;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result) {
        uint8_t* src = (uint8_t*)found + 4;
        if (src != out) {
            out[0] = src[0];
            out[1] = src[1];
        }
    }

    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_BSTTuple_u_char_bool

// @f4 0x140870860
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorChargingMovement {
// CombatPathingRequestStandard::GetBuilderType - class type of the path builder
// this request builds.
// src: PC_PDB_2019 0x140870860

// BSCRC32::GenerateCRC - CRC of a class name, written through the result pointer.
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* result, const char* name, int caseMode, int startValue);

extern const char string_515[];  // "CombatPathBuilderStandard"
extern unsigned int CombatPathBuilderStandard_GetClassType_uiclassType;  // CombatPathBuilderStandard::GetClassType's class type
extern unsigned int CombatPathBuilderStandard_GetClassType_local_static_guard;  // and the guard of its one-time initialisation

template <class T>
struct CombatFlagsT  // src: PDB 1.10.155
{
    T Flags;
};

struct CombatPathingRequestStandard  // src: PDB 1.10.155
{
    virtual unsigned int GetBuilderType() const;

    char pad008[0x13c];
    CombatFlagsT<int> Flags;
};

// Every builder variant of the standard request is a CombatPathBuilderStandard,
// so each arm hands back its class type, initialised on first use.
unsigned int CombatPathingRequestStandard::GetBuilderType() const
{
    unsigned int uiNoneClassType;
    unsigned int uiLastClassType;
    unsigned int uiFirstClassType;

    if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) != 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiFirstClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiFirstClassType;
            return uiFirstClassType;
        }
    }
    else if (((unsigned char)((unsigned int)Flags.Flags >> 1) & 1) != 0 && ((unsigned char)Flags.Flags & 1) == 0)
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiLastClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiLastClassType;
            return uiLastClassType;
        }
    }
    else
    {
        if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
        {
            CombatPathBuilderStandard_GetClassType_local_static_guard |= 1;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&uiNoneClassType, string_515, 0, 0);
            CombatPathBuilderStandard_GetClassType_uiclassType = uiNoneClassType;
            return uiNoneClassType;
        }
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorChargingMovement

// @f4 0x140870940
namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorChargingMovement_2 {
namespace BSCRC32 {
enum ForceCaseMode {};
}
namespace BSCRC32 { unsigned int GenerateCRC(unsigned int &, char const *__restrict, BSCRC32::ForceCaseMode, unsigned int); }
uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorChargingMovement(uint8_t *self);

extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;
extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;

inline bool bit_1(uint32_t f) { return (f >> 1) & 1; }

uint32_t CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorChargingMovement(uint8_t *self)
{
    uint32_t home_8;
    uint32_t home_10;
    uint32_t home_18;

    if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) == 0)) {
        if ((!bit_1(*(uint32_t *)(self + 0x144))) || (((uint8_t)self[0x144] & 1) != 0)) {
            if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
                CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
                BSCRC32::GenerateCRC(*(unsigned int *)(&home_18), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
                CombatPathBuilderOpen_GetClassType_uiclassType = home_18;
                return home_18;
            }
        }
        else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
            CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
            BSCRC32::GenerateCRC(*(unsigned int *)(&home_10), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
            CombatPathBuilderOpen_GetClassType_uiclassType = home_10;
            return home_10;
        }
    }
    else if ((CombatPathBuilderOpen_GetClassType_local_static_guard & 1) == 0) {
        CombatPathBuilderOpen_GetClassType_local_static_guard = CombatPathBuilderOpen_GetClassType_local_static_guard | 1;
        BSCRC32::GenerateCRC(*(unsigned int *)(&home_8), (char const *__restrict)("CombatPathBuilderOpen"), (BSCRC32::ForceCaseMode)(0), 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = home_8;
        return home_8;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetBuilderType_CombatBehaviorChargingMovement_2

// @f4 0x140870a20
namespace ns_BSNavmesh_GetCenter_BSFastNavmeshTriHandle {
struct Vec3
{
    float x, y, z;
    Vec3() {}
    Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
};

struct Triangle
{
    uint16_t v0, v1, v2;        // 0x00
    char pad06[0x18 - 0x6];
};

struct Mesh
{
    char pad00[0x10];
    Vec3* vertices;   // 0x10
    char pad18[0x28 - 0x18];
    Triangle* triangles;  // 0x28
};

struct TriangleRef
{
    Mesh* mesh;       // 0x00
    uint16_t index;             // 0x08
};

extern float real_3eaaaa9f;

Vec3 BSNavmesh_GetCenter(TriangleRef* ref)
{
    Mesh* mesh = ref->mesh;
    Vec3* verts = mesh->vertices;
    const Triangle& t = mesh->triangles[ref->index];
    const Vec3& a = verts[t.v0];
    const Vec3& b = verts[t.v1];
    const Vec3& c = verts[t.v2];
    return Vec3((b.x + a.x + c.x) * real_3eaaaa9f, (b.y + a.y + c.y) * real_3eaaaa9f, (b.z + a.z + c.z) * real_3eaaaa9f);
}
}   // namespace ns_BSNavmesh_GetCenter_BSFastNavmeshTriHandle

// @f4 0x140870b20
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_4;
extern unsigned char CombatBehaviorTreeConditionalNode_type_4[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_4 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_4 = CombatBehaviorTreeConditionalNode_local_static_guard_4 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_4, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_4;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement

// @f4 0x140870b80
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_3;
extern unsigned char CombatBehaviorTreeConditionalNode_type_3[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_2();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_3 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_3 = CombatBehaviorTreeConditionalNode_local_static_guard_3 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_3, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_2);
    }
    return CombatBehaviorTreeConditionalNode_type_3;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_2

// @f4 0x140870be0
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_3 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_2;
extern unsigned char CombatBehaviorTreeConditionalNode_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_3();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_3()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_2 = CombatBehaviorTreeConditionalNode_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_2, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_3);
    }
    return CombatBehaviorTreeConditionalNode_type_2;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_3

// @f4 0x140870c40
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_4 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t CombatBehaviorTreeConditionalNode_local_static_guard;
extern FixedString CombatBehaviorTreeConditionalNode_type;

void BSFixedString_ctor_char(FixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_4();

// The node type name, built on first use and released at exit.
const FixedString* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_4()
{
    if (!(CombatBehaviorTreeConditionalNode_local_static_guard & 1))
    {
        CombatBehaviorTreeConditionalNode_local_static_guard |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeConditionalNode_type, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_4);
    }
    return &CombatBehaviorTreeConditionalNode_type;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorChargingMovement_4

// @f4 0x140870ca0
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2 = CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type_2, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type_2;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorChargingMovement

// @f4 0x140870d00
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorChargingMovement_2 {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement_2();

void* CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorChargingMovement_2()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard = CombatBehaviorTreeNodeExecuteFunction_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement_2);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetClassType_CombatBehaviorChargingMovement_2

// @f4 0x140870d60
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_18;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_14[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_18 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_18 = CombatBehaviorTreeNodeObjectBase_local_static_guard_18 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_14, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeNodeObjectBase_type_14;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement

// @f4 0x140870dc0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_12;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_10[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_12 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_12 = CombatBehaviorTreeNodeObjectBase_local_static_guard_12 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_10, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_2

// @f4 0x140870e20
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_3();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_2 = CombatBehaviorTreeNodeObjectBase_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_3

// @f4 0x140870e80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_7;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_5[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_7 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_7 = CombatBehaviorTreeNodeObjectBase_local_static_guard_7 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_5, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_5;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetClassType

// @f4 0x140870ee0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_14;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_14 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_14 = CombatBehaviorTreeNodeObjectBase_local_static_guard_14 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_5);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType

// @f4 0x140870f40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_4;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_6();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_4 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_4 = CombatBehaviorTreeNodeObjectBase_local_static_guard_4 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_6);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType

// @f4 0x140870fa0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_21;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_7();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_21 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_21 = CombatBehaviorTreeNodeObjectBase_local_static_guard_21 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_7);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType

// @f4 0x140871000
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_9;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_7[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_8();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_9 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_9 = CombatBehaviorTreeNodeObjectBase_local_static_guard_9 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_7, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_8);
    }
    return CombatBehaviorTreeNodeObjectBase_type_7;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetClassType

// @f4 0x140871060
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_20;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_9();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_20 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_20 = CombatBehaviorTreeNodeObjectBase_local_static_guard_20 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_9);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType

// @f4 0x1408710c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_19;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_15[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_10();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_19 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_19 = CombatBehaviorTreeNodeObjectBase_local_static_guard_19 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_15, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_10);
    }
    return CombatBehaviorTreeNodeObjectBase_type_15;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetClassType

// @f4 0x140871120
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_4 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_6;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_4[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_11();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_4()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_6 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_6 = CombatBehaviorTreeNodeObjectBase_local_static_guard_6 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_4, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_11);
    }
    return CombatBehaviorTreeNodeObjectBase_type_4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_4

// @f4 0x140871180
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_13;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_11[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_12();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_13 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_13 = CombatBehaviorTreeNodeObjectBase_local_static_guard_13 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_11, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_12);
    }
    return CombatBehaviorTreeNodeObjectBase_type_11;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetClassType

// @f4 0x1408711e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_16;

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_13();

FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_16 & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_16 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_13);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType

// @f4 0x140871240
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_14();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard = CombatBehaviorTreeNodeObjectBase_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_14);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType

// @f4 0x1408712a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_17;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_13[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_15();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_17 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_17 = CombatBehaviorTreeNodeObjectBase_local_static_guard_17 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_13, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_15);
    }
    return CombatBehaviorTreeNodeObjectBase_type_13;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetClassType

// @f4 0x140871300
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_3;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_16();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_3 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_3 = CombatBehaviorTreeNodeObjectBase_local_static_guard_3 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_2, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_16);
    }
    return CombatBehaviorTreeNodeObjectBase_type_2;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetClassType

// @f4 0x140871360
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_5 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;
};

extern FixedString CombatBehaviorTreeNodeObjectBase_type_3;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_5;

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_17();

FixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_5()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_5 & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_5 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_3, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_17);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_3;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorChargingMovement_5

// @f4 0x1408713c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_11;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_9[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_18();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_11 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_11 = CombatBehaviorTreeNodeObjectBase_local_static_guard_11 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_9, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_18);
    }
    return CombatBehaviorTreeNodeObjectBase_type_9;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetClassType

// @f4 0x140871420
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_10;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_8[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_19();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_10 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_10 = CombatBehaviorTreeNodeObjectBase_local_static_guard_10 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_8, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_19);
    }
    return CombatBehaviorTreeNodeObjectBase_type_8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetClassType

// @f4 0x140871480
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_15;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_12[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_20();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_15 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_15 = CombatBehaviorTreeNodeObjectBase_local_static_guard_15 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_12, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_20);
    }
    return CombatBehaviorTreeNodeObjectBase_type_12;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetClassType

// @f4 0x1408714e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetClassType {
extern const char string_525[];  // "CombatBehaviorTreeNodeObject"
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_6[];
extern unsigned CombatBehaviorTreeNodeObjectBase_local_static_guard_8;

extern void BSFixedString_ctor_char(void* aString, const void* aSource);
extern void atexit_atonexit(void (*aFunc)());
extern void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_21();  // dynamic atexit destructor for type  // src: PDB 1.10.155

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorWithdraw>::GetClassType  // src: PDB 1.10.155
void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetClassType()
{
    unsigned guard = CombatBehaviorTreeNodeObjectBase_local_static_guard_8;
    if ((guard & 1) == 0) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_8 = guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_6, string_525);
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_21);
    }
    return CombatBehaviorTreeNodeObjectBase_type_6;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetClassType

// @f4 0x140871740
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement: an id that combines the hashes of two pathing policy names with the request id; each is computed once.

uint32_t CombatObjectBase_GenerateClassType(const char* name);
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* text, int unknown1, int unknown2);

static inline uint32_t HashName(const char* name)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, name, 0, 0);
    return hash;
}
extern uint32_t CombatPathRequestGeneric_local_static_guard;   // guard bit of the combined id
extern uint32_t CombatPathRequestGeneric_uiclassType;   // the combined id
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;   // guard bit of the goal policy hash
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_uiclassType;   // the goal policy hash
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;   // guard bit of the search policy hash
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;   // the search policy hash

static inline uint32_t GoalPolicyId()
{
    if ((CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = HashName("CombatPathingGoalPolicyCharge");
    }
    return CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
}

static inline uint32_t SearchPolicyId()
{
    if ((CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = HashName("CombatPathingSearchPolicyCharge");
    }
    return CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
}

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement()
{
    if ((CombatPathRequestGeneric_local_static_guard & 1) == 0)
    {
        CombatPathRequestGeneric_local_static_guard |= 1;
        CombatPathRequestGeneric_uiclassType = GoalPolicyId() ^ SearchPolicyId() ^ CombatObjectBase_GenerateClassType("CombatPathRequestGeneric");
    }
    return CombatPathRequestGeneric_uiclassType;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement

// @f4 0x140871820
namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2 {
extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* string, int unk1, int unk2);
extern uint32_t CombatObjectBase_GenerateClassType(const char* name);
extern uint32_t CombatPathRequestGeneric_local_static_guard_2;
extern uint32_t CombatPathRequestGeneric_uiclassType_2;
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;

// src: reasoned name (type id of CombatPathRequestGeneric combined with its goal and search policy name hashes)
uint32_t GetCombatPathRequestTypeId()
{
    if (!(CombatPathRequestGeneric_local_static_guard_2 & 1)) {
        CombatPathRequestGeneric_local_static_guard_2 |= 1;
        uint32_t goalHash;
        uint32_t searchHash;
        if (!(CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1)) {
            CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
            goalHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&goalHash, "CombatPathingGoalPolicyWithdraw", 0, 0);
            CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = goalHash;
        }
        uint32_t goalPolicy = CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
        if (!(CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1)) {
            CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard |= 1;
            searchHash = 0;
            BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&searchHash, "CombatPathingSearchPolicyWithdraw", 0, 0);
            CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = searchHash;
        }
        uint32_t searchPolicy = CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
        CombatPathRequestGeneric_uiclassType_2 = CombatObjectBase_GenerateClassType("CombatPathRequestGeneric") ^ searchPolicy ^ goalPolicy;
    }
    return CombatPathRequestGeneric_uiclassType_2;
}
}   // namespace ns_CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2

// @f4 0x140871900
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// CombatPathT_GetClassType_CombatBehaviorChargingMovement: an id that combines the destination-actor id with the ids of CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement and CombatSharedPathT_CombatCoveredPath_GetClassType;
// each is computed once.

extern uint32_t CombatPathT_local_static_guard_4;   // guard bit of the combined id
extern uint32_t CombatPathT_uiclassType_4;   // the combined id
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;   // guard bit of the destination-actor id
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;   // the destination-actor id

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

static inline uint32_t DestinationActorId()
{
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}

uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement()
{
    if ((CombatPathT_local_static_guard_4 & 1) == 0)
    {
        CombatPathT_local_static_guard_4 |= 1;
        CombatPathT_uiclassType_4 = DestinationActorId() ^ CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement() ^ CombatSharedPathT_CombatCoveredPath_GetClassType();
    }
    return CombatPathT_uiclassType_4;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement

// @f4 0x140871990
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_2 {
extern uint32_t CombatPathT_local_static_guard_8;
extern uint32_t CombatPathT_uiclassType_8;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement_2()
{
    if ((CombatPathT_local_static_guard_8 & 1) == 0) {
        CombatPathT_local_static_guard_8 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2() ^ CombatSharedPathT_CombatCoveredPath_GetClassType() ^ base;
        CombatPathT_uiclassType_8 = id;
        return id;
    }
    return CombatPathT_uiclassType_8;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_2

// @f4 0x140871a20
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_3 {
extern uint32_t CombatPathT_local_static_guard_3;
extern uint32_t CombatPathT_uiclassType_3;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement_3()
{
    if ((CombatPathT_local_static_guard_3 & 1) == 0) {
        CombatPathT_local_static_guard_3 |= 1;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t base = CombatPathDestinationActor_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_3 = id;
        return id;
    }
    return CombatPathT_uiclassType_3;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_3

// @f4 0x140871ab0
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_4 {
extern uint32_t CombatPathT_local_static_guard_7;
extern uint32_t CombatPathT_uiclassType_7;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* name);
uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
uint32_t CombatSharedPathT_CombatPath_GetClassType();

// Lazily computes and caches a combined identifier.
uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement_4()
{
    if ((CombatPathT_local_static_guard_7 & 1) == 0) {
        CombatPathT_local_static_guard_7 |= 1;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t base = CombatPathDestinationLocation_GetClassType_uiclassType;
        uint32_t id = CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2() ^ CombatSharedPathT_CombatPath_GetClassType() ^ base;
        CombatPathT_uiclassType_7 = id;
        return id;
    }
    return CombatPathT_uiclassType_7;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_4

// @f4 0x140871b40
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_5 {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_2;
extern uint32_t CombatPathT_local_static_guard_2;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement_5()
{
    if ((CombatPathT_local_static_guard_2 & 1) == 0) {
        CombatPathT_local_static_guard_2 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType_2 = CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_2;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_5

// @f4 0x140871bf0
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_6 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_6;
extern uint32_t CombatPathT_local_static_guard_6;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement_6()
{
    if ((CombatPathT_local_static_guard_6 & 1) == 0) {
        CombatPathT_local_static_guard_6 |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_6 = CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_6;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_6

// @f4 0x140871ca0
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_7 {
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType;
extern uint32_t CombatPathT_local_static_guard;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement_7()
{
    if ((CombatPathT_local_static_guard & 1) == 0) {
        CombatPathT_local_static_guard |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
            CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        }
        uint32_t value2 = CombatPathDestinationActor_GetClassType_uiclassType;
        CombatPathT_uiclassType = CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_7

// @f4 0x140871d50
namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_8 {
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatPathT_uiclassType_5;
extern uint32_t CombatPathT_local_static_guard_5;

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatPathT_GetClassType_CombatBehaviorChargingMovement_8()
{
    if ((CombatPathT_local_static_guard_5 & 1) == 0) {
        CombatPathT_local_static_guard_5 |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0) {
            CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
            CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        }
        uint32_t value2 = CombatPathDestinationLocation_GetClassType_uiclassType;
        CombatPathT_uiclassType_5 = CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2() ^ value2 ^ value;
    }
    return CombatPathT_uiclassType_5;
}
}   // namespace ns_CombatPathT_GetClassType_CombatBehaviorChargingMovement_8

// @f4 0x140871e00
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement {
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* out, const void* src, uint32_t mode, uint32_t seed);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);

extern uint32_t CombatPathingRequestGeneric_local_static_guard;
extern uint32_t CombatPathingRequestGeneric_uiclassType;
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
extern "C" const char string_520[];
extern "C" const char string_521[];
extern "C" const char string_523[];

inline uint32_t StringHash(const char* text)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, text, 0, 0);
    return hash;
}

inline uint32_t KeyHash(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

inline uint32_t GoalPolicy()
{
    if (!(CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = StringHash(string_520);
    }
    return CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
}

inline uint32_t SearchPolicy()
{
    if (!(CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = StringHash(string_521);
    }
    return CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement()
{
    if (!(CombatPathingRequestGeneric_local_static_guard & 1)) {
        CombatPathingRequestGeneric_local_static_guard |= 1;
        uint64_t key = ((uint64_t)GoalPolicy() << 32) | SearchPolicy();
        CombatPathingRequestGeneric_uiclassType = StringHash(string_523) ^ KeyHash(key);
    }
    return CombatPathingRequestGeneric_uiclassType;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement

// @f4 0x140871f10
namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2: an id made from the hashes of two pathing policy names (one 64-bit key, hashed again) and the hash of
// the request name; each value is computed once.

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* hash, const char* text, int unknown1, int unknown2);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, int unknown);

static inline uint32_t HashName(const char* name)
{
    uint32_t hash = 0;
    BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&hash, name, 0, 0);
    return hash;
}

static inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

extern uint32_t CombatPathingRequestGeneric_local_static_guard_2;   // guard bit of the combined id
extern uint32_t CombatPathingRequestGeneric_uiclassType_2;   // the combined id
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;   // guard bit of the goal policy hash
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;   // the goal policy hash
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;   // guard bit of the search policy hash
extern uint32_t CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;   // the search policy hash

static inline uint32_t GoalPolicyId()
{
    if ((CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = HashName("CombatPathingGoalPolicyWithdraw");
    }
    return CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
}

static inline uint32_t SearchPolicyId()
{
    if ((CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard |= 1;
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = HashName("CombatPathingSearchPolicyWithdraw");
    }
    return CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
}

uint32_t CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2()
{
    if ((CombatPathingRequestGeneric_local_static_guard_2 & 1) == 0)
    {
        CombatPathingRequestGeneric_local_static_guard_2 |= 1;
        uint64_t key = (static_cast<uint64_t>(GoalPolicyId()) << 32) | SearchPolicyId();
        CombatPathingRequestGeneric_uiclassType_2 = HashName("CombatPathingRequestGeneric") ^ HashKey(key);
    }
    return CombatPathingRequestGeneric_uiclassType_2;
}
}   // namespace ns_CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2

// @f4 0x140872020
namespace ns_CombatSharedPathT_CombatCoveredPath_GetClassType {
extern uint32_t CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard;
extern uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType_uiclassType;
extern uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatSharedPathT_CombatCoveredPath_GetClassType()
{
    if ((CombatSharedPathT_CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
        CombatSharedPathT_CombatCoveredPath_GetClassType_local_static_guard |= 1;
        if ((CombatCoveredPath_GetClassType_local_static_guard & 1) == 0) {
            CombatCoveredPath_GetClassType_local_static_guard |= 1;
            CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatCoveredPath");
        }
        uint32_t value = CombatCoveredPath_GetClassType_uiclassType;
        CombatSharedPathT_CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatSharedPath") ^ value;
    }
    return CombatSharedPathT_CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_GetClassType

// @f4 0x1408720a0
namespace ns_CombatSharedPathT_CombatPath_GetClassType {
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;
extern uint32_t CombatSharedPathT_CombatPath_GetClassType_uiclassType;
extern uint32_t CombatSharedPathT_CombatPath_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char*);

uint32_t CombatSharedPathT_CombatPath_GetClassType()
{
    if ((CombatSharedPathT_CombatPath_GetClassType_local_static_guard & 1) == 0) {
        CombatSharedPathT_CombatPath_GetClassType_local_static_guard |= 1;
        if ((CombatPath_GetClassType_local_static_guard & 1) == 0) {
            CombatPath_GetClassType_local_static_guard |= 1;
            CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
        }
        uint32_t value = CombatPath_GetClassType_uiclassType;
        CombatSharedPathT_CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatSharedPath") ^ value;
    }
    return CombatSharedPathT_CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatSharedPathT_CombatPath_GetClassType

// @f4 0x140872120
namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetClassType {
struct FixedString
{
    const char* entry;
};

extern FixedString CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
extern uint32_t CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type();

const FixedString* CombatBehaviorTreeCreateContextNodeBase_GetClassType()
{
    if (!(CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard & 1))
    {
        CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeCreateContextNodeBase_GetClassType_type, "CombatBehaviorTreeCreateContextNode");
        atexit_atonexit(atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type);
    }
    return &CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetClassType

// @f4 0x140872180
namespace ns_CombatChargingSearchData_GetClassType {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatChargingSearchData_GetClassType_uiclassType;
extern uint32_t CombatChargingSearchData_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint32_t CombatChargingSearchData_GetClassType()
{
    if ((CombatChargingSearchData_GetClassType_local_static_guard & 1) == 0)
    {
        CombatChargingSearchData_GetClassType_local_static_guard |= 1;
        CombatChargingSearchData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatChargingSearch");
    }
    return CombatChargingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatChargingSearchData_GetClassType

// @f4 0x1408721c0
namespace ns_CombatCoveredPath_GetClassType {
extern int32_t CombatCoveredPath_GetClassType_local_static_guard;
extern int32_t CombatCoveredPath_GetClassType_uiclassType;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatCoveredPath_GetClassType()
{
    int32_t flag = CombatCoveredPath_GetClassType_local_static_guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatCoveredPath";
        CombatCoveredPath_GetClassType_local_static_guard = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        CombatCoveredPath_GetClassType_uiclassType = result;
        return result;
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatCoveredPath_GetClassType

// @f4 0x140872200
namespace ns_CombatFollowTargetPathController_GetClassType {
extern int32_t CombatFollowTargetPathController_GetClassType_local_static_guard;
extern int32_t CombatFollowTargetPathController_GetClassType_uiclassType;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatFollowTargetPathController_GetClassType()
{
    int32_t flag = CombatFollowTargetPathController_GetClassType_local_static_guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatFollowTargetPathController";
        CombatFollowTargetPathController_GetClassType_local_static_guard = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        CombatFollowTargetPathController_GetClassType_uiclassType = result;
        return result;
    }
    return CombatFollowTargetPathController_GetClassType_uiclassType;
}
}   // namespace ns_CombatFollowTargetPathController_GetClassType

// @f4 0x140872240
namespace ns_CombatPath_GetClassType {
// Hash a type name into a type id.
uint32_t CombatObjectBase_GenerateClassType(const char* name);
// The function-local static type id and its guard bits.
extern uint32_t CombatPath_GetClassType_uiclassType;
extern uint32_t CombatPath_GetClassType_local_static_guard;

// src: string "CombatPath" - the type id of CombatPath, computed once.
uint32_t CombatPath_GetClassType()
{
    if ((CombatPath_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPath_GetClassType_local_static_guard |= 1;
        CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPath");
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPath_GetClassType

// @f4 0x140872280
namespace ns_CombatPathBuilderOpen_GetClassType {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathBuilderOpen_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathBuilderOpen_GetClassType_uiclassType;  // the cached type id

// src: STRING "CombatPathBuilderOpen" (the type name looked up once and cached); reasoned name for the rest. Returns the id of the
// type, computing it the first time.
uint32_t CombatPathBuilderOpen_GetClassType()
{
    uint32_t id;
    if (!(CombatPathBuilderOpen_GetClassType_local_static_guard & 1)) {
        CombatPathBuilderOpen_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&id, "CombatPathBuilderOpen", 0, 0);
        CombatPathBuilderOpen_GetClassType_uiclassType = id;
    }
    return CombatPathBuilderOpen_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderOpen_GetClassType

// @f4 0x1408722d0
namespace ns_CombatPathBuilderStandard_GetClassType {
extern int CombatPathBuilderStandard_GetClassType_local_static_guard;
extern int CombatPathBuilderStandard_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int CombatPathBuilderStandard_GetClassType()
{
    if ((CombatPathBuilderStandard_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathBuilderStandard_GetClassType_local_static_guard = CombatPathBuilderStandard_GetClassType_local_static_guard | 1;
        int result;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&result, "CombatPathBuilderStandard", 0, 0);
        CombatPathBuilderStandard_GetClassType_uiclassType = result;
    }
    return CombatPathBuilderStandard_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathBuilderStandard_GetClassType

// @f4 0x140872320
namespace ns_CombatPathDestinationActor_GetClassType {
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard, CombatPathDestinationActor_GetClassType_uiclassType;
extern const char string_514[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationActor; caches the registered type ID.
uint32_t CombatPathDestinationActor_GetClassType() {
    if (!(CombatPathDestinationActor_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_514);
    }
    return CombatPathDestinationActor_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationActor_GetClassType

// @f4 0x140872360
namespace ns_CombatPathDestinationLocation_GetClassType {
extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard, CombatPathDestinationLocation_GetClassType_uiclassType;
extern const char string_513[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPathDestinationLocation; caches the registered type ID.
uint32_t CombatPathDestinationLocation_GetClassType() {
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1)) {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        return CombatPathDestinationLocation_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_513);
    }
    return CombatPathDestinationLocation_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathDestinationLocation_GetClassType

// @f4 0x1408723a0
namespace ns_CombatPathingGoalPolicyCharge_GetClassType {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
extern uint32_t CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;

uint32_t BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* value, const char* name, uint32_t flags, uint32_t reserved);

uint32_t CombatPathingGoalPolicyCharge_GetClassType()
{
    if ((CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        uint32_t value = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&value, "CombatPathingGoalPolicyCharge", 0, 0);
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = value;
    }
    return CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyCharge_GetClassType

// @f4 0x1408723f0
namespace ns_CombatPathingGoalPolicyWithdraw_GetClassType {
extern const char string_522[];  // "CombatPathingGoalPolicyWithdraw"
extern unsigned CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
extern unsigned CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;

extern void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(unsigned int* aiCRC, const char* className, int forceCase, int a4);

// CombatPathingGoalPolicyWithdraw::GetClassType
// src: PDB 1.10.155
unsigned int CombatPathingGoalPolicyWithdraw_GetClassType()
{
    if ((CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1u) == 0)
    {
        unsigned int aiCRC = 0;
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1u;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&aiCRC, string_522, 0, 0);
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = aiCRC;
        return aiCRC;
    }
    return CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingGoalPolicyWithdraw_GetClassType

// @f4 0x140872440
namespace ns_CombatPathingSearchPolicyCharge_GetClassType {
extern int CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int CombatPathingSearchPolicyCharge_GetClassType()
{
    if ((CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard = CombatPathingSearchPolicyCharge_GetClassType_local_static_guard | 1;
        int local = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&local, "CombatPathingSearchPolicyCharge", 0, 0);
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = local;
    }
    return CombatPathingSearchPolicyCharge_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyCharge_GetClassType

// @f4 0x140872490
namespace ns_CombatPathingSearchPolicyWithdraw_GetClassType {
extern int CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

int CombatPathingSearchPolicyWithdraw_GetClassType()
{
    if ((CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard = CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard | 1;
        int result = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&result, "CombatPathingSearchPolicyWithdraw", 0, 0);
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = result;
    }
    return CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathingSearchPolicyWithdraw_GetClassType

// @f4 0x140872590
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorChargingMovement {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. One entry of a script frame: the data offset at +8.
struct ScriptFrameEntry {
    uint32_t unk00;   // 00
    uint32_t unk04;   // 04
    uint32_t offset;  // 08
    uint32_t unk0C;   // 0C
};

// src: reasoned name. A script frame: its data block, then a small array of entries (inline when the top bit of
// the capacity word is set).
struct ScriptFrame {
    char* data;                  // 00
    char unk08[8];               // 08
    uint32_t capacityAndFlag;    // 10
    uint32_t pad14;              // 14
    union {
        ScriptFrameEntry* heapEntries;    // 18
        ScriptFrameEntry inlineEntries[1];  // 18
    };
};

// src: reasoned name. The part of the state object that tracks the current frame and entry.
struct ThreadStateFrame {
    char unk000[0x128];
    ScriptFrame* frame;   // 128
    uint64_t index;       // 130
};

// src: reasoned name (one instance of a template). The address of the current entry's data in the current frame.
char* CombatBehaviorContextChild_GetContext_CombatBehaviorChargingMovement()
{
    ThreadStateFrame* state = reinterpret_cast<ThreadStateFrame*>(CombatBehaviorController_pCurrentThread);
    ScriptFrame* frame = state->frame;
    uint64_t index = state->index;
    ScriptFrameEntry* entries = (frame->capacityAndFlag & 0x80000000) ? frame->inlineEntries : frame->heapEntries;
    return frame->data + entries[static_cast<uint32_t>(index)].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorChargingMovement

// @f4 0x1408725e0
namespace ns_CombatBehaviorAccessors_GetFailed {
// src: reasoned name. The state object of the running thread (an incomplete type; views are cast per use).
struct ThreadState;

extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;  // this thread's current state object

// src: reasoned name. The part of the state object this test reads (+0x148).
struct ThreadStateMode {
    char unk000[0x148];
    uint32_t mode;  // 148
};

// src: reasoned name. Whether this thread's state object is in mode 1.
bool CombatBehaviorAccessors_GetFailed()
{
    return reinterpret_cast<ThreadStateMode*>(CombatBehaviorController_pCurrentThread)->mode == 1;
}
}   // namespace ns_CombatBehaviorAccessors_GetFailed

// @f4 0x140872610
namespace ns_BSTArray_GetFirst_CombatBehaviorChargingMovement {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArray_GetFirst_CombatBehaviorChargingMovement(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_BSTArray_GetFirst_CombatBehaviorChargingMovement

// @f4 0x140872620
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetFirst {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetFirst(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetFirst

// @f4 0x140872630
namespace ns_CombatPathingGoalPolicy_GetGoalHeuristic {
extern float real_7f7fffff;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float CombatPathingGoalPolicy_GetGoalHeuristic()
{
    return real_7f7fffff;
}
}   // namespace ns_CombatPathingGoalPolicy_GetGoalHeuristic

// @f4 0x140872640
namespace ns_CombatPathingGoalPolicyWithdraw_GetGoalLocation {
// Always false (a trivial override).
bool CombatPathingGoalPolicyWithdraw_GetGoalLocation()
{
    return false;
}
}   // namespace ns_CombatPathingGoalPolicyWithdraw_GetGoalLocation

// @f4 0x140872650
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern int CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
extern int CombatPathingGoalPolicyCharge_GetClassType_uiclassType;

struct ChargeGoal
{
    uint8_t unknown000[0x20];
};

struct GoalContainer
{
    uint8_t unknown000[0x1d0];
    ChargeGoal chargeGoal;
};

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

ChargeGoal* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement(GoalContainer* object, int goalPolicy)
{
    int flags = CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&policyIndex, "CombatPathingGoalPolicyCharge", 0, 0);
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
    }
    if (policy == goalPolicy && object != NULL)
        return &object->chargeGoal;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement

// @f4 0x1408726d0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_2 {
extern int CombatPathingGoalPolicyCharge_GetClassType_uiclassType;
extern int CombatPathingGoalPolicyCharge_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_2(void* apArg1, int apArg2)
{
    if ((CombatPathingGoalPolicyCharge_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingGoalPolicyCharge_GetClassType_local_static_guard = CombatPathingGoalPolicyCharge_GetClassType_local_static_guard | 1;
        int result = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&result, "CombatPathingGoalPolicyCharge", 0, 0);
        CombatPathingGoalPolicyCharge_GetClassType_uiclassType = result;
    }
    if (CombatPathingGoalPolicyCharge_GetClassType_uiclassType == apArg2 && apArg1 != nullptr)
    {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x1d0);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_2

// @f4 0x140872750
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_3 {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x1d0.
struct TypedPartOwner1d0 {
    char unk000[0x1d0];
    char part[1];  // 1d0
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_3(TypedPartOwner1d0* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&typeId, "CombatPathingGoalPolicyWithdraw", 0, 0);
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_3

// @f4 0x1408727d0
namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_4 {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x1d0.
struct TypedPartOwner1d0 {
    char unk000[0x1d0];
    char part[1];  // 1d0
};

// src: STRING "CombatPathingGoalPolicyWithdraw" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_4(TypedPartOwner1d0* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard & 1)) {
        CombatPathingGoalPolicyWithdraw_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&typeId, "CombatPathingGoalPolicyWithdraw", 0, 0);
        CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingGoalPolicyWithdraw_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetGoalPolicy_CombatBehaviorChargingMovement_4

// @f4 0x140872850
namespace ns_CombatPathBuilder_GetGoalRadius {
void CombatPathBuilder_GetTargetRadius();

void CombatPathBuilder_GetGoalRadius(void)
{
    CombatPathBuilder_GetTargetRadius();
    return;
}
}   // namespace ns_CombatPathBuilder_GetGoalRadius

// @f4 0x140872860
namespace ns_CombatPathingGoalPolicy_GetHeuristic {
// Zero value for callers that query this entry.
float CombatPathingGoalPolicy_GetHeuristic()
{
    return 0.0f;
}
}   // namespace ns_CombatPathingGoalPolicy_GetHeuristic

// @f4 0x1408728b0
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_GetIndex {
struct BSSmallString {
    unsigned int flags;
    unsigned int unk04;
    union {
        const char* heapData;
        char inlineData[0x30];
    };
    unsigned int length;
};

int64_t BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_GetIndex(BSSmallString* self, const char** ptr)
{
    const char* data;
    if ((self->flags & 0x80000000u) != 0)
        data = self->inlineData;
    else
        data = self->heapData;

    return (*ptr - data) / 24;
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_GetIndex

// @f4 0x1408728f0
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_GetIndex {
int64_t BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_GetIndex(uintptr_t rcx, uintptr_t rdx)
{
    int64_t a = *reinterpret_cast<int64_t*>(rdx);
    int64_t b = *reinterpret_cast<int64_t*>(rcx);
    return (a - b) >> 3;
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_GetIndex

// @f4 0x140872900
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetLast {
// src: reasoned name. A 0x28-byte item.
struct Item28 {
    char bytes[0x28];
};

// src: reasoned name. An array of 0x28-byte items (block at +0, count at +0x10).
struct Item28Array {
    Item28* data;       // 00
    uint32_t capacity;  // 08
    uint32_t pad0C;     // 0C
    uint32_t size;      // 10
};

// src: reasoned name (BSTArray<T>::back, one instance of the template). Returns the last item.
Item28* BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetLast(Item28Array* array)
{
    return &array->data[array->size - 1];
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_GetLast

// @f4 0x140872920
namespace ns_CombatFlagsT_int_GetMasked {
// Returns the bits of *value that are also set in mask.
unsigned int CombatFlagsT_int_GetMasked(const unsigned int* value, unsigned int mask)
{
    return *value & mask;
}
}   // namespace ns_CombatFlagsT_int_GetMasked

// @f4 0x140872930
namespace ns_ActorState_GetMeleeAttackState {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x8];
    uint32_t bits;  // 8
};

// src: reasoned name. Returns the 3-bit field at bits 25-27.
uint32_t ActorState_GetMeleeAttackState(const Record* record)
{
    return (record->bits >> 25) & 7;
}
}   // namespace ns_ActorState_GetMeleeAttackState

// @f4 0x140872940
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorChargingMovement {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorChargingMovement()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorChargingMovement

// @f4 0x140872970
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement {
// BSTScatterTableEntry<uint, BSTSmallArray<CombatDelegateBase,2>*>: one slot of the hash table.
struct UintBSTSmallArrayCombatDelegateBase2Entry {
    uint32_t key;
    void* value;
    UintBSTSmallArrayCombatDelegateBase2Entry* next;
};

// BSTScatterTableKernel for keys uint and values BSTSmallArray<CombatDelegateBase,2>*: the counts of a hash table.
struct UintBSTSmallArrayCombatDelegateBase2EntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBSTSmallArrayCombatDelegateBase2Entry* GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBSTSmallArrayCombatDelegateBase2Entry* UintBSTSmallArrayCombatDelegateBase2EntryKernel::GetNewEntry(UintBSTSmallArrayCombatDelegateBase2Entry* entries)
{
    UintBSTSmallArrayCombatDelegateBase2Entry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement

// @f4 0x1408729d0
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t entryCount;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;

    ScatterEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_2(ScatterEntry* entries);
};

ScatterEntry* ScatterTable::BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_2(ScatterEntry* entries)
{
    ScatterEntry* entry = 0;
    if (freeCount)
    {
        const uint32_t mask = capacity - 1;
        do
        {
            freeHint = (freeHint - 1) & mask;
            ScatterEntry* candidate = &entries[freeHint];
            if (candidate->next == 0)
                entry = candidate;
        }
        while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_2

// @f4 0x140872a30
namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_3 {
struct HashEntry
{
    uint64_t value;     // 00
    HashEntry* next;    // 08
};

struct HashTable
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry* BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_3(HashTable* table, HashEntry* entries)
{
    HashEntry* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_CombatBehaviorChargingMovement_3

// @f4 0x140872a80
namespace ns_CombatBehaviorAccessors_GetNode {
struct ThreadState {
    char pad000[0x138];
    void* current;  // 138
};

// The current thread's state object (thread-local).
extern __declspec(thread) ThreadState* CombatBehaviorController_pCurrentThread;

// The current thread's object at +0x138 of its state.
void* CombatBehaviorAccessors_GetNode()
{
    return CombatBehaviorController_pCurrentThread->current;
}
}   // namespace ns_CombatBehaviorAccessors_GetNode

// @f4 0x140874c30
namespace ns_CombatPathingSearchPolicy_GetNodeKey {
// src: reasoned name. Gives a 16-bit high part (virtual slot 1).
class HighPartSource {
public:
    virtual void Unk00();
    virtual uint32_t High();  // 01 (reasoned name)
};

// src: reasoned name. A packed id: the source of the high part and the low 16 bits.
struct PackedIdParts {
    HighPartSource* source;  // 00
    uint16_t low;            // 08
};

// src: reasoned name (the first parameter is the unused owner). Packs the high part and the low 16 bits.
uint32_t CombatPathingSearchPolicy_GetNodeKey(void* owner, const PackedIdParts* parts)
{
    return (parts->source->High() << 16) | parts->low;
}
}   // namespace ns_CombatPathingSearchPolicy_GetNodeKey

// @f4 0x140874c60
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorChargingMovement {
class SizedSource;

// src: reasoned name. A description whose 32-bit size is at +0x18.
struct SizedInfo {
    char unk00[0x18];
    uint32_t size;  // 18
};

SizedInfo* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(SizedSource* source);  // the description of the source

// src: reasoned name (one instance of a size getter template). Returns the source's size rounded up to a multiple
// of 4.
uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorChargingMovement(SizedSource* source)
{
    return (BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2(source)->size + 3) & ~3u;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorChargingMovement

// @f4 0x140874c80
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement

// @f4 0x140874c90
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_2 {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement_2();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement_2(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_2

// @f4 0x140874ca0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_3 {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement_3();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement_3(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement_3();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_3

// @f4 0x140874cb0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_4 {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement_4();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement_4(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement_4();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_4

// @f4 0x140874cc0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_5 {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement_5();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement_5(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement_5();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_5

// @f4 0x140874cd0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_6 {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement_6();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement_6(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement_6();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_6

// @f4 0x140874ce0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_7 {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement_7();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement_7(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement_7();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_7

// @f4 0x140874cf0
namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_8 {
void CombatPathT_GetClassType_CombatBehaviorChargingMovement_8();

void CombatPathT_GetObjectType_CombatBehaviorChargingMovement_8(void)
{
    CombatPathT_GetClassType_CombatBehaviorChargingMovement_8();
    return;
}
}   // namespace ns_CombatPathT_GetObjectType_CombatBehaviorChargingMovement_8

// @f4 0x140874d00
namespace ns_CombatChargingSearchData_GetObjectType {
extern int32_t CombatChargingSearchData_GetClassType_local_static_guard;
extern int32_t CombatChargingSearchData_GetClassType_uiclassType;

int32_t CombatObjectBase_GenerateClassType(const char* name);

int32_t CombatChargingSearchData_GetObjectType()
{
    int32_t flag = CombatChargingSearchData_GetClassType_local_static_guard;
    if ((flag & 1) == 0) {
        flag |= 1;
        const char* name = "CombatChargingSearch";
        CombatChargingSearchData_GetClassType_local_static_guard = flag;
        int32_t result = CombatObjectBase_GenerateClassType(name);
        CombatChargingSearchData_GetClassType_uiclassType = result;
        return result;
    }
    return CombatChargingSearchData_GetClassType_uiclassType;
}
}   // namespace ns_CombatChargingSearchData_GetObjectType

// @f4 0x140874d60
namespace ns_AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_3 {
void AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_2(void* object, void* first, void* second, void** member, void* third);

// Calls AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_2 with the address of a local holding the object's member at +0x10.
void AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_3(char* object, void* first, void* second, void* third)
{
    void* member = object + 0x10;
    AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_2(object, first, second, &member, third);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_3

// @f4 0x140874d90
namespace ns_AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_4 {
struct Pair {
    void* member;
    void* extra;
};

void AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement(void* object, void* first, void* second, Pair* pair, void* fourth);

// Calls AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement with a local pair of the object's member at +0x10 and the third argument.
void AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_4(char* object, void* first, void* second, void* third, void* fourth)
{
    Pair pair;
    pair.member = object + 0x10;
    pair.extra = third;
    AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement(object, first, second, &pair, fourth);
}
}   // namespace ns_AStarSearch_GetOrCreateAStarNode_CombatBehaviorChargingMovement_4

// @f4 0x140874de0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Actor
{
    uint8_t unknown000[0xd0];
    uint8_t unknown0d0;
};

extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;
extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement(Actor* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationActor_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationActor_GetClassType_uiclassType;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown0d0;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement

// @f4 0x140874e50
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0x120];
    uint8_t unknown120;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_2(Location* object, uint32_t typeID)
{
    uint32_t cachedTypeID;
    if ((CombatPathDestinationLocation_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        cachedTypeID = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeID;
    }
    else
    {
        cachedTypeID = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeID == typeID && object != NULL)
        return &object->unknown120;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_2

// @f4 0x140874ec0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_3 {
struct CombatPathDestinationActor
{
    uint32_t targetHandle;
};

struct CombatPath
{
    std::aligned_storage<0x98, 8>::type pathState;
    CombatPathDestinationActor destination;
};

extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

CombatPathDestinationActor* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_3(CombatPath* path, uint32_t requestedType)
{
    if (!(CombatPathDestinationActor_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationActor_GetClassType_local_static_guard |= 1;
        CombatPathDestinationActor_GetClassType_uiclassType = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
    }
    if (CombatPathDestinationActor_GetClassType_uiclassType == requestedType && path)
    {
        return &path->destination;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_3

// @f4 0x140874f30
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_4 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct Location
{
    uint8_t unknown000[0xe8];
    uint8_t unknown0e8;
};

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_4(Location* object, uint32_t typeId)
{
    uint32_t flags = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0e8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_4

// @f4 0x140874fa0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_5 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_5(Actor* actor, uint32_t typeId)
{
    uint32_t flags = CombatPathDestinationActor_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationActor_GetClassType_uiclassType;
    }
    if (cachedTypeId == typeId && actor != NULL)
        return &actor->unknown078;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_5

// @f4 0x140875010
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_6 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;

struct Location
{
    uint8_t unknown000[0xc8];
    uint8_t unknown0c8;
};

uint32_t CombatObjectBase_GenerateClassType(const char* className);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_6(Location* object, uint32_t typeId)
{
    uint32_t flags = CombatPathDestinationLocation_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (cachedTypeId == typeId && object != NULL)
        return &object->unknown0c8;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_6

// @f4 0x140875080
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_7 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

extern uint32_t CombatPathDestinationActor_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationActor_GetClassType_uiclassType;

struct Actor
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

uint32_t CombatObjectBase_GenerateClassType(const char* name);

uint8_t* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_7(Actor* actor, uint32_t typeId)
{
    uint32_t flags = CombatPathDestinationActor_GetClassType_local_static_guard;
    uint32_t cachedTypeId;
    if ((flags & 1) == 0)
    {
        CombatPathDestinationActor_GetClassType_local_static_guard = flags | 1;
        cachedTypeId = CombatObjectBase_GenerateClassType("CombatPathDestinationActor");
        CombatPathDestinationActor_GetClassType_uiclassType = cachedTypeId;
    }
    else
    {
        cachedTypeId = CombatPathDestinationActor_GetClassType_uiclassType;
    }
    if (cachedTypeId == typeId && actor != NULL)
        return &actor->unknown040;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_7

// @f4 0x1408750f0
namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_8 {
struct CombatPathDestinationLocation;

struct CombatPath
{
    std::aligned_storage<0x90, 8>::type pathState;
    unsigned char destinationStorage[1];
};

extern uint32_t CombatPathDestinationLocation_GetClassType_local_static_guard;
extern uint32_t CombatPathDestinationLocation_GetClassType_uiclassType;
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

CombatPathDestinationLocation* CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_8(CombatPath* path, uint32_t requestedType)
{
    uint32_t destinationType;
    if (!(CombatPathDestinationLocation_GetClassType_local_static_guard & 1))
    {
        CombatPathDestinationLocation_GetClassType_local_static_guard |= 1;
        destinationType = CombatObjectBase_GenerateClassType("CombatPathDestinationLocation");
        CombatPathDestinationLocation_GetClassType_uiclassType = destinationType;
    }
    else
    {
        destinationType = CombatPathDestinationLocation_GetClassType_uiclassType;
    }
    if (destinationType == requestedType && path)
    {
        return reinterpret_cast<CombatPathDestinationLocation*>(path->destinationStorage);
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathDestination_CombatBehaviorChargingMovement_8

// @f4 0x140875160
namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDestination {
class BSNavmeshInfo;
class BSPathingCell;
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return pObject; }
    T* operator->() const { return pObject; }
    T& operator*() const { return *pObject; }
    operator T*() const { return pObject; }

    T* pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return BSTArrayBase::size; }
    bool empty() const { return BSTArrayBase::size == 0; }
    T& operator[](uint32_t index) { return static_cast<T*>(Allocator::data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(Allocator::data)[index]; }
};

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const BSTArray<const BSNavmeshInfo*, BSTArrayHeapAllocator>* pNavMeshes;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usTriangle;
    unsigned char uiFlags;
    unsigned char uiClientData;
};

class BSPathingNode : public BSPathingLocation {
public:
    char pad30[0x18];
};

class BSPathingSolution {
public:
    uint32_t GetNodeCount() const { return Nodes.GetSize(); }
    BSPathingNode* GetLastNode() {
        if (Nodes.GetSize() == 0) {
            return 0;
        }
        return &Nodes[Nodes.GetSize() - 1];
    }

    char pad00[0x90];
    BSTArray<BSPathingNode, BSTArrayHeapAllocator> Nodes;
};

class CombatCoveredPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    char pad08[0x70];
};

template <class Base>
class CombatSharedPathT : public Base {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;

    BSTSmartPointer<BSPathingSolution, BSTSmartPointerIntrusiveRefCount> spPath;
};

// src: PC_PDB_2019 0x140875160
template <>
bool CombatSharedPathT<CombatCoveredPath>::GetPathDestination(BSPathingLocation& arDestination) const {
    bool bResult = true;
    if (spPath && spPath->GetNodeCount() != 0) {
        arDestination = *spPath->GetLastNode();
    } else {
        bResult = CombatCoveredPath::GetPathDestination(arDestination);
    }
    return bResult;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDestination

// @f4 0x1408751c0
namespace ns_CombatSharedPathT_CombatPath_GetPathDestination {
// src: PC_PDB_2019 0x1408751c0

class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& other);
    unsigned char reserved[48];
};

struct PathNode {
    BSPathingLocation location;
    unsigned char reserved[24];
};

class BSPathingSolution {
public:
    unsigned char reserved[0x90];
    PathNode* pBuffer;
    unsigned int reserved2[2];
    union {
        unsigned int iSize;
        volatile unsigned int viSize;
    };
};

class CombatPath {
public:
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
    unsigned char reserved[0x38];
};

// A smart path handle: the pointer is the first member and converts to bool.
struct SolutionHandle {
    BSPathingSolution* pPtr;
    operator bool() const { return pPtr != nullptr; }
    BSPathingSolution* operator->() const { return pPtr; }
};

template <class T> class CombatSharedPathT;

template <> class CombatSharedPathT<CombatPath> : public CombatPath {
public:
    SolutionHandle spPath;  // +0x40
    virtual bool GetPathDestination(BSPathingLocation& arDestination) const;
};

bool CombatSharedPathT<CombatPath>::GetPathDestination(BSPathingLocation& arDestination) const
{
    SolutionHandle path = spPath;
    if (!path || path->iSize == 0)
        return this->CombatPath::GetPathDestination(arDestination);

    unsigned int count = path->viSize;
    if (count == 0)
        arDestination = *(BSPathingLocation*)nullptr;
    else
        arDestination = path->pBuffer[count - 1].location;
    return true;
}
}   // namespace ns_CombatSharedPathT_CombatPath_GetPathDestination

// @f4 0x140875220
namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDistance {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x78];
    Object2* m78; // +0x78
    uint8_t pad80[0x48];
    int mc8; // +0xc8
};

struct Object2
{
    uint8_t pad0[0xa0];
    int ma0; // +0xa0
};

struct Object3
{
    int m0; // +0x0
};

bool CombatCoveredPath_GetPathDistance(Object*, Object3*, void*);

bool CombatSharedPathT_CombatCoveredPath_GetPathDistance(Object* arfPathDistance, Object3* apArg1)
{
    bool ret_p2;
    if (arfPathDistance->m78 != 0 && arfPathDistance->m78->ma0 != 0)
    {
        ret_p2 = true;
        apArg1->m0 = arfPathDistance->mc8; goto exit_p2;
    }
    auto t1 = arfPathDistance->m78;
    ret_p2 = CombatCoveredPath_GetPathDistance(arfPathDistance, apArg1, t1);
    exit_p2:
    return ret_p2;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_GetPathDistance

// @f4 0x140875250
namespace ns_CombatSharedPathT_CombatPath_GetPathDistance {
struct PathData {
    uint32_t GetCount() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0xa0); }
};

struct CombatSharedPath {
    PathData* GetShared() const { return *reinterpret_cast<PathData* const*>(reinterpret_cast<const uint8_t*>(this) + 0x40); }
    uint32_t GetCachedValue() const { return *reinterpret_cast<const uint32_t*>(reinterpret_cast<const uint8_t*>(this) + 0x90); }

    bool CombatPath_GetPathDistance_float(uint32_t& value);
    bool CombatSharedPathT_CombatPath_GetPathDistance(uint32_t& value);
};

// Returns the cached value while the shared path has entries, otherwise asks the base path.
bool CombatSharedPath::CombatSharedPathT_CombatPath_GetPathDistance(uint32_t& value)
{
    bool result = true;
    PathData* shared = GetShared();
    if (shared && shared->GetCount() != 0) {
        value = GetCachedValue();
    } else {
        result = CombatPath_GetPathDistance_float(value);
    }
    return result;
}
}   // namespace ns_CombatSharedPathT_CombatPath_GetPathDistance

// @f4 0x140875280
namespace ns_CombatPath_GetPathDistance_void {
// src: reasoned name. An object that may give a float (vtable slot 10).
class FloatGiver {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual bool GetValue(float* value);  // 50
};

// src: reasoned name. The object's value, or -1 when it gives none.
float CombatPath_GetPathDistance_void(FloatGiver* giver)
{
    float value = 0.0f;
    if (giver->GetValue(&value)) {
        return value;
    }
    return -1.0f;
}
}   // namespace ns_CombatPath_GetPathDistance_void

// @f4 0x1408752c0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement {
// src: reasoned name. An object that may be of a given type; its type part starts at +0x110.
struct TypedObject110 {
    char unk00[0x110];
    char typedPart[1];  // 110
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(TypedObject110* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement(TypedObject110* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement

// @f4 0x140875300
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_2 {
// The sub-object handed out at 0xD0.
struct SubObject
{
    int unk00;
};

// The object being queried.
struct SomeObject
{
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    SubObject target;  // D0
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(SomeObject* object);

// Hands out the sub-object when the object reports the wanted kind.
SubObject* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_2(SomeObject* object, uint32_t kind)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(object) == kind && object != 0)
        return &object->target;
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_2

// @f4 0x140875340
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_3 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xd8.
struct TypedObjectd8 {
    char unk00[0xd8];
    char typedPart[1];  // d8
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(TypedObjectd8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_3(TypedObjectd8* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_3

// @f4 0x140875380
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_4 {
struct Actor
{
    uint8_t unknown000[0x98];
    uint8_t unknown098;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_4(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(object, typeId) == typeId && object != NULL)
        return &object->unknown098;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_4

// @f4 0x1408753c0
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_5 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0xb8.
struct TypedObjectb8 {
    char unk00[0xb8];
    char typedPart[1];  // b8
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(TypedObjectb8* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_5(TypedObjectb8* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_5

// @f4 0x140875400
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_6 {
struct Actor
{
    uint8_t unknown000[0x78];
    uint8_t unknown078;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(Actor* object);

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_6(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(object) == typeId && object != NULL)
        return &object->unknown078;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_6

// @f4 0x140875440
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_7 {
// src: reasoned name. An object that may be of a given type; its type part starts at +0x80.
struct TypedObject80 {
    char unk00[0x80];
    char typedPart[1];  // 80
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(TypedObject80* object);  // the object's type id

// src: reasoned name (one instance of a typed-cast template). Returns the object's typed part when its type id
// is the one asked for, else null.
void* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_7(TypedObject80* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement(object) == typeId && object) {
        return object->typedPart;
    }
    return 0;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_7

// @f4 0x140875480
namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_8 {
struct Actor
{
    uint8_t unknown000[0x40];
    uint8_t unknown040;
};

uint32_t CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(Actor* object, uint32_t typeId);

uint8_t* CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_8(Actor* object, uint32_t typeId)
{
    if (CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2(object, typeId) == typeId && object != NULL)
        return &object->unknown040;
    return NULL;
}
}   // namespace ns_CombatPathT_GetPathRequest_CombatBehaviorChargingMovement_8

// @f4 0x1408754c0
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorChargingMovement(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement

// @f4 0x1408754d0
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_2 {
void CombatSharedPathT_CombatCoveredPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorChargingMovement_2(void)
{
    CombatSharedPathT_CombatCoveredPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_2

// @f4 0x1408754e0
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_3 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorChargingMovement_3(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_3

// @f4 0x1408754f0
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_4 {
void CombatSharedPathT_CombatPath_GetClassType();

void CombatPathT_GetPathType_CombatBehaviorChargingMovement_4(void)
{
    CombatSharedPathT_CombatPath_GetClassType();
    return;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_4

// @f4 0x140875500
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_5 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorChargingMovement_5() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_5

// @f4 0x140875540
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_6 {
extern uint32_t CombatCoveredPath_GetClassType_local_static_guard, CombatCoveredPath_GetClassType_uiclassType;
extern const char string_517[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatCoveredPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorChargingMovement_6() {
    if (!(CombatCoveredPath_GetClassType_local_static_guard & 1)) {
        CombatCoveredPath_GetClassType_local_static_guard |= 1;
        return CombatCoveredPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_517);
    }
    return CombatCoveredPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_6

// @f4 0x140875580
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_7 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorChargingMovement_7() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_7

// @f4 0x1408755c0
namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_8 {
extern uint32_t CombatPath_GetClassType_local_static_guard, CombatPath_GetClassType_uiclassType;
extern const char string_512[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatPath; caches the registered type ID.
uint32_t CombatPathT_GetPathType_CombatBehaviorChargingMovement_8() {
    if (!(CombatPath_GetClassType_local_static_guard & 1)) {
        CombatPath_GetClassType_local_static_guard |= 1;
        return CombatPath_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_512);
    }
    return CombatPath_GetClassType_uiclassType;
}
}   // namespace ns_CombatPathT_GetPathType_CombatBehaviorChargingMovement_8

// @f4 0x140875620
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement {
// src: reasoned name. An object with a void* field at +0x110.
struct FieldHolder_ptr_110 {
    char unk00[0x110];
    void* field;  // 110
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement(const FieldHolder_ptr_110* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement

// @f4 0x140875630
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_2 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_2(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_2

// @f4 0x140875640
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_3 {
// src: reasoned name. An object with a void* field at +0xd8.
struct FieldHolder_ptr_d8 {
    char unk00[0xd8];
    void* field;  // d8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_3(const FieldHolder_ptr_d8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_3

// @f4 0x140875650
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_4 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_4(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_4

// @f4 0x140875660
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_5 {
// src: reasoned name. An object with a void* field at +0xb8.
struct FieldHolder_ptr_b8 {
    char unk00[0xb8];
    void* field;  // b8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_5(const FieldHolder_ptr_b8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_5

// @f4 0x140875670
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_6 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_6(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_6

// @f4 0x140875680
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_7 {
// src: reasoned name. An object with a void* field at +0x80.
struct FieldHolder_ptr_80 {
    char unk00[0x80];
    void* field;  // 80
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_7(const FieldHolder_ptr_80* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_7

// @f4 0x140875690
namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_8 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_8(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetPathingRequest_CombatBehaviorChargingMovement_8

// @f4 0x1408756a0
namespace ns_GetPtr_CombatBehaviorChargingMovement {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* GetPtr_CombatBehaviorChargingMovement(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_GetPtr_CombatBehaviorChargingMovement

// @f4 0x1408756b0
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorChargingMovement {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathRequest_GetRequest_CombatBehaviorChargingMovement(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorChargingMovement

// @f4 0x1408756c0
namespace ns_CombatPathRequest_GetRequest_CombatBehaviorChargingMovement_2 {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathRequest_GetRequest_CombatBehaviorChargingMovement_2(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathRequest_GetRequest_CombatBehaviorChargingMovement_2

// @f4 0x1408756d0
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement {
// src: reasoned name. An object with a void* field at +0x110.
struct FieldHolder_ptr_110 {
    char unk00[0x110];
    void* field;  // 110
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement(const FieldHolder_ptr_110* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement

// @f4 0x1408756e0
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_2 {
// src: reasoned name. An object with a void* field at +0xd0.
struct FieldHolder_ptr_d0 {
    char unk00[0xd0];
    void* field;  // d0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement_2(const FieldHolder_ptr_d0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_2

// @f4 0x1408756f0
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_3 {
// src: reasoned name. An object with a void* field at +0xd8.
struct FieldHolder_ptr_d8 {
    char unk00[0xd8];
    void* field;  // d8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement_3(const FieldHolder_ptr_d8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_3

// @f4 0x140875700
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_4 {
// src: reasoned name. An object with a void* field at +0x98.
struct FieldHolder_ptr_98 {
    char unk00[0x98];
    void* field;  // 98
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement_4(const FieldHolder_ptr_98* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_4

// @f4 0x140875710
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_5 {
// src: reasoned name. An object with a void* field at +0xb8.
struct FieldHolder_ptr_b8 {
    char unk00[0xb8];
    void* field;  // b8
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement_5(const FieldHolder_ptr_b8* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_5

// @f4 0x140875720
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_6 {
// src: reasoned name. An object with a void* field at +0x78.
struct FieldHolder_ptr_78 {
    char unk00[0x78];
    void* field;  // 78
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement_6(const FieldHolder_ptr_78* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_6

// @f4 0x140875730
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_7 {
// src: reasoned name. An object with a void* field at +0x80.
struct FieldHolder_ptr_80 {
    char unk00[0x80];
    void* field;  // 80
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement_7(const FieldHolder_ptr_80* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_7

// @f4 0x140875740
namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_8 {
// src: reasoned name. An object with a void* field at +0x40.
struct FieldHolder_ptr_40 {
    char unk00[0x40];
    void* field;  // 40
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatPathT_GetRequest_CombatBehaviorChargingMovement_8(const FieldHolder_ptr_40* holder)
{
    return holder->field;
}
}   // namespace ns_CombatPathT_GetRequest_CombatBehaviorChargingMovement_8

// @f4 0x140875750
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement

// @f4 0x140875760
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_2 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement_2(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_2

// @f4 0x140875770
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_3 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement_3(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_3

// @f4 0x140875780
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_4 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement_4(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_4

// @f4 0x140875790
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_5 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement_5(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_5

// @f4 0x1408757a0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_6 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement_6(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_6

// @f4 0x1408757b0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_7 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement_7(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_7

// @f4 0x1408757c0
namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_8 {
void CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();

void CombatPathT_GetRequestType_CombatBehaviorChargingMovement_8(void)
{
    CombatPathRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
    return;
}
}   // namespace ns_CombatPathT_GetRequestType_CombatBehaviorChargingMovement_8

// @f4 0x1408757d0
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x208.
struct TypedPartOwner208 {
    char unk000[0x208];
    char part[1];  // 208
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement(TypedPartOwner208* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&typeId, "CombatPathingSearchPolicyCharge", 0, 0);
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingSearchPolicyCharge_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement

// @f4 0x140875850
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_2 {
uint32_t* BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(uint32_t* id, const char* name, void* unk1, void* unk2);  // looks the type name up

extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_local_static_guard;  // initialization flags of the cached id below (bit 0 once computed)
extern uint32_t CombatPathingSearchPolicyCharge_GetClassType_uiclassType;  // the cached type id

// src: reasoned name. An object with the part for this type at +0x208.
struct TypedPartOwner208 {
    char unk000[0x208];
    char part[1];  // 208
};

// src: STRING "CombatPathingSearchPolicyCharge" (the type name looked up once and cached); reasoned name for the rest. Returns the
// object's part for this type when the id asked for is this type's id, else null.
void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_2(TypedPartOwner208* object, uint32_t id)
{
    uint32_t typeId;
    if (!(CombatPathingSearchPolicyCharge_GetClassType_local_static_guard & 1)) {
        CombatPathingSearchPolicyCharge_GetClassType_local_static_guard |= 1;
        typeId = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&typeId, "CombatPathingSearchPolicyCharge", 0, 0);
        CombatPathingSearchPolicyCharge_GetClassType_uiclassType = typeId;
    }
    if (CombatPathingSearchPolicyCharge_GetClassType_uiclassType == id && object) {
        return object->part;
    }
    return 0;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_2

// @f4 0x1408758d0
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_3 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.

struct SearchPolicyObject
{
    uint8_t unknown000[0x1f8];
    uint8_t unknown1f8;
};

extern int CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
extern int CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;

void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(int* policyIndex, const char* policyName, int defaultIndex, int searchFlags);

uint8_t* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_3(SearchPolicyObject* object, int searchPolicy)
{
    int flags = CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
    int policy;
    if ((flags & 1) == 0)
    {
        int policyIndex = 0;
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard |= 1;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&policyIndex, "CombatPathingSearchPolicyWithdraw", 0, 0);
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = policyIndex;
        policy = policyIndex;
    }
    else
    {
        policy = CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
    }
    if (policy == searchPolicy && object != NULL)
        return &object->unknown1f8;
    return NULL;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_3

// @f4 0x140875950
namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_4 {
extern int CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType;
extern int CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard;
void BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(void*, const char*, int, int);

void* CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_4(void* apArg1, int apArg2)
{
    if ((CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard & 1) == 0)
    {
        CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard = CombatPathingSearchPolicyWithdraw_GetClassType_local_static_guard | 1;
        int result = 0;
        BSCRC32_GenerateCRC_u_int_char_BSCRC32_ForceCaseMode_u_int(&result, "CombatPathingSearchPolicyWithdraw", 0, 0);
        CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType = result;
    }
    if (CombatPathingSearchPolicyWithdraw_GetClassType_uiclassType == apArg2 && apArg1 != nullptr)
    {
        return reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x1f8);
    }
    return nullptr;
}
}   // namespace ns_CombatNavmeshSearchT_GetSearchPolicy_CombatBehaviorChargingMovement_4

// @f4 0x140875a80
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_4;
extern unsigned char CombatBehaviorTreeConditionalNode_type_4[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_4 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_4 = CombatBehaviorTreeConditionalNode_local_static_guard_4 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_4, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeConditionalNode_type_4;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement

// @f4 0x140875ae0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_3;
extern unsigned char CombatBehaviorTreeConditionalNode_type_3[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_2();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_3 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_3 = CombatBehaviorTreeConditionalNode_local_static_guard_3 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_3, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_2);
    }
    return CombatBehaviorTreeConditionalNode_type_3;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_2

// @f4 0x140875b40
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_3 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_2;
extern unsigned char CombatBehaviorTreeConditionalNode_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_3();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_3()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_2 = CombatBehaviorTreeConditionalNode_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_2, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_3);
    }
    return CombatBehaviorTreeConditionalNode_type_2;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_3

// @f4 0x140875ba0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_4 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard;
extern unsigned char CombatBehaviorTreeConditionalNode_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_4();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_4()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard = CombatBehaviorTreeConditionalNode_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorChargingMovement_4);
    }
    return CombatBehaviorTreeConditionalNode_type;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorChargingMovement_4

// @f4 0x140875c00
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeExecuteFunction_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2 = CombatBehaviorTreeNodeExecuteFunction_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeExecuteFunction_type_2, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeNodeExecuteFunction_type_2;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorChargingMovement

// @f4 0x140875c60
namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorChargingMovement_2 {
struct FixedString
{
    const char* text;
};

extern FixedString CombatBehaviorTreeNodeExecuteFunction_type;
extern uint32_t CombatBehaviorTreeNodeExecuteFunction_local_static_guard;
void BSFixedString_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement_2();

FixedString* CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorChargingMovement_2()
{
    if (!(CombatBehaviorTreeNodeExecuteFunction_local_static_guard & 1))
    {
        CombatBehaviorTreeNodeExecuteFunction_local_static_guard |= 1;
        FixedString* name = &CombatBehaviorTreeNodeExecuteFunction_type;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeExecuteFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeExecuteFunction_type_CombatBehaviorChargingMovement_2);
    }
    return &CombatBehaviorTreeNodeExecuteFunction_type;
}
}   // namespace ns_CombatBehaviorTreeNodeExecuteFunction_GetType_CombatBehaviorChargingMovement_2

// @f4 0x140875cc0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_18;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_14[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_18 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_18 = CombatBehaviorTreeNodeObjectBase_local_static_guard_18 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_14, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement);
    }
    return CombatBehaviorTreeNodeObjectBase_type_14;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement

// @f4 0x140875d20
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_12;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_10[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_12 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_12 = CombatBehaviorTreeNodeObjectBase_local_static_guard_12 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_10, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_10;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement_2

// @f4 0x140875d80
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_3();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_2 = CombatBehaviorTreeNodeObjectBase_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorChargingMovement_3

// @f4 0x140875de0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetType {
struct NodeName
{
    const char* text;
};

extern NodeName CombatBehaviorTreeNodeObjectBase_type_5;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_7;

void BSFixedString_ctor_char(NodeName* name, const char* text);
int atexit_atonexit(void (*cleanup)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_4();

NodeName* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_7 & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_7 |= 1;
        NodeName* name = &CombatBehaviorTreeNodeObjectBase_type_5;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_4);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_5;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_GetType

// @f4 0x140875e40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_14;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_14 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_14 = CombatBehaviorTreeNodeObjectBase_local_static_guard_14 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_5);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_GetType

// @f4 0x140875ea0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_4;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_6();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_4 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_4 = CombatBehaviorTreeNodeObjectBase_local_static_guard_4 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_6);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_GetType

// @f4 0x140875f00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_21;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_7();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_21 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_21 = CombatBehaviorTreeNodeObjectBase_local_static_guard_21 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_7);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_GetType

// @f4 0x140875f60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetType {
class BSFixedString {
public:
    BSFixedString(const char* string) throw();

    const char* data;
};

int atexit_atonexit(void (*handler)()) throw();
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_8();

extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_7;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_9;

// Returns the shared "CombatBehaviorTreeNodeObject" fixed string, creating it and registering its exit-time destructor on first use.
BSFixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_9 & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_9 |= 1;
        new (&CombatBehaviorTreeNodeObjectBase_type_7) BSFixedString("CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_8);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_7;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorChargePast_GetType

// @f4 0x140875fc0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_20;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_9();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_20 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_20 = CombatBehaviorTreeNodeObjectBase_local_static_guard_20 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_9);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_GetType

// @f4 0x140876020
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_19;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_15[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_10();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_19 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_19 = CombatBehaviorTreeNodeObjectBase_local_static_guard_19 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_15, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_10);
    }
    return CombatBehaviorTreeNodeObjectBase_type_15;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_GetType

// @f4 0x140876080
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_6;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_4[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_11();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_6 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_6 = CombatBehaviorTreeNodeObjectBase_local_static_guard_6 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_4, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_11);
    }
    return CombatBehaviorTreeNodeObjectBase_type_4;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFlipDynamicObject_GetType

// @f4 0x1408760e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetType {
struct FixedString
{
    const char* text;
};

extern FixedString CombatBehaviorTreeNodeObjectBase_type_11;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_13;
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_12();

void BSFixedString_ctor_char(FixedString* name, const char* text);
int atexit_atonexit(void (*cleanup)());

FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_13 & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_13 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_11, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_12);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_11;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_GetType

// @f4 0x140876140
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_16;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_13();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_16 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_16 = CombatBehaviorTreeNodeObjectBase_local_static_guard_16 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_13);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_GetType

// @f4 0x1408761a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_14();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard = CombatBehaviorTreeNodeObjectBase_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_14);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_GetType

// @f4 0x140876200
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_17;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_13[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_15();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_17 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_17 = CombatBehaviorTreeNodeObjectBase_local_static_guard_17 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_13, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_15);
    }
    return CombatBehaviorTreeNodeObjectBase_type_13;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_GetType

// @f4 0x140876260
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_3;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_16();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_3 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_3 = CombatBehaviorTreeNodeObjectBase_local_static_guard_3 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_2, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_16);
    }
    return CombatBehaviorTreeNodeObjectBase_type_2;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_GetType

// @f4 0x1408762c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_GetType {
struct Obj { uint8_t unknown0[8]; };
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_5;
extern Obj CombatBehaviorTreeNodeObjectBase_type_3;
extern void* atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_17;
void BSFixedString_ctor_char(Obj* obj, const char* name);
void atexit_atonexit(void* reg);
// Returns the singleton, constructing it on first use.
Obj* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_5 & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_5 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_3, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(&atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_17);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_3;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSetBlackboardFlag_GetType

// @f4 0x140876320
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_11;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_9[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_18();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_11 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_11 = CombatBehaviorTreeNodeObjectBase_local_static_guard_11 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_9, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_18);
    }
    return CombatBehaviorTreeNodeObjectBase_type_9;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSideswipe_GetType

// @f4 0x140876380
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_10;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_8[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_19();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_10 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_10 = CombatBehaviorTreeNodeObjectBase_local_static_guard_10 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_8, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_19);
    }
    return CombatBehaviorTreeNodeObjectBase_type_8;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_GetType

// @f4 0x1408763e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_15;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_12[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_20();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_15 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_15 = CombatBehaviorTreeNodeObjectBase_local_static_guard_15 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_12, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_20);
    }
    return CombatBehaviorTreeNodeObjectBase_type_12;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_GetType

// @f4 0x140876440
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_8;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_6[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_21();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_8 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_8 = CombatBehaviorTreeNodeObjectBase_local_static_guard_8 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_6, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorChargingMovement_21);
    }
    return CombatBehaviorTreeNodeObjectBase_type_6;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWithdraw_GetType

// @f4 0x1408764a0
namespace ns_CombatBehaviorTreeValueNode_unsigned_int_GetType {
void CombatBehaviorTreeValueNode_unsigned_int_GetClassType();

void CombatBehaviorTreeValueNode_unsigned_int_GetType(void)
{
    CombatBehaviorTreeValueNode_unsigned_int_GetClassType();
    return;
}
}   // namespace ns_CombatBehaviorTreeValueNode_unsigned_int_GetType

// @f4 0x1408764b0
namespace ns_CombatBehaviorTreeValueNode_float_GetType {
void CombatBehaviorTreeValueNode_float_GetClassType();

void CombatBehaviorTreeValueNode_float_GetType(void)
{
    CombatBehaviorTreeValueNode_float_GetClassType();
    return;
}
}   // namespace ns_CombatBehaviorTreeValueNode_float_GetType

// @f4 0x1408764c0
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorChargingMovement {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement();

void CombatPathingRequestGeneric_GetType_CombatBehaviorChargingMovement(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorChargingMovement

// @f4 0x1408764d0
namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorChargingMovement_2 {
void CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();

void CombatPathingRequestGeneric_GetType_CombatBehaviorChargingMovement_2(void)
{
    CombatPathingRequestGeneric_GetClassType_CombatBehaviorChargingMovement_2();
    return;
}
}   // namespace ns_CombatPathingRequestGeneric_GetType_CombatBehaviorChargingMovement_2

// @f4 0x1408764e0
namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetType {
extern int CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard;
extern unsigned char CombatBehaviorTreeCreateContextNodeBase_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type();

void* CombatBehaviorTreeCreateContextNodeBase_GetType()
{
    if ((CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard & 1) == 0)
    {
        CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard = CombatBehaviorTreeCreateContextNodeBase_GetClassType_local_static_guard | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeCreateContextNodeBase_GetClassType_type, "CombatBehaviorTreeCreateContextNode");
        atexit_atonexit(atexit_CombatBehaviorTreeCreateContextNodeBase_GetClassType_type);
    }
    return CombatBehaviorTreeCreateContextNodeBase_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNodeBase_GetType

// @f4 0x140876540
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_int_GetValue {
// src: reasoned name. An object with a uint32_t field at +0x30.
struct FieldHolder_u32_30 {
    char unk00[0x30];
    uint32_t field;  // 30
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatBehaviorTreeValueNodeT_unsigned_int_int_GetValue(const FieldHolder_u32_30* holder)
{
    return holder->field;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_int_GetValue

// @f4 0x140876550
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement {
// addr: 0x140876550
// src: reasoned name

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct TargetBaseA
{
    uint64_t unk00;
};

struct TargetBaseB
{
    uint64_t unk00;
};

struct Target : TargetBaseA, TargetBaseB
{
    bool Evaluate(bool flag);
};

typedef bool (Target::*Evaluator)(bool flag);

struct ValueNode
{
    char pad00[0x30];
    Evaluator evaluator;
    bool flag;
};

uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement(const ValueNode* node)
{
    return (((Target*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*node->evaluator)(node->flag);
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement

// @f4 0x1408765c0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_2 {
// addr: 0x1408765c0
// src: reasoned; PC_PDB_2019 0x1408765c0 (CombatBehaviorTreeValueNodeT::GetValue)

struct ValueEntry
{
    void* unk00;
    uint32_t offset;
    uint32_t unk0C;
};

struct ValueArray
{
    uint64_t base;
    uint64_t unk08;
    uint32_t flags;
    uint32_t unk14;
    union
    {
        ValueEntry* heapEntries;
        ValueEntry localEntries[1];
    };

    ValueEntry* GetEntries() // inlined accessor
    {
        return (flags & 0x80000000) ? localEntries : heapEntries;
    }
};

struct ValueHandle
{
    ValueArray* values;
    uint32_t index;
};

struct ThreadContext
{
    char pad000[0x128];
    ValueHandle handle;
};

extern __declspec(thread) ThreadContext* CombatBehaviorController_pCurrentThread;

inline void* GetValuePointer(ValueArray* const& values, const uint32_t& index) // inlined accessor
{
    return (void*)(values->GetEntries()[index].offset + values->base);
}

struct ContextBaseA
{
    uint64_t unk00;
};

struct ContextBaseB
{
    uint64_t unk00;
};

struct CombatBehaviorContextChargingMovement : ContextBaseA, ContextBaseB
{
    bool Test() const;
};

typedef bool (CombatBehaviorContextChargingMovement::*MemberFunc)() const;

struct ValueNode
{
    char pad00[0x30];
    MemberFunc func;
};

uint32_t CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_2(const ValueNode* node)
{
    return (((CombatBehaviorContextChargingMovement*)GetValuePointer(CombatBehaviorController_pCurrentThread->handle.values, CombatBehaviorController_pCurrentThread->handle.index))->*node->func)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_2

// @f4 0x140876620
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_3 {
struct CombatBehaviorTreeNode;
struct CombatBehaviorStack {
    unsigned char* pBuffer;
    unsigned int uiBufferSize, uiSize;
};
struct BehaviorFrame {
    const CombatBehaviorTreeNode* node;
    unsigned int offset;
};
struct BehaviorFrames {
    unsigned int capacity;
    union { BehaviorFrame* heap; BehaviorFrame local[16]; } storage;
    unsigned int size;
    const BehaviorFrame* data() const {
        return (capacity & 0x80000000) ? storage.local : storage.heap;
    }
};
class CombatBehaviorThread {
public:
    struct ObjectPtr {
        CombatBehaviorThread* pThread;
        unsigned int uiStackIndex;
    };
    static CombatBehaviorThread* Current();
    CombatBehaviorStack Stack;
    BehaviorFrames StackFrameArray;
    unsigned int uiStackPosition;
    ObjectPtr ContextPtr;
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextCloseMovement {};
class CombatBehaviorContextChargingMovement : public CombatBehaviorContextCloseMovement {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class T> operator T() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
template<class Context, class FunctionType> template<class T> inline CombatBehaviorMemberFunc<Context,FunctionType>::operator T() const {
    return (CurrentBehaviorContext<Context>()->*Function)();
}
struct CombatBehaviorTreeNode {
public:
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class T, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual T GetValue() const;
};
// src: PC_PDB_2019 0x140876620
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextChargingMovement, bool (CombatBehaviorContextCloseMovement::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextChargingMovement>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_3

// @f4 0x140876680
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_4 {
class StepTarget;

// src: reasoned name. A step: what it is run on at +0x30 (a function) and the source of its argument at +0x38.
struct DeferredCall {
    char unk00[0x30];
    void (*run)(StepTarget* target);  // 30
    char source[8];                   // 38
};

StepTarget* CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(void* source);  // resolves the argument

// src: reasoned name (one instance of a template). Resolves the argument and runs the call on it.
void CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_3(DeferredCall* call)
{
    call->run(CombatBehaviorTree_CombatBehaviorAttacker_operator_cast_Actor(call->source));
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorChargingMovement_4

// @f4 0x1408767a0
namespace ns_BSTArray_InitialReserve_CombatBehaviorChargingMovement {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0xc bytes through a temporary scrap-allocator functor.
void BSTArray_InitialReserve_CombatBehaviorChargingMovement(ScrapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), count, 0xc);
}
}   // namespace ns_BSTArray_InitialReserve_CombatBehaviorChargingMovement

// @f4 0x1408767e0
namespace ns_BSTArray_InitialReserve_CombatBehaviorChargingMovement_2 {
// A BSTArray on a scrap heap, seen as its allocator and base parts.
struct ScrapArrayParts {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count,
                   uint32_t itemSize);  // reserves room for count items

// src: reasoned name (BSScrapArray<T>::reserve, one instance of the template). Makes room for count items of
// 0x40 bytes through a temporary scrap-allocator functor.
void BSTArray_InitialReserve_CombatBehaviorChargingMovement_2(ScrapArrayParts* array, uint32_t count)
{
    BSTArrayBase_InitialReserve(&array->base, BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&array->allocator), count, 0x40);
}
}   // namespace ns_BSTArray_InitialReserve_CombatBehaviorChargingMovement_2

// @f4 0x140876880
namespace ns_BSTArray_Insert_u_int_BSTTuple_float_BSTTuple_u_int_bool {
// addr: 0x140876880
// src: PC_PDB_2019 0x140876880
// src: reasoned layouts from the disassembly
// BSTArray<BSTTuple<float,BSTTuple<unsigned int,bool> >,BSScrapArrayAllocator>::Insert

extern unsigned char BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];

struct AllocatorFunctor {
    void* vtbl;
    void* allocator;
};

bool BSTArrayBase_InsertUninitialized(void* base, AllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t position, uint32_t itemSize);

struct InnerTuple {
    InnerTuple(const InnerTuple& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    uint32_t first;
    bool second;
};

struct OuterTuple {
    OuterTuple(const OuterTuple& rhs) : first(rhs.first), second(rhs.second)  // memberwise
    {
    }
    float first;
    InnerTuple second;
};

struct ScrapTupleArray {
    void* heap;
    OuterTuple* data;
    uint32_t capacity;
    uint32_t pad;
    uint32_t size;
};

bool BSTArray_Insert_u_int_BSTTuple_float_BSTTuple_u_int_bool(ScrapTupleArray* self, uint32_t aiIndex, const OuterTuple& aValue) {
    AllocatorFunctor functor;
    functor.vtbl = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
    functor.allocator = self;
    OuterTuple* p = self->data;
    bool result = BSTArrayBase_InsertUninitialized(&self->size, functor, p, self->capacity, aiIndex, sizeof(OuterTuple));
    if (result) {
        p = &self->data[aiIndex];
        new (p) OuterTuple(aValue);
    }
    return result;
}
}   // namespace ns_BSTArray_Insert_u_int_BSTTuple_float_BSTTuple_u_int_bool

// @f4 0x140876910
namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert {
struct ScrapEntry {
    uint64_t key;
    uint16_t flags;
    uint8_t unk0a;
    uint8_t unk0b;
    uint32_t unk0c;
    uint32_t value;
    uint32_t unk14;
};

struct ScrapEntryArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

typedef BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> ScrapEntryAllocatorFunctor;

bool BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, void* items,
                   uint32_t capacity, uint32_t index, uint32_t itemSize);

bool BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert(ScrapEntryArray* array, uint32_t index, const ScrapEntry* entry)
{
    ScrapEntryAllocatorFunctor allocator(&array->allocator);
    bool added = BSTArrayBase_InsertUninitialized(&array->base, allocator, array->allocator.data, array->allocator.capacity, index, sizeof(ScrapEntry));
    if (added)
    {
        ScrapEntry* slot = (ScrapEntry*)array->allocator.data + index;
        if (slot)
        {
            slot->key = entry->key;
            slot->flags = entry->flags;
            slot->value = entry->value;
        }
    }
    return added;
}
}   // namespace ns_BSTArray_BSFastNavmeshEdgeHandle_BSTArrayHeapAllocator_Insert

// @f4 0x1408769a0
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint8_t padc[0x4];
    unsigned char m10; // +0x10
};

struct Object2
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    unsigned short m24; // +0x24
    unsigned char m26; // +0x26
    unsigned char m27; // +0x27
};

struct Object3
{
    void* m0; // +0x0
    unsigned short m8; // +0x8
    uint8_t pada[0x6];
    int m10; // +0x10
    int m14; // +0x14
    int m18; // +0x18
    uint8_t pad1c[0x4];
    int m20; // +0x20
    unsigned short m24; // +0x24
    unsigned char m26; // +0x26
    unsigned char m27; // +0x27
};

struct StackObj30
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
unsigned char BSTArrayBase_InsertUninitialized(void*, void*, void*, int, int, int);

int BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert(Object* apArg1, int apArg2, Object2* apArg3)
{
    StackObj30 tmp;
    int value = apArg1->m8;
    void* value2 = apArg1->m0;
    tmp.m8 = apArg1;
    tmp.m0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    unsigned char result = BSTArrayBase_InsertUninitialized(&apArg1->m10, &tmp, value2, value, apArg2, 0x28);
    if (result != 0 && ((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8) != 0)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + (((unsigned __int64)(unsigned int)apArg2) * 5) * 8);
        sub->m0 = apArg3->m0;
        sub->m8 = apArg3->m8;
        sub->m10 = apArg3->m10;
        sub->m14 = apArg3->m14;
        sub->m18 = apArg3->m18;
        sub->m20 = apArg3->m20;
        sub->m24 = apArg3->m24;
        sub->m26 = apArg3->m26;
        sub->m27 = apArg3->m27;
    }
    return result;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_Insert

// @f4 0x140876a60
namespace ns_BSTArray_InsertUninitialized_CombatBehaviorChargingMovement {
// A BSTArray on the scrap heap (allocator first, then the count).
struct ScrapArrayForResize : public BSScrapArrayAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSScrapArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0xc-byte items, passing the current block and capacity with a scrap-allocator functor.
void BSTArray_InsertUninitialized_CombatBehaviorChargingMovement(ScrapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0xc);
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatBehaviorChargingMovement

// @f4 0x140876aa0
namespace ns_BSTArray_InsertUninitialized_CombatBehaviorChargingMovement_2 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x18-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_CombatBehaviorChargingMovement_2(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x18);
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatBehaviorChargingMovement_2

// @f4 0x140876ae0
namespace ns_BSTArray_InsertUninitialized_CombatBehaviorChargingMovement_3 {
// A BSTArray on the engine heap (allocator first, then the count).
struct HeapArrayForResize : public BSTArrayHeapAllocator, public BSTArrayBase {
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& allocator, void* data,
                   uint32_t capacity, uint32_t count, uint32_t itemSize);  // sets the item count, growing the block

// src: reasoned name (BSTArray<T>::resize, one instance of the template). Sets the count to the given number of
// 0x28-byte items, passing the current block and capacity with a heap-allocator functor.
void BSTArray_InsertUninitialized_CombatBehaviorChargingMovement_3(HeapArrayForResize* array, uint32_t count)
{
    uint32_t capacity = array->capacity;
    void* data = array->data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    BSTArrayBase_InsertUninitialized(&static_cast<BSTArrayBase&>(*array), allocator, data, capacity, count, 0x28);
}
}   // namespace ns_BSTArray_InsertUninitialized_CombatBehaviorChargingMovement_3

// @f4 0x140876b20
namespace ns_CombatPathingGoalPolicyCharge_IsGoal {
// src: PC_PDB_2019 0x140876b20
// Game/AI/Combat/CombatBehaviorChargingMovement.cpp
// Charge policy goal test: ask the LOS map, or the base policy, whether the
// search node is the goal, then record the goal's charge state.

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE = 0,
        RESULT_DONE = 1
    };
};

class BSFastNavmeshTriLocation
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation
{
public:
    float fDistance;             // +0x20
    unsigned short usUserData;   // +0x24
    unsigned char ucGoalIndex;   // +0x26
    unsigned char ucFlags;       // +0x27
};

// Object reached through the policy's first pointer member.
class CombatPathingGoal
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned int uiFlags;        // +0x48
};

class CombatPathingSearch
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned long long unk58;    // +0x58
    unsigned long long unk60;    // +0x60
    unsigned long long unk68;    // +0x68
    unsigned long long unk70;    // +0x70
    unsigned long long unk78;    // +0x78
    unsigned long long unk80;    // +0x80
    unsigned long long unk88;    // +0x88
    unsigned long long unk90;    // +0x90
    unsigned long long unk98;    // +0x98
    unsigned long long unkA0;    // +0xA0
    unsigned long long unkA8;    // +0xA8
    unsigned long long unkB0;    // +0xB0
    unsigned long long unkB8;    // +0xB8
    unsigned long long unkC0;    // +0xC0
    unsigned long long unkC8;    // +0xC8
    unsigned long long unkD0;    // +0xD0
    unsigned long long unkD8;    // +0xD8
    unsigned long long unkE0;    // +0xE0
    unsigned long long unkE8;    // +0xE8
    unsigned long long unkF0;    // +0xF0
    unsigned long long unkF8;    // +0xF8
    unsigned long long unk100;   // +0x100
    unsigned long long unk108;   // +0x108
    unsigned long long unk110;   // +0x110
    CombatPathingGoal* spGoal;   // +0x118
};

// The policy's pointer at +0x28; its +0x68 is compared with 3.
class CombatPathingLOSMap
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned long long unk58;    // +0x58
    unsigned long long unk60;    // +0x60
    unsigned int uiState;        // +0x68
};

class CombatChargingSearchData
{
public:
    unsigned long long unk00;    // +0x00
    unsigned long long unk08;    // +0x08
    unsigned long long unk10;    // +0x10
    unsigned long long unk18;    // +0x18
    unsigned long long unk20;    // +0x20
    unsigned long long unk28;    // +0x28
    unsigned long long unk30;    // +0x30
    unsigned long long unk38;    // +0x38
    unsigned long long unk40;    // +0x40
    unsigned long long unk48;    // +0x48
    unsigned long long unk50;    // +0x50
    unsigned int uiChargeState;  // +0x58
};

class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicy
{
public:
    bool IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatPathingSearch* spSearch;        // +0x00
    unsigned long long unk08;             // +0x08
    unsigned long long unk10;             // +0x10
    unsigned long long unk18;             // +0x18
    unsigned long long unk20;             // +0x20
    CombatPathingLOSMap* spLOSMap;        // +0x28
};

class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    RESULT IsGoal(CombatNavmeshSearchNode const& arNode);

    CombatChargingSearchData* spSearchData;  // +0x30
};

CombatPathingGoalPolicy::RESULT CombatPathingGoalPolicyCharge::IsGoal(
    CombatNavmeshSearchNode const& arNode)
{
    RESULT eResult = RESULT_NONE;
    if (spLOSMap)
    {
        if (spLOSMap->uiState == 3)
        {
            eResult = RESULT_DONE;
        }
    }
    else
    {
        eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode)
                      ? RESULT_DONE
                      : RESULT_NONE;
    }

    if (eResult == RESULT_DONE)
    {
        spSearchData->uiChargeState = spSearch->spGoal->uiFlags & 0xF;
    }
    return eResult;
}
}   // namespace ns_CombatPathingGoalPolicyCharge_IsGoal

// @f4 0x140876c10
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement

// @f4 0x140876cd0
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement_2 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// Stand-in types: only the members this function touches.
struct BSFastNavmeshEdgeHandle;

class CombatNavmeshSearchNode
{
public:
    char pad0[0x40];
    unsigned int uiFlags;   // 40
};

template <class NODE, class EDGE>
class AStarNode
{
public:
    float fCost;
    float fHeuristic;
    NODE NodeData;
};

template <class NODE, class EDGE>
class AStarQueue
{
public:
    void AddNode(AStarNode<NODE, EDGE>* apNode);
};

template <class NODE, class EDGE, int N>
class AStarSearch
{
public:
    virtual ~AStarSearch();
    void BuildPathStart();

    char pad8[0x60];
    AStarQueue<NODE, EDGE> OpenQueue;            // 68
    char pad69[0xaf];
    AStarNode<NODE, EDGE>* pCurrentNode;         // 118
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>
{
protected:
    AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* AddWaypoint(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);

public:
    char pad120[0xa0];
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pGoalNode;   // 1C0
    char pad1c8[0x8];
};

class CombatPathingGoalPolicy
{
public:
    enum RESULT
    {
        RESULT_NONE,
        RESULT_GOAL,
        RESULT_PARTIAL_GOAL,
        RESULT_UPDATE_HEURISTIC,
        RESULT_CONTINUE,
        RESULT_WAYPOINT
    };
};

class CombatPathingGoalPolicyFindTargetLocation
{
public:
    bool IsGoal(const CombatNavmeshSearchNode& arNode);

    CombatNavmeshSearch* pSearch;   // 00
    char pad8[0x20];
};

class CombatFlankTarget
{
public:
    char pad0[0x68];
    int iState;   // 68
};

class CombatFlankData
{
public:
    char pad0[0x58];
    unsigned int uiFlankSide;   // 58
};

class CombatPathingGoalPolicyFlank : public CombatPathingGoalPolicyFindTargetLocation
{
public:
    CombatPathingGoalPolicy::RESULT IsGoal(const CombatNavmeshSearchNode& arNode)
    {
        CombatPathingGoalPolicy::RESULT eResult = CombatPathingGoalPolicy::RESULT_NONE;
        if (pFlankTarget)
        {
            if (pFlankTarget->iState == 3)
                eResult = CombatPathingGoalPolicy::RESULT_GOAL;
        }
        else
        {
            eResult = CombatPathingGoalPolicyFindTargetLocation::IsGoal(arNode) ? CombatPathingGoalPolicy::RESULT_GOAL : CombatPathingGoalPolicy::RESULT_NONE;
        }
        if (eResult == CombatPathingGoalPolicy::RESULT_GOAL)
            pFlankData->uiFlankSide = pSearch->pCurrentNode->NodeData.uiFlags & 0xf;
        return eResult;
    }

    CombatFlankTarget* pFlankTarget;   // 28
    CombatFlankData* pFlankData;       // 30
};

class CombatPathingSearchPolicyFlank
{
};

template <class GOAL, class SEARCH>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GOAL, public SEARCH
{
protected:
    virtual bool IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode);
};

// src: PC_PDB_2019 (CombatNavmeshSearchT<GOAL,SEARCH>::IsGoalNode, virtual slot 2; twin of 0x1411b3ee0)
template <>
bool CombatNavmeshSearchT<CombatPathingGoalPolicyFlank, CombatPathingSearchPolicyFlank>::IsGoalNode(const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* apNode)
{
    CombatPathingGoalPolicy::RESULT eResult = IsGoal(apNode->NodeData);
    if (eResult == CombatPathingGoalPolicy::RESULT_WAYPOINT)
    {
        AddWaypoint(apNode);
        BuildPathStart();
    }
    else if (eResult == CombatPathingGoalPolicy::RESULT_PARTIAL_GOAL)
    {
        pGoalNode = apNode;
    }
    return eResult == CombatPathingGoalPolicy::RESULT_GOAL;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement_2

// @f4 0x140876d90
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement_3 {
struct SearchPayload
{
    uint8_t unk00[8];
};

struct SearchNode
{
    uint64_t unk00;
    SearchPayload unk08;
};

struct SearchState
{
    uint8_t unk00[8];
};

struct NavSearch
{
    uint8_t pad[0x1c0];
    SearchNode* unk1C0;
    uint8_t pad2[8];
    SearchState unk1D0;
};

uint8_t CombatPathingGoalPolicyWithdraw_IsGoal(SearchState* state, SearchPayload* payload);
void CombatNavmeshSearch_AddWaypoint(NavSearch* self, SearchNode* node);
void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(NavSearch* self);

bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement(NavSearch* self, SearchNode* node)
{
    uint32_t result = CombatPathingGoalPolicyWithdraw_IsGoal(&self->unk1D0, &node->unk08);
    if (result == 5) {
        CombatNavmeshSearch_AddWaypoint(self, node);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (result == 2) {
        self->unk1C0 = node;
    }
    return result == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement_3

// @f4 0x140876e00
namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement_4 {
// src: RTTI
struct CombatNavmeshSearchT {
    char pad[0x1c0];
    void* field_1c0;
    char pad3[8];
    char field_1d0;
};

// src: reasoned from owner class and call site
struct PathRequest {
    char pad[8];
    char field_8;
};

unsigned char CombatPathingGoalPolicyWithdraw_IsGoal(void* a, void* b);
void CombatNavmeshSearch_AddWaypoint(void* a, void* b);
void AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(void* a);

bool CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement_2(CombatNavmeshSearchT* self, PathRequest* p)
{
    int status = CombatPathingGoalPolicyWithdraw_IsGoal(&self->field_1d0, &p->field_8);
    if (status == 5) {
        CombatNavmeshSearch_AddWaypoint(self, p);
        AStarSearch_BuildPathStart_CombatBehaviorChargingMovement(self);
    } else if (status == 2) {
        self->field_1c0 = p;
    }
    return status == 1;
}
}   // namespace ns_CombatNavmeshSearchT_IsGoalNode_CombatBehaviorChargingMovement_4

// @f4 0x140876e70
namespace ns_BSSpinLock_IsLockedByUs {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

// src: reasoned name. Whether the recorded thread id is the calling thread's.
bool BSSpinLock_IsLockedByUs(const uint32_t* threadId)
{
    return *threadId == GetCurrentThreadId();
}
}   // namespace ns_BSSpinLock_IsLockedByUs

// @f4 0x140876ea0
namespace ns_CombatState_IsTargetUnreachable {
float CombatState_GetUnreachableTargetDistance(void* object);  // a measure of the object

// src: reasoned name (one instance of a test template). Whether the measure is above zero.
bool CombatState_IsTargetUnreachable(void* object)
{
    return CombatState_GetUnreachableTargetDistance(object) > 0.0f;
}
}   // namespace ns_CombatState_IsTargetUnreachable

// @f4 0x140876ed0
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_LoadGame {
struct Object;
struct Type;

struct Member10_Object
{
	char data[0x4];
};

struct Member14_Object
{
	char data[0x4];
};

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x8];
	unsigned __int64 u8;
	Member10_Object k10;
	Member14_Object k14;
	Member18_Object k18;
};

struct Type
{
	char pad00[0x138];
	unsigned __int64 u138;
	char pad140[0x18];
	unsigned __int64 u158;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern __declspec(thread) Type* CombatBehaviorController_pCurrentThread;
extern MemoryManager MemoryManager_Instance_cbuffer;
void BGSLoadGameBuffer_LoadDataEndian(unsigned __int64, void*, unsigned int, unsigned int);
void AITimer_LoadGame(void*, unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
unsigned __int64 CombatBehaviorThread_ctor(unsigned __int64, unsigned __int64, Type*);
void CombatBehaviorThread_Descend_CombatBehaviorTreeNode(unsigned __int64, unsigned __int64);
void CombatBehaviorThread_Load(unsigned __int64, unsigned __int64);

void CombatBehaviorDynamicSelector_ConditionalChildSelector_LoadGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k10, 4, 4);
	BGSLoadGameBuffer_LoadDataEndian(auiArg1, &apThis->k14, 4, 4);
	AITimer_LoadGame(&apThis->k18, auiArg1);
	Type* v0 = CombatBehaviorController_pCurrentThread;
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	unsigned __int64 r4 = (unsigned __int64)MemoryManager_Instance_cbuffer.Allocate(0x198, 0, false);
	unsigned __int64 v1;
	v1 = r4;
	if (r4)
	{
	unsigned __int64 r5 = CombatBehaviorThread_ctor(r4, v0->u158, v0);
	v1 = r5;
	}
	apThis->u8 = v1;
	CombatBehaviorThread_Descend_CombatBehaviorTreeNode(v1, v0->u138);
	CombatBehaviorThread_Load(auiArg1, apThis->u8);
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_LoadGame

// @f4 0x140877090
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement {
extern "C" void CombatBehaviorStack_CheckBuffer(void* buffer, uint32_t capacity);
extern "C" void RandomChanceChildSelector_LoadGame(void* source, void* out);

// A block buffer with a bump allocator and a block-relative pointer.  src: reasoned name
struct BlockBuffer
{
    uint8_t* m_pBase;        // 0x000
    uint32_t m_uCapacity;    // 0x008
    uint32_t m_uOffset;      // 0x00c
    uint8_t m_auGap10[0x110];
    uint32_t m_uField120;    // 0x120
};

// src: reasoned name — reserves the block header and copies the relative record.
void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement(void* unused, BlockBuffer* buffer, void* out)
{
    uint32_t offset = buffer->m_uOffset + 8;
    CombatBehaviorStack_CheckBuffer(buffer, offset);

    uint32_t previous = buffer->m_uOffset;
    buffer->m_uOffset = offset;

    uint8_t* record = buffer->m_pBase + previous;
    if (record)
        *(uint32_t*)(record + 4) = 0;

    RandomChanceChildSelector_LoadGame(buffer->m_pBase + buffer->m_uField120 + 4, out);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement

// @f4 0x140877180
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement_3 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void BGSLoadGameBuffer_LoadDataEndian(void* object, void* pointer, uint32_t count, uint32_t size);

struct Element
{
    uint32_t unknown000;
    uint32_t unknown004;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement_2(void* context, Object* object, void* destination)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown004 = 0xffffffff;
    }
    BGSLoadGameBuffer_LoadDataEndian(destination, object->base + object->unknown120 + 4, 4, 4);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement_3

// @f4 0x1408771f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame {
// Scratch record appended into the behavior-tree arena; 0x18 bytes per node.
struct AoeNodeState {
    uint64_t unk00;
    uint64_t unk08;
    float unk10;
    float unk14;
};

// Arena owner: byte arena at +0x00, write cursor at +0x0c, tail offset at +0x120.
struct AoeArena {
    char* arena;   // 0x00
    int unk08;     // 0x08
    uint32_t cursor;    // 0x0c
    int unk010;    // 0x010
    int unk014;    // 0x014
    int unk018;    // 0x018
    int unk01c;    // 0x01c
    int unk020;    // 0x020
    int unk024;    // 0x024
    int unk028;    // 0x028
    int unk02c;    // 0x02c
    int unk030;    // 0x030
    int unk034;    // 0x034
    int unk038;    // 0x038
    int unk03c;    // 0x03c
    int unk040;    // 0x040
    int unk044;    // 0x044
    int unk048;    // 0x048
    int unk04c;    // 0x04c
    int unk050;    // 0x050
    int unk054;    // 0x054
    int unk058;    // 0x058
    int unk05c;    // 0x05c
    int unk060;    // 0x060
    int unk064;    // 0x064
    int unk068;    // 0x068
    int unk06c;    // 0x06c
    int unk070;    // 0x070
    int unk074;    // 0x074
    int unk078;    // 0x078
    int unk07c;    // 0x07c
    int unk080;    // 0x080
    int unk084;    // 0x084
    int unk088;    // 0x088
    int unk08c;    // 0x08c
    int unk090;    // 0x090
    int unk094;    // 0x094
    int unk098;    // 0x098
    int unk09c;    // 0x09c
    int unk0a0;    // 0x0a0
    int unk0a4;    // 0x0a4
    int unk0a8;    // 0x0a8
    int unk0ac;    // 0x0ac
    int unk0b0;    // 0x0b0
    int unk0b4;    // 0x0b4
    int unk0b8;    // 0x0b8
    int unk0bc;    // 0x0bc
    int unk0c0;    // 0x0c0
    int unk0c4;    // 0x0c4
    int unk0c8;    // 0x0c8
    int unk0cc;    // 0x0cc
    int unk0d0;    // 0x0d0
    int unk0d4;    // 0x0d4
    int unk0d8;    // 0x0d8
    int unk0dc;    // 0x0dc
    int unk0e0;    // 0x0e0
    int unk0e4;    // 0x0e4
    int unk0e8;    // 0x0e8
    int unk0ec;    // 0x0ec
    int unk0f0;    // 0x0f0
    int unk0f4;    // 0x0f4
    int unk0f8;    // 0x0f8
    int unk0fc;    // 0x0fc
    int unk100;    // 0x100
    int unk104;    // 0x104
    int unk108;    // 0x108
    int unk10c;    // 0x10c
    int unk110;    // 0x110
    int unk114;    // 0x114
    int unk118;    // 0x118
    int unk11c;    // 0x11c
    uint32_t unk120;    // 0x120
};

void CombatBehaviorStack_CheckBuffer(AoeArena* arena, uint32_t count);
void CombatBehaviorAOEAttack_LoadGame(char* node, void* context);

// CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame: virtual slot 7, node base of CombatBehaviorAOEAttack.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame(void* self, AoeArena* arena, void* context) {
    uint32_t index = arena->cursor;
    uint32_t next = index + 0x18;
    CombatBehaviorStack_CheckBuffer(arena, next);
    uint32_t old = arena->cursor;
    arena->cursor = next;
    AoeNodeState* state = (AoeNodeState*)(arena->arena + old);
    if (state) {
        state->unk00 = 0;
        state->unk08 = 0;
        state->unk10 = -3.402823466e38f;
        state->unk14 = -3.402823466e38f;
    }
    CombatBehaviorAOEAttack_LoadGame(arena->arena + arena->unk120, context);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAOEAttack_LoadGame

// @f4 0x140877260
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame {
struct BehaviorStateBuffer {
    unsigned char* data;
    uint32_t capacity;
    uint32_t used;
    unsigned char behaviorOffsets[0x110];
    uint32_t advanceOffset;
};

struct AdvanceState {
    uint64_t target;
    uint64_t path;
    uint64_t startTime;
    uint64_t flags;

    AdvanceState() : target(0), path(0), startTime(0), flags(0) {}
};

void CombatBehaviorStack_CheckBuffer(BehaviorStateBuffer*, uint32_t);
void CombatBehaviorAdvance_LoadGame(unsigned char*, void*);

struct CombatBehaviorAdvanceNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame(BehaviorStateBuffer* buffer, void* context);
};

void CombatBehaviorAdvanceNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame(BehaviorStateBuffer* buffer, void* context)
{
    const uint32_t newSize = buffer->used + sizeof(AdvanceState);
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    const uint32_t offset = buffer->used;
    buffer->used = newSize;
    new (buffer->data + offset) AdvanceState();
    CombatBehaviorAdvance_LoadGame(buffer->data + buffer->advanceOffset, context);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAdvance_LoadGame

// @f4 0x1408772d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_LoadGame {
extern void CombatBehaviorAnimate_LoadGame(uint64_t, uint64_t);
extern void CombatBehaviorStack_CheckBuffer(uint64_t, uint32_t);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_LoadGame(uint64_t argument1,int64_t *argument2,uint64_t argument3)
{
  uint32_t value1;
  uint64_t *value2;
  int value3;

  value3 = *(int *)((int64_t)argument2 + 0xc) + 0x28;
  CombatBehaviorStack_CheckBuffer((uint64_t)(argument2), (uint32_t)(value3));
  value1 = *(uint32_t *)((int64_t)argument2 + 0xc);
  *(int *)((int64_t)argument2 + 0xc) = value3;
  value2 = (uint64_t *)((uint64_t)value1 + *argument2);
  if (value2 != (uint64_t *)0x0) {
    *(uint32_t *)(value2 + 2) = 0xff7fffff;
    *(uint32_t *)((int64_t)value2 + 0x14) = 0xff7fffff;
    *value2 = 0;
    value2[1] = 0;
    value2[3] = 0x19;
    *(uint8_t *)(value2 + 4) = 1;
  }
  CombatBehaviorAnimate_LoadGame((uint64_t)((uint64_t)*(uint32_t *)(argument2 + 0x24) + *argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAnimate_LoadGame

// @f4 0x140877350
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorBackoff_LoadGame(void* pointer, void* context);

struct Element
{
    uint64_t unknown000;
    uint32_t unknown008;
    uint32_t unknown00c;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 0x10;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
        element->unknown008 = 0xff7fffff;
        element->unknown00c = 0xff7fffff;
    }
    CombatBehaviorBackoff_LoadGame(object->base + object->unknown120, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorBackoff_LoadGame

// @f4 0x140877430
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame {
struct ReferenceObject;
struct SourceController;

struct ControllerState
{
    ReferenceObject* object;
    float minimum;
    float maximum;

    ControllerState() : object(0), minimum(-FLT_MAX), maximum(-FLT_MAX) {}
};

struct ControllerBuffer
{
    static const size_t ControllerOffsetField = 0x120;

    char* bytes;
    uint32_t capacity;
    uint32_t size;

    ControllerState* GetControllerState()
    {
        const char* storage = reinterpret_cast<const char*>(this);
        const uint32_t offset = *reinterpret_cast<const uint32_t*>(storage + ControllerOffsetField);
        return reinterpret_cast<ControllerState*>(bytes + offset);
    }
};

void CombatBehaviorStack_CheckBuffer(ControllerBuffer* buffer, uint32_t requiredCapacity);
void CombatBehaviorCircle_LoadGame(ControllerState* state, const SourceController* source);

struct ControllerFactory
{
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame(ControllerBuffer* buffer, const SourceController* source);
};

void ControllerFactory::CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame(ControllerBuffer* buffer, const SourceController* source)
{
    const uint32_t newSize = buffer->size + sizeof(ControllerState);
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    const uint32_t offset = buffer->size;
    buffer->size = newSize;
    new (buffer->bytes + offset) ControllerState;
    return CombatBehaviorCircle_LoadGame(buffer->GetControllerState(), source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCircle_LoadGame

// @f4 0x1408774a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorFallback {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorFallback()
    {
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
        value00 = 0;
        value10 = -3.402823466e+38f;
        value14 = -3.402823466e+38f;
    }

    uint64_t value00;
    float value08;
    float value0C;
    float value10;
    float value14;

    // CombatBehaviorFallback::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorFallback and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorFallback>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorFallback>();
    thread->GetObject<CombatBehaviorFallback>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFallback_LoadGame

// @f4 0x1408775a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_LoadGame {
struct CombatAction;

struct ActionBuffer
{
    char* data;
    uint32_t capacity;
    uint32_t usedSize;
};

void CombatBehaviorStack_CheckBuffer(ActionBuffer* buffer, uint32_t size);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_LoadGame(CombatAction*, ActionBuffer* buffer)
{
    const uint32_t newSize = buffer->usedSize + sizeof(uint32_t);
    CombatBehaviorStack_CheckBuffer(buffer, newSize);
    buffer->usedSize = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorForceFail_LoadGame

// @f4 0x1408775d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorIdle_ctor(void* element, float value);
void CombatBehaviorIdle_LoadGame(void* pointer, void* source);

extern float real_3e800000;

struct Element
{
    float unknown000;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        CombatBehaviorIdle_ctor(element, real_3e800000);
    }
    CombatBehaviorIdle_LoadGame(object->base + object->unknown120, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIdle_LoadGame

// @f4 0x140877630
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorRepeat {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorRepeat()
    {
        value00 = 3;
        value04 = 0x3A83126F;
        value08 = -3.402823466e+38f;
        value0C = -3.402823466e+38f;
    }

    uint32_t value00;
    uint32_t value04;
    float value08;
    float value0C;

    // CombatBehaviorRepeat::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorRepeat and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorRepeat>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorRepeat>();
    thread->GetObject<CombatBehaviorRepeat>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorRepeat_LoadGame

// @f4 0x1408776a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_LoadGame {
// src: PDB 1.10.155
struct CombatBehaviorStack
{
    unsigned char* pBuffer;    // 0x0
    unsigned char  pad8[4];    // 0x8
    unsigned int   uiSize;     // 0xc
};

// src: PDB 1.10.155
struct CombatBehaviorThread
{
    CombatBehaviorStack Stack;            // 0x0
    unsigned char       pad10[0x110];     // 0x10
    unsigned int        uiStackPosition;  // 0x120
};

struct BGSLoadFormBuffer;
struct CombatBehaviorAdvance;

// src: PDB 1.10.155 - CombatBehaviorStack::CheckBuffer
void CombatBehaviorStack_CheckBuffer(CombatBehaviorStack* apStack, unsigned int auiSize);
// src: PDB 1.10.155 - CombatBehaviorAdvance::LoadGame
void CombatBehaviorAdvance_LoadGame(CombatBehaviorAdvance* apAdvance, BGSLoadFormBuffer* apBuffer);

// LoadGame, CombatBehaviorTreeNodeObjectBase<CombatBehaviorReposition>  // src: PDB 1.10.155
struct CombatBehaviorTreeNodeObjectBase
{
    void LoadGame(CombatBehaviorThread* apThread, BGSLoadFormBuffer* apLoadGameBuffer);
};

void CombatBehaviorTreeNodeObjectBase::LoadGame(
    CombatBehaviorThread* apThread,
    BGSLoadFormBuffer* apLoadGameBuffer)
{
    unsigned int newSize = apThread->Stack.uiSize + 32;
    CombatBehaviorStack_CheckBuffer(&apThread->Stack, newSize);

    unsigned int oldSize = apThread->Stack.uiSize;
    apThread->Stack.uiSize = newSize;

    unsigned char* slot = &apThread->Stack.pBuffer[oldSize];
    if (slot != nullptr)
    {
        memset(slot, 0, 32);
    }

    CombatBehaviorAdvance_LoadGame(
        (CombatBehaviorAdvance*)&apThread->Stack.pBuffer[apThread->uiStackPosition],
        apLoadGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorReposition_LoadGame

// @f4 0x140877710
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_LoadGame {
inline void* operator new(size_t, void* where) throw() { return where; }
inline void operator delete(void*, void*) throw() {}

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    // CombatBehaviorStack::CheckBuffer  // src: modding community (Buffout 4 PDB)
    void CombatBehaviorStack_CheckBuffer(uint32_t newSize);

    // Pushes a new T (its size rounded up to 4 bytes).  src: reasoned
    template <class T>
    T* Allocate()
    {
        uint32_t newSize = size + ((sizeof(T) + 3) & ~3u);
        CombatBehaviorStack_CheckBuffer(newSize);
        uint32_t offset = size;
        size = newSize;
        return new (buffer + offset) T;
    }

    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// src: RTTI (class key)
class BGSLoadFormBuffer;

// class key unknown (no RTTI)
class CombatBehaviorSequence {
public:
    // src: reasoned (the values the game stores, in its order)
    CombatBehaviorSequence()
    {
        value00 = 0;
    }

    uint32_t value00;

    // CombatBehaviorSequence::LoadGame  // src: modding community (Buffout 4 PDB)
    void LoadGame(BGSLoadFormBuffer* buffer);
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer);
};

// Pushes a new CombatBehaviorSequence and loads its state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorSequence>::LoadGame(CombatBehaviorThread* thread, BGSLoadFormBuffer* buffer)
{
    thread->stack.Allocate<CombatBehaviorSequence>();
    thread->GetObject<CombatBehaviorSequence>()->LoadGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSequence_LoadGame

// @f4 0x140877770
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement_5 {
void CombatBehaviorStack_CheckBuffer(void* object, int value);

struct Object
{
    uint8_t unknown000[0xc];
    int unknown00c;
};

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement_3(void* context, Object* object)
{
    int nextValue = object->unknown00c + 4;
    CombatBehaviorStack_CheckBuffer(object, nextValue);
    object->unknown00c = nextValue;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorChargingMovement_5

// @f4 0x140877820
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_LoadGame {
// Stand-in for the sink member; its constructor is CombatBehaviorEventSink_ctor_CombatBehaviorChargingMovement_5.
class Sink_CombatBehaviorEventSink_ctor_CombatBehaviorChargingMovement_5
{
public:
    Sink_CombatBehaviorEventSink_ctor_CombatBehaviorChargingMovement_5() throw();
};

// src: RTTI (CombatBehaviorTreeNodeObjectBase<CombatBehaviorSprintAway>, virtual slot 7)
struct CombatBehaviorSprintAway_140877820
{
    CombatBehaviorSprintAway_140877820() throw() : first(0), second(0) {}

    char tag;                       // 0x00
    Sink_CombatBehaviorEventSink_ctor_CombatBehaviorChargingMovement_5 sink;        // 0x01
    void* first;                    // 0x08
    void* second;                   // 0x10
};

struct BehaviorStack
{
    char* data;                     // 0x000
    uint32_t pad08;
    uint32_t top;                   // 0x00C
    char pad010[0x120 - 0x10];
    uint32_t frame;                 // 0x120
};

void CombatBehaviorStack_CheckBuffer(BehaviorStack* stack, uint32_t size);
void CombatBehaviorSprintAway_LoadGame(void* frame, void* argument);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_LoadGame(void* node, BehaviorStack* stack, void* argument)
{
    uint32_t top = stack->top + sizeof(CombatBehaviorSprintAway_140877820);
    CombatBehaviorStack_CheckBuffer(stack, top);
    uint32_t offset = stack->top;
    stack->top = top;
    new (stack->data + offset) CombatBehaviorSprintAway_140877820;
    CombatBehaviorSprintAway_LoadGame(stack->data + stack->frame, argument);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSprintAway_LoadGame

// @f4 0x140877890
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_LoadGame {
void CombatBehaviorStack_CheckBuffer(void* object, int value);
void CombatBehaviorSurround_LoadGame(void* pointer, void* source);

struct Element
{
    uint64_t unknown000;
};

struct Object
{
    uint8_t* base;
    uint8_t unknown008[4];
    uint32_t unknown00c;
    uint8_t unknown010[0x110];
    uint32_t unknown120;
};

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_LoadGame(void* context, Object* object, void* source)
{
    uint32_t nextOffset = object->unknown00c + 8;
    CombatBehaviorStack_CheckBuffer(object, nextOffset);
    uint32_t currentOffset = object->unknown00c;
    object->unknown00c = nextOffset;
    Element* element = (Element*)(object->base + currentOffset);
    if (element != nullptr)
    {
        element->unknown000 = 0;
    }
    CombatBehaviorSurround_LoadGame(object->base + object->unknown120, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSurround_LoadGame

// @f4 0x140877ab0
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatChargingSearchData)
class CombatChargingSearchData : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class CombatNavmeshSearch;
class CombatPathingRequest;
class BSNavmesh;

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: a goal found by a target location search.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyCharge
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatChargingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatChargingSearchData> spSearchData;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyCharge
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

template <class Goal, class Search>
class CombatPathingRequestGeneric;

// A smart pointer to an intrusively counted object.  src: PC_PDB_2019 BSTSmartPointer
template <class T>
class Unknown_SmartPointer {
public:
    T* pObject;
};

// The path request wrapper of a pathing request type.  src: PC_PDB_2019 CombatPathRequest
template <class Request>
class CombatPathRequest {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Unknown_SmartPointer<CombatPathingRequest> spRequest;
};

// A path request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathRequestGeneric
template <class Goal, class Search>
class CombatPathRequestGeneric : public CombatPathRequest<CombatPathingRequestGeneric<Goal, Search> > {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    Goal GoalData;
    Search SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x140877ab0
template <>
void CombatPathRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathRequest<CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge> >::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement

// @f4 0x140877b20
namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2 {
uint64_t CombatPathRequest_LoadGame_CombatBehaviorChargingMovement_2();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(uint64_t arg1, uint64_t arg2)
{
    CombatPathRequest_LoadGame_CombatBehaviorChargingMovement_2();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x10, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x1c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x28, 4, 4);
    CombatPathingSearchPolicyStandard_LoadGame(arg1 + 0x30, arg2);
    return BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x48, 4, 4);
}
}   // namespace ns_CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2

// @f4 0x140877bb0
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub2;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement

// @f4 0x140877d20
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_2 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    int mode;
    uint32_t unkbc;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t sub1;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t unke8;
    uint64_t unkf0;
    uint64_t unkf8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_2

// @f4 0x140877e90
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_3 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub2;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t sub1;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_3

// @f4 0x140878000
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_4 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    int mode;
    uint32_t unk84;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t sub1;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t unkc8;
    uint64_t unkd0;
    uint64_t unkd8;
    uint64_t unke0;
    uint64_t sub2;
};

extern "C" {
void CombatSharedPathT_CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatSharedPathT_CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_4

// @f4 0x140878170
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_5 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub2;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t sub1;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_5

// @f4 0x1408782e0
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_6 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    int mode;
    uint32_t unk44;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t sub1;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
    uint64_t sub2;
};

extern "C" {
void CombatCoveredPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatCoveredPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_6

// @f4 0x140878450
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_7 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub2;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t sub1;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(void* sub, void* arg);
void CombatPathDestinationActor_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement(&sub1, arg);
    CombatPathDestinationActor_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_7

// @f4 0x1408785c0
namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_8 {
struct RefCounted {
    virtual void Delete(int flags);
    long refCount;
};

struct TempObj {
    struct Vtbl {
        void* pad[14];
        void (*fn70)(TempObj*, long**);
    };
    Vtbl* vtbl;
    uint64_t pad;
};

struct CombatPathT {
    virtual void fn00();
    virtual void fn08();
    virtual void fn10();
    virtual void fn18();
    virtual void LoadGame(void* arg); // src: RTTI CombatPathT slot 4
    virtual void fn28();
    virtual void fn30();
    virtual void fn38();
    virtual void fn40();
    virtual void fn48();
    virtual void fn50();
    virtual void fn58();
    virtual void fn60();
    virtual void fn68();
    virtual void fn70();
    virtual void fn78();
    virtual void fn80();
    virtual void fn88();
    virtual RefCounted* fn90();

    uint64_t unk08;
    uint32_t unk10;
    int mode;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t sub1;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t sub2;
};

extern "C" {
void CombatPath_LoadGame(CombatPathT* self, void* arg);
void CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(void* sub, void* arg);
void CombatPathDestinationLocation_LoadGame(void* sub, void* arg);
void PathingStreamLoadGame_ctor(TempObj* obj, void* arg);
void PathingStreamLoadGame_dtor(TempObj* obj);
void CombatPathManager_SetPath(void* mgr, CombatPathT* self, RefCounted** sp, long** ptr);
void CombatPathManager_QueueRequest(void* mgr, CombatPathT* self, RefCounted** sp);
void BSPathingSolution_dtor(long* ptr);
void MemoryManager_UpdateInitState(void* mm, uint32_t* state);
void MemoryManager_Deallocate(void* mm, void* ptr, bool aligned);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
}

void CombatPathT::LoadGame(void* arg) {
    CombatPath_LoadGame(this, arg);
    CombatPathRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2(&sub1, arg);
    CombatPathDestinationLocation_LoadGame(&sub2, arg);
    if (mode == 8) {
        TempObj obj;
        PathingStreamLoadGame_ctor(&obj, arg);
        long* ptr = 0;
        obj.vtbl->fn70(&obj, &ptr);
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_SetPath(BSTSingletonSDMBase_pinstanceS_112, this, &sp, &ptr);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
        long* p = ptr;
        if (p && _InterlockedDecrement(p) == 0) {
            BSPathingSolution_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, false);
        }
        PathingStreamLoadGame_dtor(&obj);
    } else if (mode == 7) {
        RefCounted* sp = fn90();
        if (sp) {
            _InterlockedIncrement(&sp->refCount);
        }
        CombatPathManager_QueueRequest(BSTSingletonSDMBase_pinstanceS_112, this, &sp);
        RefCounted* tmp = sp;
        if (tmp && _InterlockedDecrement(&tmp->refCount) == 0) {
            tmp->Delete(1);
        }
    }
}
}   // namespace ns_CombatPathT_LoadGame_CombatBehaviorChargingMovement_8

// @f4 0x140878730
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorChargingMovement {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer;
class BGSSaveGameBuffer;

// A reference-counted object.  src: RTTI (NiRefObject)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount));
        if (newRefCount == 0) {
            DeleteThis();
        }
    }

    uint32_t uiRefCount;
};

// A counted reference.  src: PC_PDB_2019 NiPointer
template <class T>
class NiPointer {
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (old != object) {
            if (object) {
                object->IncRefCount();
            }
            m_pObject = object;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* m_pObject;
};

// src: PC_PDB_2019 (CombatObject)
class CombatObject : public NiRefObject {
};

// src: PC_PDB_2019 (CombatObjectSaveLoadManager)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by their ids.  src: PC_PDB_2019 CombatObjectT
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT {
public:
    static Object* Load(LoadBuffer* apLoadGameBuffer);
};

// src: PC_PDB_2019 (CombatChargingSearchData)
class CombatChargingSearchData : public CombatObject {
};

// src: PC_PDB_2019 (CombatTargetLocationSearch)
class CombatTargetLocationSearch : public CombatObject {
};

class BSNavmesh;

// The reference manager of an intrusively counted smart pointer.  src: PC_PDB_2019 (BSTSmartPointer argument)
struct BSTSmartPointerIntrusiveRefCount {
};

// A smart pointer.  src: PC_PDB_2019 BSTSmartPointer
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return pObject; }
    T* get() const { return pObject; }

    T* pObject;
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// A 2D point.  src: PC_PDB_2019 NiPoint2
struct NiPoint2 {
    float x;
    float y;
};

class BSNavmeshInfo;
class BSPathingCell;
class BSPathingLockData;
class BSPathingAvoidNodeArray;
class IMovementParameters;

// A BSTArray on the heap allocator.  src: PC_PDB_2019 BSTArray layout
template <class T>
class Unknown_HeapArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// A place on the navmesh.  src: PC_PDB_2019 BSPathingLocation
class BSPathingLocation {
public:
    BSPathingLocation& operator=(const BSPathingLocation& arOther);

    NiPoint3 Location;
    const BSNavmeshInfo* pNavMesh;
    const Unknown_HeapArray<const BSNavmeshInfo*>* pNavMeshes;
    BSTSmartPointer<BSPathingCell> spCell;
    uint16_t usTriangle;
    uint8_t uiFlags;
    uint8_t uiClientData;
};

// Where a path starts.  src: PC_PDB_2019 BSPathingStart
struct BSPathingStart {
    BSPathingLocation Location;
    float Tangent;
};

// Where a path ends.  src: PC_PDB_2019 BSPathingGoal
struct BSPathingGoal {
    // Moves the goal; the client data of the old location stays.
    void SetLocation(const BSPathingLocation& arLocation)
    {
        uint8_t uiClientData = Location.uiClientData;
        Location = arLocation;
        Location.uiClientData = uiClientData;
    }

    NiPoint3 TargetPoint;
    float fTargetAngleTolerance;
    BSPathingLocation Location;
    float fZDelta;
    float fGoalRadius;
    float fNormalizedSpeedAtGoal;
};

// The area a search stays in.  src: PC_PDB_2019 BSPathingSearchAreaRestrictions
struct BSPathingSearchAreaRestrictions {
    NiPoint3 Center;
    float fRadius;
};

// The restrictions of a search.  src: PC_PDB_2019 BSPathingRestrictions
struct BSPathingRestrictions {
    BSPathingAvoidNodeArray* spAvoidNodeArray;
    BSPathingSearchAreaRestrictions AreaRestrictions;
};

// The parameters of a search.  src: PC_PDB_2019 BSPathingSearchParameters
struct BSPathingSearchParameters {
    float fPreferredCostFactor;
    float fTangentSmoothingFactor;
    uint16_t uiRetryCount;
    uint16_t uiFlags;
};

// The actor a path is for.  src: PC_PDB_2019 BSPathingActorAttributes
struct BSPathingActorAttributes {
    float fRadius;
    float fHeight;
    float fFloatHeight;
    BSTSmartPointer<BSPathingLockData> spLockData;
    uint32_t uiData;
    uint8_t ucTraversalFlags;
};

// A BSTSmallArray<unsigned int, 1>.  src: PC_PDB_2019 BSTSmallArray layout
struct Unknown_SmallArray {
    uint32_t capacityAndFlag;
    union {
        void* heap;
        uint32_t local;
    };
    BSTArrayBase base;
};

// The actors a path avoids.  src: PC_PDB_2019 MovementActorAvoidanceParameters
struct MovementActorAvoidanceParameters {
    Unknown_SmallArray Actors;
    uint32_t uiFlags;
};

// How a path meanders.  src: PC_PDB_2019 MeanderSettingsData
struct MeanderSettingsData {
    int32_t eType;
    NiPoint2 AmplitudeRange;
    NiPoint2 WavelengthRange;
};

// A request for a path.  src: PC_PDB_2019 BSPathingRequest, f4decomp_symbols.json (CopyTo)
class BSPathingRequest : public BSIntrusiveRefCounted {
public:
    virtual ~BSPathingRequest();
    virtual void CopyTo(BSPathingRequest* apOther) const;

    BSPathingStart Start;
    BSPathingGoal Goal;
    BSPathingRestrictions Restrictions;
    BSPathingSearchParameters SearchParameters;
    BSPathingActorAttributes ActorAttributes;
    MovementActorAvoidanceParameters ActorAvoidanceParameters;
    BSTSmartPointer<IMovementParameters> spDefaultParameters;
    MeanderSettingsData MeanderSettings;
    Unknown_HeapArray<BSPathingStart> OptionalStartArray;
    bool bShouldMotionCorrectStartIdle;
    bool bRequiresPathStartIdle;
    bool bDisablePathEndIdle;
};

class Actor;
class BSPathingSolution;
class CombatPathingSearchArea;
class CombatNavmeshSearch;

// A handle to an actor.  src: PC_PDB_2019 BSPointerHandle
template <class T>
class BSPointerHandle {
public:
    uint32_t uiHandle;
};

// A set of combat flags.  src: PC_PDB_2019 CombatFlagsT
template <class T>
class CombatFlagsT {
public:
    T Flags;
};

// A combat request for a path.  src: PC_PDB_2019 CombatPathingRequest
class CombatPathingRequest : public BSPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSPointerHandle<Actor> hActor;
    CombatFlagsT<int> Flags;
    float fTargetHeight;
    float fSearchRadius;
    float fSearchDistance;
    NiPointer<CombatPathingSearchArea> spSearchArea;
    BSTSmartPointer<BSPathingSolution> spUpdatingPath;
};

// A triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriHandle
struct BSFastNavmeshTriHandle {
    BSNavmesh* pNavMesh;
    uint16_t usTriangle;
};

// A point on a triangle of a navmesh.  src: PC_PDB_2019 BSFastNavmeshTriLocation
struct BSFastNavmeshTriLocation : public BSFastNavmeshTriHandle {
    NiPoint3 Location;
};

// The head of every pathing goal policy.  src: PC_PDB_2019 CombatPathingGoalPolicy
class CombatPathingGoalPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Goal policy: a goal location.  src: PC_PDB_2019 CombatPathingGoalPolicyLocation
class CombatPathingGoalPolicyLocation : public CombatPathingGoalPolicy {
public:
    BSFastNavmeshTriLocation Goal;
};

// Goal policy: the standard goal.  src: PC_PDB_2019 CombatPathingGoalPolicyStandard
class CombatPathingGoalPolicyStandard : public CombatPathingGoalPolicyLocation {
};

// Goal policy: a goal found by a target location search.  src: PC_PDB_2019 CombatPathingGoalPolicyFindTargetLocation
class CombatPathingGoalPolicyFindTargetLocation : public CombatPathingGoalPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    NiPointer<CombatTargetLocationSearch> spTargetLocationSearch;
};

// src: PC_PDB_2019 CombatPathingGoalPolicyCharge
class CombatPathingGoalPolicyCharge : public CombatPathingGoalPolicyFindTargetLocation {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
    {
        CombatPathingGoalPolicyFindTargetLocation::LoadGame(apLoadGameBuffer);
        spSearchData = static_cast<CombatChargingSearchData*>(CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Load(apLoadGameBuffer));
    }

    NiPointer<CombatChargingSearchData> spSearchData;
};

// The head of every pathing search policy.  src: PC_PDB_2019 CombatPathingSearchPolicy
class CombatPathingSearchPolicy {
public:
    CombatNavmeshSearch* pSearch;
};

// Search policy: the standard search.  src: PC_PDB_2019 CombatPathingSearchPolicyStandard
class CombatPathingSearchPolicyStandard : public CombatPathingSearchPolicy {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    CombatPathingRequest* pRequest;
    bool bBackwardSearch;
    bool bLargeActor;
    bool bCanWalk;
    bool bCanSwim;
    bool bCanFloat;
};

// src: PC_PDB_2019 CombatPathingSearchPolicyCharge
class CombatPathingSearchPolicyCharge : public CombatPathingSearchPolicyStandard {
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);
};

// A combat pathing request with a goal policy and a search policy.  src: PC_PDB_2019 CombatPathingRequestGeneric
template <class GoalPolicy, class SearchPolicy>
class CombatPathingRequestGeneric : public CombatPathingRequest {
public:
    virtual void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    GoalPolicy GoalData;
    SearchPolicy SearchData;
};

// Reads the request, its goal and its search state from a save game.  src: PC_PDB_2019 0x140878730
template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyCharge, CombatPathingSearchPolicyCharge>::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    CombatPathingRequest::LoadGame(apLoadGameBuffer);
    GoalData.LoadGame(apLoadGameBuffer);
    SearchData.LoadGame(apLoadGameBuffer);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorChargingMovement

// @f4 0x1408787b0
namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2 {
uint64_t CombatPathingRequest_LoadGame();
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t CombatPathingSearchPolicyStandard_LoadGame(uint64_t, uint64_t);

uint64_t CombatPathingRequestGeneric_LoadGame_CombatBehaviorChargingMovement(uint64_t arg1, uint64_t arg2)
{
    CombatPathingRequest_LoadGame();
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x170, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x17c, static_cast<uint32_t>(static_cast<uint64_t>(4) + 0x8), 4);
    BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x188, 4, 4);
    CombatPathingSearchPolicyStandard_LoadGame(arg1 + 0x190, arg2);
    return BGSLoadGameBuffer_LoadDataEndian(arg2, arg1 + 0x1a8, 4, 4);
}
}   // namespace ns_CombatPathingRequestGeneric_LoadGame_CombatBehaviorChargingMovement_2

// @f4 0x140878bf0
namespace ns_AcquirePartnerLock_Lock {
// src: PC_PDB_2019 0x140878bf0

extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId();

namespace {
struct ActorInner {
    uint8_t u0[0x30];
    BSSpinLock lock;
};

struct ActorStub {
    uint8_t u0[0x328];
    ActorInner* inner;
};

struct CombatHandleActor {
    uint64_t u0;
    ActorStub* actor;
};
}  // namespace

class AcquirePartnerLock {
public:
    BSSpinLock* pActorLock;
    BSSpinLock* pPartnerLock;
    CombatHandleActor spActor;
    CombatHandleActor spPartner;

    bool Lock();
};

bool AcquirePartnerLock::Lock() {
    ActorInner* partnerInner = spPartner.actor->inner;
    BSSpinLock* actorLock = &spActor.actor->inner->lock;
    if (actorLock->owningThread == GetCurrentThreadId()) {
        BSSpinLock* partnerLock = &partnerInner->lock;
        pActorLock = actorLock;
        pPartnerLock = partnerLock;
        actorLock->Unlock();
        pPartnerLock->Lock();
    }
    return true;
}
}   // namespace ns_AcquirePartnerLock_Lock

// @f4 0x140878c70
namespace ns_CombatAutoSwapSpinlocks_Lock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();

void BSSpinLock_Lock(void* obj, int flag);

struct Holder {
    BSSpinLock* lock;
    void* obj;

    void CombatAutoSwapSpinlocks_Lock(BSSpinLock* a_lock, void* a_obj);
};

// Records the lock and object, releases one level of the lock held by the current thread, then hands the object on.
// src: reasoned name unknown; kept as the placeholder.
void Holder::CombatAutoSwapSpinlocks_Lock(BSSpinLock* a_lock, void* a_obj)
{
    if (a_lock->owningThread == GetCurrentThreadId()) {
        lock = a_lock;
        obj = a_obj;
        uint32_t count = a_lock->lockCount;
        uint32_t newCount = count - 1;
        if (newCount == 0) {
            a_lock->owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&a_lock->lockCount, newCount, count);
        } else {
            _InterlockedDecrement((long*)&a_lock->lockCount);
        }
        BSSpinLock_Lock(obj, 0);
    }
}
}   // namespace ns_CombatAutoSwapSpinlocks_Lock

// @f4 0x140878ce0
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_MoveItems {
// src: RTTI (BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N>>): the allocator of small arrays that keep
// up to N bytes inline. The top bit of the capacity word says the items are stored inline at +8; otherwise +8
// points at a heap block.
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;  // 00
    uint32_t pad04;            // 04
    union {
        void* heapData;      // 08
        char inlineData[N];  // 08
    };
};

// A small array keeping up to 0x30 bytes inline (count after the inline space).
struct SmallArray30 : public BSTSmallArrayHeapAllocator<0x30>, public BSTArrayBase {
};

// src: reasoned name (BSTSmallArray<T>::MoveItems, one instance of the template). Moves count 0x18-byte items
// from srcIndex to destIndex within the array's storage (inline or heap).
void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_MoveItems(SmallArray30* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* data = (array->capacityAndFlag & 0x80000000) ? static_cast<void*>(array->inlineData) : array->heapData;
    array->MoveItems(data, destIndex, srcIndex, count, 0x18);
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_MoveItems

// @f4 0x140878d20
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_MoveItems {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::MoveItems, one instance of the template). Moves count items from srcIndex to
// destIndex inside the block.
void BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_MoveItems(PointerArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(void*));
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_MoveItems

// @f4 0x140878d50
namespace ns_BSTBTreePolicy_MoveToNode_CombatBehaviorChargingMovement {
// BSTBTreePolicy_MoveToNode_CombatBehaviorChargingMovement: copies a run of slots from one store to another: count entries of the first array (16 bytes each)
// and the matching count of entries of the second array (8 bytes each), from the source index to the destination
// index. The store and its entries are private stand-ins in own words (fields by offset).

struct Slot
{
    uint8_t unknown000[0x10];
};

struct Store
{
    Slot slots[84];
    uint8_t unknown540[0x8];
    uint64_t values[84];
};

void BSTBTreePolicy_MoveToNode_CombatBehaviorChargingMovement(Store* destination, uint32_t destinationIndex, const Store* source, uint32_t sourceIndex,
                   uint32_t count)
{
    if (count)
    {
        memcpy_s(&destination->slots[destinationIndex], count * sizeof(Slot), &source->slots[sourceIndex],
                 count * sizeof(Slot));
        memcpy_s(&destination->values[destinationIndex], count * sizeof(uint64_t), &source->values[sourceIndex],
                 count * sizeof(uint64_t));
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_CombatBehaviorChargingMovement

// @f4 0x140878df0
namespace ns_BSTBTreePolicy_NewNode_CombatBehaviorChargingMovement {
struct Object
{
    uint8_t unknown000[0x540];
    Object* unknown540;
    uint8_t unknown548[0x2a0];
    uint32_t unknown7e8;
};

struct Container
{
    uint8_t unknown000[4];
    uint32_t unknown004;
    uint8_t unknown008[8];
    Object* unknown010;
};

extern Object* BSTObjectArenaHeapAlloc_Allocate(Container* container, uint32_t size);

Object* BSTBTreePolicy_NewNode_CombatBehaviorChargingMovement(Container* container)
{
    Object* object = container->unknown010;
    if (object != NULL)
    {
        container->unknown010 = object->unknown540;
    }
    else
    {
        Object* allocated = BSTObjectArenaHeapAlloc_Allocate(container, 0x800);
        container->unknown004 += 0x54;
        object = allocated;
    }
    object->unknown540 = NULL;
    object->unknown7e8 = 0;
    return object;
}
}   // namespace ns_BSTBTreePolicy_NewNode_CombatBehaviorChargingMovement

// @f4 0x140878e40
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_CombatObjectBase {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_CombatObjectBase()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_IBSTCreator_CombatObjectBase

// @f4 0x140878e50
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSTTuple_u_char_bool {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_BSTTuple_u_char_bool()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_BSTTuple_u_char_bool

// @f4 0x140878e60
namespace ns_BSTObjectArena_PageEnd_CombatBehaviorChargingMovement {
// src: reasoned name. An owner with an embedded member at +0xd000.
struct MemberOwnerd000 {
    char unk00[0xd000];
    char member[1];  // d000
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* BSTObjectArena_PageEnd_CombatBehaviorChargingMovement(MemberOwnerd000* owner)
{
    return owner->member;
}
}   // namespace ns_BSTObjectArena_PageEnd_CombatBehaviorChargingMovement

// @f4 0x140878e70
namespace ns_CombatBehaviorThread_Pause {
// Sets bit 0 of the flags word at +0x150.
void CombatBehaviorThread_Pause(void* obj)
{
    *(uint32_t*)((char*)obj + 0x150) |= 1u;
}
}   // namespace ns_CombatBehaviorThread_Pause

// @f4 0x140878e80
namespace ns_AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_PopFront {
class BSNavmesh;
struct BSFastNavmeshTriHandle {
    BSNavmesh* mesh;
    unsigned short triangle;
};

struct BSFastNavmeshEdgeHandle : BSFastNavmeshTriHandle {
    int edge;
};

struct BSFastNavmeshTriLocation {
    BSFastNavmeshTriHandle handle;
    NiPoint3 point;
};

class CombatNavmeshSearchNode {
    BSFastNavmeshTriLocation location;
    float cost;
    unsigned short index;
    unsigned char edge;
    unsigned char flags;
};

template <class Node, class Edge> class AStarNode {
public:
    float cost;
    float heuristic;
    Node data;
    Edge parentLink;
    uint64_t key;
    AStarNode* parent;
    AStarNode** previousLink;
    AStarNode* next;
};

template <class Node, class Edge> class AStarQueue {
    typedef AStarNode<Node, Edge> Entry;
    float costScale;
    Entry* buckets[20];

public:
    Entry* PopFront();
};

// src: PC_PDB_2019 0x140878e80
template <>
AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>*
AStarQueue<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>::PopFront() {
    Entry* front = nullptr;
    Entry** head = buckets;
    for (unsigned int bucket = 0; bucket < 20; ++bucket, ++head) {
        if (*head) {
            front = *head;
            if (front->next) {
                front->next->previousLink = head;
                *head = (*head)->next;
            } else {
                *head = nullptr;
            }
            front->previousLink = nullptr;
            front->next = nullptr;
            break;
        }
    }
    return front;
}
}   // namespace ns_AStarQueue_CombatNavmeshSearchNode_BSFastNavmeshEdgeHandle_PopFront

// @f4 0x140878ee0
namespace ns_CombatBehaviorThread_QAborted {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x148];
    uint32_t state;  // 148
};

// src: reasoned name. Whether the state is 2.
bool CombatBehaviorThread_QAborted(const Record* record)
{
    return record->state == 2;
}
}   // namespace ns_CombatBehaviorThread_QAborted

// @f4 0x140878ef0
namespace ns_CombatMovementRequest_QActive {
struct Record
{
    unsigned __int64 field00, field08;
    int flags;
};

// src: reasoned - checks whether the upper three-bit field equals one.
bool IsUpperFlagFieldOne(const Record* record)
{
    unsigned char field = static_cast<unsigned char>(record->flags >> 29);
    field &= 7;
    return field == 1;
}
}   // namespace ns_CombatMovementRequest_QActive

// @f4 0x140878f00
namespace ns_CombatPath_QActive {
// Stand-in layout for the object whose state accessor this is.
struct StateHolder {
    void* vtable;           // +0x00
    int field08;            // +0x08
    int field0C;            // +0x0C
    unsigned int field10;   // +0x10
    unsigned int state14;   // +0x14
    void* field18;          // +0x18
};

// Reports whether the state field holds one of the four codes above zero.
bool CombatPath_QActive(StateHolder* self) {
    unsigned int state = self->state14;
    --state;
    return state <= 3;
}
}   // namespace ns_CombatPath_QActive

// @f4 0x140878f10
namespace ns_AcquirePartnerLock_QActor {
// src: reasoned name. An object with a void* field at +0x18.
struct FieldHolder_ptr_18 {
    char unk00[0x18];
    void* field;  // 18
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* AcquirePartnerLock_QActor(const FieldHolder_ptr_18* holder)
{
    return holder->field;
}
}   // namespace ns_AcquirePartnerLock_QActor

// @f4 0x140878f20
namespace ns_CombatPath_QActor {
// CombatPath_QActor: returns the 32-bit handle at +0x10 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle {
    Handle(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint32_t handle;  // 10

    Handle CombatPath_QActor();
};

Handle Object::CombatPath_QActor()
{
    return Handle(handle);
}
}   // namespace ns_CombatPath_QActor

// @f4 0x140878f30
namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_QAllocSize {
// src: reasoned name. An object with a uint32_t field at +0x8.
struct FieldHolder_u32_8 {
    char unk00[0x8];
    uint32_t field;  // 8
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_QAllocSize(const FieldHolder_u32_8* holder)
{
    return holder->field;
}
}   // namespace ns_BSTArray_CombatNavmeshSearchNode_BSTArrayHeapAllocator_QAllocSize

// @f4 0x140878f40
namespace ns_FixedStrings_QAttackStopEvent {
struct StaticObject;

extern StaticObject FixedStrings_strAttackStopEvent;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* FixedStrings_QAttackStopEvent()
{
    return &FixedStrings_strAttackStopEvent;
}
}   // namespace ns_FixedStrings_QAttackStopEvent

// @f4 0x140878f50
namespace ns_CombatActorHitEvent_QAttacker {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatActorHitEvent_QAttacker(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatActorHitEvent_QAttacker

// @f4 0x140878f60
namespace ns_CombatMeleeAttackEvent_QAttacker {
// src: reasoned name. An object with a void* field at +0x0.
struct FieldHolder_ptr_0 {
    void* field;  // 0
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatMeleeAttackEvent_QAttacker(const FieldHolder_ptr_0* holder)
{
    return holder->field;
}
}   // namespace ns_CombatMeleeAttackEvent_QAttacker

// @f4 0x140878f70
namespace ns_CombatPathBuilder_QBadLinkArray {
// src: reasoned name. An owner with an embedded member at +0x60.
struct MemberOwner60 {
    char unk00[0x60];
    char member[1];  // 60
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatPathBuilder_QBadLinkArray(MemberOwner60* owner)
{
    return owner->member;
}
}   // namespace ns_CombatPathBuilder_QBadLinkArray

// @f4 0x140878f80
namespace ns_BSTSmallArrayHeapAllocator_256_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_256_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_256_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_256_QBuffer

// @f4 0x140878fa0
namespace ns_BSTSmallArrayHeapAllocator_320_QBuffer {
// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    uint32_t f00;           // +0x00 flag word (0x80000000 = embedded form)
    uint32_t unk04;         // +0x04 (Q4 debt)
    void* f08;              // +0x08 embedded base or pointer

    void* BSTSmallArrayHeapAllocator_320_QBuffer();
};

void* Cls::BSTSmallArrayHeapAllocator_320_QBuffer()
{
    if (f00 & 0x80000000u) {
        return &f08;
    }
    return f08;
}
}   // namespace ns_BSTSmallArrayHeapAllocator_320_QBuffer

// @f4 0x140878fc0
namespace ns_CombatNavmeshSearch_QBuilder {
// src: reasoned name. An object with a void* field at +0x168.
struct FieldHolder_ptr_168 {
    char unk00[0x168];
    void* field;  // 168
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatNavmeshSearch_QBuilder(const FieldHolder_ptr_168* holder)
{
    return holder->field;
}
}   // namespace ns_CombatNavmeshSearch_QBuilder

// @f4 0x140878fd0
namespace ns_CombatPathingGoalPolicy_QBuilder {
void* CombatPathingGoalPolicy_QBuilder(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace ns_CombatPathingGoalPolicy_QBuilder

// @f4 0x140878fe0
namespace ns_CombatPathingSearchPolicy_QBuilder {
void* CombatPathingSearchPolicy_QBuilder(char** apThis)
{
	return *reinterpret_cast<void**>(*apThis + 0x168);
}
}   // namespace ns_CombatPathingSearchPolicy_QBuilder

// @f4 0x140878ff0
namespace ns_CombatPath_QBuilding {
// src: unknown; tests whether the kind value at +0x14 equals 1.
struct KindRecord
{
    uint8_t header[0x14];
    int32_t kind;       // +0x14
};

bool CombatPath_QBuilding(const KindRecord* record)
{
    return record->kind == 1;
}
}   // namespace ns_CombatPath_QBuilding

// @f4 0x140879000
namespace ns_CombatPath_QBuilt {
// src: unknown; tests whether the kind value at +0x14 equals 8.
struct KindRecord
{
    uint8_t header[0x14];
    int32_t kind;       // +0x14
};

bool CombatPath_QBuilt(const KindRecord* record)
{
    return record->kind == 8;
}
}   // namespace ns_CombatPath_QBuilt

// @f4 0x140879010
namespace ns_CombatChargingSearchData_QChargeDistance {
// src: reasoned name. An object with a float field at +0x50.
struct FieldHolder_f32_50 {
    char unk00[0x50];
    float field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
float CombatChargingSearchData_QChargeDistance(const FieldHolder_f32_50* holder)
{
    return holder->field;
}
}   // namespace ns_CombatChargingSearchData_QChargeDistance

// @f4 0x140879020
namespace ns_CombatBehaviorTreeNode_QChildCount {
// src: reasoned name. An object with a uint32_t field at +0x20.
struct FieldHolder_u32_20 {
    char unk00[0x20];
    uint32_t field;  // 20
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint32_t CombatBehaviorTreeNode_QChildCount(const FieldHolder_u32_20* holder)
{
    return holder->field;
}
}   // namespace ns_CombatBehaviorTreeNode_QChildCount

// @f4 0x140879030
namespace ns_CombatChargingSearchData_QChosenLocation {
// src: reasoned name. An owner with an embedded member at +0x34.
struct MemberOwner34 {
    char unk00[0x34];
    char member[1];  // 34
};

// src: reasoned name (one instance of a member getter). Returns the address of the embedded member.
void* CombatChargingSearchData_QChosenLocation(MemberOwner34* owner)
{
    return owner->member;
}
}   // namespace ns_CombatChargingSearchData_QChosenLocation

// @f4 0x140879040
namespace ns_IMovementQueryStaticAvoider_QClassType {
struct StaticObject;

extern StaticObject IMovementQueryStaticAvoider_TypeString;  // a static object

// src: reasoned name (one instance of a singleton getter). Returns the static object.
StaticObject* IMovementQueryStaticAvoider_QClassType()
{
    return &IMovementQueryStaticAvoider_TypeString;
}
}   // namespace ns_IMovementQueryStaticAvoider_QClassType

// @f4 0x140879050
namespace ns_CombatController_QCombatBlackboard {
// src: reasoned name. An object with a void* field at +0x58.
struct FieldHolder_ptr_58 {
    char unk00[0x58];
    void* field;  // 58
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatBlackboard(const FieldHolder_ptr_58* holder)
{
    return holder->field;
}
}   // namespace ns_CombatController_QCombatBlackboard

// @f4 0x140879060
namespace ns_CombatBehaviorController_QCombatController {
// src: reasoned name. An object with a void* field at +0x68.
struct FieldHolder_ptr_68 {
    char unk00[0x68];
    void* field;  // 68
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatBehaviorController_QCombatController(const FieldHolder_ptr_68* holder)
{
    return holder->field;
}
}   // namespace ns_CombatBehaviorController_QCombatController

// @f4 0x140879070
namespace ns_CombatController_QCombatInventory {
// src: reasoned name. An object with a void* field at +0x50.
struct FieldHolder_ptr_50 {
    char unk00[0x50];
    void* field;  // 50
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* CombatController_QCombatInventory(const FieldHolder_ptr_50* holder)
{
    return holder->field;
}
}   // namespace ns_CombatController_QCombatInventory

// @f4 0x140879080
namespace ns_CombatBehaviorThread_QCompleted {
// src: reasoned name. The fields this function touches.
struct Record {
    char unk0[0x138];
    void* pointer;  // 138
};

// src: reasoned name. Whether the pointer at +0x138 is null.
bool CombatBehaviorThread_QCompleted(const Record* record)
{
    return record->pointer == 0;
}
}   // namespace ns_CombatBehaviorThread_QCompleted

// @f4 0x140879090
namespace ns_CombatMovementRequest_QCompleted {
bool CombatMovementRequest_QCompleted(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    return (static_cast<uint8_t>((static_cast<int32_t>(value1) >> 0x1d)) & 7) == 2;
}
}   // namespace ns_CombatMovementRequest_QCompleted

// @f4 0x1408790a0
namespace ns_CombatChargingSearchData_QConsiderDirectPath {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint32_t unk58;
    uint8_t unk5C;
};

unsigned int CombatChargingSearchData_QConsiderDirectPath(UnkObject* self) {
    return self->unk5C;
}
}   // namespace ns_CombatChargingSearchData_QConsiderDirectPath

// @f4 0x1408790b0
namespace ns_BSTHashMapBase_QContainsKey_CombatBehaviorChargingMovement {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorChargingMovement(void*);

void BSTHashMapBase_QContainsKey_CombatBehaviorChargingMovement(Object* apArg1)
{
    BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorChargingMovement(&apArg1->m8);
}
}   // namespace ns_BSTHashMapBase_QContainsKey_CombatBehaviorChargingMovement

// @f4 0x1408790c0
namespace ns_BSTScatterTableKernel_QContainsKey_CombatBehaviorChargingMovement {
struct BSTTuple8790c0 {
    uint8_t first;
    bool second;
};

struct BSTScatterTableEntry8790c0 {
    uint32_t key;
    BSTTuple8790c0 value;
    BSTScatterTableEntry8790c0* next;
};

struct BSTScatterTableKernel8790c0 {
    int32_t unk00;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    BSTScatterTableEntry8790c0* pTerminator;

    bool QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const;
};

// src: PC_PDB_2019 0x1408790c0
bool BSTScatterTableKernel8790c0::QContainsKey(BSTScatterTableEntry8790c0 const* apTable, unsigned int auiHashValue, unsigned int const& aKey) const
{
    BSTScatterTableEntry8790c0 const* result = 0;
    if (apTable) {
        BSTScatterTableEntry8790c0 const* entry = &apTable[(uiSize - 1) & auiHashValue];
        if (entry && entry->next) {
            unsigned int wanted;
            wanted = aKey;
            do {
                if (entry->key == wanted) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != pTerminator);
        }
    }
    return result ? true : false;
}
}   // namespace ns_BSTScatterTableKernel_QContainsKey_CombatBehaviorChargingMovement

// @f4 0x140879110
namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorChargingMovement {
extern "C" void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry { uint32_t key; Entry* next; };

struct Table {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry* sentinel;
    uint8_t pad18[0x8];
    Entry* entries;

    __forceinline Entry* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
        Entry* result = 0;
        if (entries) {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

// src: reasoned name (hash-table membership test)
bool ScatterSetContains(Table* table, const uint32_t& key)
{
    return table->find(key) ? true : false;
}
}   // namespace ns_BSTScatterTableBase_QContainsKeyImpl_CombatBehaviorChargingMovement

// @f4 0x140879650
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement {
// src: PC_PDB_2019 0x140879650
// BSTSingletonImplicit<BSTFactoryManager<unsigned int,IBSTCreator<CombatObjectBase>,64,BSTSingletonImplicit> >::QInstance


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

class CombatObjectBase;
// src: PC_PDB_2019 (IBSTCreator<T>)
template <class T>
struct IBSTCreator
{
    virtual ~IBSTCreator();
    virtual T* Create() const = 0;
};

// src: PC_PDB_2019 (BSTScatterTableEntry<Key, const Creator*>)
template <class Key, class Creator>
struct FactoryMapEntry
{
    Key key;                            // 00
    const Creator* value;               // 08
    FactoryMapEntry* next;              // 10
};

// The scatter tables' shared end-of-chain sentinel ("deadbeef").
extern char BSTScatterTableKernel_deadbeef_173;

// src: PC_PDB_2019 (BSTFactoryManager: a BSTStaticHashMap<Key, const Creator*, N>, reduced)
template <class Key, class Creator, int N, template <class> class Singleton>
class BSTFactoryManager
{
public:
    typedef FactoryMapEntry<Key, Creator> Entry;

    BSTFactoryManager() : uiCapacity(0), uiFree(0), uiGood(0), pSentinel((Entry*)&BSTScatterTableKernel_deadbeef_173), pEntries(0) {}
    ~BSTFactoryManager();

    uint64_t uiHashPad;                 // 00
    uint32_t uiPad08;                   // 08
    uint32_t uiCapacity;                // 0c
    uint32_t uiFree;                    // 10
    uint32_t uiGood;                    // 14
    Entry* pSentinel;                   // 18
    Entry staticEntries[(N<=8?8:N<=16?16:N<=32?32:N<=64?64:N<=128?128:N<=256?256:N<=512?512:1024)];             // 20
    Entry* pEntries;                    // 620 (N = 64)
};

template <class T>
class BSTSingletonImplicit
{
public:
    static T& QInstance();
};

typedef BSTFactoryManager<unsigned int, IBSTCreator<CombatObjectBase>, 512, BSTSingletonImplicit> FactoryInstance;

extern unsigned int BSTSingletonImplicit_initBarrier_18;
extern uint32_t BSTSingletonImplicit_local_static_guard_22;
extern FactoryInstance BSTSingletonImplicit_instance_18;
void atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement();

template <>
FactoryInstance& BSTSingletonImplicit<FactoryInstance>::QInstance()
{
    struct SpinCounter { unsigned int uiCount; };
    unsigned int uiBarrier = BSTSingletonImplicit_initBarrier_18;
    if (uiBarrier != 2)
    {
        uiBarrier = (unsigned int)_InterlockedCompareExchange((long*)&BSTSingletonImplicit_initBarrier_18, 1, 0);
        if (uiBarrier == 1)
        {
            SpinCounter spin = { 0 };
            do
            {
                if (spin.uiCount < 10000)
                {
                    ++spin.uiCount;
                    Sleep(0);
                }
                else
                {
                    Sleep(1);
                }
                uiBarrier = BSTSingletonImplicit_initBarrier_18;
            } while (uiBarrier == 1);
        }
    }

    if (!(BSTSingletonImplicit_local_static_guard_22 & 1))
    {
        BSTSingletonImplicit_local_static_guard_22 |= 1;
        new (&BSTSingletonImplicit_instance_18) FactoryInstance;
        atexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement);
    }

    if (uiBarrier == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_18 = 2;
    }
    return BSTSingletonImplicit_instance_18;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement

// @f4 0x140879730
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2 {
// The function-local static of this function, written out as the compiler generates it (guard bit, construction,
// registration), because the checker binds only placeholders.
// BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2: returns a static array that is built on first use; a state word makes the first use thread-safe
// (0 not started, 1 being built, 2 done): the first caller marks it busy, the others wait until it is done.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // the allocator's constructor
void BSTArrayBase_ctor(BSTArrayBase* base);                 // the array base's constructor

extern uint32_t BSTSingletonImplicit_initBarrier_19;                  // the state of the first use
extern uint32_t BSTSingletonImplicit_local_static_guard_23;                  // guard bit of the array
extern BSTArrayHeapAllocator BSTSingletonImplicit_instance_19;     // the array: its allocator
extern BSTArrayBase instance_MemberArray_iSize;              // the array: its element count
void atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement_2();                           // the array's destructor, run at exit
int atexit_atonexit(void (*function)());          // atexit

BSTArrayHeapAllocator* BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2()
{
    uint32_t state = BSTSingletonImplicit_initBarrier_19;
    if (state != 2)
    {
        state = _InterlockedCompareExchange(reinterpret_cast<long*>(&BSTSingletonImplicit_initBarrier_19), 1, 0);
        if (state == 1)
        {
            uint32_t spinCount = 0;
            do
            {
                uint32_t milliseconds;
                if (spinCount < 10000)
                {
                    ++spinCount;
                    milliseconds = 0;
                }
                else
                {
                    milliseconds = 1;
                }
                Sleep(milliseconds);
                state = BSTSingletonImplicit_initBarrier_19;
            } while (state == 1);
        }
    }
    if ((BSTSingletonImplicit_local_static_guard_23 & 1) == 0)
    {
        BSTSingletonImplicit_local_static_guard_23 |= 1;
        BSTArrayHeapAllocator_ctor(&BSTSingletonImplicit_instance_19);
        BSTArrayBase_ctor(&instance_MemberArray_iSize);
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorChargingMovement_2);
    }
    if (state == 0)
    {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_19 = 2;
    }
    return &BSTSingletonImplicit_instance_19;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorChargingMovement_2

// @f4 0x140879ee0
namespace ns_CombatPathRequest_Queue_CombatBehaviorChargingMovement {
// Passes a_arg and a counted copy of this holder's object to the manager at BSTSingletonSDMBase_pinstanceS_112; returns its result.

class RefCounted
{
public:
	virtual void DeleteThis(uint32_t a_flags);

	long refCount;  // 08
};

struct RefPtr
{
	RefPtr(RefCounted* a_object) : ptr(a_object)
	{
		if (ptr)
			_InterlockedIncrement(&ptr->refCount);
	}

	~RefPtr()
	{
		RefCounted* object = ptr;
		if (object && _InterlockedDecrement(&object->refCount) == 0)
			object->DeleteThis(1);
	}

	RefCounted* ptr;  // 00
};

struct Manager
{
	bool CombatPathManager_QueuePath(void* a_arg, const RefPtr& a_object) throw();
};

extern Manager* BSTSingletonSDMBase_pinstanceS_112;

struct RefHolder
{
	bool CombatPathRequest_Queue_CombatBehaviorChargingMovement(void* a_arg);

	RefCounted* object;  // 00
};

bool RefHolder::CombatPathRequest_Queue_CombatBehaviorChargingMovement(void* a_arg)
{
	RefPtr copy(object);
	return BSTSingletonSDMBase_pinstanceS_112->CombatPathManager_QueuePath(a_arg, copy);
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorChargingMovement

// @f4 0x140879f30
namespace ns_CombatPathRequest_Queue_CombatBehaviorChargingMovement_2 {
class NiRefObject
{
public: // members
    virtual void DeleteThis(uint32_t flags); // the scalar deleting destructor

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis(1);
    }

    volatile long refCount;
};

template <class T>
class NiPointer
{
public: // members
    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    T* object;
};

struct QueuedObjectManager;

extern QueuedObjectManager* BSTSingletonSDMBase_pinstanceS_112;
bool CombatPathManager_QueuePath(QueuedObjectManager* manager, void* key, NiPointer<NiRefObject>& object);

// src: reasoned name (hands a reference-counted copy of the object to the global manager)
bool CombatPathRequest_Queue_CombatBehaviorChargingMovement_2(const NiPointer<NiRefObject>& object, void* key)
{
    NiPointer<NiRefObject> copy(object);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, key, copy);
    if (copy.object)
        copy.object->DecRefCount();
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorChargingMovement_2

// @f4 0x140879f80
namespace ns_CombatSharedPathT_CombatCoveredPath_Queue {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0xb8; virtual slot 26 cancels it.
class StatedRequest_b8 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0xa0];
    uint32_t outerState;    // B8
};

void CombatPath_SetState(StatedRequest_b8* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void CombatSharedPathT_CombatCoveredPath_Queue(StatedRequest_b8* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    CombatPath_SetState(request, 7);
    request->outerState = 7;
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_Queue

// @f4 0x140879fc0
namespace ns_CombatSharedPathT_CombatPath_Queue {
// src: reasoned name. A request with a state at +0x14 and a second state word at +0x80; virtual slot 26 cancels it.
class StatedRequest_80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Cancel();  // 1A (reasoned name)

    char unk08[0xc];        // 08
    uint32_t state;         // 14
    char unk18[0x68];
    uint32_t outerState;    // 80
};

void CombatPath_SetState(StatedRequest_80* request, uint32_t state);  // moves the request to the state

// src: reasoned name (one instance of a template). Cancels the request unless it is in state 5 or 6, then moves it
// and the outer state to 7.
void CombatSharedPathT_CombatPath_Queue(StatedRequest_80* request)
{
    if (request->state - 5 > 1) {
        request->Cancel();
    }
    CombatPath_SetState(request, 7);
    request->outerState = 7;
}
}   // namespace ns_CombatSharedPathT_CombatPath_Queue

// @f4 0x14087a000
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement {
struct PathRequest;
struct CombatPathingManager;
typedef void (*DestroyPathRequest)(PathRequest* request, uint32_t flags);

struct PathRequest
{
    const DestroyPathRequest* vtable;
    long referenceCount;
};

struct CombatPathingContext
{
    uint8_t combatState[0x110];
    PathRequest* request;
};

struct PathRequestReference
{
    PathRequest* request;

    void Release()
    {
        PathRequest* current = request;
        if (current && _InterlockedDecrement(&current->referenceCount) == 0)
        {
            current->vtable[0](current, 1);
        }
    }
};

extern CombatPathingManager* BSTSingletonSDMBase_pinstanceS_112;
bool CombatPathManager_QueuePath(CombatPathingManager* manager, CombatPathingContext* context,
                   PathRequestReference* request);

bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement(CombatPathingContext* context)
{
    PathRequestReference reference = {context->request};
    if (reference.request)
    {
        _InterlockedIncrement(&reference.request->referenceCount);
    }

    const bool success = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, context, &reference);
    reference.Release();
    return success;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement

// @f4 0x14087a060
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_2 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd0.
struct CountedArgumentOwnerd0 {
    char unk00[0xd0];                // 00
    CountedCallArgument* argument;  // d0
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd0 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement_2(CountedArgumentOwnerd0* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_2

// @f4 0x14087a0c0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_3 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xd8.
struct CountedArgumentOwnerd8 {
    char unk00[0xd8];                // 00
    CountedCallArgument* argument;  // d8
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xd8 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement_3(CountedArgumentOwnerd8* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_3

// @f4 0x14087a120
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_4 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x98.
struct CountedArgumentOwner98 {
    char unk00[0x98];                // 00
    CountedCallArgument* argument;  // 98
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x98 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement_4(CountedArgumentOwner98* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_4

// @f4 0x14087a180
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_5 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0xb8.
struct CountedArgumentOwnerb8 {
    char unk00[0xb8];                // 00
    CountedCallArgument* argument;  // b8
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0xb8 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement_5(CountedArgumentOwnerb8* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_5

// @f4 0x14087a1e0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_6 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x78.
struct CountedArgumentOwner78 {
    char unk00[0x78];                // 00
    CountedCallArgument* argument;  // 78
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x78 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement_6(CountedArgumentOwner78* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_6

// @f4 0x14087a240
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_7 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x80.
struct CountedArgumentOwner80 {
    char unk00[0x80];                // 00
    CountedCallArgument* argument;  // 80
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x80 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement_7(CountedArgumentOwner80* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_7

// @f4 0x14087a2a0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_8 {
class RefCallManager;

// src: reasoned name. A counted object (BSIntrusiveRefCounted-style count at +8, deleted through its virtual
// destructor at zero).
class CountedCallArgument {
public:
    virtual ~CountedCallArgument();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;  // 08
};

// src: reasoned name. An owner holding a counted reference at +0x40.
struct CountedArgumentOwner40 {
    char unk00[0x40];                // 00
    CountedCallArgument* argument;  // 40
};

extern RefCallManager* BSTSingletonSDMBase_pinstanceS_112;  // the manager the call goes to

bool CombatPathManager_QueuePath(RefCallManager* manager, void* owner, CountedCallArgument** argument);  // the call

// src: reasoned name (one instance of a template). Passes the owner and a counted copy of its reference at
// +0x40 to 0x1411de900 on the manager, then drops the copy; returns the call's answer.
bool CombatPathT_QueueRequest_CombatBehaviorChargingMovement_8(CountedArgumentOwner40* owner)
{
    CountedCallArgument* argument = owner->argument;
    if (argument) {
        _InterlockedIncrement(&argument->refCount);
    }
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, owner, &argument);
    CountedCallArgument* held = argument;
    if (held) {
        held->DecRef();
    }
    return result;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorChargingMovement_8

// @f4 0x14087a300
namespace ns_RandomBool_void {
// src: reasoned name. An object whose 32-bit position is valid below 0x7fffffff.
class PositionedValue {
public:
    uint32_t BSRandom_UnsignedInt_void();  // the position
    bool RandomBool_void();
};

// Whether the position is valid.
bool PositionedValue::RandomBool_void()
{
    return BSRandom_UnsignedInt_void() < 0x7fffffff;
}
}   // namespace ns_RandomBool_void

// @f4 0x14087a320
namespace ns_RandomBoolChance {
float BSRandom_Float0To1();

// Whether the given value is at least the number the call returns.
bool RandomBoolChance(float value)
{
    return value >= BSRandom_Float0To1();
}
}   // namespace ns_RandomBoolChance

// @f4 0x14087a550
namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_CombatObjectBase {
void BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(uint64_t* next, uint64_t value, uint64_t* count);

bool BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_CombatObjectBase(uint64_t* object, uint64_t source, uint64_t count)
{
    BSTScatterTableBase_SetAtImpl_u_int_IBSTCreator_CombatObjectBase(object + 1, source, &count);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_u_int_IBSTCreator_CombatObjectBase

// @f4 0x14087a570
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement {
// Resizes a scatter table and re-inserts the occupied entries of the old table.
// src: PDB 1.10.155 (BSTScatterTableBase<...>::Rehash)

extern unsigned char MemoryManager_Instance_cbuffer[];  // memory manager buffer
extern unsigned MemoryManager_Instance_uiinitFence;         // memory manager init fence

void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);                         // MemoryManager::UpdateInitState
void* MemoryManager_Allocate(void* buffer, size_t bytes, unsigned align, bool aligned); // MemoryManager::Allocate
void MemoryManager_Deallocate(void* buffer, const void* memory, bool aligned);        // MemoryManager::Deallocate
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned* crc, unsigned key, unsigned seed);            // BSCRC32::GenerateCRC
void BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_4(void* table, void* entries, unsigned crc, void* entry); // SetAt

// BSTScatterTableEntry<unsigned, BSTSmallArray<CombatDelegateBase, 2> *, ...>  src: PDB 1.10.155
struct RehashEntry
{
    unsigned Key;
    void* Value;
    RehashEntry* pNext;
};

// BSTScatterTableBase<...>  src: PDB 1.10.155
struct RehashTable
{
    unsigned char gap0;
    unsigned uiSize;
    unsigned uiFree;
    unsigned uiLastFree;
    unsigned char gap10[0x10];
    RehashEntry* pTable;
};

void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement(RehashTable* table)
{
    unsigned uiSize = table->uiSize;
    RehashEntry* pTable = table->pTable;
    unsigned newSize = uiSize ? 2 * uiSize : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    RehashEntry* newTable = (RehashEntry*)MemoryManager_Allocate(MemoryManager_Instance_cbuffer, (size_t)newSize * 24, 0, false);
    table->uiSize = newSize;
    table->uiFree = newSize;
    table->pTable = newTable;
    table->uiLastFree = newSize;

    if (newTable != nullptr && newSize != 0)
    {
        RehashEntry** pNext = &newTable->pNext;
        do
        {
            *pNext = nullptr;
            pNext += 3;
            --newSize;
        } while (newSize != 0);
    }

    if (pTable != nullptr)
    {
        for (RehashEntry* entry = pTable; uiSize != 0; ++entry)
        {
            --uiSize;
            if (entry->pNext != nullptr)
            {
                unsigned crc;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&crc, entry->Key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_4(table, table->pTable, crc, entry);
            }
        }

        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pTable, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement

// @f4 0x14087a680
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2 {
struct TableEntry
{
    uint32_t key;
    uint64_t value;
    TableEntry* next;
};

struct InlineTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    TableEntry* sentinel;
    TableEntry inlineEntries[512];
    TableEntry* entries;

    void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2();
};

uint32_t* BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
void BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_5(InlineTable* table, TableEntry* entries, uint32_t hash, const TableEntry* source);

void InlineTable::BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2()
{
    uint32_t oldCount = capacity;
    TableEntry* oldEntry = entries;
    uint32_t newCapacity = oldCount ? oldCount * 2 : 512;
    TableEntry* newEntries = reinterpret_cast<TableEntry*>(reinterpret_cast<uintptr_t>(this) + offsetof(InlineTable, inlineEntries));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    freeIndex = newCapacity;
    if (newEntries)
    {
        for (uint32_t remaining = newCapacity; remaining; --remaining, ++newEntries)
            newEntries->next = 0;
    }

    if (oldEntry && oldCount)
    {
        do
        {
            --oldCount;
            if (oldEntry->next)
            {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, oldEntry->key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_5(this, entries, hash, oldEntry);
            }
            ++oldEntry;
        } while (oldCount);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_2

// @f4 0x14087a730
namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3
{
    unsigned int key;
    unsigned int pad04;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* next;
};

struct Table_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* entries;
};

void BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_6(Table_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* table, Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* source);

void BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3(Table_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* entries = (Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_CombatBehaviorChargingMovement_6(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_CombatBehaviorChargingMovement_3

// @f4 0x14087aa20
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Remove {
// 0x18-byte array element.
struct Item
{
    uint8_t bytes[0x18];
};

// Small-buffer allocator: two items inline, heap block once grown (top bit of the capacity word marks inline).
struct SmallArrayAllocator
{
    uint32_t capacity;
    uint32_t pad04;
    union
    {
        void* heap;
        uint8_t local[2 * sizeof(Item)];
    };  // 0x08

    void* GetData() { return (capacity & 0x80000000) ? local : heap; }
};

// BSTSmallArray of 0x18-byte items.
struct SmallItemArray : SmallArrayAllocator
{
    BSTArrayBase base;  // 0x38

    void BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Remove(uint32_t index, uint32_t count);
};

// Removes count items starting at index, shifting the rest down.
void SmallItemArray::BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Remove(uint32_t index, uint32_t count)
{
    if (count == base.size)
    {
        if (GetData())
            base.size = 0;
    }
    else
    {
        uint32_t tailCount = base.size - index - count;
        base.MoveItems(GetData(), index, index + count, tailCount, sizeof(Item));
        base.size -= count;
    }
}
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_Remove

// @f4 0x14087aaa0
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_Remove {
void BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_Remove(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (count == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, first, first + count,
                                  array->elements.size - first - count, 8);
        array->elements.size -= count;
    }
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_Remove

// @f4 0x14087ab00
namespace ns_BSTHashMapBase_Remove_CombatBehaviorChargingMovement {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorChargingMovement(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_CombatBehaviorChargingMovement(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorChargingMovement(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_CombatBehaviorChargingMovement

// @f4 0x14087ab50
namespace ns_BSTScatterTableKernel_Remove_CombatBehaviorChargingMovement {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorChargingMovement(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_CombatBehaviorChargingMovement(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_CombatBehaviorChargingMovement(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorChargingMovement(table, hash, key, removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_CombatBehaviorChargingMovement

// @f4 0x14087ab70
namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_RemoveAt {
// An element of the array; its fields are not identified yet.  src: PC_PDB_2019 (class name)
class CombatDelegateBase
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// The block of a BSTArray that keeps up to N bytes of elements inside the object.  src: RTTI (class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }

    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heapData;
        char localData[N];
    };
};

// Points at one element of a BSTArray.  src: PC_PDB_2019 (class name)
template <class T>
class BSTArrayIterator
{
public:
    BSTArrayIterator(T* item) : ptr(item) {}
    BSTArrayIterator(const BSTArrayIterator& other) : ptr(other.ptr) {}
    ~BSTArrayIterator() {}

    T* ptr;
};

// The engine's dynamic array.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // src: PC_PDB_2019
    void Remove(uint32_t index, uint32_t count);

    uint32_t IndexOf(BSTArrayIterator<T> it) { return static_cast<uint32_t>(it.ptr - static_cast<T*>(this->GetData())); }

    BSTArrayIterator<T> RemoveAt(BSTArrayIterator<T> it);
};

// Removes the element the iterator points at; returns an iterator to the element now at that index.
// src: PC_PDB_2019 0x14087ab70
template <class T, class Allocator>
BSTArrayIterator<T> BSTArray<T, Allocator>::RemoveAt(BSTArrayIterator<T> it)
{
    uint32_t index = IndexOf(it);
    Remove(index, 1);
    return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->GetData()) + index);
}

template BSTArrayIterator<CombatDelegateBase> BSTArray<CombatDelegateBase, BSTSmallArrayHeapAllocator<48 > >::RemoveAt(BSTArrayIterator<CombatDelegateBase>);
}   // namespace ns_BSTArray_CombatDelegateBase_BSTSmallArrayHeapAllocator_48_RemoveAt

// @f4 0x14087ac10
namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    void Clear()
    {
        if (allocator.data) {
            base.size = 0;
        }
    }

    void RemoveAt(uint32_t index)
    {
        if (base.size == 1) {
            Clear();
        } else {
            base.MoveItems(allocator.data, index, index + 1, base.size - index - 1, sizeof(void*));
            --base.size;
        }
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    RemoveAt(index);
    if (base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_CombatProblematicTargets_Target_BSTArrayHeapAllocator_RemoveAt

// @f4 0x14087acb0
namespace ns_BSTArray_RemoveFast_BSTArrayIterator_CombatProblematicTargets_Target {
struct Iterator {
    Iterator(void** p) : ptr(p) {}
    Iterator(const Iterator& other) : ptr(other.ptr) {}
    ~Iterator() {}

    void** ptr;
};

struct PointerArray {
    Iterator BSTArray_RemoveFast_BSTArrayIterator_CombatProblematicTargets_Target(Iterator pos);

    uint32_t IndexOf(Iterator it) { return (uint32_t)(it.ptr - Data()); }
    void** Data() { return static_cast<void**>(allocator.data); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

Iterator PointerArray::BSTArray_RemoveFast_BSTArrayIterator_CombatProblematicTargets_Target(Iterator pos)
{
    uint32_t index = IndexOf(pos);
    uint32_t count = base.size - index - 1;
    uint32_t moved = 1;
    if (count < moved) {
        moved = count;
    }
    base.MoveItems(allocator.data, index, base.size - moved, moved, sizeof(void*));
    if (--base.size == 0) {
        return Iterator(0);
    }
    return Iterator(Data() + index);
}
}   // namespace ns_BSTArray_RemoveFast_BSTArrayIterator_CombatProblematicTargets_Target

// @f4 0x14087ad40
namespace ns_BSTArray_RemoveFast_CombatBehaviorChargingMovement {
void BSTArray_RemoveFast_CombatBehaviorChargingMovement(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_RemoveFast_CombatBehaviorChargingMovement

// @f4 0x14087ada0
namespace ns_BSTArray_RemoveFirst_CombatBehaviorChargingMovement {
// Removes the first element of an array of 32-bit values (clearing it when that was the only one).

struct UInt32Array
{
	void BSTArray_RemoveFirst_CombatBehaviorChargingMovement();

	BSTArrayHeapAllocator allocator;  // 00
	BSTArrayBase base;                // 10
};

void UInt32Array::BSTArray_RemoveFirst_CombatBehaviorChargingMovement()
{
	if (base.size == 1) {
		if (allocator.data)
			base.size = 0;
	} else {
		base.MoveItems(allocator.data, 0, 1, base.size - 1, sizeof(uint32_t));
		--base.size;
	}
}
}   // namespace ns_BSTArray_RemoveFirst_CombatBehaviorChargingMovement

// @f4 0x14087adf0
namespace ns_BSTObjectArena_RemoveHeadPage_CombatBehaviorChargingMovement {
// The page allocator of an object arena: pages from the game heap.  src: modding community (Buffout 4 PDB)
class BSTObjectArenaHeapAlloc {
public:
    // BSTObjectArenaHeapAlloc::Deallocate  // src: modding community (Buffout 4 PDB)
    void Deallocate(void* block);
};

// A stand-in for AStarNode<CombatNavmeshSearchNode,BSFastNavmeshEdgeHandle> (104 bytes, read from the page size).  src: reasoned
struct AStarNodeCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleItem {
    uint8_t bytes[0x68];
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: modding community (Buffout 4 PDB)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void RemoveHeadPage(bool freePage);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the first page; frees it, or keeps it for reuse.  src: modding community (Buffout 4 PDB)
template <>
void BSTObjectArena<AStarNodeCombatNavmeshSearchNodeBSFastNavmeshEdgeHandleItem, BSTObjectArenaHeapAlloc, 512>::RemoveHeadPage(bool freePage)
{
    Page* page = head;
    Page* next = page->next;
    if (page == last) {
        tail = &head;
        back = 0;
        front = 0;
        last = 0;
    } else {
        front = next->items;
    }
    if (freePage) {
        Deallocate(page);
        head = next;
    } else {
        page->next = freePages;
        freePages = head;
        head = next;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_CombatBehaviorChargingMovement

// @f4 0x14087ae70
namespace ns_BSTScatterTableBase_RemoveImpl_CombatBehaviorChargingMovement {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorChargingMovement(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_CombatBehaviorChargingMovement(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_CombatBehaviorChargingMovement(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_CombatBehaviorChargingMovement

// @f4 0x14087aef0
namespace ns_BSTObjectArena_Reserve_CombatBehaviorChargingMovement {
// One 0x68-byte pooled item.
struct PoolItem
{
    uint8_t data[0x68];
};

// A block of 512 items followed by the link to the next block.
struct PoolBlock
{
    PoolItem items[512];
    PoolBlock* next;  // 0xd000
};

// Pool that hands out items from chained blocks, reusing freed blocks first.
struct ItemPool
{
    void* owner;              // 0x00
    PoolBlock** tailLink;     // 0x08
    PoolBlock* currentBlock;  // 0x10
    PoolBlock* freeBlocks;    // 0x18
    PoolItem* cursor;         // 0x20
    PoolBlock* firstBlock;    // 0x28
    uint32_t count;           // 0x30

    PoolItem* BSTObjectArena_Reserve_CombatBehaviorChargingMovement();
};

PoolBlock* BSTObjectArenaHeapAlloc_Allocate(ItemPool* pool, uint32_t size);

// Returns the next free item, starting a new block when the current one is full.
PoolItem* ItemPool::BSTObjectArena_Reserve_CombatBehaviorChargingMovement()
{
    if (!currentBlock || cursor == currentBlock->items + 512)
    {
        PoolBlock* block = freeBlocks;
        if (block)
            freeBlocks = block->next;
        else
            block = BSTObjectArenaHeapAlloc_Allocate(this, sizeof(PoolBlock));
        if (block)
        {
            block->next = 0;
            *tailLink = block;
            tailLink = &block->next;
        }
        currentBlock = block;
        cursor = block->items;
        if (!firstBlock)
            firstBlock = block;
    }
    PoolItem* item = cursor;
    ++count;
    cursor = item + 1;
    return item;
}
}   // namespace ns_BSTObjectArena_Reserve_CombatBehaviorChargingMovement

// @f4 0x14087afd0
namespace ns_CombatSharedPathT_CombatCoveredPath_RetryPath {
extern float AITimer_fTimer;

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    char pad1[0x14];        // Q4 debt (0x00-0x13)
    int f14;                // +0x14
    char pad2[0x10];        // Q4 debt (0x18-0x27)
    float f28;              // +0x28
    float f2c;              // +0x2c
    char pad3[0x88];        // Q4 debt (0x30-0xb7)
    int fB8;                // +0xb8 state

    void CombatSharedPathT_CombatCoveredPath_RetryPath();
};

extern bool CombatPath_CanRetryPath(Cls*);
extern bool CombatPath_StartRetryWaitTimer(Cls*);
extern void CombatPath_SetState(Cls*, int);
extern void CombatCoveredPath_Repath(Cls*);

void Cls::CombatSharedPathT_CombatCoveredPath_RetryPath()
{
    if (fB8 == 9 || CombatPath_CanRetryPath(this)) {
        if (fB8 == 7) {
            int six = 6;
            bool b = CombatPath_StartRetryWaitTimer(this);
            int s = b ? 9 : six;
            int arg = six;
            if (s != six) {
                arg = f14;
            }
            CombatPath_SetState(this, arg);
            fB8 = s;
        } else {
            float d = AITimer_fTimer - f28;
            if (d >= f2c) {
                CombatCoveredPath_Repath(this);
            }
        }
    } else {
        int six = 6;
        CombatPath_SetState(this, six);
        fB8 = six;
    }
}
}   // namespace ns_CombatSharedPathT_CombatCoveredPath_RetryPath

// @f4 0x14087b090
namespace ns_CombatSharedPathT_CombatPath_RetryPath {
struct Object;

struct Object
{
	char pad00[0x14];
	unsigned int u14;
	char pad18[0x10];
	float f28;
	float f2c;
	char pad30[0x50];
	unsigned int u80;
};

extern float AITimer_fTimer;
unsigned char CombatPath_CanRetryPath();
void CombatPath_SetState(Object*, unsigned int);
unsigned char CombatPath_StartRetryWaitTimer(Object*);
void CombatPath_Repath(Object*);

void CombatSharedPathT_CombatPath_RetryPath(Object* apThis)
{
	if (apThis->u80 != 9)
	{
	unsigned char r0 = CombatPath_CanRetryPath();
	if (!(unsigned char)r0)
	{
	CombatPath_SetState(apThis, 6);
	apThis->u80 = 6;
	return;
	}
	}
	if (apThis->u80 == 7)
	{
	unsigned char r2 = CombatPath_StartRetryWaitTimer(apThis);
	unsigned int v0 = (unsigned char)r2 ? 9 : 6;
	unsigned int v1;
	v1 = 6;
	if ((v0) != 6)
	{
	v1 = apThis->u14;
	}
	CombatPath_SetState(apThis, v1);
	apThis->u80 = v0;
	return;
	}
	float v2 = AITimer_fTimer - apThis->f28;
	if ((v2) >= apThis->f2c)
	{
	CombatPath_Repath(apThis);
	}
}
}   // namespace ns_CombatSharedPathT_CombatPath_RetryPath

// @f4 0x14087b190
namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame {
struct ByteBuffer {
    uint64_t unk00;
    uint8_t* data;
    uint32_t capacity;
    uint32_t position;
};

struct SubRecord {
    uint64_t unk00;
};

struct Record {
    uint64_t unk00;
    void* link;
    uint32_t id;
    float value;
    SubRecord sub;

    void CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(ByteBuffer* buffer);
};

void BGSSaveGameBuffer_ExpandBuffer(ByteBuffer* buffer, uint32_t size);
void AITimer_SaveGame(SubRecord* sub, ByteBuffer* buffer);
void CombatBehaviorThread_Save(ByteBuffer* buffer, void* link);

static inline void WriteDword(ByteBuffer* b, uint32_t v)
{
    uint32_t end = b->position + 4;
    if (end > b->capacity)
        BGSSaveGameBuffer_ExpandBuffer(b, end);
    *(uint32_t*)(b->data + b->position) = v;
    b->position = end;
}

static inline void WriteFloat(ByteBuffer* b, float v)
{
    uint32_t end = b->position + 4;
    if (end > b->capacity)
        BGSSaveGameBuffer_ExpandBuffer(b, end);
    *(float*)(b->data + b->position) = v;
    b->position = end;
}

void Record::CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame(ByteBuffer* buffer)
{
    WriteDword(buffer, id);
    WriteFloat(buffer, value);
    AITimer_SaveGame(&sub, buffer);
    CombatBehaviorThread_Save(buffer, link);
}
}   // namespace ns_CombatBehaviorDynamicSelector_ConditionalChildSelector_SaveGame

// @f4 0x14087b230
namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_SaveGame {
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t newCapacity);

// A growable byte buffer: element size four, capacity and length both in bytes.
// src: reasoned name
struct GrowBuffer {
    void* unknown0;     // +0x00
    uint8_t* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t length;    // +0x14
};

// Appends the four-byte value stored after the source's first field.
// src: reasoned name
void AppendValue(uint32_t* source, GrowBuffer* buffer)
{
    uint32_t value = source[1];
    uint32_t newLength = buffer->length + 4;
    if (newLength > buffer->capacity)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newLength);
    *reinterpret_cast<uint32_t*>(buffer->data + buffer->length) = value;
    buffer->length = newLength;
}
}   // namespace ns_CombatBehaviorFallbackSelector_NextChildSelector_SaveGame
