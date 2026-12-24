// Functions of bsaudio/BSAudioManager in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSSpinLock.h"
#include "NiPoint3.h"

// @f4 0x141ad17c0
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BSAudioManager_HandleRegisterMovingSound {
#define NIPOINT3COPY_SPECIAL_MEMBERS

class NiAVObject {
public:
  char sceneState[160];
  NiPoint3 worldTranslate;
};
template <class T> class NiPointer {
public:
  T *ptr;
};
class BSISoundOutputModel;
class BSSoundMessage {
public:
  NiPoint3 position;
  unsigned reserved;
  void *payload[5];
  unsigned id, type;
};
class SoundMessageStack {
public:
  BSSoundMessage *Pop();
};
class BSGameSound {
public:
  struct Output {
    struct Methods {
      void *otherMethods[14];
      bool (*hasOverride)(Output *);
    } *methods;
  };
  char soundState[112];
  Output *output;
  char emitterState[32];
  unsigned uiStateFlags;
  bool IsSynchronous() const { return (static_cast<unsigned char>(uiStateFlags >> 4) & 1) != 0; }
  void SetEmitterPosition(const NiPoint3 &);
  void QueueMessage(BSSoundMessage *);
  void SetOutputModel(const BSISoundOutputModel *);
};
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
void GenerateCRC(unsigned &, unsigned __int64, unsigned);
} // namespace BSCRC32

static inline unsigned SoundKeyHash(unsigned key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, key, 0);
  return hash;
}
static inline unsigned SoundKeyHash(const NiAVObject *key) {
  unsigned hash;
  BSCRC32::GenerateCRC(hash, reinterpret_cast<unsigned __int64>(key), 0);
  return hash;
}
template <class K, class T> struct SoundMapTable {
  struct Entry {
    K key;
    T value;
    Entry *next;
  };
  void *allocator;
  struct Kernel {
    unsigned state, capacity, freeCount, freeIndex;
    Entry *sentinel;
    void *storage;
    Entry *entries;
  } kernel;
  void find(K key, Entry *&out) const {
    unsigned hash = SoundKeyHash(key);
    out = 0;
    if (!kernel.entries)
      return;
    Entry *e = &kernel.entries[(kernel.capacity - 1) & hash];
    if (e && e->next) {
      do {
        if (e->key == key) {
          out = e;
          break;
        }
        e = e->next;
      } while (e && e != kernel.sentinel);
    }
  }
  __forceinline void GetOverride(K key, T &value) const {
    Entry *found;
    find(key, found);
    Entry *entry = 0;
    if (found)
      entry = found;
    if (entry)
      value = entry->value;
  }
  bool get(K key, T &value) const {
    Entry *entry;
    find(key, entry);
    bool found = entry != 0;
    if (found) {
      value = entry->value;
    }
    return found;
  }
};
typedef SoundMapTable<unsigned, NiPointer<NiAVObject>> MovingSoundTable;
struct NoOpPreviousValueFunctor {};
// SetAt takes the embedded kernel first, followed by its entry array and the key and value references.
extern bool BSTScatterTableKernel_SetAt_BSAudioManager_8(MovingSoundTable::Kernel *, MovingSoundTable::Entry *, unsigned,
                          const unsigned &, const NiPointer<NiAVObject> &,
                          NoOpPreviousValueFunctor &);
// Rehash receives the same kernel address on every failed insert.
extern void BSTScatterTableBase_Rehash_BSAudioManager_8(MovingSoundTable::Kernel *);
extern BSSpinLock MessageSpinLock_2, OutputOverrideLock;
extern __declspec(thread) unsigned etMemContextS_2;
struct SoundMemoryScope {
  unsigned previous;
  SoundMemoryScope() : previous(etMemContextS_2) { etMemContextS_2 = 46; }
  ~SoundMemoryScope() { etMemContextS_2 = previous; }
};
enum SOUND_MSG { SetPosition = 19, SetOutput = 43 };
class BSAudioManager {
  int iMessageListIndex, iMessageProcessingListIndex;
  void *pMessages[2];
  SoundMessageStack *pFreeMessages, *pGarbageMessages;
  SoundMapTable<unsigned, BSGameSound *> SoundMap;
  SoundMapTable<unsigned, void *> SoundStateMap;
  SoundMapTable<unsigned, NiPointer<NiAVObject>> MovingRefrMap;
  SoundMapTable<const NiAVObject *, const BSISoundOutputModel *> OutputOverrideMap;
  char OPMFrequencyOverrideMap[48], MultisoundMap[48];
  SoundMapTable<const NiAVObject *, NiPoint3> LocationOverrideMap;

protected:
  BSSoundMessage *AcquireMessage(SOUND_MSG, unsigned, __int64, void *, NiAVObject *,
                                 const NiPoint3 &);
  void HandleUnRegisterMovingSound(unsigned);
  void HandleRegisterMovingSound(unsigned, const NiPointer<NiAVObject> &);
};

// src: PC_PDB_2019 0x141ad17c0
void BSAudioManager::HandleRegisterMovingSound(unsigned auiSoundID,
                                               const NiPointer<NiAVObject> &arspObj) {
  unsigned soundID = auiSoundID;
  HandleUnRegisterMovingSound(soundID);
  BSGameSound *sound;
  if (SoundMap.get(soundID, sound)) {
    NiPoint3 loc;
    if (!LocationOverrideMap.get(arspObj.ptr, loc))
      loc = arspObj.ptr->worldTranslate;
    if (sound->IsSynchronous()) {
      sound->SetEmitterPosition(loc);
    } else {
      BSSoundMessage *msg;
      {
        SoundMemoryScope scope;
        BSAutoLock<BSSpinLock> guard(MessageSpinLock_2);
        msg = pFreeMessages->Pop();
      }
      soundID = auiSoundID;
      if (msg) {
        for (unsigned i = 0; i < 5; ++i)
          msg->payload[i] = 0;
        msg->id = soundID;
        msg->type = SetPosition;
        msg->position = loc;
      }
      sound->QueueMessage(msg);
    }
    const BSISoundOutputModel *model = 0;
    BSGameSound::Output *out = sound->output;
    if (!out || !out->methods->hasOverride(out)) {
      {
        BSAutoLock<BSSpinLock> guard(OutputOverrideLock);
        OutputOverrideMap.GetOverride(arspObj.ptr, model);
      }
      if (model) {
        if (sound->IsSynchronous()) {
          sound->SetOutputModel(model);
          soundID = auiSoundID;
        } else {
          soundID = auiSoundID;
          BSSoundMessage *msg = AcquireMessage(
              SetOutput, soundID, 0, const_cast<BSISoundOutputModel *>(model), 0, NiPoint3::ZERO);
          sound->QueueMessage(msg);
        }
      } else
        soundID = auiSoundID;
    }
  }
  auto &table = MovingRefrMap.kernel;
  unsigned hash = SoundKeyHash(soundID);
  NoOpPreviousValueFunctor previous;
  while (!BSTScatterTableKernel_SetAt_BSAudioManager_8(&table, table.entries, hash, auiSoundID, arspObj, previous))
    BSTScatterTableBase_Rehash_BSAudioManager_8(&table);
}
}   // namespace ns_BSAudioManager_HandleRegisterMovingSound
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
