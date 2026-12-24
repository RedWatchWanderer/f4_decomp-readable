// Functions of game/audio/TESAudio in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <math.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <intrin.h>

// @f4 0x140c8c5c0
namespace ns_TESAudio_UpdateTimeSensitiveAudio {
extern bool ESMLoaded_2;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_57;
extern const float BSTimer_fGlobalTimeMultiplier;
extern float flastTargetMultS;
extern float flastPlayerMultS;

float VATS_GetUpdateMult(void* vats, const void* reference);
float VATS_GetPlayerUpdateMult(void* vats);
void* BGSAudio_QMasterSoundCategory();
void BSSoundCategoryHandle_ctor(void* handle, void* category);
void BSSoundCategoryHandle_SetFrequency(void* handle, float frequency);
void PlayerOPMMgr_SetSoundFrequencyMult(float frequency);

namespace TESAudio
{
// src: PC_PDB_2019 0x140c8c5c0
void UpdateTimeSensitiveAudio()
{
    if (!ESMLoaded_2)
        return;

    float targetTimeScale = BSTimer_fGlobalTimeMultiplier;
    float targetMult = VATS_GetUpdateMult((void*)BSTSingletonSDMBase_pinstanceS_57, nullptr) * targetTimeScale;
    float playerTimeScale = BSTimer_fGlobalTimeMultiplier;
    float playerMult = VATS_GetPlayerUpdateMult((void*)BSTSingletonSDMBase_pinstanceS_57) * playerTimeScale;
    void* masterCategory = BGSAudio_QMasterSoundCategory();

    if (fabsf(targetMult - flastTargetMultS) > 0.001f)
    {
        void* hmasterCat;
        void* category = masterCategory ? (char*)masterCategory + 0x30 : nullptr;
        BSSoundCategoryHandle_ctor(&hmasterCat, category);
        BSSoundCategoryHandle_SetFrequency(&hmasterCat, targetMult);
        flastTargetMultS = targetMult;
    }

    if (fabsf(playerMult - flastPlayerMultS) > 0.001f)
    {
        PlayerOPMMgr_SetSoundFrequencyMult(playerMult);
        flastPlayerMultS = playerMult;
    }
}
}
}   // namespace ns_TESAudio_UpdateTimeSensitiveAudio

// @f4 0x140c8da20
namespace ns_TESAudio_PlayWeaponFireSounds {
extern void* BSTSingletonSDMBase_pinstanceS_57;
extern float BSTimer_fGlobalTimeMultiplierTarget;
extern uint16_t uWeaponSoundOverlapFadeMSecs_uValue_str;

struct Object
{
    uint8_t unk00[0x20];
    uint32_t unk20;
};

struct Subject
{
    uint8_t unk00[0xa0];
    uint32_t unkA0;
};

struct Source
{
    uint8_t unk00[0x80];
    Object* lowTarget;
    Object* fallbackTarget;
    Object* highTarget;
    float threshold;
};

float VATS_GetUpdateMult(void* data, uint32_t index);
void* BSAudioManager_QInstance();
float BSAudioManager_GetListenerDistance(void* effect, uint32_t* value);
bool BSSoundHandle_IsValid(Object* object);
void BSSoundHandle_FadeOutAndRelease(Object* object, uint16_t mode);
void BSAudioManager_GetSoundHandle(void* effect, Object* object, uint32_t* field, float value, uint32_t flags, void* unused);
void BSSoundHandle_SetObjectToFollow(Object* object, Subject* subject);
void BSSoundHandle_Play(Object* object);
uint32_t TESAudio_QCurrentReverbClass();
Object* BGSSoundKeywordMapping_GetReverbDescriptor(Source* source, uint32_t selector);
bool TESAudio_QCurrentSpaceIsExterior();

static __forceinline void Apply(Object* object, Object* fieldObject,
                                          Subject* subject, float value)
{
    if (BSSoundHandle_IsValid(object))
        BSSoundHandle_FadeOutAndRelease(object, uWeaponSoundOverlapFadeMSecs_uValue_str);
    BSAudioManager_GetSoundHandle(BSAudioManager_QInstance(), object, &fieldObject->unk20, value, 0x10, 0);
    BSSoundHandle_SetObjectToFollow(object, subject);
    BSSoundHandle_Play(object);
}

void TESAudio_PlayWeaponFireSounds(Source* source, Subject* subject,
                   Object* first, Object* second)
{
    float scale = BSTimer_fGlobalTimeMultiplierTarget;
    float factor = VATS_GetUpdateMult(BSTSingletonSDMBase_pinstanceS_57, 0) * scale;
    float value = BSAudioManager_GetListenerDistance(BSAudioManager_QInstance(), &subject->unkA0);

    Object* fieldObject;
    bool high;
    if (source->highTarget && factor <= source->threshold)
    {
        fieldObject = source->highTarget;
        high = true;
    }
    else
    {
        fieldObject = source->lowTarget;
        high = false;
    }

    if (fieldObject)
        Apply(first, fieldObject, subject, value);

    if (high)
        return;

    Object* secondaryField = BGSSoundKeywordMapping_GetReverbDescriptor(source, TESAudio_QCurrentReverbClass());
    if (!secondaryField)
    {
        if (!TESAudio_QCurrentSpaceIsExterior())
            return;
        secondaryField = source->fallbackTarget;
        if (!secondaryField)
            return;
    }
    Apply(second, secondaryField, subject, value);
}
}   // namespace ns_TESAudio_PlayWeaponFireSounds

// @f4 0x140c8e510
namespace ns_TESAudio_RegisterRepeaterRef {
class BGSSoundDescriptorForm;
class TESSound : public TESForm {
public:
  char boundAnimObjectFields[0x48];
  BGSSoundDescriptorForm *pDescriptor;
  struct {
    float MinDelay, MaxDelay;
    bool Stackable;
  } RepeatData;
};
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Handle> class BSPointerHandle : public Handle {
public:
  BSPointerHandle() {}
  BSPointerHandle(const BSPointerHandle &rhs) { value = rhs.value; }
};
class TESObjectREFR;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR : public TESForm {
public:
  char referenceComponents[0xa0];
  struct {
    char transform[0x20];
    TESForm *pObjectReference;
  } data;
  RefHandle GetHandle() throw(); // Q14: no unwind from this call
};

class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  BSSoundHandle() throw() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
  bool
  FadeOutAndRelease(unsigned short) throw(); // Q14: no unwind from this call
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned,
                 unsigned) throw(); // Q14: no unwind from this call
}
namespace BSRandom {
float Float(float, float) throw(); // Q14: no unwind from this call
}
extern void *operator_new(size_t) throw(); // Q14: no unwind from this call
namespace TESAudio {
namespace {
struct RepeaterData {
  volatile long refCount;
  BSSoundHandle soundHandle;
  TESSound *sound;
  float delay;
  RepeaterData(TESSound *marker, float interval) throw()
      : refCount(0), sound(marker), delay(interval) {}
  ~RepeaterData() throw() {
    if (soundHandle.iSoundID != ~0u)
      soundHandle.FadeOutAndRelease(500);
  }
  static void *operator new(size_t size) throw() { return operator_new(size); }
  static void operator delete(void *p) throw() {
    MemoryManager::Instance().Deallocate(p, false);
  }
};
} // namespace
} // namespace TESAudio
using namespace TESAudio;
extern void *BSTSmartPointer_operator_assign_TESAudio_RepeaterData(void *,
                           void *) throw(); // Q14: no unwind from this call
struct RepeaterPtr {
  RepeaterData *ptr;
  RepeaterPtr() throw() : ptr(0) {}
  ~RepeaterPtr() throw() {
    if (ptr && _InterlockedDecrement(&ptr->refCount) == 0) {
      RepeaterData *data = ptr;
      data->~RepeaterData();
      RepeaterData::operator delete(data);
    }
  }
};
struct RepeaterEntry {
  unsigned key;
  RepeaterData *value;
  RepeaterEntry *next;
};
struct RepeaterTable {
  unsigned flags, capacity, freeCount, lastFree;
  RepeaterEntry *sentinel;
  void *allocator;
  RepeaterEntry *entries;
  RepeaterEntry *Find(unsigned hash, const unsigned &key) throw() {
    RepeaterEntry *found = 0;
    if (entries) {
      RepeaterEntry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  bool GetAt(unsigned hash, const unsigned &key, RepeaterData *&data) throw() {
    RepeaterEntry *entry = Find(hash, key);
    bool valid = entry != 0;
    if (valid)
      data = entry->value;
    return valid;
  }
};
extern RepeaterTable TESAudio_UpdateRepeaterRefs_data;
extern bool BSTScatterTableKernel_SetAt_TESAudio_7(void *, void *, unsigned, void *, void *,
                          void *) throw(); // Q14: no unwind from this call
extern void BSTScatterTableBase_Rehash_TESAudio_7(void *) throw(); // Q14: no unwind from this call
namespace TESAudio {
// src: PC_PDB_2019 0x140c8e510
void RegisterRepeaterRef(TESObjectREFR &arMarkerRef) {
  TESSound *sound = static_cast<TESSound *>(arMarkerRef.data.pObjectReference);
  if (!sound || sound->cFormType != 0x12 ||
      (sound->RepeatData.MinDelay == 0 && sound->RepeatData.MaxDelay == 0) ||
      !sound->pDescriptor)
    return;
  RefHandle markerHndl = arMarkerRef.GetHandle();
  RepeaterPtr spdata;
  unsigned hash;
  BSCRC32::GenerateCRC(hash, markerHndl.value, 0);
  RepeaterData *data;
  if (TESAudio_UpdateRepeaterRefs_data.GetAt(hash, markerHndl.value, data)) {
    RepeaterData *value = data;
    if (value) {
      _InterlockedIncrement(&value->refCount);
      spdata.ptr = value;
      return;
    }
  }
  float delay =
      BSRandom::Float(sound->RepeatData.MinDelay, sound->RepeatData.MaxDelay);
  BSTSmartPointer_operator_assign_TESAudio_RepeaterData(&spdata, new RepeaterData(sound, delay));
  unsigned insertHash;
  BSCRC32::GenerateCRC(insertHash, markerHndl.value, 0);
  const unsigned hashValue = insertHash;
  struct NoOpPreviousValueFunctor {
  } handler;
  while (!BSTScatterTableKernel_SetAt_TESAudio_7(&TESAudio_UpdateRepeaterRefs_data, TESAudio_UpdateRepeaterRefs_data.entries, hashValue,
                        &markerHndl, &spdata, &handler))
    BSTScatterTableBase_Rehash_TESAudio_7(&TESAudio_UpdateRepeaterRefs_data);
}
} // namespace TESAudio
}   // namespace ns_TESAudio_RegisterRepeaterRef
