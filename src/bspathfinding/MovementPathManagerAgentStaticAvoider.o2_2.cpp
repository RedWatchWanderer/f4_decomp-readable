// Functions of bspathfinding/MovementPathManagerAgentStaticAvoider in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x14252e230
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_MovementPathManagerAgentStaticAvoider_dtor {
#define BSTARRAY_SPECIAL_MEMBERS

struct MovementAgent {
    virtual void A0();
    void* data_[2];
};
struct IMovementPathManagerAgent {
    virtual void P0();
};
struct MovementPathManagerAgent : MovementAgent, IMovementPathManagerAgent {
    virtual ~MovementPathManagerAgent() throw();
};
struct IPipelineStageInterface {
    virtual void Stage0();
};
void IMovementInterface_dtor(IPipelineStageInterface* stage) throw();
struct IMovementQueryStaticAvoider : IPipelineStageInterface {
    virtual ~IMovementQueryStaticAvoider() { IMovementInterface_dtor(this); }
    virtual void Q0();
};
struct IMovementSetStaticAvoider : IPipelineStageInterface {
    virtual ~IMovementSetStaticAvoider() { IMovementInterface_dtor(this); }
    virtual void S0();
};
struct MovementErrorTracker {
    ~MovementErrorTracker() throw();
    char state_[56];
};
struct IMovementControllerRegisterInterface {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Unregister(const void* key);
};
struct BSPathingRequest {
    virtual ~BSPathingRequest();
    int refCount;
};
struct BSTSmallArrayHeapAllocatorCore {
    void Deallocate() throw();
    uint32_t capacity;
    uint32_t pad_;
    union {
        void* heapData;
        char localData[40];
    };
};
struct BSPathingAvoidNode {
    char data_[40];
};
struct AvoidNodeArray : BSTSmallArrayHeapAllocatorCore, BSTArrayBase {
    ~AvoidNodeArray()
    {
        void* items = (capacity & 0x80000000) ? (void*)localData : heapData;
        if (items) {
            Deallocate();
            size = 0;
        }
    }
};
extern char IMovementQueryStaticAvoider_TypeString[], IMovementSetStaticAvoider_TypeString[];
void DestroyMovementPathManagerAgent(MovementPathManagerAgent* agent);

struct MovementPathManagerAgentStaticAvoider : MovementPathManagerAgent, IMovementQueryStaticAvoider, IMovementSetStaticAvoider {
    ~MovementPathManagerAgentStaticAvoider() throw();
    unsigned int MyID;
    IMovementControllerRegisterInterface* pRegisterInterface;
    MovementErrorTracker ErrorTracker;
    AvoidNodeArray AvoidNodes;
    BSPathingRequest* spRequest;
};

// src: PC_PDB_2019 0x14252e230
MovementPathManagerAgentStaticAvoider::~MovementPathManagerAgentStaticAvoider() throw()
{
    if (pRegisterInterface) {
        pRegisterInterface->Unregister(IMovementQueryStaticAvoider_TypeString);
        pRegisterInterface->Unregister(IMovementSetStaticAvoider_TypeString);
        pRegisterInterface = 0;
    }
    BSPathingRequest* request = spRequest;
    if (request && _InterlockedDecrement((long*)&request->refCount) == 0)
        delete request;
}
}   // namespace ns_MovementPathManagerAgentStaticAvoider_dtor
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
