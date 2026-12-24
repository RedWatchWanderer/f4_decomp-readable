// Functions of bshavok/bhkCharProxyController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141dc2a90
namespace ns_bhkCharProxyController_dtor {
struct hknpBodyId : hkHandle<unsigned, 0x7fffffff, struct hknpBodyIdBaseDiscriminant> {
};

class hknpThreadSafetyCheck {
public:
  void acquireWriteAccess();
  void releaseWriteAccess();
};
class hknpBodyManager {
public:
  void clearAllPropertiesFromBody(hknpBodyId bodyId);
};
class hknpWorld {
public:
  char pad000[0x10];
  hknpBodyManager m_bodyManager;
  char pad011[0x690 - 0x11];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  __forceinline void clearAllPropertiesFromBody(hknpBodyId bodyId) {
    m_threadSafetyCheck.acquireWriteAccess();
    m_bodyManager.clearAllPropertiesFromBody(bodyId);
    m_threadSafetyCheck.releaseWriteAccess();
  }
};

class hknpCharacterProxyListener;
class hknpCharacterProxy {
public:
  void removeListener(hknpCharacterProxyListener *listener);
};
class hknpBSCharacterProxy : public hknpCharacterProxy {
public:
  void clearOverlappingTriggers();
};
class hknpCharacterProxyListener : public hkReferencedObject {
public:
  virtual ~hknpCharacterProxyListener() {}
};

class bhkCharacterController;
class bhkWorld {
public:
  bool UnregisterCharacterForNextUpdate(bhkCharacterController &arCon);
  char pad00[0x60];
  hknpWorld *pWorld;
};

class bhkCharacterController {
public:
  virtual ~bhkCharacterController();
  virtual void Unk01(); virtual void Unk02(); virtual void Unk03(); virtual void Unk04(); virtual void Unk05(); virtual void Unk06(); virtual void Unk07(); virtual void Unk08(); virtual void Unk09(); virtual void Unk10(); virtual void Unk11(); virtual void Unk12(); virtual void Unk13(); virtual void Unk14(); virtual void Unk15(); virtual void Unk16(); virtual void Unk17(); virtual void Unk18(); virtual void Unk19(); virtual void Unk20(); virtual void Unk21(); virtual void Unk22(); virtual void Unk23(); virtual void Unk24(); virtual void Unk25(); virtual void Unk26(); virtual void Unk27(); virtual void Unk28(); virtual void Unk29(); virtual void Unk30(); virtual void Unk31(); virtual void Unk32(); virtual void Unk33(); virtual void Unk34(); virtual void Unk35(); virtual void Unk36(); virtual void Unk37(); virtual void Unk38(); virtual void Unk39(); virtual void Unk40(); virtual void Unk41(); virtual void Unk42(); virtual void Unk43(); virtual void Unk44(); virtual void Unk45(); virtual void Unk46(); virtual void Unk47(); virtual void Unk48(); virtual void Unk49(); virtual void Unk50(); virtual void Unk51(); virtual void Unk52(); virtual void Unk53(); virtual void Unk54(); virtual void Unk55(); virtual void Unk56(); virtual void Unk57(); virtual void Unk58(); virtual void Unk59(); virtual void Unk60(); virtual void Unk61(); virtual void Unk62(); virtual void Unk63();
  virtual bhkWorld *GetbhkWorldImpl() const;
  virtual hknpBodyId GetBodyIdImpl() const;
  bhkWorld *GetbhkWorld() const { return GetbhkWorldImpl(); }
  hknpBodyId GetBodyId() const { return GetBodyIdImpl(); }
  char pad08[0x448];
};

class bhkCharacterProxy {
public:
  virtual ~bhkCharacterProxy();
  char pad08[0x8];
  hknpBSCharacterProxy *pProxy;
  char pad18[0x440 - 0x18];
};

template <unsigned Bytes> class BSTSmallArrayHeapAllocator {
public:
  unsigned capacity : 31;
  unsigned isLocal : 1;
  union {
    void *heap;
    unsigned char local[Bytes];
  };
  void *GetData() { return isLocal ? local : heap; }
};
template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
  T *GetData() { return static_cast<T *>(Allocator::GetData()); }
  unsigned Find(const T &item) {
    unsigned index = -1;
    for (int i = 0; static_cast<unsigned>(i) < size && index == -1; ++i)
      if (GetData()[i] == item)
        index = i;
    return index;

  }
  void RemoveFast(unsigned index) {
    unsigned remaining = size - index - 1;
    unsigned moved = remaining < 1 ? remaining : 1;
    const unsigned srcIndex = size - moved;
    MoveItems(GetData(), index, srcIndex, moved, sizeof(T));
    --size;
  }
};

class bhkCharProxyController : public hknpCharacterProxyListener, public bhkCharacterController {
public:
  virtual ~bhkCharProxyController();
  hkVector4f CachedPredictedPosition;
  bhkCharacterProxy Proxy;
  unsigned NoSupportShapeKey;
  bool bNoStairFixup;
  void *pDeferredCommands;
};

extern BSSpinLock ProxyControllerALock;
extern BSTArray<bhkCharProxyController *, BSTSmallArrayHeapAllocator<0xa0> > ProxyControllerA;

// src: PC_PDB_2019 0x141dc2a90
bhkCharProxyController::~bhkCharProxyController() {
  {
    BSAutoLock<BSSpinLock> lock(ProxyControllerALock);
    bhkCharProxyController *self = this;
    unsigned index = ProxyControllerA.Find(self);
    if (index != -1)
      ProxyControllerA.RemoveFast(index);
  }
  Proxy.pProxy->clearOverlappingTriggers();
  bhkWorld *world = GetbhkWorld();
  if (world) {
    if (Proxy.pProxy)
      Proxy.pProxy->removeListener(this);
    world->UnregisterCharacterForNextUpdate(*this);
    hknpWorld *npWorld = world->pWorld;
    if (npWorld) {
      hknpBodyId bodyId = GetBodyId();
      npWorld->clearAllPropertiesFromBody(bodyId);
    }
  }
}
}   // namespace ns_bhkCharProxyController_dtor
