#include "BSSoundHandle.h"
#include "BSPointerHandle.h"
#include "MemoryManager.h"
#include "TESObjectREFR.h"
#include "shared/BSAudio.h"
#include "shared/BSAudioManager.h"
#include "shared/BSISoundDescriptor.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "shared/HandleManager.h"
#include "types/BGSSoundDescriptorForm.h"
#include "enums/BSContainer.h"
extern bool BSSoundHandle_IsPaused(BSSoundHandle const *self);
extern bool BSSoundHandle_Release(BSSoundHandle *self, bool abImmediate);
extern class BSAudio &BSAudioManager_QInstance();
extern float BSAudioManager_GetListenerDistance(BSAudioManager const *self, class NiPoint3 const &arEmitterPosition);
extern bool BSAudioManager_GetSoundHandle(BSAudioManager *self, class BSSoundHandle &arHandle,
                          class BSISoundDescriptor const &arDescriptor, float afDistance,
                          unsigned int auiUsageFlags, void *apData);
extern bool TESSound_CalcBeamData(class TESObjectREFR const &arRef, class NiPoint3A &arBeamLoc,
                          class NiPoint3A &arOffset);
extern bool BSSoundHandle_SetPosition(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool BSSoundHandle_SetBeamEnd(BSSoundHandle *self, class NiPoint3 const &arPos);
extern bool BSSoundHandle_Play(BSSoundHandle *self);
extern float BSRandom_Float(float aMin, float aMax);
extern bool BSSoundHandle_FadeOutAndRelease(BSSoundHandle *self, unsigned short ausMilliseconds);

namespace TESSoundDefs {
struct RepeaterData {
  float MinDelay, MaxDelay;
  bool Stackable;
};
}
class TESSound {
public:
  char formData[0x68];
  BGSSoundDescriptorForm *pDescriptor;
  TESSoundDefs::RepeaterData RepeatData;
};
struct RepeaterData {
  long uiRefCount;
  BSSoundHandle CurrSound;
  TESSound *rSoundBase;
  float Countdown;
  __forceinline ~RepeaterData() {
    if (CurrSound.iSoundID != ~0u)
      BSSoundHandle_FadeOutAndRelease(&CurrSound, 500);
  }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
};
struct RepeaterPtr {
  RepeaterData *pPtr;
  RepeaterPtr(const RepeaterPtr &other) : pPtr(other.pPtr) {
    if (pPtr)
      _InterlockedIncrement(&pPtr->uiRefCount);
  }
  __forceinline ~RepeaterPtr() {
    RepeaterData *held = pPtr;
    if (held && !_InterlockedDecrement(&held->uiRefCount))
      delete held;
  }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer() : m_pObject(0) {}
  ~NiPointer() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  T *operator->() const { return m_pObject; }
  T &operator*() const { return *m_pObject; }
  operator T *() const { return m_pObject; }
  NiPointer &operator=(T *apObject) {
      if (m_pObject != apObject) {
          T *pold = m_pObject;
          if (apObject)
              apObject->IncRefCount();
          m_pObject = apObject;
          if (pold)
              pold->DecRefCount();
      }
      return *this;
  }
};
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                              NiPointer<T> &spSmartPointerOut);
};
struct HandleEntry {
  unsigned iHandleEntryBits;
  BSHandleRefObject *pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle, NiPointer<T> &spSmartPointerOut) {
  const unsigned iBits = aHandle.iBits;
  if (iBits) {
    const unsigned iIndex = iBits & 0x1fffff;
    const unsigned iAge = iBits & 0x3e00000;
    HandleEntry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned>(spSmartPointerOut.m_pObject->m_uiRefCount) >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> RefResolver;

struct UpdateRepeater {
  const float &frameTime;
};
extern const NiPoint3 NiPoint3_ZERO;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;

// src: PC_PDB_2019 0x140c929c0
int TESAudio_lambda_cfc6498f_operator_call(UpdateRepeater *self, RefHandle &aRepeaterRefHndl, RepeaterPtr aspRepeaterData,
                  bool &arShouldRemove) throw() {
  BSSoundHandle &sound = aspRepeaterData.pPtr->CurrSound;
  if (!BSSoundHandle_IsPaused(&sound)) {
    float remaining = aspRepeaterData.pPtr->Countdown - self->frameTime;
    if (remaining <= 0.0f) {
      NiPointer<TESObjectREFR> sprepeaterRef;
      RefResolver::GetSmartPointer(aRepeaterRefHndl, sprepeaterRef);
      if (!sprepeaterRef.m_pObject)
        arShouldRemove = true;
      else {
        TESSound *source = aspRepeaterData.pPtr->rSoundBase;
        BGSSoundDescriptorForm *descriptor = source->pDescriptor;
        if (!source->RepeatData.Stackable)
          BSSoundHandle_Release(&sound, false);
        float distance = BSAudioManager_GetListenerDistance(&BSAudioManager_QInstance(), sprepeaterRef.m_pObject->data.Location);
        BSAudioManager_GetSoundHandle(&BSAudioManager_QInstance(), sound, *descriptor, distance, 16, 0);
        NiPoint3A beamPos, offset;
        beamPos.x = NiPoint3_ZERO.x;
        beamPos.y = NiPoint3_ZERO.y;
        beamPos.z = NiPoint3_ZERO.z;
        offset.x = NiPoint3_ZERO.x;
        offset.y = NiPoint3_ZERO.y;
        offset.z = NiPoint3_ZERO.z;
        if (TESSound_CalcBeamData(*sprepeaterRef.m_pObject, beamPos, offset)) {
          BSSoundHandle_SetPosition(&sound, beamPos);
          BSSoundHandle_SetBeamEnd(&sound, offset);
        } else
          BSSoundHandle_SetPosition(&sound, sprepeaterRef.m_pObject->data.Location);
        BSSoundHandle_Play(&sound);
        source = aspRepeaterData.pPtr->rSoundBase;
        remaining = BSRandom_Float(source->RepeatData.MinDelay, source->RepeatData.MaxDelay);
      }
    }
    aspRepeaterData.pPtr->Countdown = remaining;
  }
  return BSContainer::Continue;
}
