// Functions of game/ai/combat/CombatBehaviorAcquire in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1410d80c0
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorAcquire {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_12;
extern unsigned char CombatBehaviorTreeConditionalNode_type_12[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorAcquire()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_12 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_12 = CombatBehaviorTreeConditionalNode_local_static_guard_12 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_12, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire);
    }
    return CombatBehaviorTreeConditionalNode_type_12;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorAcquire

// @f4 0x1410d8120
namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorAcquire_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_11;
extern unsigned char CombatBehaviorTreeConditionalNode_type_11[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire_2();

void* CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorAcquire_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_11 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_11 = CombatBehaviorTreeConditionalNode_local_static_guard_11 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_11, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire_2);
    }
    return CombatBehaviorTreeConditionalNode_type_11;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetClassType_CombatBehaviorAcquire_2

// @f4 0x1410d8180
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquire {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_43;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_35[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquire()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_43 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_43 = CombatBehaviorTreeNodeObjectBase_local_static_guard_43 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_35, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire);
    }
    return CombatBehaviorTreeNodeObjectBase_type_35;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorAcquire

// @f4 0x1410d81e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_42;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_34[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_42 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_42 = CombatBehaviorTreeNodeObjectBase_local_static_guard_42 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_34, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_34;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetClassType

// @f4 0x1410d8240
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_40;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_32[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_40 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_40 = CombatBehaviorTreeNodeObjectBase_local_static_guard_40 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_32, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_32;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetClassType

// @f4 0x1410d82a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_41;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_33[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_41 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_41 = CombatBehaviorTreeNodeObjectBase_local_static_guard_41 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_33, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_33;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetClassType

// @f4 0x1410d8300
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_44;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_36[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_44 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_44 = CombatBehaviorTreeNodeObjectBase_local_static_guard_44 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_36, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_36;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetClassType

// @f4 0x1410d8360
namespace ns_CombatAcquireSearchDebugData_GetClassType {
extern uint32_t CombatAcquireSearchDebugData_GetClassType_local_static_guard, CombatAcquireSearchDebugData_GetClassType_uiclassType;
extern const char string_949[];
uint32_t CombatObjectBase_GenerateClassType(const char* typeName);

// src: string CombatAcquireSearchDebugData; caches the registered type ID.
uint32_t CombatAcquireSearchDebugData_GetClassType() {
    if (!(CombatAcquireSearchDebugData_GetClassType_local_static_guard & 1)) {
        CombatAcquireSearchDebugData_GetClassType_local_static_guard |= 1;
        return CombatAcquireSearchDebugData_GetClassType_uiclassType = CombatObjectBase_GenerateClassType(string_949);
    }
    return CombatAcquireSearchDebugData_GetClassType_uiclassType;
}
}   // namespace ns_CombatAcquireSearchDebugData_GetClassType

// @f4 0x1410d83f0
namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorAcquire {
struct ScopedOffsetEntry
{
    void* owner;
    uint32_t offset;
};

struct ScopedOffsetTable
{
    char* base;
    uint64_t unk08;
    uint32_t sizeAndFlags;
    uint32_t unk14;
    ScopedOffsetEntry* entries;
};

struct ScopedOffsetContext
{
    char unk000[0x128];
    ScopedOffsetTable* table;
    uint64_t index;
};

extern __declspec(thread) ScopedOffsetContext* CombatBehaviorController_pCurrentThread;

// src: reasoned name (returns the current thread's entry address within its offset table)
char* GetThreadScopedEntryAddress()
{
    ScopedOffsetContext* context = CombatBehaviorController_pCurrentThread;
    ScopedOffsetTable* table = context->table;
    uint64_t index = context->index;
    ScopedOffsetEntry* entries;
    if (table->sizeAndFlags & 0x80000000)
        entries = (ScopedOffsetEntry*)&table->entries;
    else
        entries = table->entries;
    return table->base + entries[(uint32_t)index].offset;
}
}   // namespace ns_CombatBehaviorContextChild_GetContext_CombatBehaviorAcquire

// @f4 0x1410d8440
namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSTArray_InteractionUtils_EntryPoint_BSScrapArrayAllocator_GetFirst

// @f4 0x1410d8450
namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst(UnkObject* self) {
    return self->unk08;
}
}   // namespace ns_BSTArray_InteractionUtils_MarkerData_BSScrapArrayAllocator_GetFirst

// @f4 0x1410d8460
namespace ns_BSTArray_GetFirst_CombatBehaviorAcquire {
__int64 BSTArray_GetFirst_CombatBehaviorAcquire(const __int64* value)
{
    return *value;
}
}   // namespace ns_BSTArray_GetFirst_CombatBehaviorAcquire

// @f4 0x1410d8470
namespace ns_BGSLoadedReferenceCollection_GetFurnitureMap {
// BGSLoadedReferenceCollection_GetFurnitureMap: returns address 0x188 into self.
// src: reasoned â€” sub-object address via byte arithmetic (Q4).
void* BGSLoadedReferenceCollection_GetFurnitureMap(void* self) { return (char*)self + 0x188; }
}   // namespace ns_BGSLoadedReferenceCollection_GetFurnitureMap

// @f4 0x1410d8480
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorAcquire {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorAcquire();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorAcquire()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorAcquire();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorAcquire

// @f4 0x1410d84a0
namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorAcquire {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorAcquire();

extern "C" uint32_t CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorAcquire()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorAcquire();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_GetObjectExtraSize_CombatBehaviorAcquire

// @f4 0x1410d84d0
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorAcquire {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_12;
extern unsigned char CombatBehaviorTreeConditionalNode_type_12[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorAcquire()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_12 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_12 = CombatBehaviorTreeConditionalNode_local_static_guard_12 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_12, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire);
    }
    return CombatBehaviorTreeConditionalNode_type_12;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorAcquire

// @f4 0x1410d8530
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorAcquire_2 {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_11;
extern unsigned char CombatBehaviorTreeConditionalNode_type_11[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire_2();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorAcquire_2()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_11 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_11 = CombatBehaviorTreeConditionalNode_local_static_guard_11 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_11, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorAcquire_2);
    }
    return CombatBehaviorTreeConditionalNode_type_11;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorAcquire_2

// @f4 0x1410d8590
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_43;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_35[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_43 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_43 = CombatBehaviorTreeNodeObjectBase_local_static_guard_43 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_35, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire);
    }
    return CombatBehaviorTreeNodeObjectBase_type_35;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_GetType

// @f4 0x1410d85f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_42;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_34[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_2();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_42 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_42 = CombatBehaviorTreeNodeObjectBase_local_static_guard_42 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_34, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_34;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_GetType

// @f4 0x1410d8650
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_40;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_32[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_40 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_40 = CombatBehaviorTreeNodeObjectBase_local_static_guard_40 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_32, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_32;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_GetType

// @f4 0x1410d86b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_41;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_33[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_41 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_41 = CombatBehaviorTreeNodeObjectBase_local_static_guard_41 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_33, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_33;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_GetType

// @f4 0x1410d8710
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_44;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_36[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_44 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_44 = CombatBehaviorTreeNodeObjectBase_local_static_guard_44 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_36, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAcquire_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_36;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_GetType

// @f4 0x1410d8770
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorAcquire {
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
class CombatBehaviorContextAcquireObject {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
struct OpEquals {};
template<class E, class V, class Op> class CombatBehaviorBinaryExpression {
public:
    E Operand1;
    V Operand2;
    template<class U> operator U() const;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x28];
};
template<class R, class E> class CombatBehaviorTreeValueNodeT : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual R GetValue() const;
};
// src: PC_PDB_2019 0x1410d8770
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorBinaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAcquireObject, bool (CombatBehaviorContextAcquireObject::*)()>, bool, OpEquals > > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorContextAcquireObject>()->*Value.Expression.Operand1.Function)() == Value.Expression.Operand2;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorAcquire

// @f4 0x1410d87e0
namespace ns_BSTArray_InitialReserve_CombatBehaviorAcquire {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve_CombatBehaviorAcquire(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray::BSTArray_InitialReserve_CombatBehaviorAcquire(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace ns_BSTArray_InitialReserve_CombatBehaviorAcquire

// @f4 0x1410d8820
namespace ns_CombatBehaviorContextAcquireObject_IsFurniture {
class CombatBehaviorContextAcquireObject
{
public:
    bool IsFurniture() const;

    uint64_t unk00;
    TESForm* object;        // 0x08
};

// Condition of the combat behavior tree: the object to acquire has the form type 0x2a or 0x37.
bool CombatBehaviorContextAcquireObject::IsFurniture() const
{
    if (object)
    {
        const int formType = object->cFormType;
        if (formType == 0x2a || formType == 0x37)
            return true;
    }
    return false;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_IsFurniture

// @f4 0x1410d8a90
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame {
struct Arg1;
struct Blob1;
struct Blob2;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

struct Member10_Blob1
{
	char data[0x8];
};

struct Blob1
{
	char pad00[0x10];
	Member10_Blob1 k10;
	unsigned __int64 u18;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BSTArrayHeapAllocator_ctor(Blob1*);
void BSTArrayBase_ctor(void*);
void CombatBehaviorFindObject_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x20;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	BSTArrayHeapAllocator_ctor(v2);
	BSTArrayBase_ctor(&v2->k10);
	v2->u18 = 0;
	}
	CombatBehaviorFindObject_LoadGame((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_LoadGame

// @f4 0x1410d8b00
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame {
extern "C" void CombatBehaviorStack_CheckBuffer(void* self, uint32_t size);
extern "C" void CombatBehaviorFollowPath_ctor_void(void* ptr);
extern "C" void CombatBehaviorFollowPath_LoadGame(void* ptr, void* src);

struct Cls {
    uint8_t* data;
    uint8_t unk08[4];
    uint32_t offset0c;
    uint8_t unk10[0x110];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame(Cls* self, Cls* other, void* src)
{
    uint32_t newOffset = other->offset0c + 8;
    CombatBehaviorStack_CheckBuffer(other, newOffset);
    uint32_t oldOffset = other->offset0c;
    other->offset0c = newOffset;
    void* dst = other->data + oldOffset;
    if (dst != nullptr) {
        CombatBehaviorFollowPath_ctor_void(dst);
    }
    void* dst2 = other->data + other->offset120;
    CombatBehaviorFollowPath_LoadGame(dst2, src);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_LoadGame

// @f4 0x1410d8b60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame {
// The byte buffer grown by this node's slot-7 handler: a data pointer, a
// capacity and a byte count, plus an offset used by the child update.
struct TurretNodeBuffer {
    char* data;
    uint32_t capacity;
    uint32_t size;
    char reserved[0x110];
    uint32_t childOffset;
};

void CombatBehaviorStack_CheckBuffer(TurretNodeBuffer* buffer, uint32_t count);
void AITimer_LoadGame(void* target, void* source);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame(void* /*self*/, TurretNodeBuffer* buffer, void* source)
{
    uint32_t oldSize = buffer->size;
    uint32_t newSize = oldSize + 8;
    CombatBehaviorStack_CheckBuffer(buffer, newSize);

    uint32_t prevSize = buffer->size;
    buffer->size = newSize;

    int* entry = reinterpret_cast<int*>(buffer->data + prevSize);
    if (entry) {
        entry[0] = static_cast<int>(0xff7fffff);
        entry[1] = static_cast<int>(0xff7fffff);
    }

    void* child = buffer->data + buffer->childOffset;
    AITimer_LoadGame(child, source);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_LoadGame

// @f4 0x1410d8bc0
namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorAcquire {
// addr: 0x140886780
// src: reasoned name

extern "C" {
void* BSTSingletonImplicit_QInstance_CombatBehaviorAcquire(void*);
uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void*);
void BSFixedString_ctor_void(void*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(void*, void*);
bool FindCombatBlackboardMember(void*, void*);
void BSFixedString_dtor(void*);
}

static inline bool cmpslot(void** data, uint64_t off, void* local) { return FindCombatBlackboardMember(*(void**)((char*)data+off), local); }
struct ShapeList {
    void** data;
    char pad[8];
    uint32_t count;
};

struct ShapeOwner {
    char pad[0x24];
    uint32_t value;
};

struct Context {
    void CombatStaticBlackboard_LoadGame_CombatBehaviorAcquire(void* arg2);
};

void Context::CombatStaticBlackboard_LoadGame_CombatBehaviorAcquire(void* arg2)
{
    void* arg1 = this;
    uint64_t local;
    ShapeList* list = (ShapeList*)BSTSingletonImplicit_QInstance_CombatBehaviorAcquire(arg1);
    uint32_t num = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
    if (num == 0) return;

    uint64_t count = num;
    do {
        BSFixedString_ctor_void(&local);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(arg2, &local);

        uint32_t n = list->count;
        uint32_t index = 0xffffffff;
        for (uint32_t i = 0; i < n && index == 0xffffffff; ++i) {
            if (cmpslot(list->data, (uint64_t)i*8, &local))
                index = i;
        }

        void* item;
        if (index != 0xffffffff)
            item = *(void**)((char*)list->data + (uint64_t)index*8);
        else
            item = nullptr;

        uint32_t newVal = BGSLoadGameBuffer_LoadVariableSizedValue(arg2);
        uint32_t oldVal = ((ShapeOwner*)arg2)->value;
        if (item) {
            void** vt = *(void***)item;
            uintptr_t off = *(uint32_t*)((char*)item + 0x10) + (uintptr_t)arg1;
            ((void(*)(void*, void*, uintptr_t))vt[7])(item, arg2, off);
        }
        uint32_t total = oldVal + newVal;
        if (((ShapeOwner*)arg2)->value < total)
            ((ShapeOwner*)arg2)->value = total;

        BSFixedString_dtor(&local);
    } while (--count != 0);
}
}   // namespace ns_CombatStaticBlackboard_LoadGame_CombatBehaviorAcquire

// @f4 0x1410d8d00
namespace ns_CombatBehaviorContextAcquireObject_QHasSecondaryObject {
struct Record { unsigned char unknown[0x48]; float value; };

bool CombatBehaviorContextAcquireObject_QHasSecondaryObject(const Record* self)
{
    return !(self->value < 0.0f);
}
}   // namespace ns_CombatBehaviorContextAcquireObject_QHasSecondaryObject

// @f4 0x1410d8d10
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorAcquire {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorAcquire();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_30;
extern uint32_t BSTSingletonImplicit_local_static_guard_36;
extern SingletonArray BSTSingletonImplicit_instance_30;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_30;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_30, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_30;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_36 & 1)) {
        BSTSingletonImplicit_local_static_guard_36 |= 1;
        BSTSingletonImplicit_instance_30.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorAcquire);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_30 = 2;
    }
    return &BSTSingletonImplicit_instance_30;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorAcquire

// @f4 0x1410d8e10
namespace ns_CombatBehaviorContextAcquireObject_QObject {
// Same code as 0x1400d9fc0 (matched). Original name unknown.
void* CombatBehaviorContextAcquireObject_QObject(void* value)
{
    return value;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_QObject

// @f4 0x1410d8e60
namespace ns_CombatBehaviorContextAcquireObject_QSecondaryObject {
// Same code as 0x1425d6290 (matched). Original name unknown.

void* CombatBehaviorContextAcquireObject_QSecondaryObject(void* object)
{
    return static_cast<uint8_t*>(object) + 0x30;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_QSecondaryObject

// @f4 0x1410d8e70
namespace ns_CombatBehaviorContextAcquireObject_RetrievePath {
struct RefCounted {
    void* vtable;
    long refCount;
};

struct Holder {
    uint64_t unk00[12];
    RefCounted* ptr;
};

extern "C" RefCounted** CombatBehaviorContextAcquireObject_RetrievePath(Holder* self, RefCounted** out)
{
    RefCounted* p = self->ptr;
    *out = p;
    if (p != nullptr) {
        _InterlockedIncrement(&p->refCount);
    }
    RefCounted* old = self->ptr;
    *out = p;
    if (old != nullptr) {
        self->ptr = nullptr;
        if (_InterlockedDecrement(&old->refCount) == 0) {
            void** vtbl = reinterpret_cast<void**>(old->vtable);
            reinterpret_cast<void(*)(RefCounted*)>(vtbl[1])(old);
        }
    }
    return out;
}
}   // namespace ns_CombatBehaviorContextAcquireObject_RetrievePath

// @f4 0x1410d8ed0
namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorAcquire {
extern "C" void CombatStaticBlackboard_SaveGame_CombatBehaviorAcquire(void* self, void* arg);
extern "C" void CombatAcquireObject_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* arg);

struct Cls {
    uint8_t* ptr00;
    uint8_t unk08[0x118];
    uint32_t offset120;
};

extern "C" void CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorAcquire(void* self, Cls* arg2, void* arg3)
{
    uint8_t* base = arg2->ptr00 + arg2->offset120;
    CombatStaticBlackboard_SaveGame_CombatBehaviorAcquire(base, arg3);
    CombatAcquireObject_SaveGame(base, arg3);
    CombatAcquireObject_SaveGame(base + 0x30, arg3);
    void* v = *reinterpret_cast<void**>(base + 0x60);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, v);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_SaveGame_CombatBehaviorAcquire

// @f4 0x1410d8f20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame {
uint64_t CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(uint64_t, uint64_t);
uint64_t CombatAcquireObject_SaveGame(uint64_t, uint64_t);

uint64_t CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x120);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg2);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>((static_cast<uint64_t>(value1) + value2));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, value3);
    return CombatAcquireObject_SaveGame((static_cast<uint64_t>(value1) + value2) + 0x10, arg3);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireFurniture_SaveGame

// @f4 0x1410d8f60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame {
// Combat object save: writes the packed object state into a save buffer.
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* apSaveBuffer, unsigned __int64 aObject);
// CombatAcquireObject::SaveGame  // src: PDB 1.10.155
extern "C" void CombatAcquireObject_SaveGame(void* apObject, void* apSaveBuffer);
// AITimer::SaveGame  // src: PDB 1.10.155
extern "C" void AITimer_SaveGame(void* apTimer, void* apSaveBuffer);

// Combat behavior thread: script stack used by the behavior tree nodes.
struct CombatBehaviorThread
{
    unsigned char* pBuffer;         // 0x00
    char pad[0x120 - sizeof(void*)];
    unsigned int uiStackPosition;   // 0x120
};

// CombatBehaviorTreeNodeObjectBase<CombatBehaviorAcquireItem>::SaveGame  // src: PDB 1.10.155
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame(void*, CombatBehaviorThread* apThread, void* apSaveGameBuffer)
{
    unsigned char* pNodeData = &apThread->pBuffer[apThread->uiStackPosition];

    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(apSaveGameBuffer, *(unsigned __int64*)pNodeData);
    CombatAcquireObject_SaveGame(pNodeData + 8, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x40, apSaveGameBuffer);
    AITimer_SaveGame(pNodeData + 0x38, apSaveGameBuffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAcquireItem_SaveGame

// @f4 0x1410d8fb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorFindObject_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorFindObject_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindObject_SaveGame

// @f4 0x1410d8fd0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFollowPath_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFollowPath_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFollowPath_SaveGame

// @f4 0x1410d8ff0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorUseTurret_SaveGame
