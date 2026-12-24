// Functions of game/ai/combat/BeamProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x140fa4220
namespace ns_BeamProjectile_ctor_void {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
class Projectile : public TESObjectREFR {
    char projectileState[0x160];
public:
    Projectile();
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};


struct BeamProjectileImpactEvent;
struct BSProceduralGeomEvent;
template<class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event> *> sinks, pendingRegisters, pendingUnregisters;
    unsigned char notifying;
public:
    BSTEventSource() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        lock;
        sinks.Initialize();
        pendingRegisters.Initialize();
        pendingUnregisters.Initialize();
        notifying = 0;
    }
};
class ProjectileLaunchData {
    char launchState[160];
public:
    ProjectileLaunchData();
};
class bhkCollisionQueryResultHandle {
    unsigned __int64 value;
public:
    bhkCollisionQueryResultHandle() : value(~0ULL) {}
};
class BeamProjectile : public Projectile, public BSTEventSource<BeamProjectileImpactEvent>,
                       public BSTEventSink<BSProceduralGeomEvent> {
    ProjectileLaunchData LaunchData;
    bhkCollisionQueryResultHandle hCastResult;
    float fBaseModelLength;
    bool bTransformSet, bQueueUncull, bDealtDamage;
public:
    BeamProjectile();
    virtual ~BeamProjectile();
};

// src: PC_PDB_2019 0x140fa4220
BeamProjectile::BeamProjectile() {
    fBaseModelLength = 0.0f;
    bTransformSet = false;
    bQueueUncull = false;
    bDealtDamage = false;
    cFormType = 0x45;
}
}   // namespace ns_BeamProjectile_ctor_void

// @f4 0x140fa4350
namespace ns_BeamProjectile_ctor_ProjectileLaunchData {
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long refs;
};
template <class E> class BSTEventSink {
public:
  virtual ~BSTEventSink();
};
struct BSActiveGraphIfInactiveEvent;
struct BSAnimationGraphEvent;
namespace BGSInventoryListEvent {
struct Event;
}
class IAnimationGraphManagerHolder {
public:
  virtual ~IAnimationGraphManagerHolder();
};
class IKeywordFormBase {
public:
  virtual ~IKeywordFormBase();
};
class ActorValueOwner {
public:
  virtual ~ActorValueOwner();
};
class TESObjectREFR : public TESForm,
                      public BSHandleRefObject,
                      public BSTEventSink<BSActiveGraphIfInactiveEvent>,
                      public BSTEventSink<BSAnimationGraphEvent>,
                      public BSTEventSink<BGSInventoryListEvent::Event>,
                      public IAnimationGraphManagerHolder,
                      public IKeywordFormBase,
                      public ActorValueOwner {
  char referenceState[0xb0];

public:
  TESObjectREFR();
};
class ProjectileLaunchData;
class Projectile : public TESObjectREFR {
    char projectileState[0x160];
public:
    Projectile(const ProjectileLaunchData&);
};

extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern void BSTArrayBase_ctor(BSTArrayBase*);
template<class T> struct BSTArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&count);
    }
};


struct BeamProjectileImpactEvent;
struct BSProceduralGeomEvent;
template<class Event> class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event> *> sinks, pendingRegisters, pendingUnregisters;
    unsigned char notifying;
public:
    BSTEventSource() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        lock;
        sinks.Initialize();
        pendingRegisters.Initialize();
        pendingUnregisters.Initialize();
        notifying = 0;
    }
};
class ProjectileLaunchData {
    char launchState[160];
public:
    ProjectileLaunchData(const ProjectileLaunchData&);
};
class bhkCollisionQueryResultHandle {
    unsigned __int64 value;
public:
    bhkCollisionQueryResultHandle() : value(~0ULL) {}
};
class BeamProjectile : public Projectile, public BSTEventSource<BeamProjectileImpactEvent>,
                       public BSTEventSink<BSProceduralGeomEvent> {
    ProjectileLaunchData LaunchData;
    bhkCollisionQueryResultHandle hCastResult;
    float fBaseModelLength;
    bool bTransformSet, bQueueUncull, bDealtDamage;
public:
    BeamProjectile(const ProjectileLaunchData&);
    virtual ~BeamProjectile();
};

// src: PC_PDB_2019 0x140fa4350
BeamProjectile::BeamProjectile(const ProjectileLaunchData& arLaunchData)
    : Projectile(arLaunchData), LaunchData(arLaunchData) {
    fBaseModelLength = 0.0f;
    bTransformSet = false;
    bQueueUncull = false;
    bDealtDamage = false;
    cFormType = 0x45;
}
}   // namespace ns_BeamProjectile_ctor_ProjectileLaunchData
