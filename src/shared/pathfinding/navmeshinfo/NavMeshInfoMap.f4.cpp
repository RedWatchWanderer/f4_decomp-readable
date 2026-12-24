// Functions of shared/pathfinding/navmeshinfo/NavMeshInfoMap in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include "TESForm.h"

// @f4 0x14074d9b0
namespace ns_NavMeshInfoMap_ctor {
// A game object loaded from the data files.  src: PC_PDB_2019 (class name); layout src: modding community
// (CommonLibF4: the form type at +1A)
class TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESForm();
    virtual ~TESForm();
    // src: PC_PDB_2019 (bound name)
    void SetInitialized(bool initialized);
    uint8_t pad08[0x12];
    uint8_t formType;   // +1A
    uint8_t pad1B[5];
};
// A form with bounds.  src: PC_PDB_2019 (class name)
class TESBoundObject : public TESForm {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundObject();
    virtual ~TESBoundObject();
    uint8_t pad20[0x48];
};
// A form with bounds and animations.  src: PC_PDB_2019 (class name)
class TESBoundAnimObject : public TESBoundObject {
public:
    // src: PC_PDB_2019 (bound name)
    TESBoundAnimObject();
    virtual ~TESBoundAnimObject();
};
// The base of the forms' parts.  src: PC_PDB_2019 (class name)
class BaseFormComponent {
public:
    virtual ~BaseFormComponent();
};
// A string from the string tables.  src: PC_PDB_2019 (class name)
class BGSLocalizedString {
public:
    // src: PC_PDB_2019 (bound name)
    BGSLocalizedString();
    ~BGSLocalizedString();
    const char* data;
};
// A form's name.  src: PC_PDB_2019 (class name and field name)
class TESFullName : public BaseFormComponent {
public:
    virtual ~TESFullName();
    BGSLocalizedString fullName;   // +08
};
// A form's model with material swaps.  src: PC_PDB_2019 (class name)
class BGSModelMaterialSwap : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSModelMaterialSwap();
    virtual ~BGSModelMaterialSwap();
    uint8_t pad08[0x38];
};
// A form that spells can target.  src: PC_PDB_2019 (class name)
class TESMagicTargetForm {
};
// A form that can be destroyed.  src: PC_PDB_2019 (class name)
class BGSDestructibleObjectForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSDestructibleObjectForm();
    virtual ~BGSDestructibleObjectForm();
    void* data;
};
// A form that opens and closes.  src: PC_PDB_2019 (class name)
class BGSOpenCloseForm {
public:
    virtual ~BGSOpenCloseForm();
};
// The keyword lookups of a form.  src: PC_PDB_2019 (class name)
class IKeywordFormBase {
public:
    virtual ~IKeywordFormBase();
};
// A form with keywords.  src: PC_PDB_2019 (class name)
class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase {
public:
    // src: PC_PDB_2019 (bound name)
    BGSKeywordForm();
    virtual ~BGSKeywordForm();
    uint8_t pad10[0x10];
};
// A form's property sheet.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4)
class BGSPropertySheet : public BaseFormComponent {
public:
    BGSPropertySheet() : properties(0) {}
    virtual ~BGSPropertySheet();
    void* properties;   // +08
};
// A form's forced location reference type.  src: PC_PDB_2019 (class name)
class BGSForcedLocRefType : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSForcedLocRefType();
    virtual ~BGSForcedLocRefType();
    void* forcedType;
};
// A form's terminal.  src: PC_PDB_2019 (class name)
class BGSNativeTerminalForm : public BaseFormComponent {
public:
    // src: PC_PDB_2019 (bound name)
    BGSNativeTerminalForm();
    virtual ~BGSNativeTerminalForm();
    void* terminal;
};

// A form the navmesh can be cut by.  src: PC_PDB_2019 (class name); layout src: reasoned (one pointer, cleared)
class BGSNavmeshableObject {
public:
    BGSNavmeshableObject() : data(0) {}
    void* data;
};

// A lock that many readers or one writer can hold.  src: PC_PDB_2019 (class name); layout src: reasoned
class BSReadWriteLock {
public:
    // src: PC_PDB_2019 (bound name)
    BSReadWriteLock();
    volatile uint32_t writerThread;
    volatile uint32_t lockCount;
};
// A hash map with open chains in one block. Each map type has its own end mark.  src: modding community (Buffout 4
// PDB, name); layout src: reasoned
template <uint32_t* Sentinel>
struct BSTHashMap {
    BSTHashMap() : capacity(0), free(0), lastFree(0), sentinel(Sentinel), entries(0) {}
    uint64_t unknown00;
    uint32_t unknown08;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    uint32_t* sentinel;
    uint64_t unknown20;
    void* entries;
};
// The end marks of the two maps (0xDEADBEEF).  src: reasoned
extern uint32_t BSTScatterTableKernel_deadbeef_151;
extern uint32_t BSTScatterTableKernel_deadbeef_152;
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);
// A BSTArray on the heap.  src: PC_PDB_2019 (class name BSTArray)
struct NavMeshArray {
    NavMeshArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
// The navmesh information of a world, seen from the pathing code.  src: PC_PDB_2019 (class name); size src: reasoned
class BSNavmeshInfoMap {
public:
    // src: PC_PDB_2019 (bound name)
    BSNavmeshInfoMap();
    virtual ~BSNavmeshInfoMap();
    uint8_t pad08[0x8];
};
// The paths between navmeshes worked out in advance.  src: PC_PDB_2019 (class name); size src: reasoned
class PrecomputedNavmeshInfoPathMap {
public:
    // src: PC_PDB_2019 (bound name)
    PrecomputedNavmeshInfoPathMap();
    uint8_t pad00[0x48];
};

// The navmesh information of a world.  src: PC_PDB_2019 (class name, field names)
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap, public PrecomputedNavmeshInfoPathMap {
public:
    // src: PC_PDB_2019 (bound name)
    NavMeshInfoMap();
    virtual ~NavMeshInfoMap();
    bool bUpdateAll;
    NavMeshArray StaleNavmeshInfos;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_151> InfoMap;
    BSTHashMap<&BSTScatterTableKernel_deadbeef_152> CKNavMeshInfoMap;
    BSReadWriteLock MapLock;
    bool bInit;
};

NavMeshInfoMap::NavMeshInfoMap() : bUpdateAll(false), bInit(false)
{
    formType = 0x3e;
}
}   // namespace ns_NavMeshInfoMap_ctor

// @f4 0x14074e430
namespace ns_NavMeshInfoMap_FixupNumericIDs {
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];
extern __declspec(thread) unsigned etMemContextS_2;

struct MemoryContext {
    unsigned previous;
    __forceinline MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 73; }
    __forceinline ~MemoryContext() { etMemContextS_2 = previous; }
};

struct ScrapFunctor {
    const void* const* vtable;
    void* allocator;
};

class BSScrapArrayAllocator {
public:
    void Deallocate();
    void* allocator;
    void* data;
    uint32_t capacity;
};

extern void BSTArrayBase_ctor(BSTArrayBase* self);
extern void BSTArrayBase_dtor(BSTArrayBase* self);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase* self, void* functor, unsigned reserve, unsigned itemSize);
extern void BSNavmeshInfo_FixupNumericIDs(void* info, class BSPathingNumericIDVisitor& visitor);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned& crc, unsigned data, unsigned init);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned& crc, unsigned __int64 data, unsigned init);
class NavMeshInfo;
extern bool BSTScatterTableKernel_SetAt_NavMeshInfoMap(void* self, void* table, unsigned hash, unsigned const& key, NavMeshInfo* const& value, void* handler);
extern void BSTScatterTableBase_Rehash_NavMeshInfoMap(void* self);
extern bool BSTScatterTableKernel_SetAt_NavMeshInfoMap_2(void* self, void* table, unsigned hash, unsigned __int64 const& key, void* const& value, void* handler);
extern void BSTScatterTableBase_Rehash_NavMeshInfoMap_2(void* self);

class BSPathingNumericIDVisitor {
public:
    virtual void Unknown00();
    virtual void GetNewID(unsigned& id);
};

template <class T>
struct ScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
    __forceinline ScrapArray() {
        allocator = 0;
        data = 0;
        capacity = 0;
        BSTArrayBase_ctor(this);
        size = 0;
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        BSTArrayBase_InitialReserve(this, &functor, 64, sizeof(T));
    }
    __forceinline ~ScrapArray() {
        if (data) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    __forceinline void Push(const T& value) {
        ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            new (&static_cast<T*>(data)[index]) T(value);
        }
    }
};

template <class K>
struct Entry {
    K key;
    void* value;
    Entry* next;
};

template <class K>
struct Table {
    unsigned flags, capacity, freeCount, lastFree;
    Entry<K>* sentinel;
    void* allocator;
    Entry<K>* entries;
};

struct NoOp {};

class NavMeshInfoMap {
public:
    char pad[0xa0];
    Table<unsigned> InfoMap;
    char pad2[0xd0 - 0xa0 - sizeof(Table<unsigned>)];
    Table<unsigned __int64> CKNavMeshInfoMap;
    void FixupNumericIDs(BSPathingNumericIDVisitor& arVisitor);
};

template <class K>
__forceinline bool IsEmpty(const Entry<K>* cur, const Entry<K>* end) {
    return cur < end && cur->next == 0;
}

template <class K>
__forceinline Entry<K>* End(Table<K>& t) {
    return t.entries ? t.entries + t.capacity : 0;
}

__forceinline unsigned Hash(unsigned key) {
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
    return crc;
}
__forceinline unsigned Hash(unsigned __int64 key) {
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);
    return crc;
}

// Erases the entry at the cursor and returns the cursor of the next used entry.
template <class K>
__forceinline Entry<K>* Erase(Table<K>& t, Entry<K>* cur, Entry<K>* end) {
    Entry<K>* e = cur;
    if (e) {
        Entry<K>* n = e->next;
        if (n) {
            Entry<K>* freed;
            if (n == t.sentinel) {
                Entry<K>* b = t.entries + ((t.capacity - 1) & Hash(e->key));
                if (b != e) {
                    Entry<K>* p = b;
                    while (p->next != e)
                        p = p->next;
                    p->next = t.sentinel;
                }
                freed = e;
                ++cur;
            } else {
                e->key = n->key;
                e->value = n->value;
                e->next = n->next;
                freed = n;
                if (n < e)
                    ++cur;
            }
            freed->next = 0;
            ++t.freeCount;
        }
        while (IsEmpty(cur, end))
            ++cur;
    }
    return cur;
}

__forceinline void SetAt(Table<unsigned>& t, unsigned hash, const unsigned& key, NavMeshInfo* const& value) {
    NoOp handler;
    while (!BSTScatterTableKernel_SetAt_NavMeshInfoMap(&t, t.entries, hash, key, value, &handler))
        BSTScatterTableBase_Rehash_NavMeshInfoMap(&t);
}
__forceinline void SetAt(Table<unsigned __int64>& t, unsigned hash, const unsigned __int64& key, void* const& value) {
    NoOp handler;
    while (!BSTScatterTableKernel_SetAt_NavMeshInfoMap_2(&t, t.entries, hash, key, value, &handler))
        BSTScatterTableBase_Rehash_NavMeshInfoMap_2(&t);
}

// src: PC_PDB_2019 0x14074e430
void NavMeshInfoMap::FixupNumericIDs(BSPathingNumericIDVisitor& arVisitor) {
    MemoryContext context;
    ScrapArray<NavMeshInfo*> changedInfos;
    ScrapArray<unsigned> newInfoIDs;
    Table<unsigned>& map = InfoMap;
    Entry<unsigned>* cur = 0;
    Entry<unsigned>* end = 0;
    if (map.entries) {
        cur = map.entries;
        end = map.entries + map.capacity;
        while (IsEmpty(cur, end))
            ++cur;
    }
    while (cur != End(map)) {
        unsigned id = 0;
        NavMeshInfo* info = 0;
        if (cur) {
            id = cur->key;
            info = (NavMeshInfo*)cur->value;
        }
        BSNavmeshInfo_FixupNumericIDs(info, arVisitor);
        unsigned newID = id;
        arVisitor.GetNewID(newID);
        if (newID != id) {
            changedInfos.Push(info);
            newInfoIDs.Push(newID);
            cur = Erase(map, cur, end);
        } else {
            do {
                ++cur;
            } while (cur < end && cur->next == 0);
        }
    }
    for (unsigned i = 0; i < changedInfos.size; ++i) {
        unsigned* keys = static_cast<unsigned*>(newInfoIDs.data);
        NavMeshInfo** values = static_cast<NavMeshInfo**>(changedInfos.data);
        SetAt(map, Hash(keys[i]), keys[i], values[i]);
    }
    ScrapArray<void*> changedWorlds;
    ScrapArray<unsigned __int64> newWorldKeys;
    Table<unsigned __int64>& ckmap = CKNavMeshInfoMap;
    Entry<unsigned __int64>* ckcur = 0;
    Entry<unsigned __int64>* ckend = 0;
    if (ckmap.entries) {
        ckcur = ckmap.entries;
        ckend = ckmap.entries + ckmap.capacity;
        while (IsEmpty(ckcur, ckend))
            ++ckcur;
    }
    while (ckcur != End(ckmap)) {
        void* arr = 0;
        unsigned __int64 key = 0;
        if (ckcur) {
            arr = ckcur->value;
            key = ckcur->key;
        }
        if (arr) {
            unsigned worldNewID = (unsigned)(key >> 32);
            unsigned worldID = worldNewID;
            arVisitor.GetNewID(worldNewID);
            if (worldNewID != worldID) {
                changedWorlds.Push(arr);
                newWorldKeys.Push(((unsigned __int64)worldNewID << 32) | (unsigned)key);
                ckcur = Erase(ckmap, ckcur, ckend);
            } else {
                do {
                    ++ckcur;
                } while (ckcur < ckend && ckcur->next == 0);
            }
        } else {
            ckcur = Erase(ckmap, ckcur, ckend);
        }
    }
    for (unsigned i = 0; i < changedWorlds.size; ++i) {
        unsigned __int64* keys = static_cast<unsigned __int64*>(newWorldKeys.data);
        void** values = static_cast<void**>(changedWorlds.data);
        SetAt(ckmap, Hash(keys[i]), keys[i], values[i]);
    }
}
}   // namespace ns_NavMeshInfoMap_FixupNumericIDs

// @f4 0x14074ee50
namespace ns_NavMeshInfoMap_GetAllNavMeshInfo {
class BSReadWriteLock;
extern void BSReadWriteLock_LockForRead(BSReadWriteLock *self);
extern bool BSTArrayBase_SetAllocSize(BSTArrayBase *self, void *arFunctor,
                          unsigned int auiAllocSize,
                          unsigned int auiNewAllocSize,
                          unsigned int auiElemSize);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock *self);
extern const void *BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void *BSTArrayBase_IAllocatorFunctor_vftable[];
struct HeapFunctor {
  const void *const *vtable;
  BSTArrayHeapAllocator *allocator;
};
template <class T, class A> class BSTArray : public A, public BSTArrayBase {
public:
  void Clear() {
    if (data)
      size = 0;
    size = 0;
  }
  void Reserve(unsigned n) {
    HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    BSTArrayBase_SetAllocSize(this, &functor, capacity, n, sizeof(T));
  }
  void Add(const T &value) {
    HeapFunctor functor = {BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable, this};
    unsigned index = AddUninitialized(
        reinterpret_cast<IAllocatorFunctor &>(functor), capacity, sizeof(T));
    functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
    if (index != ~0u)
      new (static_cast<T *>(data) + index) T(value);
  }
};
class BSReadWriteLock {
  unsigned state[2];
};
class ReadLockGuard {
  BSReadWriteLock *lock;

public:
  ReadLockGuard(BSReadWriteLock &l) : lock(&l) { BSReadWriteLock_LockForRead(lock); }
  ~ReadLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockRead(lock);
  }
};
class BSNavmeshInfo;
struct Entry {
  unsigned key;
  BSNavmeshInfo *value;
  Entry *next;
};
struct InfoTable {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *end() const { return entries ? entries + capacity : 0; }
};
struct Iterator {
  Entry *cur;
  Entry *end;
  bool atEmpty() const { return cur < end && !cur->next; }
  Iterator(const InfoTable &t) : cur(0), end(0) {
    if (t.entries) {
      cur = t.entries;
      end = t.entries + t.capacity;
      while (atEmpty())
        ++cur;
    }
  }
  void GetNext(BSNavmeshInfo *&value) {
    if (cur)
      value = cur->value;
    do {
      ++cur;
    } while (cur < end && !cur->next);
  }
};
class TESForm {
protected:
  virtual ~TESForm();
  char formState[24];
};
class BSNavmeshInfoMap {
public:
  virtual void
  GetAllNavMeshInfo(BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *) = 0;
};
class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
  char mapState[0x78];
  InfoTable InfoMap;
  char otherMaps[0x30];
  BSReadWriteLock MapLock;

public:
  virtual void GetAllNavMeshInfo(
      BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *apReturnArray);
};

// src: PC_PDB_2019 0x14074ee50
void NavMeshInfoMap::GetAllNavMeshInfo(
    BSTArray<BSNavmeshInfo *, BSTArrayHeapAllocator> *apReturnArray) {
  ReadLockGuard guard(MapLock);
  apReturnArray->Clear();
  apReturnArray->Reserve(InfoMap.capacity - InfoMap.freeCount);
  Iterator it(InfoMap);
  while (it.cur != InfoMap.end()) {
    BSNavmeshInfo *pinfo;
    it.GetNext(pinfo);
    apReturnArray->Add(pinfo);
  }
}
}   // namespace ns_NavMeshInfoMap_GetAllNavMeshInfo

// @f4 0x14074f3c0
namespace ns_NavMeshInfoMap_ForEach {
namespace BSContainer {
enum ForEachResult { kStop, kContinue };
}

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

template <class T> struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class TESForm {
public:
    virtual ~TESForm();

private:
    unsigned char formState[0x18];
};

class BSNavmeshInfo {
public:
    unsigned int GetFormID() const { return formID; }

private:
    unsigned int formID;
};

class NavMeshInfo : public BSNavmeshInfo {};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {};

class BSNavmeshInfoMap {
public:
    struct IVisitor {
        virtual ~IVisitor();
        virtual BSContainer::ForEachResult Visit(BSNavmeshInfo* info) = 0;
    };

    virtual ~BSNavmeshInfoMap();
    virtual BSNavmeshInfo* GetNavMeshInfoFixID(unsigned int formID);
    virtual BSNavmeshInfo* GetNavMeshInfo(unsigned int formID);
    virtual void GetAllNavMeshInfo(BSTArray<BSNavmeshInfo*>* infos);
    virtual void BuildListOfConnectedInfos(const BSNavmeshInfo* start, BSTArray<BSNavmeshInfo*>* infos);
    virtual void ForEach(IVisitor& visitor);

private:
    unsigned char interfaceState[8];
};

template <class Key, class Value> class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

public:
    class Iterator {
    public:
        Iterator(Entry* current, Entry* end) : current(current), end(end) {}
        explicit Iterator(Entry* end) : current(end), end(end) {}

        ~Iterator() {}

        bool operator!=(const Iterator& other) const { return current != other.current; }

        Iterator& operator++()
        {
            do {
                ++current;
            } while (current < end && !current->next);
            return *this;
        }

        Value GetValue() const
        {
            Value value = nullptr;
            if (current)
                value = current->value;
            return value;
        }

    private:
        Entry* current;
        Entry* end;
    };

    Iterator begin() const
    {
        Entry* storage = entries;
        Entry* current = nullptr;
        Entry* limit = nullptr;
        if (storage) {
            current = storage;
            limit = storage + capacity;
            bool finished;
            do {
                finished = current >= limit || current->next != nullptr;
                if (!finished)
                    ++current;
            } while (!finished);
        }
        return Iterator(current, limit);
    }

    Iterator end() const { return Iterator(entries ? entries + capacity : nullptr); }

private:
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int lastFree;
    Entry* sentinel;
    unsigned char allocatorState[8];
    Entry* entries;
};

class PrecomputedNavmeshInfoPathMap {
    unsigned char state[0x48];
};

class NavMeshInfoMap : public TESForm, public BSNavmeshInfoMap {
public:
    virtual void ForEach(IVisitor& visitor);

private:
    PrecomputedNavmeshInfoPathMap precomputedPaths;
    bool precomputedPathsReady;
    BSTArray<BSNavmeshInfo*> loadedInfos;
    unsigned char loadedInfoState[8];
    BSTHashMap<unsigned int, NavMeshInfo*> meshInfos;
    unsigned char cellKeyMap[0x30];
    BSReadWriteLock meshInfosLock;
    bool cellKeyMapReady;
};

// src: PC_PDB_2019 0x14074f3c0
void NavMeshInfoMap::ForEach(IVisitor& visitor)
{
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> lock(meshInfosLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    auto it = meshInfos.begin();
    while (it != meshInfos.end() && result == BSContainer::kContinue) {
        result = visitor.Visit(it.GetValue());
        ++it;
    }
}
}   // namespace ns_NavMeshInfoMap_ForEach

// @f4 0x14074f4d0
namespace ns_NavMeshInfoMap_AddNavMeshInfo {
template <class T0, class T1, template <class, class> class T2>
class BSTHashMap;
template <class T0, class T1>
struct BSTDefaultScatterTable;

extern __declspec(thread) unsigned int etMemContextS_2;

class AutoMemContext {
public:
    AutoMemContext(uint32_t context) : previous(etMemContextS_2) { etMemContextS_2 = context; }
    ~AutoMemContext() { etMemContextS_2 = previous; }

    uint32_t previous;
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t writerThread;
    uint32_t lockCount;
};

class BSAutoWriteLock {
public:
    BSAutoWriteLock(BSReadWriteLock& target) : lock(&target) { lock->LockForWrite(); }
    ~BSAutoWriteLock()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct BSTScatterTableDefaultKVStorage {
    template <class E>
    static auto GetKey(const E& entry) -> decltype((entry.first)) { return entry.first; }
    template <class E>
    static auto GetValue(E& entry) -> decltype((entry.second)) { return entry.second; }
    template <class E, class K, class V>
    static void Construct(E& entry, const K& key, const V& value)
    {
        entry.first = key;
        entry.second = value;
    }
};

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }
    const K& GetKey() const { return Storage::GetKey(*this); }
    V& GetValue() { return Storage::GetValue(*this); }
    BSTScatterTableEntry* GetNext() const { return next; }
    void SetNext(BSTScatterTableEntry* entry) { next = entry; }
    void Construct(const K& key, const V& value, BSTScatterTableEntry* nextEntry)
    {
        Storage::Construct(*this, key, value);
        next = nextEntry;
    }
    void Relocate(const BSTScatterTableEntry& other) { memcpy_s(this, sizeof(BSTScatterTableEntry), &other, sizeof(other)); }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K>
struct BSTScatterTableDefaultHashPolicy {
    static bool Equal(const K& left, const K& right) { return left == right; }
    static unsigned int Hash(const K& key)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, key, 0);
        return hash;
    }
};

template <class E>
struct BSTScatterTableHeapAllocator {
    uint64_t unk00;
    E* entries;
};

template <class K, class V, class Storage, class HashPolicy, class Allocator, unsigned int MinSize>
struct BSTScatterTableTraits {
    typedef K Key;
    typedef V Value;
    typedef Allocator AllocatorType;
    typedef HashPolicy Hasher;
    typedef BSTScatterTableEntry<K, V, Storage> Entry;
};

template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::Key Key;
    typedef typename Traits::Value Value;
    typedef typename Traits::Entry Entry;

    struct NoOpPreviousValueFunctor {
        void operator()(const Value&) const {}
    };

    Entry* GetEntry(Entry* table, unsigned int hash) const { return table + (hash & (size - 1)); }

    Entry* GetAt(Entry* table, unsigned int hash, const Key& key) const
    {
        Entry* found = 0;
        if (table) {
            Entry* entry = GetEntry(table, hash);
            if (entry && entry->next) {
                do {
                    if (entry->first == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    template <class T>
    bool GetAt(Entry* table, unsigned int hash, const Key& key, T& value) const
    {
        Entry* entry = GetAt(table, hash, key);
        bool found = entry != 0;
        if (found)
            value = entry->second;
        return found;
    }

    Entry* GetNewEntry();

    template <class F>
    bool SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor);

    uint32_t unk00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t lastFree;
    Entry* sentinel;
};

// @f4-second-body 0x140751d50
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(Entry* table, unsigned int hash, const Key& key, const Value& value, F& functor)
{
    if (table) {
        Entry* entry = GetEntry(table, hash);
        if (entry->IsEmpty()) {
            entry->Construct(key, value, sentinel);
            --freeCount;
            return true;
        }

        Entry* current = entry;
        do {
            if (Traits::Hasher::Equal(current->GetKey(), key)) {
                functor(current->GetValue());
                current->GetValue() = value;
                return true;
            }
            current = current->GetNext();
        } while (current != sentinel);

        Entry* fresh = GetNewEntry();
        if (fresh) {
            Entry* home = GetEntry(table, Traits::Hasher::Hash(entry->GetKey()));
            if (entry == home) {
                fresh->Construct(key, value, entry->GetNext());
                entry->SetNext(fresh);
            } else {
                while (home->GetNext() != entry)
                    home = home->GetNext();
                fresh->Relocate(*entry);
                home->SetNext(fresh);
                entry->Construct(key, value, sentinel);
            }
            return true;
        }
        return false;
    }
    return false;
}

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::AllocatorType {
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    bool GetAtImpl(const typename Kernel::Key& key, typename Kernel::Value& value) const
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        return Kernel::GetAt(this->entries, hash, key, value);
    }

    __forceinline void SetAt(const typename Kernel::Key& key, const typename Kernel::Value& value)
    {
        unsigned int hash = Traits::Hasher::Hash(key);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->entries, hash, key, value, functor))
            Rehash();
    }

private:
    void Rehash();
};

template <class K, class V, template <class, class> class Table>
class BSTHashMap {
public:
    bool GetAt(const K& key, V& value) const { return table.GetAtImpl(key, value); }

    uint64_t unk00;
    BSTScatterTableBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableHeapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > table;
};

class BSNavmeshInfo {
public:
    unsigned int GetID() const { return uiID; }

    unsigned int uiID;
};

class NavMeshInfo : public BSNavmeshInfo {
};

class NavMeshInfoMap {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void SetChanged(bool abChanged);

    void AddNavMeshInfo(NavMeshInfo* apNavMeshInfo);

private:
    void AddInfoToCellKeyMap(BSNavmeshInfo* apInfo);

    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    BSTHashMap<unsigned int, NavMeshInfo*, BSTDefaultScatterTable> InfoMap;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    BSReadWriteLock MapLock;
    bool bInit;
};

// src: PC_PDB_2019 0x14074f4d0
void NavMeshInfoMap::AddNavMeshInfo(NavMeshInfo* apNavMeshInfo)
{
    AutoMemContext context(0x49);
    BSAutoWriteLock lock(MapLock);

    InfoMap.table.SetAt(apNavMeshInfo->GetID(), apNavMeshInfo);
    if (bInit)
        AddInfoToCellKeyMap(apNavMeshInfo);
    SetChanged(true);
}
}   // namespace ns_NavMeshInfoMap_AddNavMeshInfo

// @f4 0x14074f610
namespace ns_NavMeshInfoMap_RemoveNavMeshInfo {
class BSReadWriteLock {
  unsigned state[2];
};
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned &aiCRC, unsigned auiData,
                          unsigned aInitialValue);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 73; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
struct WriteLockGuard {
  BSReadWriteLock *lock;
  explicit WriteLockGuard(BSReadWriteLock &l) : lock(&l) {
    BSReadWriteLock_LockForWrite(lock);
  }
  ~WriteLockGuard() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class BSNavmeshInfo;
template <class Key, class Value> struct BSTHashMap {
  struct Entry {
    Key key;
    Value value;
    Entry *next;
  };
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  unsigned size() const { return capacity - freeCount; }
};
class NavMeshInfoMap;
extern void NavMeshInfoMap_RemoveInfoFromCellKeyMap(NavMeshInfoMap *self, BSNavmeshInfo *apNavMeshInfo);
class NavMeshInfoMap {
  struct Methods {
    void *formMethods[41];
    void (*SetAltered)(NavMeshInfoMap *, bool);
  } *methods;
  char formAndStaleData[0x90];
  BSTHashMap<unsigned, BSNavmeshInfo *> InfoMap;
  BSTHashMap<unsigned __int64, void *> CKNavMeshInfoMap;
  BSReadWriteLock MapLock;

public:
  void RemoveNavMeshInfo(unsigned auiNavMeshID);
};

// src: PC_PDB_2019 0x14074f610
void NavMeshInfoMap::RemoveNavMeshInfo(unsigned auiNavMeshID) {
  MemoryContext context;
  WriteLockGuard guard(MapLock);
  typedef BSTHashMap<unsigned, BSNavmeshInfo *>::Entry Entry;
  unsigned hash;
  BSCRC32_GenerateCRC_u_int_u_int_u_int(hash, auiNavMeshID, 0);
  Entry *found = 0;
  if (InfoMap.entries) {
    Entry *cursor = InfoMap.entries + ((InfoMap.capacity - 1) & size_t(hash));
    if (cursor && cursor->next) {
      do {
        if (cursor->key == auiNavMeshID) {
          found = cursor;
          break;
        }
        cursor = cursor->next;
      } while (cursor && cursor != InfoMap.sentinel);
    }
  }
  bool hit = found != 0;
  BSNavmeshInfo *info;
  if (hit)
    info = found->value;
  if (hit) {
    unsigned eraseHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(eraseHash, auiNavMeshID, 0);
    if (InfoMap.entries) {
      Entry *entry =
          InfoMap.entries + ((InfoMap.capacity - 1) & size_t(eraseHash));
      if (entry->next) {
        Entry *previous = 0;
        do {
          if (entry->key == auiNavMeshID) {
            Entry *next = entry->next;
            if (next == InfoMap.sentinel) {
              if (previous)
                previous->next = InfoMap.sentinel;
              entry->next = 0;
            } else {
              entry->next = 0;
              memcpy_s(entry, sizeof(Entry), next, sizeof(Entry));
              next->next = 0;
            }
            ++InfoMap.freeCount;
            break;
          }
          previous = entry;
          entry = entry->next;
        } while (entry != InfoMap.sentinel);
      }
    }
    if (CKNavMeshInfoMap.size())
      NavMeshInfoMap_RemoveInfoFromCellKeyMap(this, info);
    methods->SetAltered(this, true);
  }
}
}   // namespace ns_NavMeshInfoMap_RemoveNavMeshInfo

// @f4 0x14074f7d0
namespace ns_NavMeshInfoMap_DeleteNavMeshInfo {
class BSNavmeshInfo;
class BSReadWriteLock;
class MemoryManager;
class NavMeshInfoMap;
class TESFile;
class TESForm;
extern void BSReadWriteLock_LockForWrite(BSReadWriteLock *self);
extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int &aiCRC, unsigned int auiData,
                          unsigned int aInitialValue);
extern void NavMeshInfoMap_RemoveInfoFromCellKeyMap(NavMeshInfoMap *self,
                          class BSNavmeshInfo *apNavMeshInfo);
extern class TESFile *TESForm_GetFile(TESForm const *self, int aiIndex);
extern bool TESFile_GetMaster(TESFile const *self);
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem,
                          bool abAlignmentRequired);
extern void BSReadWriteLock_UnlockWrite(BSReadWriteLock *self);

extern __declspec(thread) unsigned etMemContextS_2;
extern unsigned MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 73; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
struct WriteGuard {
  BSReadWriteLock *lock;
  WriteGuard(BSReadWriteLock *l) : lock(l) { BSReadWriteLock_LockForWrite(l); }
  ~WriteGuard() {
    if (lock)
      BSReadWriteLock_UnlockWrite(lock);
  }
};
class TESForm {
public:
  virtual ~TESForm();
  char data[0x18];
};
class TESChildCell {
public:
  virtual ~TESChildCell();
};
class BSNavmesh {
public:
  virtual ~BSNavmesh();
  long refCount;
};
class NavMesh : public TESForm, public TESChildCell, public BSNavmesh {};
struct MeshPtr {
  NavMesh *ptr;
  MeshPtr() : ptr(0) {}
  ~MeshPtr() {
    if (ptr && !_InterlockedDecrement(&ptr->refCount))
      delete ptr;
  }
  void Set(NavMesh *p) {
    if (p) {
      _InterlockedIncrement(&p->refCount);
      ptr = p;
    }
  }
};
class BSNavmeshInfo {
public:
  char info[0x40];
  BSNavmesh *pNavMesh;
  void *pBounds, *spCell;
  bool GetNavMesh(MeshPtr &out) {
    if (pNavMesh)
      out.Set(static_cast<NavMesh *>(pNavMesh));
    return pNavMesh != 0;
  }
};
class NavMeshInfo : public BSNavmeshInfo {
public:
  ~NavMeshInfo();
  static void operator delete(void *p) {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(reinterpret_cast<MemoryManager *>(MemoryManager_Instance_cbuffer), p, false);
  }
};
struct Entry {
  unsigned key;
  NavMeshInfo *value;
  Entry *next;
};
struct InfoTable {
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  bool Lookup(unsigned key, NavMeshInfo *&value) {
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, key, 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + ((capacity - 1) & size_t(crc));
      if (e && e->next)
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
    }
    bool present = found != 0;
    if (present)
      value = found->value;
    return present;
  }
};
struct MapMethods {
  void (*methods[0x148 / 8])();
  void (*SetAltered)(NavMeshInfoMap *, bool);
};
class BSReadWriteLock {
  unsigned state[2];
};
class NavMeshInfoMap {
  MapMethods *vtable;
  char formAndStale[0xa0 - 8];
  InfoTable InfoMap;
  char CKNavMeshInfoMap[0x30];
  BSReadWriteLock MapLock;

public:
  void DeleteNavMeshInfo(unsigned auiNavMeshID);
};
// src: PC_PDB_2019 0x14074f7d0
void NavMeshInfoMap::DeleteNavMeshInfo(unsigned auiNavMeshID) {
  MemoryContext context;
  WriteGuard guard(&MapLock);
  NavMeshInfo *info;
  if (InfoMap.Lookup(auiNavMeshID, info)) {
    if (info->spCell)
      NavMeshInfoMap_RemoveInfoFromCellKeyMap(this, info);
    bool altered = false;
    MeshPtr mesh;
    if (info->GetNavMesh(mesh)) {
      TESFile *file = TESForm_GetFile(mesh.ptr, 0);
      if (file && TESFile_GetMaster(file))
        altered = true;
    }
    delete info;
    {
      unsigned crc;
      BSCRC32_GenerateCRC_u_int_u_int_u_int(crc, auiNavMeshID, 0);
      if (InfoMap.entries) {
        Entry *e = InfoMap.entries + ((InfoMap.capacity - 1) & size_t(crc));
        if (e->next) {
          Entry *prev = 0;
          do {
            if (e->key == auiNavMeshID) {
              Entry *next = e->next;
              if (next == InfoMap.sentinel) {
                if (prev)
                  prev->next = InfoMap.sentinel;
                e->next = 0;
              } else {
                e->next = 0;
                memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                next->next = 0;
              }
              ++InfoMap.freeCount;
              break;
            }
            prev = e;
            e = e->next;
          } while (e != InfoMap.sentinel);
        }
      }
    }
    if (altered)
      vtable->SetAltered(this, true);
  }
}
}   // namespace ns_NavMeshInfoMap_DeleteNavMeshInfo

// @f4 0x140750ee0
namespace ns_NavMeshInfoMap_RemoveInfoFromCellKeyMap {
class TESObjectCELL {
public:
  char form[0x14];
  unsigned formID;
};
class TESWorldSpace {
public:
  char form[0x14];
  unsigned formID;
};
class PathingCell {
public:
  char state[0x14];
  unsigned cellKey;
};
class BSNavmeshInfo {
public:
  char navmeshData[0x50];
  PathingCell *spCell;
};
extern TESObjectCELL *PathingCell_GetInteriorCell(const PathingCell *);
extern TESWorldSpace *PathingCell_GetWorldSpace(const PathingCell *);
typedef unsigned __int64 CellKey;
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned &, CellKey, unsigned);
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS_2) { etMemContextS_2 = 73; }
  ~MemoryContext() { etMemContextS_2 = previous; }
};
class InfoArray : public BSTArrayHeapAllocator, public BSTArrayBase {};
extern void BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Remove(InfoArray *, unsigned, unsigned);
extern void *BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap(InfoArray *, unsigned);
struct Entry {
  CellKey key;
  InfoArray *value;
  Entry *next;
};
struct CellKeyMap {
  void *allocatorState;
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  Entry *bucket(CellKey key) const {
    unsigned crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);
    if (!entries)
      return 0;
    return entries + ((capacity - 1) & size_t(crc));
  }
};
class NavMeshInfoMap {
  char formAndNavmeshMaps[0xc8];
  CellKeyMap CKNavMeshInfoMap;
  void RemoveInfoFromCellKeyMap(BSNavmeshInfo *);
};
// src: PC_PDB_2019 0x140750ee0
void NavMeshInfoMap::RemoveInfoFromCellKeyMap(BSNavmeshInfo *apNavMeshInfo) {
  MemoryContext context;
  TESObjectCELL *interior = PathingCell_GetInteriorCell(apNavMeshInfo->spCell);
  unsigned cell = interior ? interior->formID : apNavMeshInfo->spCell->cellKey;
  PathingCell *p = apNavMeshInfo->spCell;
  if (!p)
    return;
  unsigned world;
  if (PathingCell_GetInteriorCell(p))
    world = 0;
  else {
    TESWorldSpace *space = PathingCell_GetWorldSpace(p);
    if (!space)
      return;
    world = space->formID;
  }
  CellKey key = (CellKey(world) << 32) | cell;
  CellKeyMap &map = CKNavMeshInfoMap;
  Entry *e = [&]() -> Entry * {
    Entry *cursor = map.bucket(key);
    if (!cursor || !cursor->next)
      return 0;
    do {
      if (cursor->key == key)
        break;
      cursor = cursor->next;
      if (!cursor)
        break;
      if (cursor == map.sentinel)
        return 0;
    } while (cursor);
    return cursor;
  }();
  if (e) {
    InfoArray *arr = e->value;
    if (arr) {
      int index = -1;
      for (unsigned i = 0; i < arr->size && index == -1; ++i)
        if (static_cast<BSNavmeshInfo **>(arr->data)[i] == apNavMeshInfo)
          index = i;
      if (index != -1) {
        BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_Remove(arr, index, 1);
        if (!arr->size) {
          unsigned crc;
          BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);
          if (map.entries) {
            Entry *e = map.entries + ((map.capacity - 1) & size_t(crc));
            if (e->next) {
              Entry *prev = 0;
              do {
                if (e->key == key) {
                  arr = e->value;
                  Entry *next = e->next;
                  if (next == map.sentinel) {
                    if (prev)
                      prev->next = map.sentinel;
                    e->next = 0;
                  } else {
                    e->next = 0;
                    memcpy_s(e, sizeof(Entry), next, sizeof(Entry));
                    next->next = 0;
                  }
                  ++map.freeCount;
                  break;
                }
                prev = e;
                e = e->next;
              } while (e != map.sentinel);
            }
          }
          if (arr)
            BSTArray_BSNavmeshInfo_BSTArrayHeapAllocator_scalar_deleting_dtor_NavMeshInfoMap(arr, 1);
        }
      }
    }
  }
}
}   // namespace ns_NavMeshInfoMap_RemoveInfoFromCellKeyMap

// @f4 0x140754de0
namespace ns_ClearPrecomputedPathFlag_Visit {
class BSPathingDoor;
class BSPathingCell;
class BSNavmesh;
class BSCompressedNavmeshBounds;
struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
struct BSTSmartPointer {
    T* pPtr;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
};

class BSNavmeshInfo {
public:
    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

class NavMeshInfo : public BSNavmeshInfo {
public:
    void SetAltered(bool abAltered);
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
    uint32_t uiWriterThread;
    uint32_t uiLockCount;
};

template <class T>
struct BSAutoReadLockPolicy {
    static void Lock(T& arLock) { arLock.LockForRead(); }
    static void Unlock(T& arLock) { arLock.UnlockRead(); }
};

namespace BSCRC32 {
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiKey, unsigned int auiSeed);
}

struct NavmeshInfoEntry {
    unsigned int uiKey;
    unsigned int uiPad04;
    NavMeshInfo* pValue;
    NavmeshInfoEntry* pNext;
};

class NavMeshInfoMap {
public:
    uint64_t ullBase[19];
    uint32_t uiUnk98;
    uint32_t uiUnk9C;
    uint32_t uiUnkA0;
    uint32_t uiSize;
    uint32_t uiFreeCount;
    uint32_t uiFreeOffset;
    NavmeshInfoEntry* pTerminator;
    uint64_t ullUnkB8;
    NavmeshInfoEntry* pTable;
    uint64_t ullUnkC8[6];
    BSReadWriteLock kLock;

    unsigned int CalcHash(unsigned int auiKey) const {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return uiHash;
    }

    NavmeshInfoEntry* FindEntryInChain(NavmeshInfoEntry* apEntry, unsigned int auiKey) const {
        NavmeshInfoEntry* pFound = 0;
        if (apEntry != 0 && apEntry->pNext != 0) {
            do {
                if (apEntry->uiKey == auiKey) {
                    pFound = apEntry;
                    break;
                }
                apEntry = apEntry->pNext;
            } while (apEntry != 0 && apEntry != pTerminator);
        }
        return pFound;
    }

    bool GetAt(unsigned int auiKey, NavMeshInfo*& arpValue) const {
        unsigned int uiHash = CalcHash(auiKey);
        if (pTable != 0) {
            NavmeshInfoEntry* pEntry = FindEntryInChain(&pTable[uiHash & (uiSize - 1)], auiKey);
            if (pEntry != 0) {
                arpValue = pEntry->pValue;
                return true;
            }
        }
        return false;
    }
};

class TES {
public:
    NavMeshInfoMap* GetNavMeshInfoMap();
};

extern TES* tes_2;

namespace BSContainer {
    enum ForEachResult {
        kAbort = 0,
        kContinue = 1
    };
}

class BSNavmeshInfoMap {
public:
    struct IVisitor {
        virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo& arInfo) = 0;
    };
};

namespace {

struct ClearPrecomputedPathFlag : BSNavmeshInfoMap::IVisitor {
    virtual BSContainer::ForEachResult Visit(const BSNavmeshInfo& arInfo);
};

// src: PC_PDB_2019 0x140754de0
BSContainer::ForEachResult ClearPrecomputedPathFlag::Visit(const BSNavmeshInfo& arInfo) {
    unsigned int uiKey = arInfo.NavMeshID;
    NavMeshInfo* pInfo = 0;
    NavMeshInfoMap* pMap = tes_2->GetNavMeshInfoMap();
    {
        BSAutoLock<BSReadWriteLock, BSAutoReadLockPolicy> kGuard(pMap->kLock);
        pMap->GetAt(uiKey, pInfo);
    }
    if ((pInfo->uiFlags & 0x40) != 0) {
        pInfo->uiFlags &= ~0x40;
        pInfo->SetAltered(true);
    }
    return BSContainer::kContinue;
}

}
}   // namespace ns_ClearPrecomputedPathFlag_Visit
