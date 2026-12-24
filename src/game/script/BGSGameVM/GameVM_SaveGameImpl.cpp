#include "BSFixedString.h"
class GameVM;
void BSFixedString_ctor_void(BSFixedString *) throw();
void BSFixedString_dtor(BSFixedString *) throw();
struct CachedString : BSFixedString {
  CachedString() throw() { BSFixedString_ctor_void(this); }
  ~CachedString() throw() { BSFixedString_dtor(this); }
};
namespace BSScript {
class ICachedErrorMessage;
}
void BSScript_ICachedErrorMessage_ctor(BSScript::ICachedErrorMessage *) throw();
void BSScript_ICachedErrorMessage_dtor(BSScript::ICachedErrorMessage *) throw();
namespace BSScript {
class __declspec(novtable) ICachedErrorMessage {
public:
  ICachedErrorMessage() throw() { BSScript_ICachedErrorMessage_ctor(this); }
  virtual ~ICachedErrorMessage() throw() { BSScript_ICachedErrorMessage_dtor(this); }
  virtual void GetErrorMsg(BSFixedString &) const = 0;
};
namespace Internal {
template <class T> class CachedErrorMessageImpl : public ICachedErrorMessage {
  T message;
  CachedString cache;

public:
  explicit CachedErrorMessageImpl(T text) throw() : message(text) {}
  virtual void GetErrorMsg(BSFixedString &) const;
};
} // namespace Internal
class ErrorLogger {
public:
  enum Severity { kInfo, kWarning, kError, kFatal };

private:
  void PostCachedError(const ICachedErrorMessage &aErrorFunctor, Severity aeSeverity) throw();
  friend class ::GameVM;
  char state[0xa0];
};
} // namespace BSScript

enum StorageError { Written, NoSpace };
typedef unsigned __int64 StorageSize;
struct ScratchMemory {
  char *memory;
  char *data() const { return memory; }
};
struct StreamBuffer {
  StorageSize capacity;
  ScratchMemory storage;
  char *cursor;
  StorageSize used() const { return cursor - storage.data(); }
  StorageSize remaining() const { return capacity - used(); }
  void rewind() { cursor = storage.data(); }
};
class BSStorage;
extern StorageError BSStorage_PrepareStreamBuffer(BSStorage *, StorageSize) throw();
class BSStorage {
public:
  virtual ~BSStorage();
  virtual StorageSize getSize() const = 0;
  virtual StorageSize getPosition() const = 0;
  virtual StorageError seek(StorageSize, unsigned) const = 0;
  virtual StorageError read(StorageSize, void *) const = 0;
  virtual StorageError write(StorageSize, const void *) = 0;
  unsigned refs, flags;
  StreamBuffer *buffer;
  bool buffered;
  template <class T> StorageError put(T value) throw() {
    StorageError error;
    if (buffered && buffer) {
      error = BSStorage_PrepareStreamBuffer(this, sizeof(T));
      if (error == Written) {
        StreamBuffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = write(sizeof(T), &value);
    }
    return error;
  }
};

struct SaveFileHandleReaderWriter;
void GameScript_SaveFileHandleReaderWriter_ctor(SaveFileHandleReaderWriter *, const void *) throw();
void BSScript_IHandleReaderWriter_dtor(SaveFileHandleReaderWriter *) throw();
namespace BSScript { struct IHandleReaderWriter {}; }
struct SaveFileHandleReaderWriter : BSScript::IHandleReaderWriter {
  void *vtable;
  const void *policy;
  explicit SaveFileHandleReaderWriter(const void *handlePolicy) throw() { GameScript_SaveFileHandleReaderWriter_ctor(this, handlePolicy); }
  ~SaveFileHandleReaderWriter() throw() { BSScript_IHandleReaderWriter_dtor(this); }
};
namespace BSScript { class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
  virtual bool SaveGame(BSStorage &, SaveFileHandleReaderWriter &, bool);
  bool Save(BSStorage &storage, SaveFileHandleReaderWriter &handles, bool counting) throw() {
    return SaveGame(storage, handles, counting);
  }
};
}
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  explicit MemoryContext(unsigned context) throw() : previous(etMemContextS_2) { etMemContextS_2 = context; }
  ~MemoryContext() throw() { etMemContextS_2 = previous; }
};
class GameVM {
  char vmState[0xb8];
  BSScript::IVMSaveLoadInterface *pSaveLoadInterface;
  char vmPolicies[0x70];
  BSScript::ErrorLogger kLogger;
  char loggerState[0x10];
  char kHandlePolicy[0xa8];
  bool SaveUserLogs(BSStorage &) throw();
  bool SaveDelayedFunctors(BSStorage &) throw();
  bool SaveGameImpl(BSStorage &, bool) throw();
};

namespace GameScript {
class TimerEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class LOSEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class SleepEventHandler { public: bool SaveGame(void * aSaveLoadInterface, BSStorage &) const throw(); };
class TrackedStatsEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class InventoryEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class CustomEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class CombatEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class DistanceEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class MenuEventHandler { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, const BSScript::IHandleReaderWriter &, BSStorage &) const throw(); };
class WaitEventHandler { public: bool SaveGame(void * aSaveLoadInterface, BSStorage &) const throw(); };
class TeleportEventHandler { public: bool SaveGame(void * aSaveLoadInterface, BSStorage &) const throw(); };
bool SaveAllBindingData(BSStorage &) throw();
class AnimCallbackMgr { public: bool SaveGame(const BSScript::IVMSaveLoadInterface &, BSStorage &) const throw(); };
class PathingCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
class QuestCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
class SoundCallbackMgr { public: bool SaveGame(BSStorage &) const throw(); };
}
extern GameScript::TimerEventHandler *BSTSingletonSDMBase_pinstanceS_88;
extern GameScript::LOSEventHandler *BSTSingletonSDMBase_pinstanceS_87;
extern GameScript::SleepEventHandler *BSTSingletonSDMBase_pinstanceS_318;
extern GameScript::TrackedStatsEventHandler *BSTSingletonSDMBase_pinstanceS_322;
extern GameScript::InventoryEventHandler *BSTSingletonSDMBase_pinstanceS_314;
extern GameScript::CustomEventHandler *BSTSingletonSDMBase_pinstanceS_313;
extern GameScript::CombatEventHandler *BSTSingletonSDMBase_pinstanceS_311;
extern GameScript::DistanceEventHandler *BSTSingletonSDMBase_pinstanceS_86;
extern GameScript::MenuEventHandler *BSTSingletonSDMBase_pinstanceS_315;
extern GameScript::WaitEventHandler *BSTSingletonSDMBase_pinstanceS_323;
extern GameScript::TeleportEventHandler *BSTSingletonSDMBase_pinstanceS_321;
extern GameScript::AnimCallbackMgr *BSTSingletonSDMBase_pinstanceS_310;
extern GameScript::PathingCallbackMgr *BSTSingletonSDMBase_pinstanceS_316;
extern GameScript::QuestCallbackMgr *BSTSingletonSDMBase_pinstanceS_317;
extern GameScript::SoundCallbackMgr *BSTSingletonSDMBase_pinstanceS_319;
extern const char string_1106[], string_1107[];

// src: PC_PDB_2019 0x1413765e0
bool GameVM::SaveGameImpl(BSStorage &arStorage, bool abCalculatingFileSize) throw() {
  typedef BSScript::Internal::CachedErrorMessageImpl<const char *> Message;
  if (abCalculatingFileSize)
    kLogger.PostCachedError(Message(string_1106), BSScript::ErrorLogger::kInfo);
  else
    kLogger.PostCachedError(Message(string_1107), BSScript::ErrorLogger::kInfo);
  SaveFileHandleReaderWriter handleReaderWriter(kHandlePolicy);
  bool saved = pSaveLoadInterface->Save(arStorage, handleReaderWriter, abCalculatingFileSize);
  MemoryContext context(0x12);
  return saved && arStorage.put<unsigned short>(17) == Written
      && BSTSingletonSDMBase_pinstanceS_88->SaveGame(*pSaveLoadInterface, arStorage)
      && SaveUserLogs(arStorage)
      && SaveDelayedFunctors(arStorage)
      && BSTSingletonSDMBase_pinstanceS_87->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && BSTSingletonSDMBase_pinstanceS_318->SaveGame(pSaveLoadInterface, arStorage)
      && BSTSingletonSDMBase_pinstanceS_322->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && BSTSingletonSDMBase_pinstanceS_314->SaveGame(*pSaveLoadInterface, arStorage)
      && BSTSingletonSDMBase_pinstanceS_313->SaveGame(*pSaveLoadInterface, arStorage)
      && BSTSingletonSDMBase_pinstanceS_311->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && BSTSingletonSDMBase_pinstanceS_86->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && BSTSingletonSDMBase_pinstanceS_315->SaveGame(*pSaveLoadInterface, handleReaderWriter, arStorage)
      && BSTSingletonSDMBase_pinstanceS_323->SaveGame(pSaveLoadInterface, arStorage)
      && BSTSingletonSDMBase_pinstanceS_321->SaveGame(pSaveLoadInterface, arStorage)
      && GameScript::SaveAllBindingData(arStorage)
      && BSTSingletonSDMBase_pinstanceS_310->SaveGame(*pSaveLoadInterface, arStorage)
      && BSTSingletonSDMBase_pinstanceS_316->SaveGame(arStorage)
      && BSTSingletonSDMBase_pinstanceS_317->SaveGame(arStorage)
      && BSTSingletonSDMBase_pinstanceS_319->SaveGame(arStorage);
}
