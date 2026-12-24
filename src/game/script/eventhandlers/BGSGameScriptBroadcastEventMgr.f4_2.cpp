// Functions of game/script/eventhandlers/BGSGameScriptBroadcastEventMgr in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1412e8b10
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_GameScript_Internal_BroadcastEventManager_LoadGame {
#define BSTARRAY_SPECIAL_MEMBERS

class BSStorage {
public:
  virtual ~BSStorage();
  virtual size_t GetSize() const = 0;
  virtual size_t GetPosition() const = 0;
  virtual int Seek(size_t, int) const = 0;
  virtual int Read(size_t, void *) const = 0;
  template <class T> int ReadValue(T &value) const {
    T saved;
    int error = Read(sizeof(T), &saved);
    if (!error)
      value = saved;
    return error;
  }
};
namespace BSScript {
class Object {
public:
  void IncRef();
  unsigned DecRef();
  ~Object();
  static void operator delete(void *object) {
    MemoryManager::Instance().Deallocate(object, false);
  }
};
} // namespace BSScript

template <class T> struct BSTSmartPointerIntrusiveRefCount {
  static void Acquire(T *object) {
    if (object)
      object->IncRef();
  }
  static void Release(T *object) {
    if (object && !object->DecRef())
      delete object;
  }
};
template <class T,
          template <class> class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *pPtr;
  BSTSmartPointer() : pPtr(0) {}
  BSTSmartPointer(const BSTSmartPointer &other) : pPtr(other.pPtr) {
    Policy<T>::Acquire(other.pPtr);
  }
  ~BSTSmartPointer() { Policy<T>::Release(pPtr); }
};
namespace BSScript {
typedef BSTSmartPointer<Object> ObjectPtr;
class IVMSaveLoadInterface {
public:
  struct Methods {
    void *preceding[11];
    bool (*ResolveObject)(const IVMSaveLoadInterface *, unsigned long long,
                          ObjectPtr &);
  } *methods;
};
struct ErrorContext {
  const unsigned long long &objectID;
  const char *const &eventType;
};
struct CachedError {
  struct Header {
    const void *methods;
    const ErrorContext *text;
    explicit Header(const ErrorContext &message);
    ~Header();
  } header;
  struct Text : BSFixedString {
    Text();
    ~Text();
  } cachedString;
  explicit CachedError(const ErrorContext &message) : header(message) {}
};

class IVirtualMachine {
public:
  struct Methods {
    void *preceding[61];
    void (*PostError)(const IVirtualMachine *, const CachedError &, unsigned);
  } *methods;
};
} // namespace BSScript
extern void BSScript_ICachedErrorMessage_ctor(BSScript::CachedError::Header *);
extern void BSScript_ICachedErrorMessage_dtor(BSScript::CachedError::Header *);
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable[];
extern void BSFixedString_ctor_void(BSFixedString *);
extern void BSFixedString_dtor(BSFixedString *);

namespace BSScript {
inline CachedError::Header::Header(const ErrorContext &message) {
  BSScript_ICachedErrorMessage_ctor(this);
  methods = BSScript_Internal_CachedErrorMessageImpl_lambda_b9860220_vftable;
  text = &message;
}
inline CachedError::Header::~Header() { BSScript_ICachedErrorMessage_dtor(this); }
inline CachedError::Text::Text() { BSFixedString_ctor_void(this); }
inline CachedError::Text::~Text() { BSFixedString_dtor(this); }
} // namespace BSScript
namespace GameScript {
namespace Internal {
struct EventArray : BSTArray<BSScript::ObjectPtr, BSTArrayHeapAllocator> {
  bool Contains(const BSScript::ObjectPtr &object) const {
    unsigned index = ~0u;
    for (unsigned i = 0; i < size && index == ~0u; ++i)
      if (static_cast<BSScript::ObjectPtr *>(data)[i].pPtr == object.pPtr)
        index = i;
    return index != ~0u;
  }
  void Add(const BSScript::ObjectPtr &object) {
    unsigned index =
        AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(this),
                         capacity, sizeof(object));
    if (index != ~0u)
      new (static_cast<BSScript::ObjectPtr *>(data) + index)
          BSScript::ObjectPtr(object);
  }
};
class BroadcastEventManager {
  BSSpinLock EventLock;
  EventArray WantsEvents;

public:
  bool LoadGame(const BSScript::IVMSaveLoadInterface &, const BSStorage &,
                bool &, const char *, const BSScript::IVirtualMachine &);
};

// src: PC_PDB_2019 0x1412e8b10
bool BroadcastEventManager::LoadGame(
    const BSScript::IVMSaveLoadInterface &aSaveLoadInterface,
    const BSStorage &aStorage, bool &arDataValid, const char *aEventType,
    const BSScript::IVirtualMachine &aVM) {
  BSAutoLock<BSSpinLock> lock(EventLock);
  unsigned count = 0;
  bool success = !aStorage.ReadValue(count);
  unsigned long long objectID = 0;
  BSScript::ObjectPtr spobject;
  for (unsigned i = 0; i < count && success; ++i) {
    success = !aStorage.ReadValue(objectID);
    if (success) {
      if (aSaveLoadInterface.methods->ResolveObject(&aSaveLoadInterface,
                                                    objectID, spobject)) {
        if (!WantsEvents.Contains(spobject))
          WantsEvents.Add(spobject);
      } else {
        arDataValid = false;
        BSScript::ErrorContext message = {objectID, aEventType};
        BSScript::CachedError error(message);
        aVM.methods->PostError(&aVM, error, 2);
      }
    }
  }
  return success;
}
} // namespace Internal
} // namespace GameScript
}   // namespace ns_GameScript_Internal_BroadcastEventManager_LoadGame
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
