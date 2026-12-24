// Functions of game/ai/combat/CombatBehaviorAvoidThreat in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <string.h>
#include "TESForm.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x1410f1210
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(rcx + 208, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1220
namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(rcx + 152, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1230
namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(rcx + 120, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1240
namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
// src: reasoned name

void* CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(void*, void*);

void* CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(char* rcx)
{
    return CombatPathRequest_Start_CombatPathingGoalPolicyAvoidThreat(rcx + 64, rcx);
}
}   // namespace ns_CombatPathT_StartRequest_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1250
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyAvoidThreat_CombatPathingSearchPolicyTunnel

// @f4 0x1410f12a0
namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyAvoidThreat {
struct Sub {
    virtual void U0(); virtual void U1(); virtual void U2(); virtual void U3();
    virtual void U4(); virtual void U5(); virtual void U6(); virtual void U7();
    virtual void U8();
    virtual bool Check(void* parent);
};
struct Obj {
    uint64_t pad0[0x118 / 8];
    void* unk118;
    uint64_t pad1[(0x170 - 0x120) / 8];
    Sub* unk170;
};
bool CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyAvoidThreat(Obj* self) {
    bool ok = (self->unk118 != 0);
    if (!ok && self->unk170->Check(self)) {
        ok = true;
    }
    return ok;
}
}   // namespace ns_CombatNavmeshSearchT_StartSearch_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1300
namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_Update {
// src: PC_PDB_2019 0x1410f1300 (declaration types; members are read and written at byte offsets)

class CombatBehaviorThread {
public:
    enum RESULT { kSucceeded = 0, kFailed = 1 };

    void Ascend();
    void SetFailed(bool failed);

    bool IsFailed() const { return result == kFailed; }

    uint8_t unk000[0x148];
    uint32_t result;  // 148
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;  // the combat behavior thread running on this thread
extern float AITimer_fTimer;                                     // current combat time

class NextChildSelector {
};

template <class T>
class CombatBehaviorFallbackSelector {
public:
    void Enter();

    void Update()
    {
        if (CombatBehaviorController_pCurrentThread->IsFailed()) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Enter();
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    }

    uint8_t unk00;      // 00
    T selector;         // 01
    uint32_t childIndex;  // 04
};

template <class T>
class CombatBehaviorImmediateFallbackSelector : public CombatBehaviorFallbackSelector<T> {
public:
    void Update();

    float startTime;  // 08
    float duration;   // 0C
};

template <>
void CombatBehaviorImmediateFallbackSelector<NextChildSelector>::Update()
{
    if (CombatBehaviorController_pCurrentThread->IsFailed() && !((duration + startTime) - AITimer_fTimer >= 0.0f)) {
        CombatBehaviorThread* thread = CombatBehaviorController_pCurrentThread;
        thread->SetFailed(true);
        thread->Ascend();
    } else {
        CombatBehaviorFallbackSelector<NextChildSelector>::Update();
    }
}
}   // namespace ns_CombatBehaviorImmediateFallbackSelector_NextChildSelector_Update

// @f4 0x1410f1390
namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextAvoidThreat {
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
    const void* pActiveNode;
    char pad140[8];
    int eStatus;
    void Ascend();
    void Descend(unsigned int auiChild);
};
extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;
inline CombatBehaviorThread* CombatBehaviorThread::Current(){return CombatBehaviorController_pCurrentThread;}
class CombatBehaviorContextAvoidThreat {};
struct OpNot {};
template<class Context, class F> class CombatBehaviorMemberFunc {
public:
    F Function;
};
template<class E, class Op> class CombatBehaviorUnaryExpression {
public:
    E Operand;
};
template<class E> class CombatBehaviorExpression {
public:
    E Expression;
};
template<class Context> inline Context* CurrentBehaviorContext() {
    CombatBehaviorThread::ObjectPtr c = CombatBehaviorThread::Current()->ContextPtr;
    return reinterpret_cast<Context*>(c.pThread->Stack.pBuffer + c.pThread->StackFrameArray.data()[c.uiStackIndex].offset);
}
struct CombatBehaviorTreeNode {
    virtual ~CombatBehaviorTreeNode();
    char pad08[0x20];
};
template<class E> class CombatBehaviorTreeNodeEvaluateFunction : public CombatBehaviorTreeNode {
public:
    E Value;
    virtual void Update(CombatBehaviorThread* apThread) const;
};
// src: PC_PDB_2019 0x1410f1390
template<>
void CombatBehaviorTreeNodeEvaluateFunction<CombatBehaviorExpression<CombatBehaviorUnaryExpression<CombatBehaviorMemberFunc<CombatBehaviorContextAvoidThreat, bool (CombatBehaviorContextAvoidThreat::*)()>, OpNot> > >::Update(CombatBehaviorThread* apThread) const {
    const void* pNode = apThread->pActiveNode;
    if (!(!(CurrentBehaviorContext<CombatBehaviorContextAvoidThreat>()->*Value.Expression.Operand.Function)()))
        apThread->eStatus = 1;
    if (pNode == apThread->pActiveNode)
        apThread->Ascend();
}
}   // namespace ns_CombatBehaviorTreeNodeEvaluateFunction_Update_CombatBehaviorContextAvoidThreat

// @f4 0x1410f1420
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorImmediateFallbackSelector {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorImmediateFallbackSelector_NextChildSelector_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorImmediateFallbackSelector(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorImmediateFallbackSelector(BehaviorThread* thread)
{
    CombatBehaviorImmediateFallbackSelector_NextChildSelector_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410f1430
namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatNewThreatEvent {
struct Ptr {
    unsigned __int64 m_base;
    char m_pad_0x8[0x118];
    unsigned m_off;
};

extern "C" void CombatBehaviorWaitForEventBase_Update_CombatNewThreatEvent(unsigned __int64, Ptr*);
void CombatBehaviorTreeNodeObjectBase_Update_CombatNewThreatEvent(int, Ptr* p) { CombatBehaviorWaitForEventBase_Update_CombatNewThreatEvent(p->m_off + p->m_base, p); }
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Update_CombatNewThreatEvent

// @f4 0x1410f1440
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorAvoidThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Update(BehaviorThread* thread)
{
    CombatBehaviorAvoidThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Update

// @f4 0x1410f1450
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Update {
extern float AITimer_fTimer;
extern __declspec(thread) uint32_t CombatBehaviorController_pCurrentThread;
extern void CombatBehaviorThread_Ascend(uint64_t);

void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Update(uint64_t argument1,int64_t *argument2)
{

  if (*(float *)((uint64_t)*(uint32_t *)(argument2 + 0x24) + 0x14 + *argument2) <=
      AITimer_fTimer - *(float *)((uint64_t)*(uint32_t *)(argument2 + 0x24) + 0x10 + *argument2)) {
    CombatBehaviorThread_Ascend((uint64_t)(*(uint64_t *)
                   &CombatBehaviorController_pCurrentThread));
    return;
  }
  return;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Update

// @f4 0x1410f14a0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorDodgeThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Update(BehaviorThread* thread)
{
    CombatBehaviorDodgeThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Update

// @f4 0x1410f14b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorEvadeThreat_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Update(BehaviorThread* thread)
{
    CombatBehaviorEvadeThreat_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Update

// @f4 0x1410f14c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Update {
// A combat behavior thread: its object stack and the offset of the current frame.
struct BehaviorThread {
    char* stack;           // 000
    char pad008[0x118];
    uint32_t frameOffset;  // 120
};
// Run the node's behavior object (CombatBehaviorGroundAttack) in the given frame.
void CombatBehaviorResetResource_Update(void* object);

// Stand-in for CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>.
struct BehaviorTreeNode {
    void CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Update(BehaviorThread* thread);
};

// src: RTTI - CombatBehaviorTreeNodeObjectBase<CombatBehaviorGroundAttack>, virtual function slot 4:
// forward to the behavior object in the thread's current frame.
void BehaviorTreeNode::CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Update(BehaviorThread* thread)
{
    CombatBehaviorResetResource_Update(thread->stack + thread->frameOffset);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Update

// @f4 0x1410f14d0
namespace ns_CombatBehaviorWaitForEventBase_Update_CombatNewThreatEvent {
class CombatNewThreatEvent;

class CombatBehaviorThread {
public:
    uint8_t unk00[0x148];
    int iStatus;
    uint32_t unk14c;
    uint32_t uiFlags;
    bool GetAscendingUpdate() const;
    void Ascend();
    void Descend(unsigned int);
    void SetFailed(bool);
    bool IsSucceeded() const { return iStatus == 1; }
};

extern __declspec(thread) CombatBehaviorThread* CombatBehaviorController_pCurrentThread;

template <class T>
class CombatFlagsT {
public:
    T flags;
    bool Get0() const { return (flags & 1) != 0; }
    bool Get1() const { return ((flags >> 1) & 1) != 0; }
};

class CombatBehaviorBranch {
public:
    uint32_t unk00;
};

template <class E>
class CombatBehaviorWaitForEvent;

template <class T, class E>
class CombatBehaviorWaitForEventBase : public CombatBehaviorBranch {
public:
    CombatFlagsT<unsigned int> Flags;
    void Update();
};

// src: PC_PDB_2019 0x1410f14d0
template <class T, class E>
void CombatBehaviorWaitForEventBase<T, E>::Update()
{
    CombatBehaviorThread* pThread = CombatBehaviorController_pCurrentThread;
    if (pThread->GetAscendingUpdate()) {
        const bool bSucc = CombatBehaviorController_pCurrentThread->IsSucceeded(); if ((bSucc && Flags.Get1()) || (!bSucc && Flags.Get0())) {
            CombatBehaviorController_pCurrentThread->SetFailed(false);
            Flags.flags |= 4;
            pThread->uiFlags |= 1;
        } else {
            CombatBehaviorController_pCurrentThread->Ascend();
        }
    } else {
        CombatBehaviorController_pCurrentThread->Descend(0);
    }
}

template void CombatBehaviorWaitForEventBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>, CombatNewThreatEvent>::Update();
}   // namespace ns_CombatBehaviorWaitForEventBase_Update_CombatNewThreatEvent

// @f4 0x1410f1580
namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAvoidThreat {
extern __declspec(thread) void* volatile CombatBehaviorController_pCurrentThread;
void CreateContextNode_AvoidThreat_SyncThreadSlot() { CombatBehaviorController_pCurrentThread = CombatBehaviorController_pCurrentThread; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_UpdateContext_CombatBehaviorContextAvoidThreat

// @f4 0x1410f15b0
namespace ns_CombatPathT_UpdateDestination_CombatBehaviorAvoidThreat {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatBehaviorAvoidThreat(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatBehaviorAvoidThreat

// @f4 0x1410f15e0
namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatSharedPathT_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1610
namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatCoveredPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1640
namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat {
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t state;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t flags;
};

void CombatPath_Restart(Obj* obj);
void CombatPath_SetState(Obj* obj, int arg);

static int GetMode(Obj* obj)
{
    if (obj->state == 2 && (obj->flags & 1))
        return 2;
    return 0;
}

void CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat(Obj* obj)
{
    switch (GetMode(obj)) {
    case 1:
        CombatPath_SetState(obj, 6);
        break;
    case 2:
        CombatPath_Restart(obj);
        break;
    }
}
}   // namespace ns_CombatPathT_UpdateDestination_CombatPath_CombatPathRequestGeneric_CombatPathingGoalPolicyAvoidThreat

// @f4 0x1410f1670
namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAvoidThreat {
// CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAvoidThreat: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAvoidThreat(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeConditionalNode_Validate_CombatBehaviorContextAvoidThreat

// @f4 0x1410f1680
namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAvoidThreat {
// CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAvoidThreat: true if the dword at 0x20 of arg2 equals 1.
// src: reasoned â€” cmp immediate + sete bool test on second arg (L34, Q4).
bool CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAvoidThreat(void* self, void* other) { return *(int*)((char*)other + 0x20) == 1; }
}   // namespace ns_CombatBehaviorTreeCreateContextNode_Validate_CombatBehaviorContextAvoidThreat

// @f4 0x1410f1690
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorImmediateFallbackSelector {
class NextChildSelector;

template <class T> class CombatBehaviorImmediateFallbackSelector;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorNode_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is above 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is above 0.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorImmediateFallbackSelector(CombatBehaviorTreeNodeObjectBase<CombatBehaviorImmediateFallbackSelector<NextChildSelector>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorNode_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatBehaviorImmediateFallbackSelector

// @f4 0x1410f16a0
namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatNewThreatEvent {
class CombatNewThreatEvent;

template <class T> class CombatBehaviorTreeNodeObjectBase;

template <class T> class CombatBehaviorWaitForEvent;

struct CombatBehaviorThread;

bool CombatBehaviorBranch_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 1

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 1.
bool CombatBehaviorTreeNodeObjectBase_Validate_CombatNewThreatEvent(CombatBehaviorTreeNodeObjectBase<CombatBehaviorWaitForEvent<CombatNewThreatEvent>>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorBranch_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_Validate_CombatNewThreatEvent

// @f4 0x1410f16b0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Validate {
class CombatBehaviorAvoidThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreat_Validate

// @f4 0x1410f16c0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Validate {
class CombatBehaviorAvoidThreatCover;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorAvoidThreatCover>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAvoidThreatCover_Validate

// @f4 0x1410f16d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Validate {
class CombatBehaviorDodgeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorDodgeThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorDodgeThreat_Validate

// @f4 0x1410f16e0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Validate {
class CombatBehaviorEvadeThreat;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorEvadeThreat>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorEvadeThreat_Validate

// @f4 0x1410f16f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Validate {
class CombatBehaviorResetResource;

template <class T> class CombatBehaviorTreeNodeObjectBase;

struct CombatBehaviorThread;

bool CombatBehaviorAction_Validate(CombatBehaviorThread* thread);  // whether the thread's state (+0x20) is 0

// src: RTTI (slot 8 of CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>'s vtable); the function's name is not known. It answers whether the thread's state (+0x20) is 0.
bool CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Validate(CombatBehaviorTreeNodeObjectBase<CombatBehaviorResetResource>* node, CombatBehaviorThread* thread)
{
    return CombatBehaviorAction_Validate(thread);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorResetResource_Validate

// @f4 0x1410f1700
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_begin

// @f4 0x1410f1720
namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_NiPointer_CombatThreat_BSTArrayHeapAllocator_end

// @f4 0x142abca50
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat

// @f4 0x142abca80
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAvoidThreat {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAvoidThreat()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatBehaviorAvoidThreat

// @f4 0x142abca90
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat

// @f4 0x142abcaa0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat

// @f4 0x142abcab0
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat

// @f4 0x142abcac0
namespace ns_init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatBehaviorAvoidThreat {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatBehaviorAvoidThreat()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatNewThreatEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatBehaviorAvoidThreat

// @f4 0x142abcae0
namespace ns_init_AvoidThreatTree {
// The global behavior tree object built here; only its vtable pointer is touched directly.  src: RTTI
struct CombatBehaviorTreeAvoidThreat {
    const void* const* vtable;
};

// the global tree instance
extern CombatBehaviorTreeAvoidThreat AvoidThreatTree;
// vtable of CombatBehaviorTreeAvoidThreat (src: RTTI)
extern const void* const CombatBehaviorTreeAvoidThreat_vftable[];

// CombatBehaviorTree base constructor (tree name).
void CombatBehaviorTree_ctor(void* tree, const char* name);
// destroys the global tree at exit
extern void atexit_AvoidThreatTree();
int atexit_atonexit(void (*func)());

// src: RTTI + STRING "AvoidThreat": dynamic initializer of the global CombatBehaviorTreeAvoidThreat
void InitCombatBehaviorTreeAvoidThreat()
{
    CombatBehaviorTree_ctor(&AvoidThreatTree, "AvoidThreat");
    AvoidThreatTree.vtable = CombatBehaviorTreeAvoidThreat_vftable;
    atexit_atonexit(atexit_AvoidThreatTree);
}
}   // namespace ns_init_AvoidThreatTree

// @f4 0x142abcb20
namespace ns_init_DEG_15_CombatBehaviorAvoidThreat {
extern float DEG_1_CombatBehaviorAvoidThreat;
extern float DEG_15_CombatBehaviorAvoidThreat;

// Derives one global setting from another at startup.
void init_DEG_15_CombatBehaviorAvoidThreat()
{
    DEG_15_CombatBehaviorAvoidThreat = DEG_1_CombatBehaviorAvoidThreat * 15.0f;
}
}   // namespace ns_init_DEG_15_CombatBehaviorAvoidThreat

// @f4 0x142abcb40
namespace ns_init_DEG_1_CombatBehaviorAvoidThreat {
extern float DEG_TO_RAD_CombatBehaviorAvoidThreat;
extern float DEG_1_CombatBehaviorAvoidThreat;

void init_DEG_1_CombatBehaviorAvoidThreat()
{
    DEG_1_CombatBehaviorAvoidThreat = DEG_TO_RAD_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_DEG_1_CombatBehaviorAvoidThreat

// @f4 0x142abcb60
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAvoidThreat {
extern unsigned char EmptyIdentifierSC_CombatBehaviorAvoidThreat[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAvoidThreat()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatBehaviorAvoidThreat, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_CombatBehaviorAvoidThreat

// @f4 0x142abcb70
namespace ns_init_autoRegisterCombatPathingGoalPolicyAvoidThreat {

struct StaticSlot {
    void* vtable;
};

int CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat();
void AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyAvoidThreat(StaticSlot* slot, int value);
void AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyAvoidThreat(StaticSlot* slot, int value);
void AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyAvoidThreat(StaticSlot* slot);
int atexit_atonexit(void (*callback)());
void atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat();

extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20;
extern StaticSlot autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_23;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_24;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatCoveredPath;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_25;
extern char AutoRegisterCombatPathingRequestGeneric_vftable_26;

// Static initialiser: sets up six registered slots and their vtables, then registers cleanup.
void init_autoRegisterCombatPathingGoalPolicyAvoidThreat() {
    AutoRegisterSmartPtrDerivedPathingType_ctor_CombatPathingGoalPolicyAvoidThreat(&autoRegisterCombatPathingGoalPolicyAvoidThreat, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat());
    AutoRegisterPathBuilderFactory_ctor_CombatPathingGoalPolicyAvoidThreat(&autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8, CombatPathingRequestGeneric_GetClassType_CombatPathingGoalPolicyAvoidThreat());
    AutoRegisterCombatPathingRequestGenericPath_ctor_CombatPathingGoalPolicyAvoidThreat(&autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10);
    autoRegisterCombatPathingGoalPolicyAvoidThreat.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_23;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_24;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatPath;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_CombatPathingGoalPolicyAvoidThreat_CombatCoveredPath;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_25;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28.vtable = &AutoRegisterCombatPathingRequestGeneric_vftable_26;
    atexit_atonexit(atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat);
}
}   // namespace ns_init_autoRegisterCombatPathingGoalPolicyAvoidThreat

// @f4 0x142abcc10
namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAvoidThreat {
extern float fHk2BSScaleSC_CombatBehaviorAvoidThreat;
extern float fBS2HkScaleSC_CombatBehaviorAvoidThreat;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAvoidThreat()
{
    fBS2HkScaleSC_CombatBehaviorAvoidThreat = 1.0f / fHk2BSScaleSC_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_CombatBehaviorAvoidThreat

// @f4 0x142abcc30
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat {
extern float DEG_15_CombatBehaviorAvoidThreat;
extern float fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat()
{
    fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat = DEG_15_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatBehaviorAvoidThreat

// @f4 0x142abcc50
namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAvoidThreat {
extern float DEG_1_CombatBehaviorAvoidThreat;
extern float fSmallAngleS_CombatBehaviorAvoidThreat;

void init_Movement_Constants_fSmallAngleS_CombatBehaviorAvoidThreat()
{
    fSmallAngleS_CombatBehaviorAvoidThreat = DEG_1_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatBehaviorAvoidThreat

// @f4 0x142abcc70
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAvoidThreat {
extern float DEG_1_CombatBehaviorAvoidThreat;
extern float fSmallAngleSpeedS_CombatBehaviorAvoidThreat;

void init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAvoidThreat()
{
    fSmallAngleSpeedS_CombatBehaviorAvoidThreat = DEG_1_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatBehaviorAvoidThreat

// @f4 0x142abcc90
namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAvoidThreat {
extern float fBS2HkScaleSC_CombatBehaviorAvoidThreat;
extern float vBS2HkScaleSC_CombatBehaviorAvoidThreat;
extern float vBS2HkScaleSC_m128_f32_1_CombatBehaviorAvoidThreat;
extern float vBS2HkScaleSC_m128_f32_2_CombatBehaviorAvoidThreat;

void init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAvoidThreat()
{
	vBS2HkScaleSC_CombatBehaviorAvoidThreat = fBS2HkScaleSC_CombatBehaviorAvoidThreat;
	vBS2HkScaleSC_m128_f32_1_CombatBehaviorAvoidThreat = fBS2HkScaleSC_CombatBehaviorAvoidThreat;
	vBS2HkScaleSC_m128_f32_2_CombatBehaviorAvoidThreat = fBS2HkScaleSC_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_CombatBehaviorAvoidThreat

// @f4 0x142abccc0
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAvoidThreat {
extern float fHk2BSScaleSC_CombatBehaviorAvoidThreat;
extern float vHk2BSScaleSC_CombatBehaviorAvoidThreat;
extern float vHk2BSScaleSC_m128_f32_1_CombatBehaviorAvoidThreat;
extern float vHk2BSScaleSC_m128_f32_2_CombatBehaviorAvoidThreat;

void init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAvoidThreat()
{
	vHk2BSScaleSC_CombatBehaviorAvoidThreat = fHk2BSScaleSC_CombatBehaviorAvoidThreat;
	vHk2BSScaleSC_m128_f32_1_CombatBehaviorAvoidThreat = fHk2BSScaleSC_CombatBehaviorAvoidThreat;
	vHk2BSScaleSC_m128_f32_2_CombatBehaviorAvoidThreat = fHk2BSScaleSC_CombatBehaviorAvoidThreat;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatBehaviorAvoidThreat

// @f4 0x142bebb00
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatBehaviorAvoidThreat

// @f4 0x142bebb60
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatBehaviorAvoidThreat

// @f4 0x142bebb70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatBehaviorAvoidThreat

// @f4 0x142bebb80
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatBehaviorAvoidThreat

// @f4 0x142bebb90
namespace ns_atexit_AvoidThreatTree {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char AvoidThreatTree;
void CombatBehaviorTree_dtor(void *object);

void atexit_AvoidThreatTree() { CombatBehaviorTree_dtor(&AvoidThreatTree); }
}   // namespace ns_atexit_AvoidThreatTree

// @f4 0x142bebba0
namespace ns_atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

extern unsigned char IPathBuilderFactoryBase_vftable[];
extern unsigned char IBSTCreator_BSPathingRequest_vftable[];
extern unsigned char IBSTCreator_CombatObjectBase_vftable[];
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20;
extern void* autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28;

void* atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat()
{
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_28 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_20 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_18 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_10 = IBSTCreator_CombatObjectBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat_at_8 = IPathBuilderFactoryBase_vftable;
    autoRegisterCombatPathingGoalPolicyAvoidThreat = IBSTCreator_BSPathingRequest_vftable;
    return IBSTCreator_BSPathingRequest_vftable;
}
}   // namespace ns_atexit_autoRegisterCombatPathingGoalPolicyAvoidThreat

// @f4 0x142bebbe0
namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat;
void BSTArray_DestructItems_CombatStaticBlackboardMemberBase(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat()
{
    if (BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat.heap.data) {
        BSTArray_DestructItems_CombatStaticBlackboardMemberBase(&BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat, 0, BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat.base.size);
        BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat.heap.Deallocate();
        BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat.base.size = 0;
    }
    BSTArrayBase_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat.base);
    BSTArrayHeapAllocator_dtor(&BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat.heap);
}
}   // namespace ns_atexit_BSTSingletonImplicit_instance_CombatBehaviorContextAvoidThreat

// @f4 0x142bebc40
namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat() { BSFixedString_dtor(&CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat); }
}   // namespace ns_atexit_CombatBehaviorTreeConditionalNode_type_CombatBehaviorContextAvoidThreat

// @f4 0x142bebc50
namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat() { BSFixedString_dtor(&CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeEvaluateFunction_type_CombatBehaviorContextAvoidThreat

// @f4 0x142bebc60
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorImmediateFallbackSelector

// @f4 0x142bebc70
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatNewThreatEvent

// @f4 0x142bebc80
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreat

// @f4 0x142bebc90
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorAvoidThreatCover

// @f4 0x142bebca0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorDodgeThreat

// @f4 0x142bebcb0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorEvadeThreat

// @f4 0x142bebcc0
namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource;
void BSFixedString_dtor(void *object);

void atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource() { BSFixedString_dtor(&CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource); }
}   // namespace ns_atexit_CombatBehaviorTreeNodeObjectBase_type_CombatBehaviorResetResource
