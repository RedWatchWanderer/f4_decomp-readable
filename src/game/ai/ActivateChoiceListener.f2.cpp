// Functions of game/ai/ActivateChoiceListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "TESForm.h"
#include "shared/DynamicMemoryManagementPol.h"
#include "Actor.h"
#include "types/BGSEntryPointFunctionData.h"
#include "types/MultiActivateManager.h"

// @f4 0x1408329a0  game/ai/ActivateChoiceListener.cpp:54
namespace ns_ActivateChoiceListener_PopulateData {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() throw() { _InterlockedIncrement(&refCount); }
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};


template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw();
  ~NiPointer() throw() {
    if (ptr)
      ptr->DecRef();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pOld = ptr;
    if (pOld != apObject) {
      if (apObject)
        apObject->IncRef();
      ptr = apObject;
      if (pOld)
        pOld->DecRef();
    }
    return *this;
  }
  operator T *() const throw() { return ptr; }
  T *operator->() const throw() { return ptr; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.value;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.ptr);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        ((unsigned int)spSmartPointerOut.ptr->refCount >> 11) != iIndex)
      spSmartPointerOut = 0;
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.ptr != 0;
}

template <class T> NiPointer<T>::NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pPtr;
  ~BSTSmartPointer() throw() {
    T *p = pPtr;
    if (p && _InterlockedDecrement(&p->refCount) == 0)
      delete p;
  }
  const BSTSmartPointer &operator=(T *apRhs) throw() {
    T *old = pPtr;
    if (apRhs != old) {
      if (apRhs)
        _InterlockedIncrement(&apRhs->refCount);
      pPtr = apRhs;
      if (old && _InterlockedDecrement(&old->refCount) == 0)
        delete old;
    }
    return *this;
  }
};


template <class CharT, int N, class Pol> class BSStringT {
public:
  CharT *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  const CharT *c_str() const throw() { return pString ? pString : ""; }
  bool Set(const CharT *apString, unsigned __int64 auiMaxLen) throw();
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

template <class CharT, int N, class Pol>
unsigned __int64 BSStrrchr(const BSStringT<CharT, N, Pol> &arString, CharT acCharToFind) throw();

class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  bool GetActivateText(BSString &arstrResultString) throw();
};

class ViewCasterBase {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActivatePickRef() const throw();
};

class TBO_InstanceData {
public:
  virtual ~TBO_InstanceData() throw();
  volatile long refCount;
};

class BGSObjectInstance {
public:
  TESForm *pObject;
  BSTSmartPointer<TBO_InstanceData> spInstanceData;
  BGSObjectInstance(TESForm *apObject, TBO_InstanceData *apInstanceData) throw();
};

class BGSEntryPoint {
public:
  enum ENTRY_POINT { SET_ACTIVATE_LABEL = 0x51 };
  static bool HandleEntryPoint(ENTRY_POINT aEntryPoint, Actor *apPerkOwner, ...) throw();
};

class BGSLocalizedString {
public:
  void *data;
  const char *QString() const throw();
};

class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData {
public:
  BGSLocalizedString ButtonLabel;
};

template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned int uiCapacityFlags;
  union {
    T *pHeap;
    T local[N];
  };
  unsigned int iSize;
  unsigned int size() const throw() { return iSize; }
  T &operator[](unsigned int i) throw() {
    return ((uiCapacityFlags & 0x80000000) ? local : pHeap)[i];
  }
};

extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern Actor *pPlayer_2;

class IMultiActivateUser;
class MultiActivateManager {
public:
  enum BUTTON_INDEX {};
  struct ButtonInfo {
    BSString TextStr;
    BSTSmartPointer<IMultiActivateUser> spCallbackObj;
  };
};

class IMultiActivateUser {
public:
  virtual ~IMultiActivateUser() throw();
  volatile long refCount;
  virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo &aData) = 0;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
  BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4> ActivateChoiceListA;
  float SkipDefaultChoice;
  virtual void PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo &aData);
};

// src: PC_PDB_2019 0x1408329a0
void ActivateChoiceListener::PopulateData(MultiActivateManager::BUTTON_INDEX aIndex, MultiActivateManager::ButtonInfo &aData) {
  NiPointer<TESObjectREFR> sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
  if (sppickRef) {
    if (ActivateChoiceListA.size() != 0) {
      BGSObjectInstance pickRefInstance(sppickRef, 0);
      unsigned int uiIndex = SkipDefaultChoice == 0.0f ? aIndex - 1 : aIndex;
      if (aIndex == ::MultiActivateManager::BTN_A && SkipDefaultChoice == 0.0f) {
        sppickRef->GetActivateText(aData.TextStr);
        unsigned __int64 newlinePos = BSStrrchr(aData.TextStr, '\n');
        if (newlinePos != (unsigned __int64)-1)
          aData.TextStr.Set(aData.TextStr.c_str() + 1 + newlinePos, 0);
        BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::SET_ACTIVATE_LABEL, pPlayer_2, &pickRefInstance, &aData.TextStr);
        aData.spCallbackObj = this;
      } else if (uiIndex < ActivateChoiceListA.size()) {
        aData.TextStr.Set(ActivateChoiceListA[uiIndex]->ButtonLabel.QString(), 0);
        aData.spCallbackObj = this;
      }
    }
  }
}
}   // namespace ns_ActivateChoiceListener_PopulateData

// @f4 0x140832b40  game/ai/ActivateChoiceListener.cpp:85
namespace ns_ActivateChoiceListener_OnButtonRelease {
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject() throw();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void IncRef() throw() { _InterlockedIncrement(&refCount); }
  void DecRef() throw() {
    if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};


template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() throw() : m_pObject(0) {}
  NiPointer(T *p) throw() : m_pObject(p) {
    if (m_pObject)
      m_pObject->IncRef();
  }
  explicit NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw();
  NiPointer(const NiPointer &other) throw() : m_pObject(other.m_pObject) {
    T *object = other.m_pObject;
    if (object)
      object->IncRef();
    m_pObject = object;
  }
  void Set(T *value) throw() {
    T *old = m_pObject;
    if (value != old) {
      if (value)
        value->IncRef();
      m_pObject = value;
      if (old)
        old->DecRef();
    }
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRef();
  }
  operator T *() const throw() { return m_pObject; }
  T *operator->() const throw() { return m_pObject; }
};

class ExtraDataList;
class TESBoundObject;
class MagicItem;
class BGSPerk {
public:
  char pad[0x14];
  unsigned int iFormID;
};


class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char pad30[0x100 - 0x30];
  ExtraDataList *extraList;
  bool ActivateRef(TESObjectREFR *apActionRef, TESBoundObject *apObjecttoGet, int aiCount,
                   bool abDefaultProcessingOnly, bool abFromScript, bool abLooping) throw();
  void QuickRelease(MagicItem *apSpell, TESObjectREFR *apTarget, TESBoundObject *apSource) throw();
};

namespace TESObjectREFR_Events {
void SendPerkEntryRun(unsigned int auiPerkFormID, unsigned short ausPerkEntryID,
                      const NiPointer<TESObjectREFR> &apTargetRef,
                      const NiPointer<TESObjectREFR> &apPerkOwner) throw();
}

class ViewCasterBase {
public:
  BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QActivatePickRef() const throw();
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
  static bool GetSmartPointer(const H &h, NiPointer<T> &out) {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.m_pObject->refCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.m_pObject != 0;
  }
};
extern short ExtraDataList_GetCount(const ExtraDataList *self) throw();
class BGSEntryPointFunctionData;
extern unsigned short BGSEntryPointFunctionData_GetID(const BGSEntryPointFunctionData *self) throw();
extern BGSPerk *BGSEntryPointFunctionData_GetParentPerk(const BGSEntryPointFunctionData *self) throw();

extern ViewCasterBase *BSTSingletonSDMBase_pinstanceS_ViewCaster;
extern TESObjectREFR *pPlayer_2;

class BGSEntryPointFunctionData {
public:
  virtual ~BGSEntryPointFunctionData() throw();
  char pad[0x18];
};
class BGSEntryPointFunctionDataActivateChoice : public BGSEntryPointFunctionData {
public:
  MagicItem *pSpell;
};

template <class T, unsigned N> class BSTSmallArray {
public:
  unsigned int uiCapacityFlags;
  union {
    T *pHeap;
    T local[N];
  };
  unsigned int iSize;
  unsigned int size() const throw() { return iSize; }
  T &operator[](unsigned int i) throw() {
    return ((uiCapacityFlags & 0x80000000) ? local : pHeap)[i];
  }
};

class MultiActivateManager {
public:
  enum BUTTON_INDEX {};
};

class IMultiActivateUser {
public:
  virtual ~IMultiActivateUser() throw();
  void *pad;
};

class ActivateChoiceListener : public IMultiActivateUser {
public:
  BSTSmallArray<BGSEntryPointFunctionDataActivateChoice *, 4> ActivateChoiceListA;
  float SkipDefaultChoice;
  virtual void OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex);
};

template <class T> NiPointer<T>::NiPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &h) throw() : m_pObject(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}

// src: PC_PDB_2019 0x140832b40
void ActivateChoiceListener::OnButtonRelease(MultiActivateManager::BUTTON_INDEX aIndex) {
  NiPointer<TESObjectREFR> sppickRef(BSTSingletonSDMBase_pinstanceS_ViewCaster->QActivatePickRef());
  if (sppickRef) {
    unsigned int uiIndex = SkipDefaultChoice == 0.0f ? aIndex - 1 : aIndex;
    if (aIndex == ::MultiActivateManager::BTN_A && SkipDefaultChoice == 0.0f) {
      TESObjectREFR *pPlayer = pPlayer_2;
      sppickRef->ActivateRef(pPlayer, 0, ExtraDataList_GetCount(sppickRef->extraList), false, false, false);
    } else if (uiIndex < ActivateChoiceListA.size()) {
      BGSEntryPointFunctionDataActivateChoice *pselectedChoice = ActivateChoiceListA[uiIndex];
      unsigned short usid = BGSEntryPointFunctionData_GetID(pselectedChoice);
      BGSPerk *pPerk = BGSEntryPointFunctionData_GetParentPerk(pselectedChoice);
      if (usid != 0xffff && pPerk)
        TESObjectREFR_Events::SendPerkEntryRun(pPerk->iFormID, usid, NiPointer<TESObjectREFR>(sppickRef),
                                               NiPointer<TESObjectREFR>(pPlayer_2));
      if (pselectedChoice->pSpell)
        pPlayer_2->QuickRelease(pselectedChoice->pSpell, sppickRef, 0);
    }
  }
}
}   // namespace ns_ActivateChoiceListener_OnButtonRelease
