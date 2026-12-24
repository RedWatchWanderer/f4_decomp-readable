// Functions of shared/tesforms/world/TESObjectCELL_Reference in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include <new>
#include "NiPoint3.h"

// @f4 0x1403e26b0
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_TESObjectCELL_AddMultiBoundRef {
#define NIPOINT3_SPECIAL_MEMBERS

class TESObjectCELL;
class TESObjectREFR;
class ExtraDataList;
class BSMultiBoundNode;

struct __declspec(align(16)) MatrixRow {
  float x, y, z, w;
  __forceinline void Set(float a, float b, float c, float d) {
    x = a;
    y = b;
    z = c;
    w = d;
  }
  __forceinline MatrixRow &operator=(const MatrixRow &v) {
    Set(v.x, v.y, v.z, v.w);
    return *this;
  }
};
class __declspec(align(16)) NiMatrix3 {
public:
  MatrixRow entry[3];
  __forceinline NiMatrix3 &operator=(const NiMatrix3 &m) {
    for (int i = 0; i < 3; i++)
      entry[i] = m.entry[i];
    return *this;
  }
};
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long refCount;
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  __forceinline void DecRefCount() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char formData[8];
  unsigned flags, formID;
  unsigned short gameFlags;
  unsigned char formType;
  bool TestFlag(unsigned bit) const { return ((flags >> bit) & 1) != 0; }
  bool IsDeleted() const { return TestFlag(5); }
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer(T *value) throw() : ptr(value) {
    if (value)
      value->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) throw() : ptr(rhs.ptr) { Acquire(ptr); }
  void Acquire(T *value) throw() {
    if (value)
      value->IncRefCount();
    ptr = value;
  }
  NiPointer &operator=(const NiPointer &p) {
    Set(p.ptr);
    return *this;
  }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->DecRefCount();
    }
  }
  __forceinline ~NiPointer() throw() {
    if (ptr)
      ptr->DecRefCount();
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned bits;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  bool operator==(const BSPointerHandle &h) const {
    return this->bits == h.bits;
  }
  BSPointerHandle() throw() {}
  BSPointerHandle(unsigned value) throw() { this->bits = value; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { this->bits = rhs.bits; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
extern unsigned BSUntypedPointerHandle_21_5_hNull;
extern Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(TESObjectREFR *) throw();
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0xc0 - 0x30];
  NiPoint3 angle;
  float anglePad;
  NiPoint3 position;
  float positionPad;
  TESForm *objectReference;
  char inventoryData[0x100 - 0xe8];
  ExtraDataList *extraList;
  static __forceinline Handle MakeHandle(TESObjectREFR *ref) throw() {
    if (ref && !(ref->refCount & 0x3ff))
      return Handle(BSUntypedPointerHandle_21_5_hNull);
    return BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(ref);
  }
};

class BSMultiBoundShape {
public:
  struct Methods {
    void *dtor;
    void (*DeleteThis)(BSMultiBoundShape *);
    void *objectQueries[38];
    int (*GetType)(BSMultiBoundShape *);
    void *shapeQueries[7];
    void (*SetPosition)(BSMultiBoundShape *, const NiPoint3 &);
  } *methods;
  long refCount;
  char shapeBounds[0x40 - 12];
  NiMatrix3 rotation;
};
class BSMultiBound {
public:
  char boundData[0x18];
  BSMultiBoundShape *shape;
  __forceinline void SetShape(BSMultiBoundShape *value) throw() {
    BSMultiBoundShape *old = shape;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      shape = value;
      if (old) {
        long count = _InterlockedDecrement(&old->refCount);
        if (count == 0)
          old->methods->DeleteThis(old);
      }
    }
  }
};
class BSMultiBoundNode {
public:
  struct Methods {
    void *dtor;
    void (*DeleteThis)(BSMultiBoundNode *);
    void *nodeMethods[49];
    void (*UpdateNode)(BSMultiBoundNode *);
  } *methods;
  long refCount;
  char sceneData[0x140 - 12];
  BSMultiBound *multiBound;
  char cullingData[8];
  void IncRefCount() throw() { _InterlockedIncrement(&refCount); }
  __forceinline void DecRefCount() throw() {
    long count = _InterlockedDecrement(&refCount);
    if (count == 0)
      methods->DeleteThis(this);
  }
};
class BSMultiBoundRoom : public BSMultiBoundNode {};
class BGSPrimitive {
public:
  struct Methods {
    void *queries[4];
    BSMultiBoundShape *(*GetShape)(BGSPrimitive *, const NiPoint3 &);
  } *methods;
};
class BGSLightingTemplate;
class ExtraDataList {
public:
  Handle GetMasterRoom() throw();
};
class TESObjectCELL {
  char cellState[0xd0];
  void *pLoadedData;

public:
  BSMultiBoundNode *AddMultiBoundRef(Handle ahRef, bool abIsOverlapped) throw();
};
extern __declspec(thread) unsigned etMemContextS_2;
struct ScopedMemoryContext {
  unsigned previous;
  ScopedMemoryContext() throw() : previous(etMemContextS_2) {
    etMemContextS_2 = 103;
  }
  ~ScopedMemoryContext() throw() { etMemContextS_2 = previous; }
};
extern TESForm *pBoundMarker_2, *pRoomMarker_2;
extern BSMultiBoundRoom *TESObjectREFR_GetMultiBoundRoom(Handle) throw();
extern BSMultiBound *TESObjectREFR_GetMultiBound(Handle) throw();
extern BSMultiBoundNode *BSMultiBoundNode_ctor_void(void *) throw();
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef T Object;
  // Clear a stale handle when resolving a mutable reference.
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.bits;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.bits = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }

  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.bits;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
extern class BSMultiBoundRoom *ExtraDataList_GetRoom(ExtraDataList *self) throw();
extern void BSMultiBoundRoom_AddJoinedMultiBound(BSMultiBoundRoom *self,
                          class BSMultiBound *apJoinedShape) throw();
extern class BGSLightingTemplate *
ExtraDataList_GetRoomLightingTemplate(ExtraDataList const *self) throw();
extern void
ExtraDataList_SetRoomLightingTemplate(ExtraDataList *self,
              class BGSLightingTemplate *apLightingTemplate) throw();
extern void *NiAVObject_operator_new(unsigned __int64 blocksize) throw();
extern void BSMultiBoundNode_SetMultiBound(BSMultiBoundNode *self,
                          class BSMultiBound *apMultiBound) throw();
extern class BGSPrimitive *ExtraDataList_GetPrimitive(ExtraDataList const *self) throw();
extern class NiMatrix3 &TESObjectREFR_GetOrientation(TESObjectREFR const *self,
                                      class NiMatrix3 &arRot) throw();
extern void *TESObjectCELL_GetMultiboundRefMap(TESObjectCELL *self) throw();
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue) throw();
extern void *TESObjectCELL_GetRefMultiboundMap(TESObjectCELL *self) throw();
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue) throw();

static __forceinline unsigned KeyHash(const Handle &key) throw() {
  unsigned hash;
  BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, key.bits, 0);
  return hash;
}
static __forceinline unsigned KeyHash(BSMultiBoundNode *const &key) throw() {
  unsigned hash;
  BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<size_t>(key), 0);
  return hash;
}
struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class E> struct BSTScatterTableHeapAllocator {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
  BSTScatterTableEntry(const K &k, const V &v, BSTScatterTableEntry *n)
      : key(k), value(v), next(n) {}
  void Init(const K &k, const V &value, BSTScatterTableEntry *n) {
    new (this) BSTScatterTableEntry(k, value, n);
  }
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef K Key;
  typedef V Value;
  typedef BSTScatterTableEntry<K, V, S> Entry;
};
template <class Traits> class BSTScatterTableKernel {
public:
  typedef typename Traits::Entry Entry;
  typedef typename Traits::Value V;
  struct NoOpPreviousValueFunctor {};
  unsigned traits, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const typename Traits::Key &key) { return KeyHash(key); }
  Entry *GetNewEntry(Entry *);
  template <class Previous>
  bool SetAt(Entry *table, unsigned hash, const typename Traits::Key &key,
             const V &value, Previous &previous) {
    if (!table)
      return false;
    Entry *target = &table[hash & (capacity - 1)];
    if (!target->next) {
      target->Init(key, value, sentinel);
      --freeCount;
      return true;
    }
    for (Entry *entry = target; entry != sentinel; entry = entry->next) {
      if (entry->key == key) {
        entry->value = value;
        return true;
      }
    }
    Entry *fresh = GetNewEntry(table);
    if (!fresh)
      return false;
    Entry *home = &table[Hash(target->key) & (capacity - 1)];
    if (home == target) {
      fresh->Init(key, value, target->next);
      target->next = fresh;
    } else {
      while (home->next != target)
        home = home->next;
      memcpy_s(fresh, sizeof(*fresh), target, sizeof(*target));
      home->next = fresh;
      target->Init(key, value, sentinel);
    }
    return true;
  }
};
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
  typedef BSTScatterTableKernel<Traits> Kernel;
  void Rehash();

public:
  __forceinline void set(const typename Traits::Key &key,
                         const typename Traits::Value &value) {
    unsigned hash = Kernel::Hash(key);
    typename Kernel::NoOpPreviousValueFunctor previous;
    while (!this->SetAt(this->entries, hash, key, value, previous))
      Rehash();
  }
};

template <class K, class V> struct MultiBoundMap {
  typedef BSTScatterTableDefaultKVStorage Storage;
  typedef BSTScatterTableEntry<K, V, Storage> Entry;
  typedef BSTScatterTableTraits<K, V, Storage,
                                BSTScatterTableDefaultHashPolicy<K>,
                                BSTScatterTableHeapAllocator<Entry>, 8>
      Traits;
  void *allocator;
  BSTScatterTableBase<Traits> table;
};
typedef MultiBoundMap<Handle, NiPointer<BSMultiBoundNode>> ForwardMap;
typedef MultiBoundMap<BSMultiBoundNode *, Handle> ReverseMap;

// src: PC_PDB_2019 0x1403e26b0
BSMultiBoundNode *TESObjectCELL::AddMultiBoundRef(Handle ahRef,
                                                  bool abIsOverlapped) throw() {
  ScopedMemoryContext context;
  NiPointer<TESObjectREFR> spref(0);
  RefManager::GetSmartPointer(ahRef, spref);
  if (!pLoadedData || !spref.ptr ||
      (spref.ptr->objectReference != pBoundMarker_2 &&
       spref.ptr->objectReference != pRoomMarker_2))
    return 0;
  BSMultiBoundNode *pmbnode = ExtraDataList_GetRoom(spref.ptr->extraList);
  BSMultiBound *bound;
  if (!pmbnode) {
    if (spref.ptr->objectReference == pRoomMarker_2) {
      pmbnode = TESObjectREFR_GetMultiBoundRoom(TESObjectREFR::MakeHandle(spref.ptr));
      if (!pmbnode) {
        if (spref.ptr->extraList->GetMasterRoom().bits && !abIsOverlapped) {
          bound = TESObjectREFR_GetMultiBound(ahRef);
          Handle hmasterRef = spref.ptr->extraList->GetMasterRoom();
          BSMultiBoundRoom *master = TESObjectREFR_GetMultiBoundRoom(hmasterRef);
          if (master) {
            BSMultiBoundRoom_AddJoinedMultiBound(master, bound);
            NiPointer<TESObjectREFR> spmasterRef(0);
            RefManager::GetSmartPointer(hmasterRef, spmasterRef);
            if (ExtraDataList_GetRoomLightingTemplate(spref.ptr->extraList) &&
                !ExtraDataList_GetRoomLightingTemplate(spmasterRef.ptr->extraList)) {
              ExtraDataList *dest = spmasterRef.ptr->extraList;
              ExtraDataList_SetRoomLightingTemplate(dest, ExtraDataList_GetRoomLightingTemplate(spref.ptr->extraList));
            }
          }
        }
        return 0;
      }
      bound = pmbnode->multiBound;
    } else {
      void *mem = NiAVObject_operator_new(sizeof(BSMultiBoundNode));
      pmbnode = mem ? BSMultiBoundNode_ctor_void(mem) : 0;
      bound = TESObjectREFR_GetMultiBound(ahRef);
      BSMultiBoundNode_SetMultiBound(pmbnode, bound);
    }
  } else
    bound = pmbnode->multiBound;
  BSMultiBoundShape *shape = bound->shape;
  if (!shape) {
    BGSPrimitive *primitive = ExtraDataList_GetPrimitive(spref.ptr->extraList);
    if (primitive) {
      NiPoint3 akangle;
      akangle.x = spref.ptr->angle.x;
      akangle.y = spref.ptr->angle.y;
      akangle.z = spref.ptr->angle.z;
      shape = primitive->methods->GetShape(primitive, akangle);
      bound->SetShape(shape);
    }
  }
  if (shape) {
    shape->methods->SetPosition(shape, spref.ptr->position);
    if (shape->methods->GetType(shape) == 2) {
      NiMatrix3 rot;
      shape->rotation = TESObjectREFR_GetOrientation(spref.ptr, rot);
    }
    BSMultiBoundNode_SetMultiBound(pmbnode, bound);
    static_cast<ForwardMap *>(TESObjectCELL_GetMultiboundRefMap(this))->table.set(ahRef, pmbnode);
    static_cast<ReverseMap *>(TESObjectCELL_GetRefMultiboundMap(this))->table.set(pmbnode, ahRef);
  }
  pmbnode->methods->UpdateNode(pmbnode);
  return pmbnode;
}
}   // namespace ns_TESObjectCELL_AddMultiBoundRef
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")
