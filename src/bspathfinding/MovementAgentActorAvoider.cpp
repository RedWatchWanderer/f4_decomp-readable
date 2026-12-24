// Functions of bspathfinding/MovementAgentActorAvoider in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <stddef.h>
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <atomic>
#include <float.h>

// @f4 0x142543b50
namespace ns_IMovementQueryActorAvoidance_dtor {
struct Obj {
    void* m_value;
};

extern "C" char IMovementQueryActorAvoidance_vftable;
extern "C" void IMovementInterface_dtor(Obj*);
void IMovementQueryActorAvoidance_dtor(Obj* self) { self->m_value = &IMovementQueryActorAvoidance_vftable; IMovementInterface_dtor(self); }
}   // namespace ns_IMovementQueryActorAvoidance_dtor

// @f4 0x142543d00
namespace ns_MovementAgentActorAvoider_GetPipelineStageInterface {
class MovementAgentActorAvoider;

extern void* IMovementPathManagerAgent_StageString;  // an interface id
extern void* IMovementPlannerAgent_StageString;  // an interface id

// src: RTTI (slot 3 of MovementAgentActorAvoider's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x20 for IMovementPathManagerAgent_StageString, +0x18 for IMovementPlannerAgent_StageString, otherwise null.
void* MovementAgentActorAvoider_GetPipelineStageInterface(MovementAgentActorAvoider* object, void* const* id)
{
    void* key = *id;
    if (key == IMovementPathManagerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    if (key == IMovementPlannerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    return 0;
}
}   // namespace ns_MovementAgentActorAvoider_GetPipelineStageInterface

// @f4 0x142543d40
namespace ns_MovementAgentActorAvoider_RegisterWithController {
class MovementAgentActorAvoider;

extern const void* IMovementQueryActorAvoidance_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementAgentActorAvoider's vtable); the function's name is not known. Keeps the registry it is given at +0x38 and
// asks it (its second virtual function) for the interface IMovementQueryActorAvoidance_TypeString, stored at +0x28.
void MovementAgentActorAvoider_RegisterWithController(MovementAgentActorAvoider* object, Registry* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry**>(bytes + 0x38) = registry;
    registry->Find(&IMovementQueryActorAvoidance_TypeString, bytes + 0x28);
}
}   // namespace ns_MovementAgentActorAvoider_RegisterWithController

// @f4 0x142543d70
namespace ns_MovementAgentActorAvoider_UnregisterWithController {
// The name of the empty avoidance state.  src: reasoned name
extern "C" char IMovementQueryActorAvoidance_TypeString[];

// An avoidance object with a virtual release entry.  src: reasoned name
// (0x142543d70 is MovementAgentActorAvoider, virtual function slot 10)
struct AvoidanceObject
{
    virtual void unused00();
    virtual void unused08();
    virtual void unused10();
    virtual void unused18();
    virtual void SetName(const char* name);
};

// Actor avoidance state: a reference to an avoidance object at +0x38.
// src: RTTI (MovementAgentActorAvoider)
struct MovementAgentActorAvoider
{
    uint8_t unknown000[0x38];   // 0x00
    AvoidanceObject* target;    // 0x38

    void Reset();
};

// src: RTTI (MovementAgentActorAvoider, virtual function slot 10)
void MovementAgentActorAvoider::Reset()
{
    if (this->target != NULL) {
        this->target->SetName(IMovementQueryActorAvoidance_TypeString);
        this->target = NULL;
    }
}
}   // namespace ns_MovementAgentActorAvoider_UnregisterWithController

// @f4 0x142543db0
namespace ns_MovementAgentActorAvoider_Activate {
class MovementAgentActorAvoider;

struct Source {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementAgentActorAvoider's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x30.
void MovementAgentActorAvoider_Activate(MovementAgentActorAvoider* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x30) = (*reinterpret_cast<Source**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementAgentActorAvoider_Activate

// @f4 0x142543de0
namespace ns_MovementAgentActorAvoider_Init {
class IMovementParameters
{
public:
    virtual ~IMovementParameters();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04(uint32_t& handle) const;
};

// MovementAgent base first; the avoided actor's handle is kept at +0x68.
class MovementAgentActorAvoider
{
public:
    const void* const* vtable;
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
    uint32_t actorHandle;

    void Init(const IMovementParameters& source);
};

// Copies the actor handle reported by the source into this avoider.
void MovementAgentActorAvoider::Init(const IMovementParameters& source)
{
    uint32_t handle;
    source.Unk04(handle);
    actorHandle = handle;
}
}   // namespace ns_MovementAgentActorAvoider_Init

// @f4 0x142543e10
namespace ns_MovementAgentActorAvoider_GetAgentType {
extern int S4_MovementAgentActorAvoider;
extern unsigned char TypeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentActorAvoider_QClassAgentType_TypeString();

void* MovementAgentActorAvoider_GetAgentType()
{
    if ((S4_MovementAgentActorAvoider & 1) == 0)
    {
        S4_MovementAgentActorAvoider = S4_MovementAgentActorAvoider | 1;
        BSFixedString_ctor_char(TypeString, "Actor Avoider");
        atexit_atonexit(atexit_MovementAgentActorAvoider_QClassAgentType_TypeString);
    }
    return TypeString;
}
}   // namespace ns_MovementAgentActorAvoider_GetAgentType

// @f4 0x142543e70
namespace ns_MovementAgentActorAvoider_QClassAgentType {
extern int S4_MovementAgentActorAvoider;
extern unsigned char TypeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentActorAvoider_QClassAgentType_TypeString();

void* MovementAgentActorAvoider_QClassAgentType()
{
    if ((S4_MovementAgentActorAvoider & 1) == 0)
    {
        S4_MovementAgentActorAvoider = S4_MovementAgentActorAvoider | 1;
        BSFixedString_ctor_char(TypeString, "Actor Avoider");
        atexit_atonexit(atexit_MovementAgentActorAvoider_QClassAgentType_TypeString);
    }
    return TypeString;
}
}   // namespace ns_MovementAgentActorAvoider_QClassAgentType

// @f4 0x142543ed0
namespace ns_MovementAgentActorAvoider_GetAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentActorAvoider_GetAgentSaveType() { return 11; }
}   // namespace ns_MovementAgentActorAvoider_GetAgentSaveType

// @f4 0x142543ee0
namespace ns_MovementAgentActorAvoider_QClassAgentSaveType {
// Returns a fixed byte-sized constant.
unsigned char MovementAgentActorAvoider_QClassAgentSaveType() { return 11; }
}   // namespace ns_MovementAgentActorAvoider_QClassAgentSaveType

// @f4 0x142543ef0
namespace ns_MovementAgentActorAvoider_GetPlannerAgentType {
extern int S4_MovementAgentActorAvoider;
extern unsigned char TypeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentActorAvoider_QClassAgentType_TypeString();

void* MovementAgentActorAvoider_GetPlannerAgentType()
{
    if ((S4_MovementAgentActorAvoider & 1) == 0)
    {
        S4_MovementAgentActorAvoider = S4_MovementAgentActorAvoider | 1;
        BSFixedString_ctor_char(TypeString, "Actor Avoider");
        atexit_atonexit(atexit_MovementAgentActorAvoider_QClassAgentType_TypeString);
    }
    return TypeString;
}
}   // namespace ns_MovementAgentActorAvoider_GetPlannerAgentType

// @f4 0x142543f50
namespace ns_MovementAgentActorAvoider_GetPathManagerAgentType {
extern int S4_MovementAgentActorAvoider;
extern unsigned char TypeString[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementAgentActorAvoider_QClassAgentType_TypeString();

void* MovementAgentActorAvoider_GetPathManagerAgentType()
{
    if ((S4_MovementAgentActorAvoider & 1) == 0)
    {
        S4_MovementAgentActorAvoider = S4_MovementAgentActorAvoider | 1;
        BSFixedString_ctor_char(TypeString, "Actor Avoider");
        atexit_atonexit(atexit_MovementAgentActorAvoider_QClassAgentType_TypeString);
    }
    return TypeString;
}
}   // namespace ns_MovementAgentActorAvoider_GetPathManagerAgentType

// @f4 0x142543fb0
namespace ns_MovementAgentActorAvoider_UpdateSmallDelta {
struct Owner {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual bool IsActive();
};

struct Avoider {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Update(void* actor);
};

// src: RTTI (slot 2 of MovementAgentActorAvoider's vtable); the function's name is not known. While the owner (the
// pointer just before this base) is active, updates the avoider at +0x10 with the context's actor (+0x50).
void MovementAgentActorAvoider_UpdateSmallDelta(char* base, void* unused, char* context)
{
    Owner* owner = *reinterpret_cast<Owner**>(base - 8);
    if (owner->IsActive()) {
        reinterpret_cast<Avoider*>(base + 0x10)->Update(*reinterpret_cast<void**>(context + 0x50));
    }
}
}   // namespace ns_MovementAgentActorAvoider_UpdateSmallDelta

// @f4 0x142544000
namespace ns_MovementAgentActorAvoider_UpdateLargeDelta {
class MovementAgentActorAvoider;

void MovementAgentActorAvoider_UpdateLargeDelta(MovementAgentActorAvoider*)
{
}
}   // namespace ns_MovementAgentActorAvoider_UpdateLargeDelta

// @f4 0x142544010
namespace ns_MovementAgentActorAvoider_SetNewPath {
struct RenderResource
{
    virtual ~RenderResource();
    long references;
};

struct ResourcePtr
{
    RenderResource* resource;

    void Assign(RenderResource* replacement)
    {
        RenderResource* previous = resource;
        if (replacement != previous)
        {
            if (replacement)
                _InterlockedIncrement(&replacement->references);
            resource = replacement;
            if (previous && !_InterlockedDecrement(&previous->references))
                delete previous;
        }
    }
};

struct ResourceBinding
{
    uint64_t bindingState[4];
    ResourcePtr current;
};

void BSPathingRequest_RemoveAvoidNodes(RenderResource* resource, uint32_t state);

void MovementAgentActorAvoider_SetNewPath(ResourceBinding* binding, const ResourcePtr& source)
{
    binding->current.Assign(source.resource);
    BSPathingRequest_RemoveAvoidNodes(binding->current.resource, 2);
}
}   // namespace ns_MovementAgentActorAvoider_SetNewPath

// @f4 0x142544060
namespace ns_MovementAgentActorAvoider_PathManagerUpdate {
class BSPathingRequest;

class MovementActorAvoidanceParameters {
public:
  char pad0[0x18];
  unsigned Flags;
};
class MovementAvoidancePriority {
public:
  int iPriority;
  unsigned uiFlags;
};

extern MovementActorAvoidanceParameters &BSPathingRequest_QActorAvoidanceParameters(BSPathingRequest *self) throw();
extern bool MovementActorAvoidanceParameters_ShouldAvoidActor(const MovementActorAvoidanceParameters *self, unsigned int aiThisActorID,
                          const MovementAvoidancePriority &arThisActorPriority, unsigned int aiOtherActorID,
                          const MovementAvoidancePriority &arOtherActorPriority) throw();

extern bool bUseActorAvoidanceSC_uValue_str;
extern float fMaxTimeBlockedByActorsSC_uValue_str;
extern char IMovementQueryPathFollowing_TypeString[];
extern char IMovementPlannerSetArbitration_TypeString[];

struct AvoidActorInfo {
  NiPoint3 CurrentLocation, AvoidNodeLocation, MovementDirection;
  MovementAvoidancePriority Priority;
  unsigned iActorID;
  float fActorRadius, fTimeSinceLastCheck, fMovementSpeed;
  bool bTriggerRepath;
};

class IMovementPathManager {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void GetDistanceToStoppingPoint(float &arDistance) const;
};
class IMovementQuerySpeed {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual float GetSpeed() const;
};
class IMovementControllerRegisterInterface {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void *QueryInterface(const void *apID) const;
};

class IMovementState {
public:
  virtual void v0();
  virtual void v1();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void v8();
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual float GetWidth() const;
  virtual float GetLength() const;
  virtual float GetHeight() const;
  virtual void v15();
  virtual void v16();
  virtual void v17();
  virtual void v18();
  virtual void v19();
  virtual void v20();
  virtual void v21();
  virtual bool IsMoving() const;
};

struct MovementPathManagerUpdateData {
  float fTimeDelta;
};
struct MovementPathManagerAgentReturnData {
  int eResult;
};

class MovementAgent {
public:
  virtual ~MovementAgent();
  void *pAgentName;
  IMovementState *pMovementState;
};
class IMovementPlannerAgent { public: virtual ~IMovementPlannerAgent(); };
class IMovementPathManagerAgent {
public:
  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                 MovementPathManagerAgentReturnData &arReturnData) = 0;
};
class IMovementQueryActorAvoidance { public: virtual ~IMovementQueryActorAvoidance(); };

class MovementAgentActorAvoider : public MovementAgent, public IMovementPlannerAgent,
                                  public IMovementPathManagerAgent, public IMovementQueryActorAvoidance {
public:
  enum STATE { STATE_NONE };
  unsigned MyID;
  IMovementControllerRegisterInterface *pRegisterInterface;
  BSPathingRequest *spRequest;
  struct {
    AvoidActorInfo *data;
    unsigned capacity;
    unsigned pad;
    unsigned size;
  } AvoidActorsA;
  MovementAvoidancePriority Priority;
  STATE eState;

  virtual void PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                 MovementPathManagerAgentReturnData &arReturnData);
private:
  void UpdateAvoidActors(float afTimeDelta);
};

// src: PC_PDB_2019 0x142544060
void MovementAgentActorAvoider::PathManagerUpdate(const MovementPathManagerUpdateData &arUpdateData,
                                                  MovementPathManagerAgentReturnData &arReturnData) {
  arReturnData.eResult = 0;
  if (bUseActorAvoidanceSC_uValue_str && eState == STATE_NONE) {
    if (spRequest && (BSPathingRequest_QActorAvoidanceParameters(spRequest).Flags & 3) == 1)
      return;
    UpdateAvoidActors(arUpdateData.fTimeDelta);
    IMovementPathManager *pPathManager =
        pRegisterInterface ? static_cast<IMovementPathManager *>(pRegisterInterface->QueryInterface(IMovementQueryPathFollowing_TypeString)) : 0;
    float fdistanceToStopingPoint = 0.0f;
    if (pPathManager)
      pPathManager->GetDistanceToStoppingPoint(fdistanceToStopingPoint);
    if (fdistanceToStopingPoint > pMovementState->GetLength() * 0.5f) {
      for (unsigned i = 0; i < AvoidActorsA.size && arReturnData.eResult == 0; ++i) {
        AvoidActorInfo &rinfo = AvoidActorsA.data[i];
        if (MovementActorAvoidanceParameters_ShouldAvoidActor(&BSPathingRequest_QActorAvoidanceParameters(spRequest), MyID, Priority, rinfo.iActorID, rinfo.Priority)) {
          if (rinfo.bTriggerRepath) {
            arReturnData.eResult = 3;
          } else if (pMovementState->IsMoving() && pRegisterInterface) {
            IMovementQuerySpeed *pSpeed =
                static_cast<IMovementQuerySpeed *>(pRegisterInterface->QueryInterface(IMovementPlannerSetArbitration_TypeString));
            if (pSpeed) {
              float fMinSpeed = fMaxTimeBlockedByActorsSC_uValue_str;
              if (pSpeed->GetSpeed() > fMinSpeed)
                arReturnData.eResult = 4;
            }
          }
        }
      }
    }
  }
}
}   // namespace ns_MovementAgentActorAvoider_PathManagerUpdate

// @f4 0x142544610
namespace ns_MovementAgentActorAvoider_OnPathComplete {
struct Obj {
    char m_pad_0x0[0x28];
    void* m_guard;
    char m_pad_0x30[0x8];
    int m_value;
};

void MovementAgentActorAvoider_OnPathComplete(Obj* self) { if (self->m_guard) self->m_value = 0; }
}   // namespace ns_MovementAgentActorAvoider_OnPathComplete

// @f4 0x142544630
namespace ns_MovementAgentActorAvoider_ClearPath {
// A reference-counted engine object.  src: reasoned name
struct RefObject {
    void** vtbl;              // 0x00
    volatile long refCount;   // 0x08
};

// The owning object: the released reference, the array data and its size.
// src: reasoned name
struct Owner {
    unsigned char unknown000[0x20];
    RefObject* object;        // 0x20
    void* arrayData;          // 0x28
    unsigned char unknown030[8];
    uint32_t arraySize;       // 0x38
};

// Destroys the object through its first virtual.  src: reasoned name
typedef void (__fastcall* DeleteThisFn)(RefObject*, uint32_t);
struct RefVtbl {
    DeleteThisFn deleteThis;  // 0x00
};

// Drops the owned reference and empties the array bookkeeping.
// src: reasoned name
void MovementAgentActorAvoider_ClearPath(Owner* self)
{
    RefObject* object = self->object;
    if (object != NULL) {
        self->object = NULL;
        if (_InterlockedDecrement(&object->refCount) == 0)
            ((RefVtbl*)object->vtbl)->deleteThis(object, 1);
    }

    if (self->arrayData != NULL)
        self->arraySize = 0;
}
}   // namespace ns_MovementAgentActorAvoider_ClearPath

// @f4 0x142544680
namespace ns_MovementAgentActorAvoider_AreActorsToAvoidCloseBy {
struct Point {
  float x, y, z;
  float DistanceSquared(const Point &p) const {
    float dx = x - p.x, dy = y - p.y, dz = z - p.z;
    return dx * dx + dy * dy + dz * dz;
  }
};
struct ActorMotion;
struct MotionQueries {
  void (*baseMethods[3])();
  void (*getPosition)(ActorMotion *, Point &);
  void (*movementMethods[7])();
  float (*getRadius)(ActorMotion *);
};
struct ActorMotion {
  MotionQueries *queries;
};
struct AvoidanceObstacle {
  Point position;
  float motion[9];
  float radius;
  float parameters[3];
};
struct AvoidanceQuery {
  void *dispatch;
  void *state[2];
  void *active;
  AvoidanceObstacle *obstacles;
  unsigned capacity;
  unsigned allocation;
  unsigned count;
};
struct MovementAgentActorAvoider {
  void *dispatch;
  void *movementState;
  ActorMotion *actor;
  void *agentState[2];
  AvoidanceQuery query;
};

bool MovementAgentActorAvoider_AreActorsToAvoidCloseBy(AvoidanceQuery *query, float margin) {
  bool hit = query->active != 0;
  if (hit) {
    hit = false;
    MovementAgentActorAvoider *avoider =
        reinterpret_cast<MovementAgentActorAvoider *>(
            reinterpret_cast<char *>(query) -
            offsetof(MovementAgentActorAvoider, query));
    Point position;
    avoider->actor->queries->getPosition(avoider->actor, position);
    float radius = avoider->actor->queries->getRadius(avoider->actor);

    for (unsigned i = 0; i < query->count && !hit; ++i) {

      float reach = radius + margin + query->obstacles[i].radius;
      hit = query->obstacles[i].position.DistanceSquared(position) <
            reach * reach;
    }
  }
  return hit;
}
}   // namespace ns_MovementAgentActorAvoider_AreActorsToAvoidCloseBy

// @f4 0x142544b90
namespace ns_MovementAgentActorAvoider_SaveGame {
struct BSPathingRequest;   // src: PDB 1.10.155

// BSPathingStreamWrite vtable, the serialization entry points in slot order.  // src: PDB 1.10.155
struct BSPathingStreamWrite;
struct BSPathingStreamWriteVtbl {
    bool(__fastcall* DoWrite)(BSPathingStreamWrite*, const void*);
    bool(__fastcall* DoWrite_2)(BSPathingStreamWrite*, float);
    bool(__fastcall* DoWrite_3)(BSPathingStreamWrite*, unsigned __int64);
    bool(__fastcall* DoWrite_4)(BSPathingStreamWrite*, __int64);
    bool(__fastcall* DoWrite_5)(BSPathingStreamWrite*, unsigned int);
    bool(__fastcall* DoWrite_6)(BSPathingStreamWrite*, int);
    bool(__fastcall* DoWrite_7)(BSPathingStreamWrite*, unsigned __int16);
    bool(__fastcall* DoWrite_8)(BSPathingStreamWrite*, __int16);
    bool(__fastcall* DoWrite_9)(BSPathingStreamWrite*, unsigned __int8);
    bool(__fastcall* DoWrite_10)(BSPathingStreamWrite*, char);
    bool(__fastcall* DoWrite_11)(BSPathingStreamWrite*, bool);
    bool(__fastcall* DoWriteNumericID)(BSPathingStreamWrite*, unsigned int);
    bool(__fastcall* DoWritePathingRequest)(BSPathingStreamWrite*, const void*);
};

struct BSPathingStreamWrite {
    BSPathingStreamWriteVtbl* vtable;
};

struct AvoidActorInfo;   // src: PDB 1.10.155

// BSTArray<AvoidActorInfo,BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// src: PDB 1.10.155
struct MovementAvoidancePriority {
    unsigned int iPriority;
    unsigned int iTieBreaker;
};

// The members of MovementAgentActorAvoider this function touches.  // src: PDB 1.10.155
struct MovementAgentActorAvoider {
    char pad[0x40];
    BSPathingRequest* spRequest;          // +0x40 BSTSmartPointer<BSPathingRequest,BSTSmartPointerIntrusiveRefCount>
    AvoidActorInfoArray AvoidActorsA;     // +0x48
    MovementAvoidancePriority Priority;   // +0x60
    enum STATE {
        FULL_AVOIDANCE,
        ADD_AVOID_NODES_ONLY,
    };
    STATE eState;                         // +0x68
};

void AvoidActorInfo_Write(AvoidActorInfo* info, BSPathingStreamWrite* arStream);   // AvoidActorInfo::Write  // src: PDB 1.10.155
void MovementAvoidancePriority_Write(MovementAvoidancePriority* priority, BSPathingStreamWrite* arStream);  // MovementAvoidancePriority::Write  // src: PDB 1.10.155

// MovementAgentActorAvoider::SaveGame  // src: PDB 1.10.155
void MovementAgentActorAvoider_SaveGame(MovementAgentActorAvoider* thisPtr, BSPathingStreamWrite* arStream)
{
    arStream->vtable->DoWritePathingRequest(arStream, &thisPtr->spRequest);

    uint64_t count = thisPtr->AvoidActorsA.size;
    arStream->vtable->DoWrite_5(arStream, (unsigned int)count);
    if ((unsigned int)count != 0) {
        uint64_t offset = 0;
        do {
            AvoidActorInfo* info = (AvoidActorInfo*)((char*)thisPtr->AvoidActorsA.data + offset);
            AvoidActorInfo_Write(info, arStream);
            offset += 64;
            --count;
        } while (count != 0);
    }

    MovementAvoidancePriority_Write(&thisPtr->Priority, arStream);
    arStream->vtable->DoWrite_5(arStream, thisPtr->eState);
}
}   // namespace ns_MovementAgentActorAvoider_SaveGame

// @f4 0x142544c20
namespace ns_MovementAgentActorAvoider_LoadGame {
struct Stream
{
    typedef void (*Read)(Stream* stream, void* value);
    enum ReadSlot { ReadCount = 4, ReadIdentifier = 13 };
    const Read* dispatch;
};

struct Record
{
    uint8_t fields[64];
};

struct RecordArray
{
    Record* entries;
    uint32_t capacity;
    uint32_t growth;
    uint32_t count;
};

struct RecordBounds
{
    uint32_t first;
    uint32_t last;
};

void BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize(RecordArray* records, uint32_t count);
void AvoidActorInfo_Read(Record* record, Stream* input);
void MovementAvoidancePriority_Read(RecordBounds* bounds, Stream* input);

struct RecordCollection
{
    uint8_t collectionState[0x40];
    uint64_t identifier;
    RecordArray records;
    RecordBounds bounds;
    uint32_t revision;

    void MovementAgentActorAvoider_LoadGame(Stream* input);
};

void RecordCollection::MovementAgentActorAvoider_LoadGame(Stream* input)
{
    input->dispatch[Stream::ReadIdentifier](input, &identifier);
    uint32_t count;
    input->dispatch[Stream::ReadCount](input, &count);
    BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize(&records, count);
    for (uint32_t index = 0; index < count; ++index)
        AvoidActorInfo_Read(&records.entries[index], input);
    MovementAvoidancePriority_Read(&bounds, input);
    input->dispatch[Stream::ReadCount](input, &count);
    revision = count;
}
}   // namespace ns_MovementAgentActorAvoider_LoadGame

// @f4 0x1425453b0
namespace ns_FindAvoidInfoByNumericID {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
};
bool FindAvoidInfoByNumericID(const Record* record, unsigned int expected)
{
    return record->unk2c == expected;
}
}   // namespace ns_FindAvoidInfoByNumericID

// @f4 0x1425453c0
namespace ns_BSTArray_ConstructItems_AvoidActorInfo_BSScrapArrayAllocator {
struct MovementPoint {
    float x, y, z;
    MovementPoint(const MovementPoint &other) : x(other.x), y(other.y), z(other.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &other) : index(other.index), detail(other.detail) {}
};

struct MovementRecord {
    MovementPoint position;
    MovementPoint avoidanceDirection;
    MovementPoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameter;
    float elapsed;
    float threshold;
    unsigned char flags;
};

struct MovementRecordStorage {
    void *allocator;
    MovementRecord *data;
};

// src: reasoned from the movement avoidance update and array insertion
void ConstructAllocatedMovementAvoidanceRecords(MovementRecordStorage *storage, unsigned first, unsigned count,
                                       const MovementRecord &value) {
    MovementRecord *next = storage->data + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) MovementRecord(value);
}
}   // namespace ns_BSTArray_ConstructItems_AvoidActorInfo_BSScrapArrayAllocator

// @f4 0x1425456b0
namespace ns_BSTArray_ConstructItems_AvoidActorInfo {
struct MovementPoint {
    float x, y, z;
    MovementPoint(const MovementPoint &other) : x(other.x), y(other.y), z(other.z) {}
};

struct ObstacleKey {
    int index;
    unsigned detail;
    ObstacleKey(const ObstacleKey &other) : index(other.index), detail(other.detail) {}
};

struct MovementRecord {
    MovementPoint position;
    MovementPoint avoidanceDirection;
    MovementPoint direction;
    ObstacleKey obstacle;
    unsigned actorHandle;
    float parameter;
    float elapsed;
    float threshold;
    unsigned char flags;
};

// src: reasoned from the movement avoidance update and array insertion
void ConstructMovementAvoidanceRecords(MovementRecord **storage, unsigned first, unsigned count,
                                       const MovementRecord &value) {
    MovementRecord *next = *storage + first;
    for (unsigned i = 0; i < count; ++i, ++next)
        new (next) MovementRecord(value);
}
}   // namespace ns_BSTArray_ConstructItems_AvoidActorInfo

// @f4 0x142545c10
namespace ns_Find_AvoidActorInfo {
typedef uint64_t (*StoredCallback1)(uint64_t, uint64_t);

uint32_t Find_AvoidActorInfo(int64_t argument1,uint32_t *argument2,uint32_t argument3,uintptr_t argument4)

{
  uint32_t value1;
  char value2;
  uint32_t value3;

  value1 = *(uint32_t *)(argument1 + 0x18);
  value3 = 0xffffffff;
  while ((argument3 < value1 && (value3 == 0xffffffff))) {
    value2 = (char)(reinterpret_cast<StoredCallback1>(argument4)((uint64_t)((uint64_t)argument3 * 0x40 + *(int64_t *)(argument1 + 8)), (uint64_t)(*argument2)));
    if (value2 != '\0') {
      value3 = argument3;
    }
    argument3 = argument3 + 1;
  }
  return value3;
}
}   // namespace ns_Find_AvoidActorInfo

// @f4 0x142545c90
namespace ns_BSPathingStreamRead_Read_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator {
class DispatchInterface_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize(uint64_t, uint32_t);
uint64_t AvoidActorInfo_Read(uint64_t, uint64_t);

uint8_t BSPathingStreamRead_Read_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value321 = outputValue1;
    BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize(arg2, value321);
    const uint32_t value461 = outputValue1;
    uint32_t loopValue1 = 0;
    if (!(value461 <= 0)) {
        for (;;) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg2);
            AvoidActorInfo_Read(((static_cast<uint64_t>(loopValue1) << 6) + value611), arg1);
            loopValue1 = (loopValue1 + 1);
            const uint32_t value711 = outputValue1;
            if (!(loopValue1 < value711)) {
                break;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSPathingStreamRead_Read_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator

// @f4 0x142545cf0
namespace ns_BSPathingStreamRead_Read_MovementAvoidancePriority {
// src: reasoned name

void MovementAvoidancePriority_Read(void*, void*);

bool BSPathingStreamRead_Read_MovementAvoidancePriority(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Read(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStreamRead_Read_MovementAvoidancePriority

// @f4 0x142545d10
namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentActorAvoider_STATE {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum_MovementAgentActorAvoider_STATE(Source* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace ns_BSPathingStreamRead_ReadEnum_MovementAgentActorAvoider_STATE

// @f4 0x142545d30
namespace ns_BSPathingStreamWrite_Write_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator {
struct Elem
{
    char data[0x40];
};

struct Array
{
    Elem* data;       // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10
};

class Stream
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Reserve(uint32_t count);
};

void AvoidActorInfo_Write(Elem* element, Stream* stream);

bool BSPathingStreamWrite_Write_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator(Stream* stream, Array* array)
{
    uint32_t count = array->size;
    stream->Reserve(count);
    for (uint32_t i = 0; i < count; ++i)
        AvoidActorInfo_Write(&array->data[i], stream);
    return true;
}
}   // namespace ns_BSPathingStreamWrite_Write_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator

// @f4 0x142545d90
namespace ns_BSPathingStreamWrite_Write_MovementAvoidancePriority {
// src: reasoned name

void MovementAvoidancePriority_Write(void*, void*);

bool BSPathingStreamWrite_Write_MovementAvoidancePriority(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Write(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStreamWrite_Write_MovementAvoidancePriority

// @f4 0x142545db0
namespace ns_AutoRegisterCreator_ctor_MovementAgentActorAvoider {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementAgentActorAvoider;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl_MovementAgent(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance_MovementAgent();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance_MovementAgent()->creators.BSTScatterTableBase_SetAtImpl_MovementAgent(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementAgentActorAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace ns_AutoRegisterCreator_ctor_MovementAgentActorAvoider

// @f4 0x142545e00
namespace ns_AutoRegisterFactory_ctor_MovementAgentActorAvoider {
struct AutoRegisterFactory_ctor_MovementAgentActorAvoider_Registrar {
    void** vtable;
};

struct AutoRegisterFactory_ctor_MovementAgentActorAvoider_Manager {
    uint8_t base[8];
    uint8_t factories[1];
};

AutoRegisterFactory_ctor_MovementAgentActorAvoider_Manager* BSTSingletonImplicit_QInstance_MovementAgent();
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* factories, const char* name, AutoRegisterFactory_ctor_MovementAgentActorAvoider_Registrar** creator);

extern void* AutoRegisterFactory_vftable_MovementAgentActorAvoider[];

// Constructor: sets the vtable and registers this creator with the factory manager under the given name.
AutoRegisterFactory_ctor_MovementAgentActorAvoider_Registrar* AutoRegisterFactory_ctor_MovementAgentActorAvoider(AutoRegisterFactory_ctor_MovementAgentActorAvoider_Registrar* self, const char* name)
{
    AutoRegisterFactory_ctor_MovementAgentActorAvoider_Registrar* creator = self;
    self->vtable = AutoRegisterFactory_vftable_MovementAgentActorAvoider;
    BSTScatterTableBase_SetAtImpl_MovementAgent(BSTSingletonImplicit_QInstance_MovementAgent()->factories, name, &creator);
    return self;
}
}   // namespace ns_AutoRegisterFactory_ctor_MovementAgentActorAvoider

// @f4 0x142545e50
namespace ns_AutoRegisterMovementAgentCreator_MovementAgentActorAvoider_ctor {
// Vtables stored into the object during construction.
extern void* AutoRegisterFactory_vftable_MovementAgentActorAvoider;
extern void* AutoRegisterMovementAgentCreator_MovementAgentActorAvoider_vftable;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance_MovementAgent(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl_MovementAgent(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_MovementAgentActorAvoider_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &AutoRegisterFactory_vftable_MovementAgentActorAvoider;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance_MovementAgent(object);
    BSTScatterTableBase_SetAtImpl_MovementAgent(&base->field_08, manager, &self);
    object->vtable = &AutoRegisterMovementAgentCreator_MovementAgentActorAvoider_vftable;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_MovementAgentActorAvoider_ctor

// @f4 0x142545ec0
namespace ns_BSScrapArray_AvoidActorInfo_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<AvoidActorInfo>: a BSTArray<AvoidActorInfo, BSScrapArrayAllocator>.
class AvoidActorInfoScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    AvoidActorInfoScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AvoidActorInfoScrapArray* AvoidActorInfoScrapArray::BSScrapArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 64  /* sizeof(AvoidActorInfo) */);
    return this;
}
}   // namespace ns_BSScrapArray_AvoidActorInfo_ctor

// @f4 0x142545f30
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
class AvoidActorInfoScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    AvoidActorInfoScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
AvoidActorInfoScrapBSTArray* AvoidActorInfoScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 64  /* sizeof(AvoidActorInfo) */);
    return this;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_ctor

// @f4 0x142545fa0
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_ctor

// @f4 0x142546120
namespace ns_BSScrapArray_AvoidActorInfo_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_AvoidActorInfo_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_AvoidActorInfo_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_AvoidActorInfo_dtor

// @f4 0x142546150
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_dtor {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_AvoidActorInfo_BSScrapArrayAllocator_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_AvoidActorInfo_BSScrapArrayAllocator_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_dtor

// @f4 0x142546180
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_dtor {
struct AvoidActorInfo;  // AvoidActorInfo
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void AvoidActorInfoArray::BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_dtor

// @f4 0x1425462f0
namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentActorAvoider {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterCreator_scalar_deleting_dtor_MovementAgentActorAvoider(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterCreator_scalar_deleting_dtor_MovementAgentActorAvoider(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterCreator_scalar_deleting_dtor_MovementAgentActorAvoider

// @f4 0x142546340
namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorAvoider {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorAvoider(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorAvoider(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterFactory_scalar_deleting_dtor_MovementAgentActorAvoider

// @f4 0x142546390
namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorAvoider {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorAvoider(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorAvoider(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_AutoRegisterMovementAgentCreator_scalar_deleting_dtor_MovementAgentActorAvoider

// @f4 0x1425463e0
namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementAgentActorAvoider {
class MovementAgent;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementAgentActorAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, creator, 0);
    }
    return creator;
}
}   // namespace ns_BSTDerivedCreator_scalar_deleting_dtor_MovementAgentActorAvoider

// @f4 0x142546430
namespace ns_AvoidActorInfo_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AvoidActorInfo_scalar_deleting_dtor(void* apArg1, unsigned char apArg2)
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
}   // namespace ns_AvoidActorInfo_scalar_deleting_dtor

// @f4 0x142546480
namespace ns_IMovementQueryActorAvoidance_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryActorAvoidance, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryActorAvoidance
{
public:
	virtual ~IMovementQueryActorAvoidance() { IMovementInterface_dtor(this); }

	void* IMovementQueryActorAvoidance_scalar_deleting_dtor(unsigned int flags);
};

void* IMovementQueryActorAvoidance::IMovementQueryActorAvoidance_scalar_deleting_dtor(unsigned int flags)
{
	this->IMovementQueryActorAvoidance::~IMovementQueryActorAvoidance();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IMovementQueryActorAvoidance_scalar_deleting_dtor

// @f4 0x1425464e0
namespace ns_MovementAgentActorAvoider_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementAgentActorAvoider_dtor(void*, int);

void* MovementAgentActorAvoider_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MovementAgentActorAvoider_dtor(apArg1, apArg2);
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
}   // namespace ns_MovementAgentActorAvoider_scalar_deleting_dtor

// @f4 0x142546540
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Add {
class ScrapHeap;

// src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    ScrapHeap* allocator; // 0x00
    void*      data;      // 0x08
    uint32_t   capacity;  // 0x10
};

struct Item
{
    uint8_t unk00[0x40];
};

struct Array : BSScrapArrayAllocator, BSTArrayBase
{
    void     BSTArray_ConstructItems_AvoidActorInfo_BSScrapArrayAllocator(uint32_t index, uint32_t count, const Item& item);
    uint32_t BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Add(const Item& item);
};

// Appends a copy of the item and returns its index, or 0xFFFFFFFF when the array could not grow.
uint32_t Array::BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Add(const Item& item)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(Item));
    if (index != 0xFFFFFFFF)
    {
        BSTArray_ConstructItems_AvoidActorInfo_BSScrapArrayAllocator(index, 1, item);
    }
    return index;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Add

// @f4 0x1425465b0
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Add_MovementAgentActorAvoider {
uint64_t BSTArray_ConstructItems_AvoidActorInfo(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Add_MovementAgentActorAvoider(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_AvoidActorInfo(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Add_MovementAgentActorAvoider

// @f4 0x142546620
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Add_MovementAgentActorAvoider_2 {
// Stand-in (Q5 flagged until include/ has the class): owner with a BSTArrayBase subobject at +0x10.
class Coll {
public:
    void* unk00;        // +0x00
    uint32_t f08;       // +0x08
    uint32_t unk0c;     // +0x0c
    BSTArrayBase f10;   // +0x10

    uint32_t BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Add_MovementAgentActorAvoider_2();
};

extern void BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_ConstructDefaultItems(Coll*, uint32_t, int);

uint32_t Coll::BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Add_MovementAgentActorAvoider_2()
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor((BSTArrayHeapAllocator*)this);
    uint32_t r = f10.AddUninitialized(functor, f08, 0x40);
    if (r != 0xFFFFFFFFu) {
        BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_ConstructDefaultItems(this, r, 1);
    }
    return r;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Add_MovementAgentActorAvoider_2

// @f4 0x142546680
namespace ns_BSTObjectArena_Add_ObstacleMovingSphere {
extern "C" void* BSTObjectArena_Reserve_ObstacleMovingSphere(void* self);

struct Cls {
    uint8_t unk00[0x38];
    uint32_t unk38;
};

struct Data {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" uint32_t BSTObjectArena_Add_ObstacleMovingSphere(Cls* self, Data* src)
{
    uint32_t* dst = static_cast<uint32_t*>(BSTObjectArena_Reserve_ObstacleMovingSphere(self));
    if (dst != nullptr) {
        dst[0] = src->unk00;
        dst[1] = src->unk04;
        dst[2] = src->unk08;
        dst[3] = src->unk0c;
        dst[4] = src->unk10;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        dst[5] = src->unk14;
        dst[6] = src->unk18;
    }
    return self->unk38 - 1;
}
}   // namespace ns_BSTObjectArena_Add_ObstacleMovingSphere

// @f4 0x1425466e0
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_AddUninitialized {
struct AvoidActorInfo;  // AvoidActorInfo
class ScrapHeap;

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
struct AvoidActorInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AvoidActorInfoArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_AddUninitialized

// @f4 0x142546720
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_AddUninitialized {
struct AvoidActorInfo;  // AvoidActorInfo

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t AvoidActorInfoArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x142546760
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_Clear

// @f4 0x142546790
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Clear {
struct AvoidActorInfo;  // AvoidActorInfo

// BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>
struct AvoidActorInfoArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void AvoidActorInfoArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Clear

// @f4 0x1425467c0
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_ConstructDefaultItems {
// BSTArray<AvoidActorInfo,BSScrapArrayAllocator>::ConstructDefaultItems
// src: PC_PDB_2019 0x1425467c0
class NiPoint3
{
public:
    float x, y, z;
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
};
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

struct AvoidActorInfo
{
    NiPoint3 kPos;
    NiPoint3 kVelocity;
    char pad18[0xc];
    unsigned int uiHandle;   // +0x24
    void* pActor;            // +0x28
    unsigned int uiFlags;    // +0x30
    float fDistance;         // +0x34
    unsigned int uiPad38;    // +0x38
    bool bAvoid;             // +0x3c
    AvoidActorInfo() : kPos(NiPoint3_ZERO), kVelocity(NiPoint3_ZERO), uiHandle(0xFFFFFFFF), pActor(0), uiFlags(0), fDistance(3.402823466e+38f), uiPad38(0), bAvoid(false) {}
};

struct AvoidActorArray
{
    void* pHeap;
    AvoidActorInfo* pData;
    unsigned int uiCapacity;
    unsigned int pad14;
    unsigned int uiSize;

    void BSTArray_AvoidActorInfo_BSScrapArrayAllocator_ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

void AvoidActorArray::BSTArray_AvoidActorInfo_BSScrapArrayAllocator_ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    AvoidActorInfo* p = pData + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++p)
        new (p) AvoidActorInfo();
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_ConstructDefaultItems

// @f4 0x142546860
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_ConstructDefaultItems {
struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
};
extern NiPoint3 NiPoint3_ZERO;
struct MovementAvoidancePriority {
    int priority;
    unsigned flags;
    MovementAvoidancePriority() : priority(-1), flags(0) {}
};
struct AvoidActorInfo {
    NiPoint3 CurrentLocation, AvoidNodeLocation, MovementDirection;
    MovementAvoidancePriority Priority;
    unsigned iActorID;
    float fActorRadius, fTimeSinceLastCheck, fMovementSpeed;
    bool bTriggerRepath;

    AvoidActorInfo() : CurrentLocation(NiPoint3_ZERO), AvoidNodeLocation(NiPoint3_ZERO),
        iActorID(0), fActorRadius(0), fTimeSinceLastCheck(FLT_MAX), fMovementSpeed(0), bTriggerRepath(false) {}
};
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
    void ConstructDefaultItems(unsigned, unsigned);
};

template<>
// src: PC_PDB_2019 0x142546860
void BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned aiStartIndex, unsigned aiCount)
{
    AvoidActorInfo* next = static_cast<AvoidActorInfo*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) AvoidActorInfo;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x142546900
namespace ns_BSTDerivedCreator_MovementAgentActorAvoider_MovementAgent_Create {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class MovementAgent;

class MovementAgentActorAvoider;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementAgentActorAvoider_ctor(void* memory);  // MovementAgentActorAvoider's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementAgentActorAvoider on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementAgentActorAvoider, MovementAgent>* creator)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x70, 0, false);
    if (memory) {
        return MovementAgentActorAvoider_ctor(memory);
    }
    return 0;
}
}   // namespace ns_BSTDerivedCreator_MovementAgentActorAvoider_MovementAgent_Create

// @f4 0x142546950
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace ns_BSTDerivedCreator_MovementAgentActorAvoider_MovementAgent_Destroy {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_MovementAgentActorAvoider_MovementAgent_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace ns_BSTDerivedCreator_MovementAgentActorAvoider_MovementAgent_Destroy
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142546970
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_AvoidActorInfo_BSScrapArrayAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_DestructItems

// @f4 0x142546980
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_DestructItems

// @f4 0x142546990
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_InitialReserve {
// BSTArray_AvoidActorInfo_BSScrapArrayAllocator_InitialReserve: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 64-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_AvoidActorInfo_BSScrapArrayAllocator_InitialReserve(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_AvoidActorInfo_BSScrapArrayAllocator_InitialReserve(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 64);
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_InitialReserve

// @f4 0x142546a00
namespace ns_BSPathingStream_Trait_AvoidActorInfo_Read {
// src: reasoned name

void AvoidActorInfo_Read(void*, void*);

bool BSPathingStream_Trait_AvoidActorInfo_Read(char* rcx, char* rdx)
{
    AvoidActorInfo_Read(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_AvoidActorInfo_Read

// @f4 0x142546a20
namespace ns_BSPathingStream_Trait_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Read {
class DispatchInterface_1d {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
uint64_t BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize(uint64_t, uint32_t);
uint64_t AvoidActorInfo_Read(uint64_t, uint64_t);

uint8_t BSPathingStream_Trait_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Read(uint64_t arg1, uint64_t arg2)
{
    uint32_t outputValue1;
    reinterpret_cast<DispatchInterface_1d*>(arg1)->Invoke(reinterpret_cast<uintptr_t>(&outputValue1));
    const uint32_t value321 = outputValue1;
    BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize(arg2, value321);
    const uint32_t value461 = outputValue1;
    uint32_t loopValue1 = 0;
    if (!(value461 <= 0)) {
        for (;;) {
            const uint64_t value611 = *reinterpret_cast<const uint64_t*>(arg2);
            AvoidActorInfo_Read(((static_cast<uint64_t>(loopValue1) << 6) + value611), arg1);
            loopValue1 = (loopValue1 + 1);
            const uint32_t value711 = outputValue1;
            if (!(loopValue1 < value711)) {
                break;
            }
        }
    }
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_Read

// @f4 0x142546a80
namespace ns_BSPathingStream_Trait_MovementAvoidancePriority_Read {
// src: reasoned name

void MovementAvoidancePriority_Read(void*, void*);

bool BSPathingStream_Trait_MovementAvoidancePriority_Read(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Read(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_MovementAvoidancePriority_Read

// @f4 0x142546aa0
namespace ns_AvoidActorInfo_Read {
// src: PC_PDB_2019 (BSPathingStreamRead: one reader per value type; the float is slot 1, the bool slot 10, a 4-byte
// id slot 12)
class BSPathingStreamRead
{
public:
    virtual void unresolved_vfunc_0();
    virtual void ReadFloat(float& afValue);         // slot 1 (+0x08)
    virtual void unresolved_vfunc_2();
    virtual void unresolved_vfunc_3();
    virtual void unresolved_vfunc_4();
    virtual void unresolved_vfunc_5();
    virtual void unresolved_vfunc_6();
    virtual void unresolved_vfunc_7();
    virtual void unresolved_vfunc_8();
    virtual void unresolved_vfunc_9();
    virtual void ReadBool(bool& abValue);           // slot 10 (+0x50)
    virtual void unresolved_vfunc_11();
    virtual void ReadID(unsigned int& auiID);       // slot 12 (+0x60)
};

// Reads a point's three coordinates.
inline void ReadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

// src: PC_PDB_2019 (MovementAvoidancePriority)
class MovementAvoidancePriority
{
public:
    void Read(BSPathingStreamRead& arStream);

    char cData[8];
};

// src: PC_PDB_2019 (AvoidActorInfo, 64 bytes)
struct AvoidActorInfo
{
    void Read(BSPathingStreamRead& arStream);

    NiPoint3 CurrentLocation;               // 0x00
    NiPoint3 AvoidNodeLocation;             // 0x0c
    NiPoint3 MovementDirection;             // 0x18
    MovementAvoidancePriority Priority;     // 0x24
    unsigned int iActorID;                  // 0x2c
    float fActorRadius;                     // 0x30
    float fTimeSinceLastCheck;              // 0x34
    float fMovementSpeed;                   // 0x38
    bool bTriggerRepath;                    // 0x3c
};

// Reads the avoided actor's id, the actor's location and the node it avoids, its radius and the time since the last
// check, its movement direction and speed, its priority and whether to repath.
// src: PC_PDB_2019 0x142546aa0
void AvoidActorInfo::Read(BSPathingStreamRead& arStream)
{
    arStream.ReadID(iActorID);
    ReadPoint(arStream, CurrentLocation);
    ReadPoint(arStream, AvoidNodeLocation);
    arStream.ReadFloat(fActorRadius);
    arStream.ReadFloat(fTimeSinceLastCheck);
    ReadPoint(arStream, MovementDirection);
    arStream.ReadFloat(fMovementSpeed);
    Priority.Read(arStream);
    arStream.ReadBool(bTriggerRepath);
}
}   // namespace ns_AvoidActorInfo_Read

// @f4 0x142546b90
namespace ns_BSTObjectArena_Reserve_ObstacleMovingSphere {
struct Pool;

extern "C" void* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, unsigned int size);

struct Block
{
    unsigned char data[0x380];
    Block* next;
};

struct Pool
{
    unsigned char pad_0[0x10];
    Block** tail;
    Block* current;
    Block* recycled;
    unsigned char* cursor;
    Block* first;
    unsigned int allocCount;
};

// src: reasoned name
void* PoolAlloc(Pool* pool)
{
    Block* block = pool->current;
    if (block == 0 || pool->cursor == block->data + 0x380)
    {
        Block* fresh = pool->recycled;
        if (fresh != 0)
        {
            pool->recycled = fresh->next;
        }
        else
        {
            fresh = (Block*)BSTObjectArenaScrapAlloc_Allocate(pool, 0x388);
        }
        if (fresh != 0)
        {
            Block** link = &fresh->next;
            *link = 0;
            Block** oldTail = pool->tail;
            *oldTail = fresh;
            pool->tail = link;
        }
        pool->current = fresh;
        pool->cursor = fresh->data;
        if (pool->first == 0)
        {
            pool->first = fresh;
        }
    }
    unsigned char* result = pool->cursor;
    ++pool->allocCount;
    pool->cursor = result + 0x1c;
    return result;
}
}   // namespace ns_BSTObjectArena_Reserve_ObstacleMovingSphere

// @f4 0x142546c20
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_SetAllocSize {
struct AvoidActorInfo;  // AvoidActorInfo
class ScrapHeap;

// BSTArrayBase::SetAllocSize  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_SetAllocSize(BSTArrayBase& array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t newSize, uint32_t itemSize);

// BSTArray<AvoidActorInfo, BSScrapArrayAllocator>
struct AvoidActorInfoArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    void SetAllocSize(uint32_t newSize);  // BSTArray::SetAllocSize  // src: modding community (Buffout 4 PDB)
};

// Grows or shrinks the block to room for newSize items.
void AvoidActorInfoArrayScrap::SetAllocSize(uint32_t newSize)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    BSTArrayBase_SetAllocSize(*this, allocator, currentCapacity, newSize, 64  /* sizeof(AvoidActorInfo) */);
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_SetAllocSize

// @f4 0x142546c60
namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_SetSize {
class BSScrapArrayAllocator
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    void* QBuffer() { return pBuffer; }
    bool Allocate(unsigned int auiMinNewSize, unsigned int auiElemSize);
    bool Reallocate(unsigned int aMinNewSizeInItems, unsigned int aFrontCopyCount, unsigned int aShiftCount,
                    unsigned int aBackCopyCount, unsigned int aElemSize);
    void Deallocate();

protected:
    void* pHeap;
    void* pBuffer;
    unsigned int uiAllocSize;
};

struct AvoidActorInfo
{
    ~AvoidActorInfo() {}
    uint64_t unk00[8];
};

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x142546c60
template <>
bool BSTArray<AvoidActorInfo, BSScrapArrayAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(AvoidActorInfo));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(AvoidActorInfo));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSScrapArrayAllocator_SetSize

// @f4 0x142546d00
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x142546d00 (function name, parameter name)
// src: PDB 1.10.155 (class, member, method and parameter names, layouts)

// The heap allocator's two accessors, which BSTArray.h declares, with the bodies of the game's own copies
// (0x140011fe0, 0x1400248d0); the game's code inlines them.// src: PDB 1.10.155 (the size, 0x8, and the destructor; its members are not used here); a private stand-in until
// include/ has it
class MovementAvoidancePriority
{
public:
    ~MovementAvoidancePriority() {}

private:
    uint8_t unknown000[0x8];
};

// src: PDB 1.10.155 (the size, 0x40, and the priority member, whose destructor the element's own runs; the other
// members are not used here); a private stand-in until include/ has it
struct AvoidActorInfo
{
    uint8_t unknown000[0x24];
    MovementAvoidancePriority Priority;
    uint8_t unknown02c[0x14];
};

// src: PDB 1.10.155 (the array over the shared BSTArray.h base types: SetSize, Clear, ConstructDefaultItems,
// DestructItems and their parameters); Clear and DestructItems with their bodies as the template defines them
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    bool SetSize(unsigned int aiNewSize);

    void Clear(bool abFreeMemory)
    {
        T* item = static_cast<T*>(this->QBuffer());
        if (item)
        {
            unsigned int count = size;
            for (unsigned int i = 0; i < count; ++i)
            {
                item->~T();
                ++item;
            }
            if (abFreeMemory)
                this->Deallocate();
            size = 0;
        }
    }

private:
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);

    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
    {
        T* item = static_cast<T*>(this->QBuffer()) + aiStartIndex;
        for (unsigned int i = 0; i < aiCount; ++i)
        {
            item->~T();
            ++item;
        }
    }
};

// The instance is written as its explicit specialization, because the checker binds no explicit instantiation of a
// class template's member; the body is the template's for this element and allocator. Size 0 empties the array; a
// larger size than the block holds grows the block first (a first allocation or a reallocation that keeps the items)
// and fails without changing the size when it cannot; new items are default-constructed, removed ones destroyed.
template <>
bool BSTArray<AvoidActorInfo, BSTArrayHeapAllocator>::SetSize(unsigned int aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0)
    {
        Clear(false);
    }
    else if (aiNewSize == size)
    {
        result = true;
    }
    else if (aiNewSize > QAllocSize())
    {
        if (QAllocSize() == 0)
            result = Allocate(aiNewSize, sizeof(AvoidActorInfo));
        else
            result = Reallocate(aiNewSize, size, 0, 0, sizeof(AvoidActorInfo));
        if (result)
            ConstructDefaultItems(size, aiNewSize - size);
    }
    else if (aiNewSize < size)
    {
        DestructItems(aiNewSize, size - aiNewSize);
    }
    else
    {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result)
        size = aiNewSize;
    return result;
}
}   // namespace ns_BSTArray_AvoidActorInfo_BSTArrayHeapAllocator_SetSize
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")

// @f4 0x142546da0
namespace ns_BSPathingStream_Trait_AvoidActorInfo_Write {
struct EventTarget;
struct EventData;

void AvoidActorInfo_Write(EventData* data, EventTarget* target);

// Forwards the event to the handler with the arguments swapped; always succeeds.
bool BSPathingStream_Trait_AvoidActorInfo_Write(EventTarget* target, EventData* data)
{
    AvoidActorInfo_Write(data, target);
    return true;
}
}   // namespace ns_BSPathingStream_Trait_AvoidActorInfo_Write

// @f4 0x142546dc0
namespace ns_BSPathingStream_Trait_Write_AvoidActorInfo {
// Saves an array of 0x40-byte records: writes the count through the stream, then each record.  Always succeeds.

class SaveStream
{
public:
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void WriteCount(uint32_t a_count);  // slot 4
};

struct SavedRecord
{
	void AvoidActorInfo_Write(SaveStream* a_stream);  // save

	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	uint64_t unk20;  // 20
	uint64_t unk28;  // 28
	uint64_t unk30;  // 30
	uint64_t unk38;  // 38
};

struct SavedRecordArray
{
	SavedRecord* data;  // 00
	uint32_t capacity;  // 08
	uint32_t unk0C;     // 0C
	uint32_t size;      // 10
};

bool BSPathingStream_Trait_Write_AvoidActorInfo(SaveStream* a_stream, SavedRecordArray* a_records)
{
	uint32_t count = a_records->size;
	a_stream->WriteCount(count);
	for (uint32_t i = 0; i < count; ++i)
		a_records->data[i].AvoidActorInfo_Write(a_stream);
	return true;
}
}   // namespace ns_BSPathingStream_Trait_Write_AvoidActorInfo

// @f4 0x142546e20
namespace ns_BSPathingStream_Trait_MovementAvoidancePriority_Write {
// src: reasoned name

void MovementAvoidancePriority_Write(void*, void*);

bool BSPathingStream_Trait_MovementAvoidancePriority_Write(char* rcx, char* rdx)
{
    MovementAvoidancePriority_Write(rdx, rcx);
    return 1;
}
}   // namespace ns_BSPathingStream_Trait_MovementAvoidancePriority_Write

// @f4 0x142546e40
namespace ns_AvoidActorInfo_Write {
class Arg1;
struct Object;

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(unsigned int);
	virtual void V11(unsigned int);
};

struct Member24_Object
{
	char data[0x8];
};

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
	Member24_Object k24;
	unsigned int u2c;
	float f30;
	float f34;
	float f38;
	unsigned char u3c;
};

void MovementAvoidancePriority_Write(void*, Arg1*);

void AvoidActorInfo_Write(Object* apThis, Arg1* apArg1)
{
	apArg1->V11(apThis->u2c);
	apArg1->V1(apThis->f0);
	apArg1->V1(apThis->f4);
	apArg1->V1(apThis->f8);
	apArg1->V1(apThis->fc);
	apArg1->V1(apThis->f10);
	apArg1->V1(apThis->f14);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f18);
	apArg1->V1(apThis->f1c);
	apArg1->V1(apThis->f20);
	apArg1->V1(apThis->f38);
	MovementAvoidancePriority_Write(&apThis->k24, apArg1);
	apArg1->V10(apThis->u3c);
}
}   // namespace ns_AvoidActorInfo_Write

// @f4 0x142b3d800
namespace ns_init_IMovementQueryActorAvoidance_TypeString {
class BSFixedString;

extern BSFixedString IMovementQueryActorAvoidance_TypeString;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_IMovementQueryActorAvoidance_TypeString();
extern int atexit_atonexit(void (*cleanup)());

void init_IMovementQueryActorAvoidance_TypeString()
{
    BSFixedString_ctor_char(&IMovementQueryActorAvoidance_TypeString, "IMovementQueryActorAvoidance");
    atexit_atonexit(atexit_IMovementQueryActorAvoidance_TypeString);
}
}   // namespace ns_init_IMovementQueryActorAvoidance_TypeString

// @f4 0x142b3d830
namespace ns_init_DEG_15_MovementAgentActorAvoider {
extern float DEG_1_MovementAgentActorAvoider;
extern float real_41700000;
extern float DEG_15_MovementAgentActorAvoider;

void init_DEG_15_MovementAgentActorAvoider()
{
	DEG_15_MovementAgentActorAvoider = real_41700000 * DEG_1_MovementAgentActorAvoider;
}
}   // namespace ns_init_DEG_15_MovementAgentActorAvoider

// @f4 0x142b3d850
namespace ns_init_DEG_1_MovementAgentActorAvoider {
extern float DEG_TO_RAD_MovementAgentActorAvoider;
extern float DEG_1_MovementAgentActorAvoider;

void init_DEG_1_MovementAgentActorAvoider()
{
    DEG_1_MovementAgentActorAvoider = DEG_TO_RAD_MovementAgentActorAvoider;
}
}   // namespace ns_init_DEG_1_MovementAgentActorAvoider

// @f4 0x142b3d870
namespace ns_init_DEG_360_MovementAgentActorAvoider {
extern float DEG_1_MovementAgentActorAvoider;
extern float real_43b40000;
extern float DEG_360_MovementAgentActorAvoider;

void init_DEG_360_MovementAgentActorAvoider()
{
	DEG_360_MovementAgentActorAvoider = real_43b40000 * DEG_1_MovementAgentActorAvoider;
}
}   // namespace ns_init_DEG_360_MovementAgentActorAvoider

// @f4 0x142b3d9b0
namespace ns_init_bUseActorAvoidanceSC {
// dynamic initializer for 'bUseActorAvoidanceSC'  // src: PDB 1.10.155

extern unsigned int tls_index;            // thread-local guard index
extern __declspec(thread) int etMemContextS;  // dynamic-initialization guard
extern void* SettingT_INISettingCollection_pCollection;                   // INISettingCollection instance
extern unsigned char bUseActorAvoidanceSC[];         // bUseActorAvoidanceSC setting

void SettingT_INISettingCollection_InitCollection();                 // initialize the settings collection
__int64 atexit_atonexit(__int64);       // register an atexit callback
void atexit_bUseActorAvoidanceSC();                 // atexit destructor for the setting  // src: PDB 1.10.155

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_bUseActorAvoidanceSC()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_INISettingCollection_InitCollection();
    void* collection = SettingT_INISettingCollection_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, bUseActorAvoidanceSC);

    __int64 destructor = (__int64)&atexit_bUseActorAvoidanceSC;
    etMemContextS = savedGuard;
    return atexit_atonexit(destructor);
}
}   // namespace ns_init_bUseActorAvoidanceSC

// @f4 0x142b3db60
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentActorAvoider {
extern float DEG_15_MovementAgentActorAvoider;
extern float fMaxAngleToConsiderForwardC_MovementAgentActorAvoider;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentActorAvoider()
{
    fMaxAngleToConsiderForwardC_MovementAgentActorAvoider = DEG_15_MovementAgentActorAvoider;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_MovementAgentActorAvoider

// @f4 0x142b3de20
namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentActorAvoider {
extern float DEG_1_MovementAgentActorAvoider;
extern float fSmallAngleS_MovementAgentActorAvoider;

void init_Movement_Constants_fSmallAngleS_MovementAgentActorAvoider()
{
    fSmallAngleS_MovementAgentActorAvoider = DEG_1_MovementAgentActorAvoider;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_MovementAgentActorAvoider

// @f4 0x142b3de40
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAgentActorAvoider {
extern float DEG_1_MovementAgentActorAvoider;
extern float fSmallAngleSpeedS_MovementAgentActorAvoider;

void init_Movement_Constants_fSmallAngleSpeedS_MovementAgentActorAvoider()
{
    fSmallAngleSpeedS_MovementAgentActorAvoider = DEG_1_MovementAgentActorAvoider;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_MovementAgentActorAvoider

// @f4 0x142b3de60
namespace ns_init_iMaxActorsToAvoidSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting iMaxActorsToAvoidSC;   // INISetting "iMaxActorsToAvoid:Pathfinding"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_iMaxActorsToAvoidSC();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "iMaxActorsToAvoid:Pathfinding": registers it with the INISettingCollection.
// src: STRING "iMaxActorsToAvoid:Pathfinding" (the key of the setting at iMaxActorsToAvoidSC)
void InitINISetting_iMaxActorsToAvoid_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&iMaxActorsToAvoidSC);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_iMaxActorsToAvoidSC);
}
}   // namespace ns_init_iMaxActorsToAvoidSC

// @f4 0x142c03650
namespace ns_atexit_IMovementQueryActorAvoidance_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryActorAvoidance_TypeString;
void BSFixedString_dtor(void *object);

void atexit_IMovementQueryActorAvoidance_TypeString() { BSFixedString_dtor(&IMovementQueryActorAvoidance_TypeString); }
}   // namespace ns_atexit_IMovementQueryActorAvoidance_TypeString

// @f4 0x142c03660
namespace ns_atexit_MovementAgentActorAvoider_QClassAgentType_TypeString {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TypeString;
void BSFixedString_dtor(void *object);

void atexit_MovementAgentActorAvoider_QClassAgentType_TypeString() { BSFixedString_dtor(&TypeString); }
}   // namespace ns_atexit_MovementAgentActorAvoider_QClassAgentType_TypeString

// @f4 0x142c03670
namespace ns_atexit_autoRegisterMovementAgentActorAvoider {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char IBSTCreator_MovementAgent_vftable;
extern void* autoRegisterMovementAgentActorAvoider;

void atexit_autoRegisterMovementAgentActorAvoider()
{
    autoRegisterMovementAgentActorAvoider = &IBSTCreator_MovementAgent_vftable;
}
}   // namespace ns_atexit_autoRegisterMovementAgentActorAvoider

// @f4 0x142c03680
namespace ns_atexit_bUseActorAvoidanceSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bUseActorAvoidanceSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bUseActorAvoidance:Pathfinding" (the key of the setting at bUseActorAvoidanceSC)
void DestroyINISetting_bUseActorAvoidance_Pathfinding()
{
	bUseActorAvoidanceSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bUseActorAvoidanceSC));
	Setting_dtor(&bUseActorAvoidanceSC);
}
}   // namespace ns_atexit_bUseActorAvoidanceSC

// @f4 0x142c03700
namespace ns_atexit_fAvoidNodeRadiusAddSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAvoidNodeRadiusAddSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAvoidNodeRadiusAdd:Pathfinding" (the key of the setting at fAvoidNodeRadiusAddSC)
void DestroyINISetting_fAvoidNodeRadiusAdd_Pathfinding()
{
	fAvoidNodeRadiusAddSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAvoidNodeRadiusAddSC));
	Setting_dtor(&fAvoidNodeRadiusAddSC);
}
}   // namespace ns_atexit_fAvoidNodeRadiusAddSC

// @f4 0x142c03740
namespace ns_atexit_fAvoidanceTimeDeltaSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fAvoidanceTimeDeltaSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAvoidanceTimeDelta:Pathfinding" (the key of the setting at fAvoidanceTimeDeltaSC)
void DestroyINISetting_fAvoidanceTimeDelta_Pathfinding()
{
	fAvoidanceTimeDeltaSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fAvoidanceTimeDeltaSC));
	Setting_dtor(&fAvoidanceTimeDeltaSC);
}
}   // namespace ns_atexit_fAvoidanceTimeDeltaSC

// @f4 0x142c03780
namespace ns_atexit_fMaxAvoidanceRadiusSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxAvoidanceRadiusSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAvoidanceRadius:Pathfinding" (the key of the setting at fMaxAvoidanceRadiusSC)
void DestroyINISetting_fMaxAvoidanceRadius_Pathfinding()
{
	fMaxAvoidanceRadiusSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxAvoidanceRadiusSC));
	Setting_dtor(&fMaxAvoidanceRadiusSC);
}
}   // namespace ns_atexit_fMaxAvoidanceRadiusSC

// @f4 0x142c037c0
namespace ns_atexit_fMaxDistanceMovedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxDistanceMovedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

void atexit_fMaxDistanceMovedSC()
{
	fMaxDistanceMovedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxDistanceMovedSC));
	Setting_dtor(&fMaxDistanceMovedSC);
}
}   // namespace ns_atexit_fMaxDistanceMovedSC

// @f4 0x142c03800
namespace ns_atexit_fMaxTimeBlockedByActorsSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxTimeBlockedByActorsSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxTimeBlockedByActors:Pathfinding" (the key of the setting at fMaxTimeBlockedByActorsSC)
void DestroyINISetting_fMaxTimeBlockedByActors_Pathfinding()
{
	fMaxTimeBlockedByActorsSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxTimeBlockedByActorsSC));
	Setting_dtor(&fMaxTimeBlockedByActorsSC);
}
}   // namespace ns_atexit_fMaxTimeBlockedByActorsSC

// @f4 0x142c03840
namespace ns_atexit_fMaxTimeSizeAvoidNodeSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMaxTimeSizeAvoidNodeSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxTimeSizeAvoidNode:Pathfinding" (the key of the setting at fMaxTimeSizeAvoidNodeSC)
void DestroyINISetting_fMaxTimeSizeAvoidNode_Pathfinding()
{
	fMaxTimeSizeAvoidNodeSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMaxTimeSizeAvoidNodeSC));
	Setting_dtor(&fMaxTimeSizeAvoidNodeSC);
}
}   // namespace ns_atexit_fMaxTimeSizeAvoidNodeSC

// @f4 0x142c03880
namespace ns_atexit_fMinAvoidanceRadiusSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMinAvoidanceRadiusSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMinAvoidanceRadius:Pathfinding" (the key of the setting at fMinAvoidanceRadiusSC)
void DestroyINISetting_fMinAvoidanceRadius_Pathfinding()
{
	fMinAvoidanceRadiusSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMinAvoidanceRadiusSC));
	Setting_dtor(&fMinAvoidanceRadiusSC);
}
}   // namespace ns_atexit_fMinAvoidanceRadiusSC

// @f4 0x142c038c0
namespace ns_atexit_fMinDistanceMovedSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* fMinDistanceMovedSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

void atexit_fMinDistanceMovedSC()
{
	fMinDistanceMovedSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&fMinDistanceMovedSC));
	Setting_dtor(&fMinDistanceMovedSC);
}
}   // namespace ns_atexit_fMinDistanceMovedSC

// @f4 0x142c03900
namespace ns_atexit_iMaxActorsToAvoidSC {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* iMaxActorsToAvoidSC;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "iMaxActorsToAvoid:Pathfinding" (the key of the setting at iMaxActorsToAvoidSC)
void DestroyINISetting_iMaxActorsToAvoid_Pathfinding()
{
	iMaxActorsToAvoidSC = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&iMaxActorsToAvoidSC));
	Setting_dtor(&iMaxActorsToAvoidSC);
}
}   // namespace ns_atexit_iMaxActorsToAvoidSC
