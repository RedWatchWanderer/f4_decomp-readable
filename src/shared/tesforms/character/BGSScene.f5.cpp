// Functions of shared/tesforms/character/BGSScene in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiPoint3.h"
#include <intrin.h>
#include "NiAVObject.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "TESForm.h"

// @f4 0x1405911d0  shared/tesforms/character/BGSScene.cpp:2346
namespace ns_BGSScene_FindCenterPointFunctor_operator_call {
class TESObjectREFR;
class TESQuest;
class BGSBaseAlias;

namespace BSContainer { enum ForEachResult { Stop, Continue }; }
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  long refCount;
  void Release() throw() {
    if ((_InterlockedDecrement(&refCount) & 0x3ff) == 0)
      DeleteThis();
  }
};
template <unsigned Bits, unsigned Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  struct Methods {
    void *formMethods[0x460 / 8];
    NiAVObject *(*Get3D)(TESObjectREFR *);
  };
  NiAVObject *Get3D() throw() {
    return (*reinterpret_cast<Methods **>(this))->Get3D(this);
  }
  char referenceState[0xd0 - 0x30];
  NiPoint3 data_location;
};
class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
  BGSBaseAlias *GetAlias(unsigned) const throw();
};
class BGSBaseAlias {
public:
  char aliasData[0x1c];
  unsigned uiFlags;
  bool hasFlag(unsigned bit) const {
    return ((unsigned char)(uiFlags >> bit) & 1) != 0;
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->Release();
  }
  void Set(T *value) throw() {
      if (m_pObject != value) {
          T *old = m_pObject;
          if (value)
              _InterlockedIncrement(&value->refCount);
          m_pObject = value;
          if (old)
              old->Release();
      }
  }
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(
        const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &handle,
        NiPointer<T> &out) throw()
  {
      const unsigned int bits = handle.value;
      if (bits)
      {
          const unsigned int index = bits & 0x1fffff;
          const unsigned int age = bits & 0x3e00000;
          HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
          out.Set(static_cast<T*>(entry.object));
          if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age || (static_cast<unsigned int>(out.m_pObject->refCount) >> 11) != index)
          {
              out.Set(0);
          }
      }
      else
      {
          out.Set(0);
      }
      return out.m_pObject != 0;
  }
};
struct RefPtr : NiPointer<TESObjectREFR> {
  explicit RefPtr(const ObjectHandle &handle) throw() {
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(handle, *this);
  }
};
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
enum SCENE_ACTOR_FLAG { SAF_NONE };
class BGSScene {
public:
  char formAndKeywords[0xa8];
  TESQuest *pParentQuest;
  TESQuest *GetParentQuest() const { return pParentQuest; }
  unsigned GetReferencesSceneID(const TESObjectREFR *) const throw();
  bool GetSceneActorFlagValue(unsigned, SCENE_ACTOR_FLAG) const throw();
  class FindCenterPointFunctor {
  public:
    BGSScene *pParentScene;
    NiPoint3 MinLocation;
    NiPoint3 MaxLocation;
    unsigned short usCount;
    bool bIgnoreParentScene;
    BSContainer::ForEachResult operator()(unsigned auiAliasID);
  };
};

static inline float MINF(float a, float b) { return a < b ? a : b; }
static inline float MAXF(float a, float b) { return a > b ? a : b; }
// src: PC_PDB_2019 0x1405911d0
BSContainer::ForEachResult BGSScene::FindCenterPointFunctor::operator()(unsigned auiAliasID) {
  if (auiAliasID != ~0u && pParentScene) {
    const unsigned &aliasID = auiAliasID;
    RefPtr spref(pParentScene->GetParentQuest()->GetAliasedRef(aliasID));

    if (spref.m_pObject && spref.m_pObject != TESObjectREFR_pPlayerRefr && spref.m_pObject->Get3D()) {
      BGSScene *scene = pParentScene;
      unsigned id = scene->GetReferencesSceneID(spref.m_pObject);
      BGSBaseAlias *alias = scene->GetParentQuest()->GetAlias(id);
      bool ignore = alias ? alias->hasFlag(24) : false;
      if (!ignore && !scene->GetSceneActorFlagValue(id, (SCENE_ACTOR_FLAG)1)) {
        const NiPoint3 &loc = spref.m_pObject->data_location;
        if (MinLocation.x == 3.402823466e+38F) {
          MinLocation = loc;
        } else {
          MinLocation.x = MINF(MinLocation.x, loc.x);
          MinLocation.y = MINF(MinLocation.y, loc.y);
          MinLocation.z = MINF(MinLocation.z, loc.z);
        }
        if (MaxLocation.x == 1.175494351e-38F) {
          MaxLocation = loc;
        } else {
          MaxLocation.x = MAXF(MaxLocation.x, loc.x);
          MaxLocation.y = MAXF(MaxLocation.y, loc.y);
          MaxLocation.z = MAXF(MaxLocation.z, loc.z);
        }
        ++usCount;
      }
    }
  }
  return BSContainer::Continue;
}
}   // namespace ns_BGSScene_FindCenterPointFunctor_operator_call
