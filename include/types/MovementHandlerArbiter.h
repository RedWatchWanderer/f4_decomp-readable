// MovementHandlerArbiter: class
// src: PDB 1.10.155 type record (bases, members, virtual functions, member functions). Declarations only.
#pragma once
#include "f4_common.h"
#include "shared/IMovementHandlerAgent.h"
#include "BSTArray.h"
#include "types/MovementHandlerDebugData.h"
#include "types/MovementArbiter.h"
#include "BSTArray_inst.h"
#include "NiPointer.h"

template<class T0, class T1> class IMovementAgentDataTracker;
template<class T0, template<class> class T1> class BSTSmartPointer;
template<class T0> struct BSTSmartPointerIntrusiveRefCount;
class BSFixedString;
class BSPathingStreamRead;
class BSPathingStreamWrite;
class IMovementControllerRegisterInterface;
struct IMovementHandlerAgent;
class MovementAgent;
struct MovementHandlerOutputDataLargeDelta;
struct MovementHandlerOutputDataSmallDelta;
struct MovementHandlerUpdateDataLargeDelta;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementUpdateDataLargeDelta;
struct MovementUpdateDataSmallDelta;
class NiNode;

class MovementHandlerArbiter : public MovementArbiter
{
public:
    struct StateData;
    struct StateData
    {
    public:
        MovementHandlerDebugData DebugData;   // 0x0
    };   // size 0x2c
    // virtual functions of this class in vftable order
    virtual ~MovementHandlerArbiter();
    virtual const BSFixedString & GetPipelineStage() const;
    virtual const BSFixedString & GetArbiterType() const;
    virtual unsigned char GetArbiterSaveType() const;
    virtual void RegisterWithController(IMovementControllerRegisterInterface &);
    virtual void Activate();
    virtual void Init(BSPathingStreamRead &);
    virtual void UpdateSmallDelta(MovementUpdateDataSmallDelta &);
    virtual void UpdateLargeDelta(MovementUpdateDataLargeDelta &);
    virtual void UnregisterWithController();
    virtual void SaveGame(BSPathingStreamWrite &) const;
    virtual void LoadGame(BSPathingStreamRead &);
    virtual bool AddAgent(void *);   // const BSTSmartPointer<MovementAgent,BSTSmartPointerIntrusiveRefCount> &
    virtual bool RemoveAgent(void *);   // const BSTSmartPointer<MovementAgent,BSTSmartPointerIntrusiveRefCount> &
    virtual void RemoveAllAgents();
    MovementHandlerArbiter();
    static const BSFixedString & QClassArbiterType();
    static unsigned char QClassArbiterSaveType();
    void UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta &, MovementHandlerOutputDataSmallDelta &);
    void UpdateLargeDelta(const MovementHandlerUpdateDataLargeDelta &, MovementHandlerOutputDataLargeDelta &);
    void SetInDataTracker(IMovementAgentDataTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta> &);
    void SetOutDataTracker(IMovementAgentDataTracker<IMovementHandlerAgent,MovementHandlerOutputDataSmallDelta> &);
    MovementHandlerArbiter::StateData State;   // 0x18
    unsigned int MyID;   // 0x44
    BSTArray<IMovementHandlerAgent *,BSTArrayHeapAllocator> pAgentsA;   // 0x48
    IMovementControllerRegisterInterface * pRegisterInterface;   // 0x60
    NiPointer<NiNode> spDebugGeometry;   // 0x68
    IMovementAgentDataTracker<IMovementHandlerAgent,MovementHandlerUpdateDataSmallDelta> * pInDataTracker;   // 0x70
    IMovementAgentDataTracker<IMovementHandlerAgent,MovementHandlerOutputDataSmallDelta> * pOutDataTracker;   // 0x78
};   // size 0x80

static_assert(sizeof(MovementHandlerArbiter) == 0x80, "sizeof(MovementHandlerArbiter)");
static_assert(offsetof(MovementHandlerArbiter, State) == 0x18, "offsetof(MovementHandlerArbiter, State)");
static_assert(offsetof(MovementHandlerArbiter, MyID) == 0x44, "offsetof(MovementHandlerArbiter, MyID)");
static_assert(offsetof(MovementHandlerArbiter, pAgentsA) == 0x48, "offsetof(MovementHandlerArbiter, pAgentsA)");
static_assert(offsetof(MovementHandlerArbiter, pRegisterInterface) == 0x60, "offsetof(MovementHandlerArbiter, pRegisterInterface)");
static_assert(offsetof(MovementHandlerArbiter, spDebugGeometry) == 0x68, "offsetof(MovementHandlerArbiter, spDebugGeometry)");
static_assert(offsetof(MovementHandlerArbiter, pInDataTracker) == 0x70, "offsetof(MovementHandlerArbiter, pInDataTracker)");
static_assert(offsetof(MovementHandlerArbiter, pOutDataTracker) == 0x78, "offsetof(MovementHandlerArbiter, pOutDataTracker)");
