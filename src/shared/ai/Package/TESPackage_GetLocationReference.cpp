#include "NiRefObject.h"
#include "TESForm.h"
#include "types/BGSKeyword.h"

class Actor;
class TESPackage;
enum PACK_LOC_TYPE {
  nearReference = 0,
  nearCurrentLocation = 2,
  nearEditorLocation = 3,
  objectID = 4,
  PLT_TYPE = 5,
  linkedReference = 6,
  referenceAlias = 8,
  locationAlias = 9,
  PLT_EDITOR_CELL = 13,
  collectionAlias = 14
};
class PackageLocation {
public:
  PACK_LOC_TYPE GetLocType() const throw();
  TESObjectREFR *GetLocReference() const throw();
  void *vtable;
  char eLocType;
  unsigned iRad, uiRefCollectionIndex;
  union {
    TESForm *pObject;
    unsigned uiAliasID;
  };
};
class BSHandleRefObject : public NiRefObject {
public:
  void ReleaseHandleRef() throw() {
    long count = _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  TESObjectREFR *GetLinkedRef(BGSKeyword *) throw();
};
template <unsigned INDEX_BITS, unsigned AGE_BITS> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle(const BSUntypedPointerHandle &src)
      : handle(src.handle) {}
  const unsigned *Raw() const { return &handle; }
  unsigned handle;
};
template <class T, class H> class BSPointerHandle : public H {};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class AIProcess {
public:
  RefHandle GetGenericLocation() const throw();
};
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *) throw();
class Actor : public TESObjectREFR {
public:
  char actorState[0x300 - 0x30];
  AIProcess *pCurrentProcess;
};
class BGSLocation : public TESForm {
public:
  char locationData[0x70 - 0x20];
  RefHandle hWorldLocMarker;
};
class TESQuest {
public:
  BGSLocation *GetAliasedLoc(unsigned) const throw();
  RefHandle GetAliasCollectionRef(unsigned, int) const throw();
  RefHandle GetAliasedRef(unsigned) const throw();
};
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

struct SmartPtr;
bool ResolveHandle(const unsigned *, SmartPtr &) throw();
struct SmartPtr {
  TESObjectREFR *m_pObject;
  SmartPtr(const unsigned *ahHandle) : m_pObject(0) {
    ResolveHandle(ahHandle, *this);
  }
  SmartPtr() : m_pObject(0) {}
  ~SmartPtr() throw() {
    if (m_pObject)
      m_pObject->ReleaseHandleRef();
  }
  void Set(TESObjectREFR *value) {
    TESObjectREFR *old = m_pObject;
    if (old != value) {
      if (value)
        value->IncRefCount();
      m_pObject = value;
      if (old)
        old->ReleaseHandleRef();
    }
  }
};

inline bool ResolveHandle(const unsigned *ahHandle,
                                    SmartPtr &out) throw() {
  if (*ahHandle) {
    unsigned index = *ahHandle & 0x1fffff;
    unsigned age = *ahHandle & 0x3e00000;
    HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
    out.Set(static_cast<TESObjectREFR *>(entry.object));
    if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
        (out.m_pObject->m_uiRefCount >> 11) != index)
      out.Set(0);
  } else
    out.Set(0);
  return out.m_pObject != 0;
}

class TESPackage : public TESForm {
public:
  char packageData[0x38 - 0x20];
  PackageLocation *pPackLoc;
  char packageEvents[0x70 - 0x40];
  TESQuest *pOwnerQuest;
  TESObjectREFR *GetLocationReference(Actor *apActor);
};

// src: PC_PDB_2019 0x14071aa30
TESObjectREFR *TESPackage::GetLocationReference(Actor *apActor) {
  TESObjectREFR *result = 0;
  PackageLocation *pLoc = pPackLoc;
  if (pLoc && pLoc->GetLocType() != nearCurrentLocation) {
    switch (pLoc->GetLocType()) {
    case nearReference:
      if (pLoc->GetLocReference())
        result = pLoc->GetLocReference();
      break;
    case linkedReference:
      if (apActor && apActor->GetLinkedRef(0))
        result = apActor->GetLinkedRef(0);
      break;
    case nearEditorLocation:
    case PLT_EDITOR_CELL:
      if (apActor)
        result = apActor;
      break;
    case objectID:
    case PLT_TYPE:
      if (apActor && apActor->pCurrentProcess &&
          AIProcess_GetPackageThatIsRunning_2(apActor->pCurrentProcess) == this) {
        SmartPtr spref(
            apActor->pCurrentProcess->GetGenericLocation().Raw());
        result = spref.m_pObject;
        if (!result)
          result = apActor;
      }
      break;
    case locationAlias:
    case referenceAlias:
    case collectionAlias: {
      TESQuest *pquest = pOwnerQuest;
      SmartPtr spref;
      if (pquest) {
        if (pLoc->GetLocType() == locationAlias) {
          BGSLocation *ploc = pquest->GetAliasedLoc(pLoc->uiAliasID);
          if (ploc) {
            RefHandle marker = ploc->hWorldLocMarker;
            ResolveHandle(&marker.handle, spref);
            result = spref.m_pObject;
          }
        } else if (pLoc->GetLocType() == collectionAlias) {
          ResolveHandle(
              pquest
                  ->GetAliasCollectionRef(pLoc->uiAliasID,
                                          pLoc->uiRefCollectionIndex)
                  .Raw(),
              spref);
          result = spref.m_pObject;
        } else if (pLoc->GetLocType() == referenceAlias) {
          ResolveHandle(pquest->GetAliasedRef(pLoc->uiAliasID).Raw(),
                                  spref);
          result = spref.m_pObject;
        }
      }

      if (!result)
        result = apActor;

      break;
    }
    }
  } else if (apActor)
    result = apActor;
  return result;
}
