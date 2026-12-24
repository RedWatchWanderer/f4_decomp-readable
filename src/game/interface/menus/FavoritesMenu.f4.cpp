// Functions of game/interface/menus/FavoritesMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include <intrin.h>
#include <memory>
#include <new>

// @f4 0x14126fcb0
namespace ns_FavoritesManager_UseQuickkeyItem {
class BSFixedString;
class ActorValueInfo;
class BGSEquipSlot;
class Actor;

class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};

class TESFileArray;
class TESForm : public BaseFormComponent {
    const TESFileArray* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;

public:
    enum FormType { kWeapon = 0x2b };
    uint8_t formType;
};

class TESBoundObject : public TESForm {};

class TESObjectWEAP : public TESBoundObject {
    unsigned char WeaponState[0x2cf - 0x20];

public:
    enum WeaponType { kGun = 7, kLauncher = 9 };
    unsigned char weaponType;
};

class PipboyValue {
public:
    virtual ~PipboyValue();

private:
    unsigned int uiId;
    bool IsDirtyToGame;
    bool IsDirtyToCompanion;
    PipboyValue* pParentValue;
};

template <class T>
class PipboyPrimitiveValue : public PipboyValue {
public:
    T Value;
};

class PipboyArray : public PipboyValue {
public:
    const PipboyValue* operator[](unsigned int index) const { return pValues[index]; }

private:
    PipboyValue** pValues;
};

class PipboyObject : public PipboyValue {
public:
    template <class T> const T* GetMember(const BSFixedString& name) const;
    template <class T> const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};

struct BGSEquipIndex { unsigned int index; };

class AIProcess {
public:
    void Update3dModel(Actor* actor, bool force);
};

class Actor {
    unsigned char ActorState[0x300];

public:
    AIProcess* currentProcess;
    unsigned int GetCurrentAmmoCount(BGSEquipIndex index);
};

class PlayerCharacter : public Actor {
    unsigned char PlayerState[0xd88 - 0x308];

public:
    class ScopedInventoryChangeMessageContext {
        bool suppressChangeMessages;
        bool suppressEquipMessages;

    public:
        ScopedInventoryChangeMessageContext(bool suppressChangeMessages, bool suppressEquipMessages);
        ~ScopedInventoryChangeMessageContext();
    };

    int queuedWeaponAmmo;
    void SetStimpakTarget(const ActorValueInfo* target);
};

namespace InventoryInterface {
class Handle {
    unsigned int id;

public:
    explicit Handle(const unsigned int& id);
    ~Handle();
};
}

extern "C" InventoryInterface::Handle* InventoryInterface_Handle_ctor_u_int(InventoryInterface::Handle* handle, const unsigned int& id);
inline InventoryInterface::Handle::Handle(const unsigned int& id) { InventoryInterface_Handle_ctor_u_int(this, id); }

class BGSInventoryInterface {
public:
    TESBoundObject* GetObjectA(const unsigned int& handleID) const;
};

class ActorEquipManager {
public:
    bool ToggleEquipItem(Actor* actor, const InventoryInterface::Handle& handle, unsigned int stackIndex,
                         const BGSEquipSlot* slot, bool queue, bool force);
};

extern "C" unsigned int GetCurrentWeaponQuickkey();
extern "C" const BGSEquipIndex BGSEquipIndex_DEFAULT;
extern "C" PlayerCharacter* pPlayer_2;
extern "C" BGSInventoryInterface* BSTSingletonSDMBase_pinstanceS_49;
extern "C" ActorEquipManager* BSTSingletonSDMBase_pinstanceS_71;
extern "C" TESBoundObject* SuperStimpakObject_pForm;
extern "C" TESBoundObject* StimpakObject_pForm;
extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC;
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC;

class FavoritesManager {
    enum { kQuickkeyCount = 12 };

    class QuickkeyAmmoArray {
        uint32_t capacity;
        union {
            int inlineData[kQuickkeyCount];
            int* heapData;
        };

    public:
        int& operator[](unsigned int index) { return (capacity >> 31 ? inlineData : heapData)[index]; }
    };

    unsigned char FavoritesState[0x1b0];
    QuickkeyAmmoArray QuickkeyAmmo;
    unsigned char QuickkeyState[0x2c8 - 0x1b0 - sizeof(QuickkeyAmmoArray)];
    bool allowStimpak;

    const PipboyObject* GetQuickkeyInvEntry(int index);

public:
    bool UseQuickkeyItem(int index);
};

// src: PC_PDB_2019 0x14126fcb0
bool FavoritesManager::UseQuickkeyItem(int index) {
    PlayerCharacter::ScopedInventoryChangeMessageContext changeContext(true, false);
    const PipboyObject* entry = GetQuickkeyInvEntry(index);
    bool equipped = false;
    if (entry) {
        const unsigned int currentQuickkey = GetCurrentWeaponQuickkey();
        if (currentQuickkey <= kQuickkeyCount - 1) {
            const unsigned int ammo = pPlayer_2->GetCurrentAmmoCount(BGSEquipIndex_DEFAULT);
            QuickkeyAmmo[currentQuickkey] = static_cast<int>(ammo);
        }

        const unsigned int handleID = entry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->Value;
        const PipboyArray* stacks = entry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        const unsigned int stackIndex = static_cast<const PipboyPrimitiveValue<unsigned int>*>((*stacks)[0])->Value;
        const TESBoundObject* object = BSTSingletonSDMBase_pinstanceS_49->GetObjectA(handleID);
        const bool isStimpak = object == SuperStimpakObject_pForm || object == StimpakObject_pForm;
        if (!allowStimpak) {
            if (isStimpak)
                goto done;
        } else if (isStimpak) {
            pPlayer_2->SetStimpakTarget(nullptr);
        }

        if (object && object->formType == TESForm::kWeapon) {
            const TESObjectWEAP* weapon = static_cast<const TESObjectWEAP*>(object);
            if ((weapon->weaponType == TESObjectWEAP::kGun || weapon->weaponType == TESObjectWEAP::kLauncher) &&
                QuickkeyAmmo[index] >= 0) {
                pPlayer_2->queuedWeaponAmmo = QuickkeyAmmo[index];
                QuickkeyAmmo[index] = -1;
            }
        }
        {
            const InventoryInterface::Handle handle(handleID);
            equipped = BSTSingletonSDMBase_pinstanceS_71->ToggleEquipItem(pPlayer_2, handle, stackIndex, nullptr, false, false);
        }
        PlayerCharacter* player = pPlayer_2;
        if (AIProcess* process = player->currentProcess)
            process->Update3dModel(player, true);
    }
done:
    return equipped;
}
}   // namespace ns_FavoritesManager_UseQuickkeyItem

// @f4 0x141270140
namespace ns_FavoritesManager_QueueBufferedGeometry {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

template <class T> class NiPointer {
public:
  NiPointer &operator=(T *apObject) {
    T *old = m_pObject;
    if (old != apObject) {
      if (apObject)
        _InterlockedIncrement(&apObject->refCount);
      m_pObject = apObject;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(IO_TASK_PRIORITY aePriority, QueuedFile *apParent)
      : spCollection(), pParent(apParent), ePriority(aePriority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spCollection.ptr)
      spCollection.ptr->QueueMe();
  }
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spCollection;
  QueuedFile *pParent;
  IO_TASK_PRIORITY ePriority;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils

class TBO_InstanceData;

class BGSPreloadable {
public:
  virtual ~BGSPreloadable();
  virtual unsigned GetFormComponentType() const;
  virtual void InitializeDataComponent();
  virtual void ClearDataComponent();
  virtual void InitComponent();
  virtual void Vf05();
  virtual void Vf06();
  virtual void QueueModelsImpl(BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> &arQueue,
                               IO_TASK_PRIORITY aePriority, QueuedFile *apParent,
                               const TBO_InstanceData *apInstanceData) const;
};

class TESBoundObject {
public:
  char formHeader[26];
  unsigned char formType;
  char formData[229];
  BGSPreloadable preloadable;
};

class PipboyValue {
public:
  virtual ~PipboyValue();
  char valueState[16];
};

template <class T> class PipboyPrimitiveValue : public PipboyValue {
public:
  T value;
};

template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};

class PipboyArray : public PipboyValue {
public:
  BSTArray<PipboyValue *> Elements;
};

class PipboyObject : public PipboyValue {
public:
  template <class T> const PipboyPrimitiveValue<T> *GetPrimitiveMember(const BSFixedString &arName) const;
  template <class T> const T *GetMember(const BSFixedString &arName) const;
};

class BGSInventoryInterface {
public:
  TESBoundObject *GetObjectA(const unsigned &arHandleID) const;
};

class TESObjectREFR {
public:
  TBO_InstanceData *GetInventoryItemInstanceData(TESBoundObject *apObject, unsigned auiStackID) const;
};

class BSCloneReserver;
extern void DeferredDeleter_Add_NiPointer_QueuedFile(const NiPointer<BSCloneReserver> &aspCloneReserver);  // DeferredDeleter::Add

extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString PipboyInventoryData_StackIDKeySC;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_49;
extern TESObjectREFR *pPlayer_2;

class FavoritesManager {
  char favoriteState[240];
  NiPointer<QueuedFile> spBufferedFavGeometryA[12];

  const PipboyObject *GetQuickkeyInvEntry(int aQuickkeyIndex);

public:
  void QueueBufferedGeometry(int aStoredSlot);
};

// src: PC_PDB_2019 0x141270140
void FavoritesManager::QueueBufferedGeometry(int aStoredSlot) {
  if (static_cast<unsigned>(aStoredSlot) > 11)
    return;
  const PipboyObject *entry = GetQuickkeyInvEntry(aStoredSlot);
  if (spBufferedFavGeometryA[aStoredSlot]) {
    DeferredDeleter_Add_NiPointer_QueuedFile(reinterpret_cast<const NiPointer<BSCloneReserver> &>(spBufferedFavGeometryA[aStoredSlot]));
    spBufferedFavGeometryA[aStoredSlot] = 0;
  }
  if (entry) {
    unsigned handleID = entry->GetPrimitiveMember<unsigned int>(PipboyInventoryData_HandleIDKeySC)->value;
    const PipboyArray *stackIDs = entry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
    unsigned stackID = static_cast<const PipboyPrimitiveValue<unsigned int> *>(stackIDs->Elements[0])->value;
    TESBoundObject *object = BSTSingletonSDMBase_pinstanceS_49->GetObjectA(handleID);
    if (object && object->formType == 43) {
      TBO_InstanceData *instance = pPlayer_2->GetInventoryItemInstanceData(object, stackID);
      spBufferedFavGeometryA[aStoredSlot] = new QueuedFile(IO_TASK_PRIORITY_DEFAULT, 0, true);
      BSAutoQueuedResourceCollection<AnimationSystemUtils::TESModelAndAnimationHandles> queued(
          IO_TASK_PRIORITY_DEFAULT, spBufferedFavGeometryA[aStoredSlot]);
      object->preloadable.QueueModelsImpl(queued, IO_TASK_PRIORITY_DEFAULT, spBufferedFavGeometryA[aStoredSlot],
                                          instance);
    }
  }
}
}   // namespace ns_FavoritesManager_QueueBufferedGeometry

// @f4 0x1412710d0
namespace ns_FavoritesManager_FinishLoadGame {
namespace BSContainer
{
    enum ForEachResult
    {
        Stop = 0,
        Continue = 1,
    };
}

// src: PC_PDB_2019 (BSReadWriteLock, 8 bytes)
class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();

    unsigned int uiWriterThread;
    unsigned int uiLock;
};

// Scoped read lock.  src: PC_PDB_2019 (BSAutoReadLock)
class BSAutoReadLock
{
public:
    explicit BSAutoReadLock(BSReadWriteLock& arLock) : pLock(&arLock) { pLock->LockForRead(); }
    ~BSAutoReadLock()
    {
        if (pLock)
            pLock->UnlockRead();
    }

    BSReadWriteLock* pLock;
};

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }
        const T* operator->() const { return pItem; }

        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

class TESBoundObject;

// src: PC_PDB_2019 (BGSInventoryItem, 16 bytes)
class BGSInventoryItem
{
public:
    struct Stack;

    static BGSInventoryItem& GetScratchItem();

    TESBoundObject* pObject;
    Stack* pStackData;
};

// src: PC_PDB_2019 (BGSInventoryList: its items at 0x58, its lock at 0x78)
class BGSInventoryList
{
public:
    char cEventSource[0x58];
    BSTArray<BGSInventoryItem> data;
    unsigned int uiPad70;
    float fCachedWeight;
    BSReadWriteLock rwLock;
};

class TESContainer;
class BGSLoadGameBuffer;

// src: PC_PDB_2019 (TESObjectREFR::pInventoryList at 0xf8)
class PlayerCharacter
{
public:
    char cTESObjectREFR[0xf8];
    BGSInventoryList* pInventoryList;
};

extern PlayerCharacter* pPlayer_2;   // the player

TESContainer* TESObjectREFR_HasContainer(PlayerCharacter* apRef);   // TESObjectREFR::HasContainer

class FavoritesManager;

// The lambda in FavoritesMenu.cpp that restores the quick keys of one item: what it captures, in order.
class lambda_917479537c31b15b443b66a1869088ef
{
public:
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const { return lambda_91747953_operator_call(arItem); }
    BSContainer::ForEachResult lambda_91747953_operator_call(const BGSInventoryItem& arItem) const;   // operator(), out of line

    unsigned int& ruiQuickkeyFoundBitfield;
    FavoritesManager* pThis;
};

// The container lambda: visits the base container's objects through the scratch item.
struct ContainerObjectVisitor
{
    BGSInventoryItem& rScratchItem;
    lambda_917479537c31b15b443b66a1869088ef& rFunctor;
};

void TESContainer_ForEachContainerObject_lambda_11cf885d(TESContainer* apContainer, const ContainerObjectVisitor& arFunctor);   // TESContainer::ForEachContainerObject<lambda>

// src: PC_PDB_2019 (FavoritesManager, 720 bytes)
class FavoritesManager
{
public:
    void FinishLoadGame(BGSLoadGameBuffer* apBuffer);
};

// After a load, re-checks the quick keys against the player's inventory.
// src: PC_PDB_2019 0x1412710d0
void FavoritesManager::FinishLoadGame(BGSLoadGameBuffer*)
{
    unsigned int quickkeyFoundBitfield = 0;
    lambda_917479537c31b15b443b66a1869088ef func = { quickkeyFoundBitfield, this };
    PlayerCharacter* pPlayer = pPlayer_2;
    BGSInventoryList* pList = pPlayer->pInventoryList;
    if (pList)
    {
        BSAutoReadLock kLock(pList->rwLock);
        for (BSTArray<BGSInventoryItem>::const_iterator it = pList->data.begin(), itEnd = pList->data.end(); it != itEnd; ++it)
        {
            if (func(*it) != BSContainer::Continue)
                break;
        }
    }
    else
    {
        TESContainer* pContainer = TESObjectREFR_HasContainer(pPlayer);
        if (pContainer)
        {
            ContainerObjectVisitor kVisitor = { BGSInventoryItem::GetScratchItem(), func };
            TESContainer_ForEachContainerObject_lambda_11cf885d(pContainer, kVisitor);
        }
    }
}
}   // namespace ns_FavoritesManager_FinishLoadGame

// @f4 0x1412711c0
namespace ns_FavoritesManager_PreloadFavoritesGeometry {
enum IO_TASK_PRIORITY { IO_TASK_PRIORITY_DEFAULT = 3 };

extern char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char *, unsigned *);
extern void *MemoryManager_Allocate(void *, size_t, unsigned, bool);
class QueuedFile {
public:
  QueuedFile(IO_TASK_PRIORITY, QueuedFile *, bool);
  virtual ~QueuedFile();
  static void *operator new(size_t size) throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(MemoryManager_Instance_cbuffer, size, 0, false);
  }
  void QueueMe();

  char queueState[0x28];
  volatile long refCount;
  char queueTail[0x2c];
};

struct BSTSmartPointerGamebryoRefCount;
template <class T, class Policy> class BSTSmartPointer {
public:
  BSTSmartPointer() : ptr(0) {}
  ~BSTSmartPointer() {
    T *p = ptr;
    if (p) {
      unsigned remaining = _InterlockedDecrement(&p->refCount);
      if (!remaining)
        delete p;
    }
  }
  void assign(T *file) {
    T *old = ptr;
    if (old != file) {
      if (file)
        _InterlockedIncrement(&file->refCount);
      ptr = file;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
  T *operator->() const { return ptr; }
  T *ptr;
};

template <class T> class BSAutoQueuedResourceCollection {
public:
  BSAutoQueuedResourceCollection(QueuedFile *aParent, unsigned priority)
      : spHandles(), parent(aParent), flags(priority) {}
  virtual ~BSAutoQueuedResourceCollection() {
    if (spHandles.ptr)
      spHandles.ptr->QueueMe();
  }
  const BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> &operator->();
  BSTSmartPointer<T, BSTSmartPointerGamebryoRefCount> spHandles;
  QueuedFile *parent;
  unsigned flags;
};

namespace AnimationSystemUtils {
class TESModelAndAnimationHandles : public QueuedFile {};
} // namespace AnimationSystemUtils
typedef BSAutoQueuedResourceCollection<
    AnimationSystemUtils::TESModelAndAnimationHandles>
    ModelCollection;
class FavoritesManager;
class BGSInventoryInterface;
class TESObjectREFR;
class TBO_InstanceData;
struct ModelPart;
struct ModelMethods {
  void *operations[7];
  void (*queue)(ModelPart *, ModelCollection &, unsigned, QueuedFile *,
                TBO_InstanceData *);
};
struct ModelPart {
  ModelMethods *methods;
};
class TESBoundObject {
public:
  char formHeader[26];
  unsigned char type;
  char formData[229];
  ModelPart model;
};
struct PipboyValue;
struct ValueMethods {
  void (*base[5])();
  void (*Changed)(PipboyValue *);
};
struct PipboyValue {
  ValueMethods *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, const char *, unsigned);
struct BSFixedString {
  const char *data;
  bool operator==(const BSFixedString &rhs) const { return data == rhs.data; }
};
struct MemberMapStorage {
  struct Entry {
    BSFixedString key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedString &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key == key) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedString &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedString &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
template <class T> struct BSTArray : BSTArrayHeapAllocator, BSTArrayBase {
  T &operator[](unsigned i) const { return static_cast<T *>(data)[i]; }
};
struct PipboyArray : PipboyValue {
  BSTArray<PipboyValue *> Elements;
};
extern BSFixedString PipboyInventoryData_HandleIDKeySC;
extern BSFixedString PipboyInventoryData_StackIDKeySC;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_49;
extern TESObjectREFR *pPlayer_2;
extern const PipboyObject *FavoritesManager_GetQuickkeyInvEntry(FavoritesManager *, int);
extern void DeferredDeleter_Add_NiPointer_QueuedFile(void *);
extern TESBoundObject *BGSInventoryInterface_GetObjectA(const BGSInventoryInterface *,
                                     const unsigned &);
extern TBO_InstanceData *TESObjectREFR_GetInventoryItemInstanceData(const TESObjectREFR *, TESBoundObject *,
                                       unsigned);
class FavoritesManager {
  char favoriteState[240];
  BSTSmartPointer<QueuedFile, BSTSmartPointerGamebryoRefCount>
      spBufferedFavGeometryA[12];

public:
  void PreloadFavoritesGeometry();
};
// src: PC_PDB_2019 0x1412711c0
void FavoritesManager::PreloadFavoritesGeometry() {
  for (int i = 0; i < 12; ++i) {
    if (static_cast<unsigned>(i) > 11)
      continue;
    const PipboyObject *entry = FavoritesManager_GetQuickkeyInvEntry(this, i);
    if (spBufferedFavGeometryA[i].ptr) {
      DeferredDeleter_Add_NiPointer_QueuedFile(&spBufferedFavGeometryA[i]);
      spBufferedFavGeometryA[i].assign(0);
    }
    if (entry) {
      unsigned handle = entry->Get<PipboyUInt>(PipboyInventoryData_HandleIDKeySC)->value;
      unsigned stackID =
          static_cast<PipboyUInt *>(
              entry->Get<PipboyArray>(PipboyInventoryData_StackIDKeySC)->Elements[0])
              ->value;
      TESBoundObject *object = BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_49, handle);
      if (object && object->type == 43) {
        TBO_InstanceData *instance =
            TESObjectREFR_GetInventoryItemInstanceData(pPlayer_2, object, stackID);
        spBufferedFavGeometryA[i].assign(
            new QueuedFile(IO_TASK_PRIORITY_DEFAULT, 0, true));
        QueuedFile *parent = spBufferedFavGeometryA[i].ptr;
        ModelCollection collection(parent, 3);
        object->model.methods->queue(&object->model, collection, 3, parent,
                                     instance);
      }
    }
  }
}
}   // namespace ns_FavoritesManager_PreloadFavoritesGeometry

// @f4 0x141271790
namespace ns_FavoritesMenu_ctor {
namespace Scaleform {
// A counted pointer of Scaleform objects.  src: PC_PDB_2019 (class name)
template <class T>
class Ptr {
public:
    T* pObject;
};
namespace GFx {
// A Scaleform movie.  src: PC_PDB_2019 (class name)
class Movie {
public:
    // How a movie fills its view.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
    enum ScaleModeType {
        kNoScale = 0,
        kShowAll = 1,
        kExactFit = 2,
        kNoBorder = 3,
    };
};
// A value passed between the game and its Scaleform movies (0x20 bytes).  src: PC_PDB_2019 (layout)
class Value {
public:
    void* pObjectInterface;
    uint32_t Type;
    void* pData;
    uint64_t DataAux;
};
}  // namespace GFx
}  // namespace Scaleform

// The engine's shared string.  src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    // src: PC_PDB_2019 (bound names)
    const char* QString() const;
    BSFixedString& operator=(const BSFixedString& other);
    const char* data;
};

// The colours of the HUD.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum HUDColorTypes {
    kNoColorMultiplier = 0,
    kMenuNoColorBackground = 1,
    kGameplayHUDColor = 2,
};
// The colours of a shaded background.  src: PC_PDB_2019 (enum name); values src: reasoned
enum BackgroundColorTypes {
    kBackgroundColor_Normal = 0,
    kBackgroundColor_HUD = 1,
};
// A colour.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class NiColor {
public:
    NiColor(float r, float g, float b) : r(r), g(g), b(b) {}
    float r;
    float g;
    float b;
};

// A display object drawn with the game's shader effects.  src: PC_PDB_2019 (class name)
class BSGFxShaderFXTarget {
public:
    // src: PC_PDB_2019 (bound names)
    void CreateAndSetFiltersToHUD(HUDColorTypes type, float alpha);
    void EnableShadedBackground(BackgroundColorTypes type, float alpha);
    void EnableShadedBackground(const NiColor& color, float alpha);
};

// A movie object the game holds.  src: PC_PDB_2019 (class name)
class BSGFxObject {
public:
    // Makes a T from the arguments and gives it to the pointer.  src: PC_PDB_2019 (bound names)
    template <class T, class A>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument);
    template <class T, class A, class B>
    static void make_unique_ptr(std::unique_ptr<T>& pointer, A& argument1, B& argument2);
};

// A BSTArray of pointers.  src: PC_PDB_2019 (class name BSTArray)
template <class T>
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void push_back(T item)
    {
        uint32_t currentCapacity = capacity;
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
        uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(T));
        new (&static_cast<T*>(data)[index]) T(item);
    }
};

class UIMessage;
class IMenu;
class HUDModeType;

// Loads the menus' movies.  src: PC_PDB_2019 (class name)
class BSScaleformManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool LoadMovie(IMenu& menu, Scaleform::Ptr<Scaleform::GFx::Movie>& movie, const char* name, const char* rootPath,
        Scaleform::GFx::Movie::ScaleModeType scaleMode, float backgroundAlpha);
};
// The Scaleform manager singleton.  src: PC_PDB_2019 (BSScaleformManager* pinstanceS)
extern BSScaleformManager* BSTSingletonSDMBase_pinstanceS_52;

// What a message to a menu asks.  src: PC_PDB_2019 (enum name); values src: modding community (CommonLibF4)
enum UI_MESSAGE_TYPE {
    kMessage_Update = 0,
    kMessage_Show = 1,
    kMessage_Reshow = 2,
    kMessage_Hide = 3,
};
// The queue of messages to the menus.  src: PC_PDB_2019 (class name)
class UIMessageQueue {
public:
    // src: PC_PDB_2019 (bound name)
    void AddMessage(const BSFixedString& menu, UI_MESSAGE_TYPE type);
};
// The UI message queue.  src: PC_PDB_2019 (UIMessageQueue* pinstanceS)
extern UIMessageQueue* BSTSingletonSDMBase_pinstanceS_35;

// The alpha of the shaded objects.  src: reasoned
extern float real_3f800000;

// The Scaleform callback side of a menu.  src: PC_PDB_2019 (class name)
class SWFToCodeFunctionHandler {
public:
    virtual ~SWFToCodeFunctionHandler();
    uint8_t pad08[8];
};
// An object that takes input events.  src: PC_PDB_2019 (class name)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();
    bool inputEventHandlingEnabled;
};
// A menu.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    Scaleform::GFx::Value menuObj;                         // +20
    Scaleform::Ptr<Scaleform::GFx::Movie> uiMovie;         // +40
    BSFixedString menuName;                                // +48
    BSFixedString customRendererName;                      // +50
    unsigned int menuFlags;                                // +58
    uint8_t pad5C[8];
    uint8_t depthPriority;                                 // +64
    uint8_t pad65[3];
    unsigned int inputContext;                             // +68
    uint8_t pad6C[4];
};
// A menu with shader-effect objects and a button bar.  src: PC_PDB_2019 (class name)
class GameMenuBase : public IMenu {
protected:
    // src: PC_PDB_2019 (bound names)
    GameMenuBase();
    void SetUpButtonBar(BSGFxShaderFXTarget& buttonBar, const char* name, HUDColorTypes colorType);
    void SetMenuHUDMode(const HUDModeType& mode);

public:
    PointerArray<BSGFxShaderFXTarget*> shaderFXObjects;    // +70
    std::unique_ptr<BSGFxShaderFXTarget> filterHolder;     // +88  src: modding community (CommonLibF4)
    uint8_t pad90[0x50];
};

// A receiver of one kind of event.  src: PC_PDB_2019 (class name)
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink();
};

// The names of the game's menus.  src: PC_PDB_2019 (namespace name)
namespace InterfaceStrings {
    // src: PC_PDB_2019 (bound name)
    const BSFixedString& QFavoritesMenu();
}

// A counted pointer.  src: PC_PDB_2019 (class name)
template <class T>
struct BSTSmartPointerIntrusiveRefCount {
};
template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* operator->() const { return ptr; }
    T* ptr;
};

// The events the player's input sends.  src: PC_PDB_2019 (namespace name)
namespace UserEvents {
    // Who asks for a change of the input.  src: PC_PDB_2019 (enum name); value src: reasoned
    enum SENDER_ID {
        kSender_Menu = 2,
    };
}

// One layer of switched-off input.  src: PC_PDB_2019 (class name); layout src: reasoned (its index +0)
class BSInputEnableLayer {
public:
    unsigned int layerIndex;
};

// The layers of switched-off input.  src: PC_PDB_2019 (class name)
class BSInputEnableManager {
public:
    // src: PC_PDB_2019 (bound name)
    bool AllocateNewLayer(BSTSmartPointer<BSInputEnableLayer>& layer, const char* debugName);
    // Switches kinds of input on or off in a layer.  src: reasoned
    void EnableUserEvent(const BSTSmartPointer<BSInputEnableLayer>& layer, unsigned int userEvents, bool enable,
        UserEvents::SENDER_ID sender)
    {
        EnableUserEvent(layer->layerIndex, userEvents, enable, sender);
    }

private:
    // src: PC_PDB_2019 (bound name)
    void EnableUserEvent(unsigned int layerIndex, unsigned int userEvents, bool enable, UserEvents::SENDER_ID sender);
};
// The input layer manager singleton.  src: PC_PDB_2019 (BSInputEnableManager* pinstanceS)
extern BSInputEnableManager* BSTSingletonSDMBase_pinstanceS_20;

// The input devices.  src: PC_PDB_2019 (class name)
class BSInputDeviceManager {
public:
    // BSInputDeviceManager::IsGamepadConnected  // src: PC_PDB_2019 0x141b2bf40
    bool QUsingGamepad();
};
// The input device manager singleton.  src: PC_PDB_2019 (BSInputDeviceManager* pinstanceS)
extern BSInputDeviceManager* BSTSingletonSDMBase_pinstanceS_116;

// The favorites menu's input layer.  src: PC_PDB_2019 (spInputLayer)
extern BSTSmartPointer<BSInputEnableLayer> spInputLayer_4;

// The favorites menu (the quick keys).  src: PC_PDB_2019 (class name and field names)
class FavoritesMenu : public GameMenuBase {
public:
    // src: PC_PDB_2019 (bound name)
    FavoritesMenu(const UIMessage& arMessage);
    virtual ~FavoritesMenu();

    std::unique_ptr<BSGFxShaderFXTarget> FavEntryClipTargets[12];   // +E0
    bool PreviousMovementToDirectionalValue;                        // +140
};

// Builds the favorites menu: its movie, the shaded filter holder and an input layer that switches off all input but
// the menu's own; with no gamepad connected, the menu also keeps the cursor and switches off one more kind of input.
// src: PC_PDB_2019 0x141271790
FavoritesMenu::FavoritesMenu(const UIMessage&)
    : PreviousMovementToDirectionalValue(false)
{
    menuFlags |= 0x1a000;
    inputContext = 1;
    const char* name = InterfaceStrings::QFavoritesMenu().QString();
    if (BSTSingletonSDMBase_pinstanceS_52->LoadMovie(*this, uiMovie, name, "root1.Menu_mc", Scaleform::GFx::Movie::kShowAll, 0.0f)) {
        BSGFxObject::make_unique_ptr(filterHolder, menuObj);
        filterHolder->CreateAndSetFiltersToHUD(kGameplayHUDColor, real_3f800000);
        shaderFXObjects.push_back(filterHolder.get());
        BSTSingletonSDMBase_pinstanceS_20->AllocateNewLayer(spInputLayer_4, "Favorites Menu Input Layer");
        BSTSingletonSDMBase_pinstanceS_20->EnableUserEvent(spInputLayer_4, 0xffffffff, false, UserEvents::kSender_Menu);
        BSTSingletonSDMBase_pinstanceS_20->EnableUserEvent(spInputLayer_4, 0x44b, true, UserEvents::kSender_Menu);
    }
    if (!BSTSingletonSDMBase_pinstanceS_116->QUsingGamepad()) {
        menuFlags |= 0x8000000;
        BSTSingletonSDMBase_pinstanceS_20->EnableUserEvent(spInputLayer_4, 0x41, false, UserEvents::kSender_Menu);
    }
}
}   // namespace ns_FavoritesMenu_ctor

// @f4 0x141271950
namespace ns_FavoritesMenu_dtor {
extern "C" {
extern const unsigned char FavoritesMenu_vftable[];
extern const unsigned char FavoritesMenu_vftable_2[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 spInputLayer_4;

int BSInputEnableLayer_DecRef(void* apLayer);  // BSInputEnableLayer::DecRef
void MemoryManager_UpdateInitState(void* apBuffer, unsigned* apInitState);  // MemoryManager::UpdateInitState
void MemoryManager_Deallocate(void* apBuffer, void* apMemory, bool aDeallocate);  // MemoryManager::Deallocate
void GameMenuBase_dtor(void* apThis);  // GameMenuBase::~GameMenuBase
}

struct BSGFxShaderFXTarget
{
    virtual ~BSGFxShaderFXTarget() {}
};

struct ClipArray
{
    std::unique_ptr<BSGFxShaderFXTarget> clips[12];
};

struct FavoritesMenu
{
    const void* vftableCodeHandler;  // 0x00
    unsigned char pad08[8];          // 0x08
    const void* vftableInputUser;    // 0x10
    unsigned char pad18[0xC8];       // 0x18
    ClipArray favEntryClipTargets;   // 0xE0
    bool previousMovementToDirectionalValue;  // 0x140
};

// FavoritesMenu::~FavoritesMenu  // src: PDB 1.10.155
void FavoritesMenu_dtor(FavoritesMenu* apThis)
{
    apThis->vftableCodeHandler = FavoritesMenu_vftable;
    apThis->vftableInputUser = FavoritesMenu_vftable_2;

    unsigned __int64 layer = spInputLayer_4;
    if (layer)
    {
        spInputLayer_4 = 0;
        if (BSInputEnableLayer_DecRef((void*)layer) == 0)
        {
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, (void*)layer, false);
        }
    }

    apThis->favEntryClipTargets.~ClipArray();

    GameMenuBase_dtor(apThis);
}
}   // namespace ns_FavoritesMenu_dtor

// @f4 0x141271a20
namespace ns_FavoritesMenu_ProcessMessage {
// The engine heap.  src: f4decomp_symbols.json (MemoryManager members)
class MemoryManager {
public:
    void* Allocate(size_t auiSize, uint32_t auiAlignment, bool abAligned);
    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apManager, uint32_t* apState);

public:
    static void* GlobalAllocate(size_t auiSize);
    static void GlobalDeallocate(void* apMemory);
};

// The engine heap and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline void* MemoryManager::GlobalAllocate(size_t auiSize)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer.Allocate(auiSize, 0, false);
}

inline void MemoryManager::GlobalDeallocate(void* apMemory)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
}

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray on the heap allocator.  src: RTTI (BSTArray layout)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const T& aItem)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        T* slot = static_cast<T*>(data) + index;
        if (slot) {
            *slot = aItem;
        }
    }
};

namespace Scaleform {
namespace GFx {
class Movie;

// The base of the Flash callback handlers.  src: PC_PDB_2019 Scaleform::GFx::FunctionHandler
class FunctionHandler {
public:
    virtual ~FunctionHandler();

    void* pRefCountImpl;
};

// A user-interface value.  src: PC_PDB_2019 Scaleform::GFx::Value; f4decomp_symbols.json (ObjectInterface members)
class Value {
public:
    class ObjectInterface {
    public:
        void ObjectRelease(Value* val, void* pobj);
        bool GetMember(void* pdata, const char* name, Value* pval, bool isdobj) const;
        bool SetMember(void* pdata, const char* name, const Value& value, bool isdobj);
        bool Invoke(void* pdata, Value* presult, const char* name, const Value* pargs, size_t nargs, bool isdobj);
    };

    enum ValueType {
        VT_UInt = 4,
        VT_DisplayObject = 10,
        VTC_TypeMask = 0x8f
    };

    Value() : pObjectInterface(nullptr), Type(0) {}
    Value(uint32_t v) : pObjectInterface(nullptr), Type(VT_UInt) { UInt = v; }
    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = 0;
    }

    Value& operator=(uint32_t v)
    {
        SetUInt(v);
        return *this;
    }

    ValueType GetType() const { return ValueType(Type & VTC_TypeMask); }
    bool IsDisplayObject() const { return GetType() == VT_DisplayObject; }
    bool IsManagedValue() const { return ((Type >> 6) & 1) != 0; }
    void ReleaseManagedValue()
    {
        pObjectInterface->ObjectRelease(this, pData);
        pObjectInterface = nullptr;
    }
    void SetUInt(uint32_t v)
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_UInt;
        UInt = v;
    }

    bool GetMember(const char* name, Value* pval) const { return pObjectInterface->GetMember(pData, name, pval, IsDisplayObject()); }
    bool SetMember(const char* name, const Value& val) { return pObjectInterface->SetMember(pData, name, val, IsDisplayObject()); }
    bool Invoke(const char* name, Value* presult, const Value* pargs, size_t nargs)
    {
        return pObjectInterface->Invoke(pData, presult, name, pargs, nargs, IsDisplayObject());
    }

    ObjectInterface* pObjectInterface;
    uint32_t Type;
    union {
        void* pData;
        uint32_t UInt;
    };
    uint64_t DataAux;
};
}
}

class BSGFxFunctionBase;
class ButtonHintBar;

// src: PC_PDB_2019 UsesBSGFXFunctionHandler (layout)
class UsesBSGFXFunctionHandler {
public:
    BSTArray<BSGFxFunctionBase*> pFunctionsA;
};

// src: PC_PDB_2019 BSGFxObject (bases)
class BSGFxObject : public Scaleform::GFx::Value, public UsesBSGFXFunctionHandler {
};

// A display object of a movie.  src: PC_PDB_2019 BSGFxDisplayObject (layout)
class BSGFxDisplayObject : public BSGFxObject {
public:
    // src: PC_PDB_2019 BSGFxDisplayObject::InitialDisplayState
    struct InitialDisplayState {
        float OriginalWidth;
        float OriginalHeight;
    };

    virtual ~BSGFxDisplayObject();

    BSGFxDisplayObject* pParentDisplayObject;
    InitialDisplayState InitialState;
};

// src: PC_PDB_2019 BSTEventSink<ApplyColorUpdateEvent>
class Unknown_ColorSink {
public:
    virtual ~Unknown_ColorSink();
};

// src: PC_PDB_2019 NiRect<float>
struct Unknown_Rect {
    float m_left;
    float m_right;
    float m_top;
    float m_bottom;
};

// src: PC_PDB_2019 NiColorA
struct NiColorA {
    float r;
    float g;
    float b;
    float a;
};

// src: PC_PDB_2019 UIShaderColors (layout)
struct UIShaderColors {
    Unknown_Rect BackgroundQuad;
    NiColorA BackgroundColor;
    NiColorA ColorMultipliers;
    float ColorBrightness;
    int32_t EnabledStates;
};

// A display object whose colors follow the HUD colors.  src: PC_PDB_2019 BSGFxShaderFXTarget (layout)
class BSGFxShaderFXTarget : public BSGFxDisplayObject, public Unknown_ColorSink {
public:
    BSGFxShaderFXTarget(const Scaleform::GFx::Value& arFlashObject);

    static void* operator new(size_t auiSize) { return MemoryManager::GlobalAllocate(auiSize); }
    static void operator delete(void* apMemory) { MemoryManager::GlobalDeallocate(apMemory); }

    UIShaderColors ShaderFX;
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    uint32_t eHUDColorType;
    uint32_t eBackgroundColorType;
};

static_assert(sizeof(BSGFxShaderFXTarget) == 176, "BSGFxShaderFXTarget");

// The data some user-interface messages carry.  src: PC_PDB_2019 IUIMessageData
class IUIMessageData;

// What a user-interface message asks of a menu.  src: PC_PDB_2019 UI_MESSAGE_TYPE
enum UI_MESSAGE_TYPE {
    UI_MESSAGE_UPDATE = 0,
    UI_MESSAGE_SHOW = 1,
    UI_MESSAGE_RESET = 2,
    UI_MESSAGE_HIDE = 3,
    UI_MESSAGE_USER_EVENT = 7
};

// How a menu handled a message.  src: PC_PDB_2019 UI_MESSAGE_RESULTS
enum UI_MESSAGE_RESULTS {
    UI_MESSAGE_RESULT_HANDLED = 0
};

// A message to a menu.  src: PC_PDB_2019 UIMessage (layout)
class UIMessage {
public:
    virtual ~UIMessage();
    virtual void Unk08();
    virtual IUIMessageData* QData();

    const char* Menu;
    UI_MESSAGE_TYPE eType;
};

// src: PC_PDB_2019 IUIMessageData
class IUIMessageData : public UIMessage {
};

// A message data holding a string, a fixed string or one value.  src: PC_PDB_2019 BSUIMessageData (layout)
class BSUIMessageData : public IUIMessageData {
public:
    void* pString;
    const char* FixedString;
    uint32_t uiData;
};

// The data of a user event message: the event's ID.
class Unknown_EventData : public IUIMessageData {
public:
    uint32_t uiEventID;
};

// The user event that refreshes the favorites.
extern uint32_t hPlayer_2;

// src: PC_PDB_2019 SWFToCodeFunctionHandler
class SWFToCodeFunctionHandler : public Scaleform::GFx::FunctionHandler {
};

// The input handler part of a menu.  src: PC_PDB_2019 BSInputEventUser (layout)
class BSInputEventUser {
public:
    virtual ~BSInputEventUser();

    bool InputEventHandlingEnabled;
};

// The base of every menu.  src: PC_PDB_2019 IMenu (layout)
class IMenu : public SWFToCodeFunctionHandler, public BSInputEventUser {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

    Scaleform::GFx::Value MenuObj;
    Scaleform::GFx::Movie* pUIMovie;
    const char* CustomRendererName;
    const char* MenuName;
    uint32_t uiMenuFlags;
    uint32_t AdvanceWithoutRenderCount;
    bool bPassesTopMenuTest;
    bool bMenuCanBeVisible;
    bool bHasQuadsForCumstomRenderer;
    bool bHasDoneFirstAdvanceMovie;
    uint8_t ucDepthPriority;
    uint32_t eInputContext;
};

// src: PC_PDB_2019 UIShaderFXInfo
struct UIShaderFXInfo;

// The engine's reader/writer lock.  src: PC_PDB_2019 BSReadWriteLock (layout)
struct BSReadWriteLock {
    uint32_t uiWriterThread;
    uint32_t uiLock;
};

// An optional HUD mode.  src: PC_PDB_2019 BSTOptional<HUDModeType> (layout)
struct Unknown_HUDMode {
    double AlignedBuffer;
    bool hasValue;
};

// The base of the game's own menus.  src: PC_PDB_2019 GameMenuBase (layout)
class GameMenuBase : public IMenu {
public:
    BSTArray<BSGFxShaderFXTarget*> ShaderFXObjectsA;
    std::unique_ptr<BSGFxShaderFXTarget> pFilterHolder;
    std::unique_ptr<ButtonHintBar> pButtonHintBar_mc;
    BSTArray<UIShaderFXInfo*> CachedColorFXInfosA;
    BSTArray<UIShaderFXInfo*> CachedBackgroundFXInfosA;
    BSReadWriteLock CachedQuadsLock;
    Unknown_HUDMode MenuHUDMode;
};

namespace UIUtils {
void PlayMenuSound(const char* apSoundName);
}

// The favorites wheel.  src: PC_PDB_2019 FavoritesMenu (layout)
class FavoritesMenu : public GameMenuBase {
public:
    virtual UI_MESSAGE_RESULTS ProcessMessage(UIMessage& arMessage);

protected:
    void PopulateFavorites();

public:
    std::unique_ptr<BSGFxShaderFXTarget> FavEntryClipTargets[12];
    bool PreviousMovementToDirectionalValue;
};

static_assert(sizeof(IMenu) == 112, "IMenu");
static_assert(sizeof(GameMenuBase) == 224, "GameMenuBase");
static_assert(sizeof(FavoritesMenu) == 328, "FavoritesMenu");

// src: PC_PDB_2019 0x141271a20
UI_MESSAGE_RESULTS FavoritesMenu::ProcessMessage(UIMessage& arMessage)
{
    UI_MESSAGE_RESULTS result = UI_MESSAGE_RESULT_HANDLED;
    switch (arMessage.eType) {
    case UI_MESSAGE_SHOW: {
        Scaleform::GFx::Value favCross;
        MenuObj.GetMember("Cross_mc", &favCross);
        for (uint32_t i = 0; i < 12; ++i) {
            Scaleform::GFx::Value entryClip;
            Scaleform::GFx::Value entryIdxVal(i);
            favCross.Invoke("GetEntryClip", &entryClip, &entryIdxVal, 1);
            if (entryClip.IsDisplayObject()) {
                std::unique_ptr<BSGFxShaderFXTarget>& rTarget = FavEntryClipTargets[i];
                rTarget = std::unique_ptr<BSGFxShaderFXTarget>(new BSGFxShaderFXTarget(entryClip));
                ShaderFXObjectsA.Add(rTarget.get());
            }
        }
        PopulateFavorites();
        if (arMessage.QData()) {
            Scaleform::GFx::Value startingSelectionVal;
            startingSelectionVal = static_cast<BSUIMessageData*>(arMessage.QData())->uiData;
            MenuObj.SetMember("selectedIndex", startingSelectionVal);
        }
        UIUtils::PlayMenuSound("UIPipBoyFavoriteMenuUp");
        break;
    }
    case UI_MESSAGE_HIDE:
        UIUtils::PlayMenuSound("UIPipBoyFavoriteMenuDown");
        break;
    case UI_MESSAGE_USER_EVENT:
        if (arMessage.QData() && static_cast<Unknown_EventData*>(arMessage.QData())->uiEventID == hPlayer_2) {
            PopulateFavorites();
        }
        break;
    default:
        result = IMenu::ProcessMessage(arMessage);
        break;
    }
    return result;
}
}   // namespace ns_FavoritesMenu_ProcessMessage

// @f4 0x1412725e0
namespace ns_lambda_eaef85d2_operator_call {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &hash, unsigned __int64 data, unsigned seed);

struct BSFixedStringCS {
  const char *data;
  BSFixedStringCS *BSFixedStringCS_ctor_BSFixedString(const BSFixedStringCS &source);
  BSFixedStringCS *BSFixedStringCS_ctor_BSFixedString_2(BSFixedStringCS &source);
  void BSFixedStringCS_dtor();
  const char *QString() const;
  ~BSFixedStringCS() { BSFixedStringCS_dtor(); }
};
struct BSFixedStringKey {
  const char *data;
};
extern BSFixedStringKey PipboyInventoryData_FavoriteKeySC, PipboyInventoryData_TextKeySC, PipboyInventoryData_CountKeySC,
    PipboyInventoryData_FavoriteIconTypeKeySC, PipboyInventoryData_ValueTypeKeySC, PipboyInventoryData_ValueKeySC, PipboyInventoryData_DamageTypeKeySC, PipboyInventoryData_FilterFlagKeySC,
    PipboyInventoryData_ItemCardInfoKeySC;
extern BSFixedStringCS PipboyInventoryMenu_ScaleformTextKeySC, PipboyInventoryMenu_ScaleformCountKeySC, PipboyInventoryMenu_ScaleformFavIconTypeKeySC,
    PipboyInventoryMenu_ScaleformAmmoTextKeySC, PipboyInventoryMenu_ScaleformAmmoCountKeySC;

namespace Scaleform {
namespace GFx {
class Movie;
class Value;
class ObjectInterface {
public:
  virtual ~ObjectInterface();
  Movie *pMovieRoot;
};
void Scaleform_GFx_Value_ObjectInterface_ObjectRelease(ObjectInterface *self, Value *value, void *data);
bool Scaleform_GFx_Value_ObjectInterface_SetMember(ObjectInterface *self, void *data, const char *name,
                   const Value &value, bool isDisplayObject);
bool Scaleform_GFx_Value_ObjectInterface_SetElement(ObjectInterface *self, void *data, unsigned index,
                   const Value &value);
void Scaleform_GFx_Movie_CreateObject(Movie *movie, Value *value, const char *className,
                   const Value *args, unsigned argCount);

class Value {
public:
  enum ValueType {
    VT_Undefined = 0,
    VT_UInt = 4,
    VT_String = 6,
    VT_DisplayObject = 10,
    VTC_ManagedBit = 0x40,
    VTC_ConvertBit = 0x80,
    VTC_TypeMask = VTC_ConvertBit | 0x0f
  };
  union ValueUnion {
    unsigned UValue;
    const char *pString;
    void *pData;
  };
  Value() : pObjectInterface(0), Type(VT_Undefined) {}
  Value(unsigned value) : pObjectInterface(0), Type(VT_UInt) {
    mValue.UValue = value;
  }
  Value(const char *value) : pObjectInterface(0), Type(VT_String) {
    mValue.pString = value;
  }
  ~Value() {
    if (IsManagedValue())
      ReleaseManagedValue();
    Type = VT_Undefined;
  }
  bool IsManagedValue() const {
    return ((static_cast<unsigned>(Type) >> 6) & 1) != 0;
  }
  bool IsDisplayObject() const {
    return (Type & VTC_TypeMask) == VT_DisplayObject;
  }
  void ReleaseManagedValue() {
    Scaleform_GFx_Value_ObjectInterface_ObjectRelease(pObjectInterface, this, mValue.pData);
    pObjectInterface = 0;
  }
  bool SetMember(const char *name, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetMember(pObjectInterface, mValue.pData, name, value,
                         IsDisplayObject());
  }
  bool SetElement(unsigned index, const Value &value) {
    return Scaleform_GFx_Value_ObjectInterface_SetElement(pObjectInterface, mValue.pData, index, value);
  }
  ObjectInterface *pObjectInterface;
  ValueType Type;
  ValueUnion mValue;
  unsigned __int64 DataAux;
};
} // namespace GFx
} // namespace Scaleform
using Scaleform::GFx::Value;

struct PipboyValue {
  void *methods;
  char valueState[16];
};
struct PipboyUInt : PipboyValue {
  unsigned value;
};
struct PipboyString : PipboyValue {
  BSFixedStringCS value;
};
struct MemberMapStorage {
  struct Entry {
    BSFixedStringKey key;
    PipboyValue *value;
    Entry *next;
  };
  void *tableState;
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *Find(const BSFixedStringKey &key) const {
    unsigned hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, (unsigned __int64)key.data, 0);
    Entry *match = 0;
    Entry *e = 0;
    if (entries) {
      e = entries + ((capacity - 1) & hash);
      if (e && e->next) {
        do {
          if (e->key.data == key.data) {
            match = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return match;
  }
  bool GetAt(const BSFixedStringKey &key, PipboyValue *&output) const {
    Entry *e = Find(key);
    bool hit = e != 0;
    if (hit)
      output = e->value;
    return hit;
  }
};
struct PipboyObject : PipboyValue {
  MemberMapStorage MemberMap;
  template <class T> T *Get(const BSFixedStringKey &key) const {
    PipboyValue *value = 0;
    MemberMap.GetAt(key, value);
    return static_cast<T *>(value);
  }
};
struct ObjectWithValue28;
struct PipboyArray : PipboyValue {
  PipboyObject **items;
};
struct Owner_140b926e0;
struct Owner_140b85640;
void *ScatterTableFindValue_140b926e0(Owner_140b926e0 *owner,
                                      const unsigned __int64 &key);
void *ScatterTableFindValue_140b85640(Owner_140b85640 *owner,
                                      const unsigned __int64 &key);
unsigned ReadValue28(const ObjectWithValue28 *object);
void PipboySubMenu_UpdateCSStringDataEntry(const PipboyObject *source, const BSFixedStringKey &key,
                   const BSFixedStringCS &scaleformKey, Value &target);
void PipboyInventoryMenu_UpdateConditionalDataEntry(const PipboyObject *source, const BSFixedStringKey &typeKey,
                   const BSFixedStringKey &key,
                   const BSFixedStringCS &scaleformKey, Value &target);

struct FavoritesMenu {
  char pad[0x40];
  Scaleform::GFx::Movie *movie;
};
struct lambda_eaef85d283fa556c9c45e047921135dd {
  FavoritesMenu *menu;
  Value *array;
  int operator()(PipboyObject *pEntry) const;
};

// src: PC_PDB_2019 0x1412725e0
int lambda_eaef85d283fa556c9c45e047921135dd::operator()(
    PipboyObject *pEntry) const {
  PipboyUInt *indexValue = pEntry->Get<PipboyUInt>(PipboyInventoryData_FavoriteKeySC);
  if (!indexValue)
    return 1;
  int index = indexValue->value;
  if (index >= 0) {
  Value favFlashEntry;
  Scaleform_GFx_Movie_CreateObject(menu->movie, &favFlashEntry, 0, 0, 0);
  {
    BSFixedStringCS copy;
    copy.BSFixedStringCS_ctor_BSFixedString(pEntry->Get<PipboyString>(PipboyInventoryData_TextKeySC)->value);
    BSFixedStringCS moved;
    Value nameValue(moved.BSFixedStringCS_ctor_BSFixedString_2(copy)->QString());
    favFlashEntry.SetMember(PipboyInventoryMenu_ScaleformTextKeySC.QString(), nameValue);
  }
  favFlashEntry.SetMember(PipboyInventoryMenu_ScaleformCountKeySC.QString(),
                          Value(pEntry->Get<PipboyUInt>(PipboyInventoryData_CountKeySC)->value));
  favFlashEntry.SetMember(PipboyInventoryMenu_ScaleformFavIconTypeKeySC.QString(),
                          Value(pEntry->Get<PipboyUInt>(PipboyInventoryData_FavoriteIconTypeKeySC)->value));
  if (static_cast<PipboyUInt *>(ScatterTableFindValue_140b926e0(
          (Owner_140b926e0 *)pEntry, (const unsigned __int64 &)PipboyInventoryData_FilterFlagKeySC))
          ->value &
      2) {
    PipboyArray *inventory = (PipboyArray *)ScatterTableFindValue_140b85640(
        (Owner_140b85640 *)pEntry, (const unsigned __int64 &)PipboyInventoryData_ItemCardInfoKeySC);
    bool found = false;
    for (unsigned i = 0; !found && i < ReadValue28((ObjectWithValue28 *)inventory);
         ++i) {
      PipboyObject *item = inventory->items[i];
      PipboyUInt *kind = (PipboyUInt *)ScatterTableFindValue_140b926e0(
          (Owner_140b926e0 *)item, (const unsigned __int64 &)PipboyInventoryData_DamageTypeKeySC);
      if (kind && kind->value == Value::VT_DisplayObject) {
        PipboySubMenu_UpdateCSStringDataEntry(item, PipboyInventoryData_TextKeySC, PipboyInventoryMenu_ScaleformAmmoTextKeySC, favFlashEntry);
        PipboyInventoryMenu_UpdateConditionalDataEntry(item, PipboyInventoryData_ValueTypeKeySC, PipboyInventoryData_ValueKeySC, PipboyInventoryMenu_ScaleformAmmoCountKeySC,
                      favFlashEntry);
        found = true;
      }
    }
  }
  array->SetElement(index, favFlashEntry);
  }
  return 1;
}
}   // namespace ns_lambda_eaef85d2_operator_call

// @f4 0x141273680
namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_91747953 {

struct Manager;
struct Lock {
    uint32_t owningThread;
    uint32_t lockCount;
};
struct Inner {
    char pad_00[0x20];
};
struct Owner {
    char pad_00[0x58];
    Inner inner;
    Lock lock;
};
struct Pair {
    void* first;
    void* second;
};
struct Holder {
    char pad_00[0xf8];
    Owner* owner;
};

void BSReadWriteLock_LockForRead(Lock* lock);
void BSReadWriteLock_UnlockRead(Lock* lock);
void BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953(Inner* target, void* value);
Manager* TESObjectREFR_HasContainer();
void* BGSInventoryItem_GetScratchItem();
void TESContainer_ForEachContainerObject_lambda_11cf885d(Manager* manager, Pair* pair);

// Scoped hold of a lock for the duration of a block.
struct LockHold {
    Lock* lock;
    LockHold(Lock* target) {
        lock = target;
        BSReadWriteLock_LockForRead(lock);
    }
    ~LockHold() {
        if (lock) BSReadWriteLock_UnlockRead(lock);
    }
};

// Applies a value to the owner's sub-object under its lock, or forwards it to a manager.
void TESObjectREFR_ForEachInventoryItem_lambda_91747953(Holder* holder, void* value, bool skip) {
    Owner* owner = holder->owner;
    if (owner) {
        LockHold hold(&owner->lock);
        BSTArray_BGSInventoryItem_BSTArrayHeapAllocator_ForEach_lambda_91747953(&owner->inner, value);
    } else if (!skip) {
        Manager* manager = TESObjectREFR_HasContainer();
        if (manager) {
            Pair pair;
            pair.first = BGSInventoryItem_GetScratchItem();
            pair.second = value;
            TESContainer_ForEachContainerObject_lambda_11cf885d(manager, &pair);
        }
    }
}
}   // namespace ns_TESObjectREFR_ForEachInventoryItem_lambda_91747953

// @f4 0x141274d90
namespace ns_TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu {
namespace Scaleform {

class SysAllocPaged;
class AllocInfo;

// A Scaleform memory heap.  src: modding community (CommonLibF4)
class MemoryHeap {
public:
    struct HeapDesc;
    class LimitHandler;

    virtual ~MemoryHeap();
    virtual void CreateArena(uint64_t arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(uint64_t arena) = 0;
    virtual bool ArenaIsEmpty(uint64_t arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const HeapDesc& desc) = 0;
    virtual void SetLimitHandler(LimitHandler* handler) = 0;
    virtual void SetLimit(uint64_t newLimit) = 0;
    virtual void AddRef() = 0;
    virtual void Release() = 0;
    virtual void* Alloc(uint64_t size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(uint64_t size, uint64_t align, const AllocInfo* info = 0) = 0;
};

}

// Scaleform::Memory::pGlobalHeap, the heap Scaleform objects are allocated from (set by
// Scaleform::MemoryHeap::CreateRootHeapMH).  src: modding community (Buffout 4 PDB)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

// The thread's current memory context (which pool new allocations are counted against).  src: reasoned
extern __declspec(thread) uint32_t etMemContextS_2;

// Sets the thread's memory context for its lifetime.  src: reasoned
struct MemoryContextScope {
    explicit MemoryContextScope(uint32_t context) : saved(etMemContextS_2) { etMemContextS_2 = context; }
    ~MemoryContextScope() { etMemContextS_2 = saved; }
    uint32_t saved;
};

// src: RTTI (class key)
class UIMessage;

// A menu.  src: RTTI (class key)
class IMenu {
};

// src: RTTI (class key)
class FavoritesMenu : public IMenu {
public:
    // FavoritesMenu::FavoritesMenu(UIMessage&)  // src: modding community (Buffout 4 PDB)
    FavoritesMenu* FavoritesMenu_ctor(UIMessage& message);
};

// src: modding community (Buffout 4 PDB)
extern char* g_pFavoritesMenuName;

// Makes the menu named MenuName.  src: modding community (Buffout 4 PDB)
template <class T, char** MenuName>
class TMenuFactory {
public:
    static IMenu* CreateMenu(UIMessage& message);
};

// Allocates and constructs a FavoritesMenu.  src: modding community (Buffout 4 PDB)
template <>
IMenu* TMenuFactory<FavoritesMenu, &g_pFavoritesMenuName>::CreateMenu(UIMessage& message)
{
    MemoryContextScope context(66);
    void* memory = Scaleform_Memory_pGlobalHeap->Alloc(0x148);  // sizeof(FavoritesMenu)
    if (memory) {
        return static_cast<FavoritesMenu*>(memory)->FavoritesMenu_ctor(message);
    }
    return 0;
}
}   // namespace ns_TMenuFactory_FavoritesMenu_g_pFavoritesMenuNameA_CreateMenu
