#include "f4_common.h"

// addr: 0x14089b9f0
// src: PC_PDB_2019 0x14089b9f0
// src: public symbol name, PC_PDB_2019 0x14089b9f0
// CombatBehaviorTreeCreateContextNode<CombatBehaviorContextThrow>::Enter

class LocalCombatBehaviorContextThrow;
class LocalCombatBehaviorStack;
class LocalCombatBehaviorThread;

inline void* operator new(size_t, void* p) { return p; }
inline void operator delete(void*, void*) {}

struct LocalCombatStaticBlackboardMemberArray
{
    char pad00[0x18];
    unsigned int size;
};

struct LocalBGSObjectInstance
{
    void* object;
    void* instanceData;
};

// BSTSingletonImplicit<CombatStaticBlackboardMemberArray<...> >::QInstance
LocalCombatStaticBlackboardMemberArray& BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow();
// CombatBehaviorStack::CheckBuffer
void CombatBehaviorStack_CheckBuffer(LocalCombatBehaviorStack* stack, unsigned int size);
// CombatStaticBlackboard<...>::CombatStaticBlackboard
void* CombatStaticBlackboard_ctor_CombatBehaviorContextThrow(LocalCombatBehaviorContextThrow* board);
// BGSObjectInstance::BGSObjectInstance
void* BGSObjectInstance_ctor_TESForm(LocalBGSObjectInstance* instance, void* form, void* data);
// CombatBehaviorThread::Descend
void CombatBehaviorThread_Descend_uint(LocalCombatBehaviorThread* thread, unsigned int child);

struct BGSObjectInstanceInit : public LocalBGSObjectInstance
{
    BGSObjectInstanceInit(void* form, void* data) throw() { BGSObjectInstance_ctor_TESForm(this, form, data); }
};

struct LocalCombatStaticBlackboard
{
    LocalCombatStaticBlackboard() throw() { CombatStaticBlackboard_ctor_CombatBehaviorContextThrow((LocalCombatBehaviorContextThrow*)this); }
};

class LocalCombatBehaviorContextThrow : public LocalCombatStaticBlackboard
{
public:
    LocalCombatBehaviorContextThrow() throw() : target(0), weapon(0, 0), handle(0xffffffff), time(-3.402823466e+38F) {}
    void* target;
    BGSObjectInstanceInit weapon;
    unsigned int handle;
    float time;
};

class LocalCombatBehaviorStack
{
public:
    char* Allocate(unsigned int size)
    {
        unsigned int end = used + size;
        CombatBehaviorStack_CheckBuffer(this, end);
        unsigned int start = used;
        used = end;
        return buffer + start;
    }
    char* buffer;
    unsigned int capacity;
    unsigned int used;
};

struct CombatBehaviorContextIndex
{
    CombatBehaviorContextIndex(unsigned int v) : value(v) {}
    unsigned int value;
    unsigned int reserved;
};

struct CombatBehaviorContextFrame
{
    CombatBehaviorContextFrame(LocalCombatBehaviorThread* t, unsigned int i) : thread(t), index(i) {}
    LocalCombatBehaviorThread* thread;
    CombatBehaviorContextIndex index;
};

class LocalCombatBehaviorThread
{
public:
    LocalCombatBehaviorStack stack;
    char pad10[0x108];
    unsigned int depth;
    char pad11c[0xc];
    CombatBehaviorContextFrame frame;
    char pad138[0x10];
    int state;
};

class LocalCombatBehaviorTreeCreateContextNode
{
public:
    void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Enter(LocalCombatBehaviorThread* apThread) const;
};

// Pushes a fresh throw context and the previous context frame onto the thread stack, then descends.
void LocalCombatBehaviorTreeCreateContextNode::CombatBehaviorTreeCreateContextNode_CombatBehaviorContextThrow_Enter(LocalCombatBehaviorThread* apThread) const
{
    unsigned int size = (BSTSingletonImplicit_QInstance_CombatBehaviorContextThrow().size + 3) & ~3;
    size = (size + sizeof(LocalCombatBehaviorContextThrow)) & ~3;
    new (apThread->stack.Allocate(size)) LocalCombatBehaviorContextThrow;
    CombatBehaviorContextFrame* saved = (CombatBehaviorContextFrame*)apThread->stack.Allocate(sizeof(CombatBehaviorContextFrame));
    saved->thread = apThread->frame.thread;
    saved->index = apThread->frame.index;
    apThread->frame = CombatBehaviorContextFrame(apThread, apThread->depth - 1);
    if (apThread->state != 1)
        CombatBehaviorThread_Descend_uint(apThread, 0);
}
