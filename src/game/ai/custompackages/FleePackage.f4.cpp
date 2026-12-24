// Functions of game/ai/custompackages/FleePackage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"

// @f4 0x140f53e90
namespace ns_FleePackage_dtor {
// FleePackage_dtor: 116 bytes.
// Real name (PC_PDB_2019): FleePackage::~FleePackage
// Declaration: virtual FleePackage::~FleePackage()
// Decorated: ??1FleePackage@@UEAA@XZ
// Original source file: Game/Ai/CustomPackages/FleePackage.cpp
// Tag it: // src: PC_PDB_2019 0x140f53e90   (pack.json "pdb" has the layouts of the classes involved)
// Read it with `python3 f4check.py --disasm 0x140f53e90` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`


void BSTArrayBase_dtor(BSTArrayBase* apBase);                     // BSTArrayBase::~BSTArrayBase
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);       // BSTArrayHeapAllocator::~BSTArrayHeapAllocator

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        Clear();
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }

    void Clear()
    {
        if (data) {
            Deallocate();
            size = 0;
        }
    }
};

class TESObjectREFR;

template <class T>
class BSPointerHandle
{
public:
    unsigned int uiHandle;
};

class TESPackage
{
public:
    virtual ~TESPackage();

    char unk08[0xC8 - 0x08];
};

class FleePackage : public TESPackage
{
public:
    virtual ~FleePackage();

    BSTArray<BSPointerHandle<TESObjectREFR> > AvoidRefsA;   // C8
    NiPoint3 pFleePoint;                                      // E0
    float fFleeTimer;                                         // EC
    BSPointerHandle<TESObjectREFR> hTeleportDoor;             // F0
    BSPointerHandle<TESObjectREFR> hRefFleeTo;                // F4
    bool bEvaluatePoint;                                      // F8
    bool bCombatMode;                                         // F9
    bool bFleeSucceeded;                                      // FA
    bool bknowstarget;                                        // FB
    bool busehorse;                                           // FC
};

// src: PC_PDB_2019 0x140f53e90
FleePackage::~FleePackage()
{
    AvoidRefsA.Clear();
    hTeleportDoor.uiHandle = 0;
    hRefFleeTo.uiHandle = 0;
}
}   // namespace ns_FleePackage_dtor

// @f4 0x140f54900
namespace ns_FleePackage_ShouldShutDown {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long iRefCount;
  void DecRefCount() {
    long count = _InterlockedDecrement(&iRefCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class Actor;
struct ActorMethods {
  void *precedingMethods[0xfe];
  bool (*IsInCombat)(Actor *);
};
class TESForm {
public:
  virtual ~TESForm();
  char formState[0x12];
  unsigned char cFormType;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};
class Actor : public TESObjectREFR {};
extern Actor *TESObjectREFR_pPlayerRefr;
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  ~NiPointer() {
    if (ptr)
      ptr->DecRefCount();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->iRefCount);
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
                  NiPointer<T> &out) {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->iRefCount) >> 11) != index) {
        handle.value = 0;
        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
struct AvoidArray : BSTArrayHeapAllocator, BSTArrayBase {};
class FleePackage {
  char packageState[0xc8];
  AvoidArray AvoidRefsA;
  float pFleePoint[3];
  float fFleeTimer;
  RefHandle hTeleportDoor, hRefFleeTo;
  bool bEvaluatePoint, bCombatMode;

public:
  bool ShouldShutDown();
};

// src: PC_PDB_2019 0x140f54900
bool FleePackage::ShouldShutDown() {
  bool shutDown = AvoidRefsA.size == 0;
  if (AvoidRefsA.size == 1) {
    NiPointer<TESObjectREFR> spref;
    RefManager::GetSmartPointer(*static_cast<RefHandle *>(AvoidRefsA.data),
                                spref);
    if (bCombatMode) {
      if (spref.ptr) {
        Actor *actor =
            spref.ptr->cFormType == 0x41 ? static_cast<Actor *>(spref.ptr) : 0;
        shutDown =
            actor == TESObjectREFR_pPlayerRefr &&
            !(*reinterpret_cast<ActorMethods **>(actor))->IsInCombat(actor);
      } else
        shutDown = true;
    } else {
      NiPointer<TESObjectREFR> spfleeTo;
      RefManager::GetSmartPointer(hRefFleeTo, spfleeTo);
      shutDown = spref.ptr == spfleeTo.ptr;
    }
  }
  return shutDown;
}
}   // namespace ns_FleePackage_ShouldShutDown

// @f4 0x140f54f10
namespace ns_FleePackage_EvaluateReferenceforTeleportDoor {
struct Reference_FleePackage_EvaluateReferenceforTeleportDoor;
struct Link_TESObjectREFR_GetLock { void* vtable; Reference_FleePackage_EvaluateReferenceforTeleportDoor* destination; unsigned char flags; };
struct RefCount_FleePackage_EvaluateReferenceforTeleportDoor { virtual void slot0(); virtual void Destroy(); long count; void Release() { if(!(_InterlockedDecrement(&count)&0x3ff)) Destroy(); } };
struct Reference_FleePackage_EvaluateReferenceforTeleportDoor {
    char unknown00[16]; unsigned flags; char unknown14[12]; RefCount_FleePackage_EvaluateReferenceforTeleportDoor ref; char unknown30[176]; void* base;
    bool Disabled() const { return (flags>>5)&1; }
    bool Deleted() const { return (flags>>14)&1; }
    bool Persistent() const { return (flags>>11)&1; }
    void* TESObjectREFR_GetTeleport(); bool TESObjectREFR_GetInterior();
    float TESObjectREFR_GetDistanceSqFromReference(Reference_FleePackage_EvaluateReferenceforTeleportDoor*,int,int,bool);
    Link_TESObjectREFR_GetLock* TESObjectREFR_GetLock();
    bool TESObjectREFR_IsAnOwner(Reference_FleePackage_EvaluateReferenceforTeleportDoor*,bool,int);
    bool Actor_HasObjects(Reference_FleePackage_EvaluateReferenceforTeleportDoor*,int,int,int,int*);
    void* TESObjectREFR_GetLinkedDoorTeleportPosition();
};
struct Location_BSPathingLocation_dtor { char data[48]; ~Location_BSPathingLocation_dtor(); };
struct Query_Pathing_MakePathingLocation_Actor {
    void Pathing_MakePathingLocation_Actor(Location_BSPathingLocation_dtor*,Reference_FleePackage_EvaluateReferenceforTeleportDoor*);
    void Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(Location_BSPathingLocation_dtor*,void*,Reference_FleePackage_EvaluateReferenceforTeleportDoor*);
    bool BSPathing_CanCreatePath(Location_BSPathingLocation_dtor*,Location_BSPathingLocation_dtor*,int);
};
extern void* pJailMarker_2;
extern Reference_FleePackage_EvaluateReferenceforTeleportDoor* pcombatActor_FleePackage;
extern Reference_FleePackage_EvaluateReferenceforTeleportDoor* spstaticTeleportDoor_FleePackage;
extern Query_Pathing_MakePathingLocation_Actor* BSTSingletonSDMBase_pinstanceS_3;
extern const float real_43000000, real_44480000;
bool FleePackage_EvaluateReferenceforTeleportDoor(Reference_FleePackage_EvaluateReferenceforTeleportDoor* reference, Reference_FleePackage_EvaluateReferenceforTeleportDoor* other) {
    if(!reference || reference->Disabled() || reference->Deleted() || reference->Persistent()) return false;
    int status=0;
    if(!other) return false;
    if(reference->base==pJailMarker_2) return false;
    if(!reference->TESObjectREFR_GetTeleport()) return false;
    float limit=pcombatActor_FleePackage && pcombatActor_FleePackage->TESObjectREFR_GetInterior()?real_43000000:real_44480000;
    float distance=reference->TESObjectREFR_GetDistanceSqFromReference(other,0,0,true);
    float playerDistance=reference->TESObjectREFR_GetDistanceSqFromReference(pcombatActor_FleePackage,0,0,true);
    if(playerDistance>limit*limit || playerDistance>distance) {
        Link_TESObjectREFR_GetLock* link=reference->TESObjectREFR_GetLock();
        if(link && (link->flags&1) && !reference->TESObjectREFR_IsAnOwner(other,true,0)) {
            Reference_FleePackage_EvaluateReferenceforTeleportDoor* destination=link->destination;
            if(!destination) return false;
            if(!other->Actor_HasObjects(destination,0,1,0,&status)) return false;
        }
        Location_BSPathingLocation_dtor target;
        BSTSingletonSDMBase_pinstanceS_3->Pathing_MakePathingLocation_Actor(&target,other);
        Location_BSPathingLocation_dtor origin;
        Query_Pathing_MakePathingLocation_Actor* query=BSTSingletonSDMBase_pinstanceS_3;
        void* process=reference->TESObjectREFR_GetLinkedDoorTeleportPosition();
        query->Pathing_MakePathingLocation_NiPoint3_TESObjectREFR(&origin,process,reference);
        if(!BSTSingletonSDMBase_pinstanceS_3->BSPathing_CanCreatePath(&target,&origin,0)) return false;
        Reference_FleePackage_EvaluateReferenceforTeleportDoor* previous=spstaticTeleportDoor_FleePackage;
        if(previous!=reference) {
            _InterlockedIncrement(&reference->ref.count);
            spstaticTeleportDoor_FleePackage=reference;
            if(previous) previous->ref.Release();
        }
        return true;
    }
    return false;
}
}   // namespace ns_FleePackage_EvaluateReferenceforTeleportDoor

// @f4 0x140f55350
namespace ns_FleePackage_CreateAvoidNodeArray {
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager* apInstanceBuffer, unsigned* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned auiAlignment, bool abAlignmentRequired) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();

class PackageTarget {
public:
    int GetTargValue() const throw();
};

struct BSPathingAvoidNodeArray {
    static void* operator new(size_t) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(BSPathingAvoidNodeArray), 0, false);
    }
    BSPathingAvoidNodeArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
        uiRefCount = 0;
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    unsigned unk14;
    unsigned uiRefCount;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {};
typedef BSTArray<unsigned, BSTArrayHeapAllocator> AvoidRefs;

struct AvoidIterator {
    AvoidIterator(AvoidRefs& refs, bool atEnd) {
        pointer = refs.size == 0 ? 0 : static_cast<unsigned*>(refs.data) + (atEnd ? refs.size : 0);
    }
    AvoidIterator(const AvoidIterator& other) : pointer(other.pointer) {}
    ~AvoidIterator() {}
    bool operator!=(const AvoidIterator& other) const { return pointer != other.pointer; }
    void Erase(AvoidRefs& refs) {
        unsigned* data = static_cast<unsigned*>(refs.data);
        unsigned index = static_cast<unsigned>(pointer - data);
        if (refs.size == 1) {
            if (data)
                refs.size = 0;
        } else {
            unsigned remaining = refs.size - index - 1;
            refs.MoveItems(data, index, index + 1, remaining, sizeof(unsigned));
            --refs.size;
        }
        pointer = !refs.size ? 0 : static_cast<unsigned*>(refs.data) + index;
    }
    unsigned* pointer;
};

class FleePackage {
public:
    BSPathingAvoidNodeArray* CreateAvoidNodeArray();

    char pad[0x40];
    PackageTarget* pTarget;
    char pad48[0xc8 - 0x48];
    AvoidRefs AvoidRefsA;
};

struct AvoidVisitor {
    BSPathingAvoidNodeArray** ppavoidNodeArray;
    float* pfavoidNodeRadius;
    AvoidVisitor(BSPathingAvoidNodeArray** a, float* r) : ppavoidNodeArray(a), pfavoidNodeRadius(r) {}
};
enum VisitAction { Stop, Continue };
extern VisitAction lambda_9205c370_operator_call(AvoidVisitor* visitor, unsigned* handle, bool* remove) throw();

// src: PC_PDB_2019 0x140f55350
BSPathingAvoidNodeArray* FleePackage::CreateAvoidNodeArray()
{
    BSPathingAvoidNodeArray* pavoidNodeArray = new BSPathingAvoidNodeArray;
    float favoidNodeRadius;
    if (pTarget) {
        favoidNodeRadius = (float)pTarget->GetTargValue();
        if (!(favoidNodeRadius > 256.0f))
            favoidNodeRadius = 256.0f;
    } else {
        favoidNodeRadius = 512.0f;
    }
    {
        AvoidVisitor visitor(&pavoidNodeArray, &favoidNodeRadius);
        AvoidIterator it(AvoidRefsA, false);
        VisitAction action = Continue;
        while (it != AvoidIterator(AvoidRefsA, true) && action == Continue) {
            bool remove = false;
            action = lambda_9205c370_operator_call(&visitor, it.pointer, &remove);
            if (remove) {
                it.Erase(AvoidRefsA);
            } else {
                ++it.pointer;
            }
        }
    }
    return pavoidNodeArray;
}
}   // namespace ns_FleePackage_CreateAvoidNodeArray
