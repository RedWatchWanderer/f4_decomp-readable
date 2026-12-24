// Functions of game/ai/combat/CombatBehaviorActionTree in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include <stdint.h>

// @f4 0x1410df030
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorActionTree {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorActionTree();

void* CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorActionTree()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2 = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_2, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorActionTree);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_2;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetClassType_CombatBehaviorActionTree

// @f4 0x1410df090
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree {
// CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree: returns the type name string "CombatBehaviorTreeNodeObject", building the
// shared string on first use and scheduling its release at exit.

extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_47;
extern BSFixedString CombatBehaviorTreeNodeObjectBase_type_39;

BSFixedString* BSFixedString_ctor_char(BSFixedString* a_string, const char* a_text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_address();
int atexit_atonexit(void (*a_function)());

const BSFixedString* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_47 & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_47 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_type_39, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_address);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_39;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree

// @f4 0x1410df0f0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_46;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_38[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_2();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_46 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_46 = CombatBehaviorTreeNodeObjectBase_local_static_guard_46 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_38, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_38;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_2

// @f4 0x1410df150
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_48;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_40[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_48 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_48 = CombatBehaviorTreeNodeObjectBase_local_static_guard_48 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_40, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_40;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetClassType

// @f4 0x1410df1b0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_3 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_49;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_41[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_4();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_3()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_49 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_49 = CombatBehaviorTreeNodeObjectBase_local_static_guard_49 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_41, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_41;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_3

// @f4 0x1410df210
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_50;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_42[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_50 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_50 = CombatBehaviorTreeNodeObjectBase_local_static_guard_50 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_42, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_42;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetClassType

// @f4 0x1410df270
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_51;
extern unsigned char CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_6();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_51 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_51 = CombatBehaviorTreeNodeObjectBase_local_static_guard_51 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_6);
    }
    return CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType

// @f4 0x1410df2d0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_4 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_45;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_37[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_7();

void* CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_4()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_45 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_45 = CombatBehaviorTreeNodeObjectBase_local_static_guard_45 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_37, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_7);
    }
    return CombatBehaviorTreeNodeObjectBase_type_37;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetClassType_CombatBehaviorActionTree_4

// @f4 0x1410df330
namespace ns_CombatInventory_GetEquipSlotCount {
struct CombatInventorySlots
{
    uint64_t unk00, unk08;
    unsigned int slotCount;         // 0x10
};
class CombatInventory
{
public:
    unsigned int GetEquipSlotCount() const;

    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40, unk48, unk50, unk58;
    uint64_t unk60, unk68, unk70, unk78, unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8;
    CombatInventorySlots* slots;    // 0xe0
};

// Number of child branches the equip part of the combat behavior tree starts: one without slot data.
unsigned int CombatInventory::GetEquipSlotCount() const
{
    return slots ? slots->slotCount : 1;
}
}   // namespace ns_CombatInventory_GetEquipSlotCount

// @f4 0x1410df350
namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorActionTree {
struct Object
{
    uint8_t pad0[0x18];
    int field;
};

Object* BSTSingletonImplicit_QInstance_CombatBehaviorActionTree();

int CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorActionTree()
{
    Object* obj = BSTSingletonImplicit_QInstance_CombatBehaviorActionTree();
    return obj->field;
}
}   // namespace ns_CombatBehaviorStaticBlackboardBase_GetMemberSize_CombatBehaviorActionTree

// @f4 0x1410df370
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_GetObjectExtraSize {
struct UnkStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

extern "C" UnkStruct* BSTSingletonImplicit_QInstance_CombatBehaviorActionTree();

extern "C" uint32_t CombatBehaviorContext_CombatBehaviorEquipContext_GetObjectExtraSize()
{
    UnkStruct* ptr = BSTSingletonImplicit_QInstance_CombatBehaviorActionTree();
    uint32_t val = ptr->unk18;
    val += 3;
    val &= 0xfffffffc;
    return val;
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_GetObjectExtraSize

// @f4 0x1410df390
namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorActionTree {
extern int CombatBehaviorTreeConditionalNode_local_static_guard_13;
extern unsigned char CombatBehaviorTreeConditionalNode_type_13[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorActionTree();

void* CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorActionTree()
{
    if ((CombatBehaviorTreeConditionalNode_local_static_guard_13 & 1) == 0)
    {
        CombatBehaviorTreeConditionalNode_local_static_guard_13 = CombatBehaviorTreeConditionalNode_local_static_guard_13 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeConditionalNode_type_13, "CombatBehaviorTreeConditionalNode");
        atexit_atonexit(atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorActionTree);
    }
    return CombatBehaviorTreeConditionalNode_type_13;
}
}   // namespace ns_CombatBehaviorTreeConditionalNode_GetType_CombatBehaviorActionTree

// @f4 0x1410df3f0
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorActionTree {
extern int CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2;
extern unsigned char CombatBehaviorTreeNodeEvaluateFunction_type_2[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorActionTree();

void* CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorActionTree()
{
    if ((CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2 & 1) == 0)
    {
        CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2 = CombatBehaviorTreeNodeEvaluateFunction_local_static_guard_2 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeEvaluateFunction_type_2, "CombatBehaviorTreeNodeEvaluateFunction");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorActionTree);
    }
    return CombatBehaviorTreeNodeEvaluateFunction_type_2;
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_GetType_CombatBehaviorActionTree

// @f4 0x1410df450
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorActionTree {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_47;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_39[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorActionTree()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_47 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_47 = CombatBehaviorTreeNodeObjectBase_local_static_guard_47 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_39, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree);
    }
    return CombatBehaviorTreeNodeObjectBase_type_39;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorActionTree

// @f4 0x1410df4b0
namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorActionTree_2 {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_46;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_38[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_2();

void* CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorActionTree_2()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_46 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_46 = CombatBehaviorTreeNodeObjectBase_local_static_guard_46 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_38, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_2);
    }
    return CombatBehaviorTreeNodeObjectBase_type_38;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_GetType_CombatBehaviorActionTree_2

// @f4 0x1410df510
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_48;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_40[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_3();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_48 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_48 = CombatBehaviorTreeNodeObjectBase_local_static_guard_48 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_40, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_3);
    }
    return CombatBehaviorTreeNodeObjectBase_type_40;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_GetType

// @f4 0x1410df570
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_49;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_41[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_4();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_49 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_49 = CombatBehaviorTreeNodeObjectBase_local_static_guard_49 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_41, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_4);
    }
    return CombatBehaviorTreeNodeObjectBase_type_41;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_GetType

// @f4 0x1410df5d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetType {
extern int CombatBehaviorTreeNodeObjectBase_local_static_guard_50;
extern unsigned char CombatBehaviorTreeNodeObjectBase_type_42[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_5();

void* CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetType()
{
    if ((CombatBehaviorTreeNodeObjectBase_local_static_guard_50 & 1) == 0)
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_50 = CombatBehaviorTreeNodeObjectBase_local_static_guard_50 | 1;
        BSFixedString_ctor_char(CombatBehaviorTreeNodeObjectBase_type_42, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_5);
    }
    return CombatBehaviorTreeNodeObjectBase_type_42;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_GetType

// @f4 0x1410df630
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetType {
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_51;
extern BSFixedString CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_6_address();
int atexit_atonexit(void (*func)());

// src: STRING "CombatBehaviorTreeNodeObject" (function-local static type name)
BSFixedString* GetCombatBehaviorTreeNodeObjectString()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_51 & 1)) {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_51 |= 1;
        BSFixedString_ctor_char(&CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_6_address);
    }
    return &CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetClassType_type;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_GetType

// @f4 0x1410df690
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_GetType {
struct FixedString
{
    const char* text;
};

extern FixedString CombatBehaviorTreeNodeObjectBase_type_37;
extern uint32_t CombatBehaviorTreeNodeObjectBase_local_static_guard_45;

void BSFixedString_ctor_char(FixedString* destination, const char* text);
void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_7();
int atexit_atonexit(void (*cleanup)());

FixedString* CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_GetType()
{
    if (!(CombatBehaviorTreeNodeObjectBase_local_static_guard_45 & 1))
    {
        CombatBehaviorTreeNodeObjectBase_local_static_guard_45 |= 1;
        FixedString* name = &CombatBehaviorTreeNodeObjectBase_type_37;
        BSFixedString_ctor_char(name, "CombatBehaviorTreeNodeObject");
        atexit_atonexit(atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorActionTree_7);
    }
    return &CombatBehaviorTreeNodeObjectBase_type_37;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_GetType

// @f4 0x1410df6f0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree {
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
enum COMBAT_WEAPON_TYPE { kCOMBAT_WEAPON_TYPE };
class CombatInventoryItem;
template<class T> class NiPointer {
public:
    T* pObject;
    operator T*() const { return pObject; }
};
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
    template<class U> operator U() const;
};
template<class F, class E> class CombatBehaviorFunc1 {
public:
    F Function;
    E Arg1;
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
// src: PC_PDB_2019 0x1410df6f0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorFunc1<COMBAT_WEAPON_TYPE (*)(const CombatInventoryItem*), CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, const NiPointer<CombatInventoryItem>& (CombatBehaviorEquipContext::*)() const> > > > >::GetValue() const {
    return Value.Expression.Function((CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Arg1.Expression.Function)());
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree

// @f4 0x1410df750
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree_2 {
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
struct CombatInventoryItem { public: enum TYPE { kTYPE }; };
class CombatBehaviorEquipContext {};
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
// src: PC_PDB_2019 0x1410df750
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, CombatInventoryItem::TYPE (CombatBehaviorEquipContext::*)() const> > >::GetValue() const {
    return (CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree_2

// @f4 0x1410df7a0
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree_3 {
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
class CombatBehaviorEquipContext {};
template<class Context, class FunctionType> class CombatBehaviorMemberFunc {
public:
    FunctionType Function;
    template<class T> operator T() const;
};
struct OpNot {};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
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
// src: PC_PDB_2019 0x1410df7a0
template<>
unsigned int CombatBehaviorTreeValueNodeT<unsigned int, CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorEquipContext, bool (CombatBehaviorEquipContext::*)()>, OpNot > > >::GetValue() const {
    return !(CurrentBehaviorContext<CombatBehaviorEquipContext>()->*Value.Expression.Operand.Function)();
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree_3

// @f4 0x1410df800
namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_GetValue {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_GetValue(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_unsigned_int_COMBAT_WEAPON_TYPE_GetValue

// @f4 0x1410df810
namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree_4 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_CombatBehaviorTreeValueNodeT_GetValue_CombatBehaviorActionTree_4

// @f4 0x1410df820
namespace ns_CombatBehaviorChildSelector_ValueChildSelector_LoadGame {
// Does nothing (an empty override or callback).
void CombatBehaviorChildSelector_ValueChildSelector_LoadGame()
{
}
}   // namespace ns_CombatBehaviorChildSelector_ValueChildSelector_LoadGame

// @f4 0x1410df900
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree

// @f4 0x1410df930
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree_2 {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
	char pad08[0x4];
	unsigned int uc;
	char pad10[0x110];
	unsigned int u120;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void CombatBehaviorDynamicConditionalNode_ctor(unsigned __int64, float);
void CombatBehaviorDynamicConditionalNode_LoadGame(unsigned __int64, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree_2(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x10;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	unsigned __int64 v2 = (unsigned __int64)v1 + apArg1->u0;
	if ((v2))
	{
	CombatBehaviorDynamicConditionalNode_ctor(v2, 0.0f);
	}
	CombatBehaviorDynamicConditionalNode_LoadGame((unsigned __int64)apArg1->u120 + apArg1->u0, auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree_2

// @f4 0x1410df990
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_LoadGame

// @f4 0x1410df9c0
namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree_3 {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree_3(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_LoadGame_CombatBehaviorActionTree_3

// @f4 0x1410df9f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_LoadGame

// @f4 0x1410dfa20
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_LoadGame {
void CombatBehaviorStack_CheckBuffer(void*, int);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_LoadGame(void* apArg1, void* apArg2)
{
    int offset = *(int*)((uintptr_t)apArg2 + 0xc);
    offset += 4;
    CombatBehaviorStack_CheckBuffer(apArg2, offset);
    *(int*)((uintptr_t)apArg2 + 0xc) = offset;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_LoadGame

// @f4 0x1410dfa50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_LoadGame {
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
	unsigned int u18;
	char pad1c[0x4];
	unsigned int u20;
};

void CombatBehaviorStack_CheckBuffer(Arg1*, unsigned int);
void BSTArrayHeapAllocator_ctor(Blob1*);
void BSTArrayBase_ctor(void*);
void CombatBehaviorSpawnParallel_LoadGame(Blob2*, unsigned __int64);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_LoadGame(void*, Arg1* apArg1, unsigned __int64 auiArg2)
{
	unsigned int v0 = apArg1->uc + 0x28;
	CombatBehaviorStack_CheckBuffer(apArg1, v0);
	unsigned int v1 = apArg1->uc;
	apArg1->uc = v0;
	Blob1* v2 = (Blob1*)((char*)apArg1->u0 + (unsigned __int64)v1);
	if (v2)
	{
	BSTArrayHeapAllocator_ctor(v2);
	BSTArrayBase_ctor(&v2->k10);
	v2->u18 = 0;
	v2->u20 = 2;
	}
	CombatBehaviorSpawnParallel_LoadGame((Blob2*)((char*)apArg1->u0 + (unsigned __int64)apArg1->u120), auiArg2);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_LoadGame

// @f4 0x1410dfad0
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorActionTree {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorActionTree();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_31;
extern uint32_t BSTSingletonImplicit_local_static_guard_37;
extern SingletonArray BSTSingletonImplicit_instance_31;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_31;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_31, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_31;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_37 & 1)) {
        BSTSingletonImplicit_local_static_guard_37 |= 1;
        BSTSingletonImplicit_instance_31.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorActionTree);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_31 = 2;
    }
    return &BSTSingletonImplicit_instance_31;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorActionTree

// @f4 0x1410dfbc0
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorEquipContext_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorEquipContext_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_SaveGame

// @f4 0x1410dfbe0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree

// @f4 0x1410dfbf0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree_2 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorDynamicConditionalNode_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree_2(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorDynamicConditionalNode_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree_2

// @f4 0x1410dfc10
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_SaveGame

// @f4 0x1410dfc20
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree_3 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree_3()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorActionTree_3

// @f4 0x1410dfc30
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_SaveGame

// @f4 0x1410dfc40
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_SaveGame

// @f4 0x1410dfc50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorSpawnParallel_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorSpawnParallel_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_SaveGame

// @f4 0x1410dfc70
namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Update {
// Does nothing (an empty override or callback).
void CombatBehaviorContext_CombatBehaviorEquipContext_Update()
{
}
}   // namespace ns_CombatBehaviorContext_CombatBehaviorEquipContext_Update

// @f4 0x1410dfc80
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorActionTree {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// src: PC_PDB_2019 0x1410dfc80
// CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee,
// bool (CombatBehaviorContextFlee::*)() const> > >::Update

// The game keeps the active behavior context holder in a thread-local pointer (its .tls offset is 0x8f0).
extern "C" __declspec(thread) void* CombatBehaviorController_pCurrentThread_global;

class CombatBehaviorThread;
class CombatBehaviorTreeNode;

// The context the expression evaluates: an empty base is enough, the code only calls a stored member function on it.
class CombatBehaviorContextFlee {
public:
    bool IsFleeing() const;
};

// One entry of the context table: the low dword pair is unused here, the offset at +8 locates the context.
struct ContextEntry {
    uint64_t unk00;
    uint32_t offset;
    uint32_t unk0C;
};

// The context table: a base address the entry offsets are relative to, a flag word and the entry storage, which is
// either inline at +0x18 or a heap block whose pointer sits there.
struct ContextTable {
    uint8_t* base;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t flags;
    uint32_t unk14;
    union {
        ContextEntry* pHeap;
        ContextEntry inlineEntries[1];
    };
};

// The thread-local holder: the table pointer and the index of the context in use.
struct ContextHolder {
    uint8_t unk00[0x128];
    ContextTable* pTable;
    uint32_t index;
};

// The stored evaluation target of the expression.
template <class TContext, class TFunc>
class CombatBehaviorMemberFunc {
public:
    bool Evaluate(TContext* apContext) const { return (apContext->*pFunc)(); }

    TFunc pFunc;
};

// The expression wrapping the member function call.
template <class TMemberFunc>
class CombatBehaviorExpression {
public:
    template <class TContext>
    bool Evaluate(TContext* apContext) const { return m_MemberFunc.Evaluate(apContext); }

    TMemberFunc m_MemberFunc;
};

class CombatBehaviorThread {
public:
    void Ascend();

    uint8_t unk00[0x138];
    const CombatBehaviorTreeNode* pCurrentNode;   // 0x138
    const CombatBehaviorTreeNode* pPreviousNode;  // 0x140
    uint32_t eStatus;                             // 0x148
};

class CombatBehaviorTreeNode {
public:
    uint8_t unk00[0x20];
};

template <class TExpression>
class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    virtual void Update(CombatBehaviorThread* apThread) const;

    TExpression Expression;
};

template <class TExpression>
void CombatBehaviorTreeNodeEvaluateFunction<TExpression>::Update(CombatBehaviorThread* apThread) const
{
    const CombatBehaviorTreeNode* pCurrentNode = apThread->pCurrentNode;
    ContextHolder* pHolder = static_cast<ContextHolder*>(CombatBehaviorController_pCurrentThread_global);
    uint32_t uiIndex = pHolder->index;
    ContextTable* pTable = pHolder->pTable;
    ContextEntry* pEntries = (pTable->flags & 0x80000000u) ? pTable->inlineEntries : pTable->pHeap;
    CombatBehaviorContextFlee* pContext = reinterpret_cast<CombatBehaviorContextFlee*>(pTable->base + pEntries[uiIndex].offset);
    if (!Expression.Evaluate(pContext))
        apThread->eStatus = 1;
    if (pCurrentNode == apThread->pCurrentNode)
        apThread->Ascend();
}

template class CombatBehaviorTreeNodeEvaluateFunction<
    CombatBehaviorExpression<CombatBehaviorMemberFunc<CombatBehaviorContextFlee, bool (CombatBehaviorContextFlee::*)() const> > >;
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorActionTree

// @f4 0x1410dfd10
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorActionTree {
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorActionTree()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorActionTree

// @f4 0x1410dfd40
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorActionTree_2 {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDynamicConditionalNode_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorActionTree_2(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorActionTree_2(BehaviorThread* thread)
{
    CombatBehaviorDynamicConditionalNode_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorActionTree_2

// @f4 0x1410dfd50
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update(BehaviorThread* thread)
{
    CombatBehaviorEquipObject_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Update

// @f4 0x1410dfd60
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipObject_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update(BehaviorThread* thread)
{
    CombatBehaviorEquipObject_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipRangedWeapon_Update

// @f4 0x1410dfd70
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEquipSpell_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update(BehaviorThread* thread)
{
    CombatBehaviorEquipSpell_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Update

// @f4 0x1410dfd80
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Update {
struct CombatBehaviorThread;

// The behavior-tree thread this OS thread is running, a thread-local pointer.
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

void CombatBehaviorThread_Ascend_void(CombatBehaviorThread* thread);

// The node is finished, so the running behavior thread goes back to its parent node.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Update()
{
    CombatBehaviorThread_Ascend_void(CombatBehaviorController_pCurrentThread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Update

// @f4 0x1410dfdb0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorParallel_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update(BehaviorThread* thread)
{
    CombatBehaviorParallel_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Update

// @f4 0x1410dfdc0
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorActionTree {
// Thread-local slot that caches the current equip context node.
// src: reasoned name from the behavior-tree context-node role
extern "C" __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;

// CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorActionTree: behavior-tree equip-context node hook (virtual slot 10).
// src: RTTI (?$CombatBehaviorTreeCreateContextNode@VCombatBehaviorEquipContext)
void CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorActionTree()
{
    void* context = CombatBehaviorController_pCurrentThread;
    CombatBehaviorController_pCurrentThread = context;
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorActionTree

// @f4 0x1410dfdf0
namespace ns_CombatBehaviorChildSelector_ValueChildSelector_Validate {
bool CombatBehaviorNode_Validate(void* apThis);
bool ValueChildSelector_Validate(void* apThis);

bool CombatBehaviorChildSelector_ValueChildSelector_Validate(void* apThis)
{
	bool bA = CombatBehaviorNode_Validate(apThis);
	if (!ValueChildSelector_Validate(apThis))
		bA = false;
	return bA;
}
}   // namespace ns_CombatBehaviorChildSelector_ValueChildSelector_Validate

// @f4 0x1410dfe30
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorActionTree {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorActionTree: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorActionTree(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorActionTree

// @f4 0x1410dfe40
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate {
// CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorEquipContext_Validate

// @f4 0x1410dfe50
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree {
// CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree: a filter's test of an object: true when both CombatBehaviorNode_Validate and ValueChildSelector_Validate accept it (both are
// always asked). The filter's own fields are not used. The filter and the object are private stand-ins in own words.

struct TestedObject;

bool CombatBehaviorNode_Validate(TestedObject* object);
bool ValueChildSelector_Validate(TestedObject* object);

struct ObjectFilter
{
    bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree(TestedObject* object);
};

bool ObjectFilter::CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree(TestedObject* object)
{
    bool accepted = CombatBehaviorNode_Validate(object);
    if (!ValueChildSelector_Validate(object))
        accepted = false;
    return accepted;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree

// @f4 0x1410dfe90
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree_2 {
extern void CombatBehaviorDynamicConditionalNode_Validate(void* value);

void CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree_2(void*, void* value)
{
    CombatBehaviorDynamicConditionalNode_Validate(value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree_2

// @f4 0x1410dfea0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Validate {
class CombatBehaviorEquipObject;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipObject>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipObject_Validate

// @f4 0x1410dfeb0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree_3 {
class CombatBehaviorEquipRangedWeapon;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree_3(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipRangedWeapon>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorActionTree_3

// @f4 0x1410dfec0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Validate {
class CombatBehaviorEquipSpell;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEquipSpell>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEquipSpell_Validate

// @f4 0x1410dfed0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Validate {
class CombatBehaviorPause;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorPause>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorPause_Validate

// @f4 0x1410dfee0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Validate {
class CombatBehaviorSpawnParallel;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorSpawnParallel>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorNode_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorSpawnParallel_Validate
