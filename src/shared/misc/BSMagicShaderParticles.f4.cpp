// Functions of shared/misc/BSMagicShaderParticles in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"

// @f4 0x1401cc5b0
namespace ns_BSMagicShaderParticles_dtor {

namespace BSModelDB { struct DBTraits {}; }

class NiNode;

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    uint32_t m_uiRefCount;

    void DecRefCount() {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if (newRefCount == 0)
            DeleteThis();
    }
};

class NiNode : public NiRefObject {};

template <class T> class NiPointer {
public:
    T* m_pObject;
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        if (m_pObject != apObject) {
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
};

namespace BSResource {
    struct EntryBase;

    template <class T, class A> class Entry {};
    template <class D> class EntryDB;

    template <class D, class DB> struct EntryDBTraits {
        struct CArgs {};
    };

    struct EntryDBBaseUtil {
        static bool ReleaseEntryAction(EntryBase* apEntry);
    };

    template <class T> class EntryQueue {
    public:
        void* pHead;
        void* pTail;
        uint32_t uiCount;
        void Push(T* apEntry);
    };
}

typedef BSResource::Entry<NiPointer<NiNode>, BSResource::EntryDBTraits<BSModelDB::DBTraits, BSResource::EntryDB<BSModelDB::DBTraits> >::CArgs> ModelEntry;

namespace BSResource {
    template <> class EntryDB<BSModelDB::DBTraits> {
    public:
        uint8_t unk000[0x88700];
        EntryQueue<ModelEntry> aQueues[512];
        uint32_t uiQueueIndex;
    };
}

extern "C" BSResource::EntryDB<BSModelDB::DBTraits>* BSTSingletonSDMBase_pinstanceS_BSModelDB;

namespace BSResource {
    template <class T, class DB> class RHandleType {
    public:
        T* pEntry;
        ~RHandleType() {
            T* e = pEntry;
            if (e) {
                DB* pDB = BSTSingletonSDMBase_pinstanceS_BSModelDB;
                if (EntryDBBaseUtil::ReleaseEntryAction((EntryBase*)e)) {
                    // The ring slot before the current one; kept as add/and like the shipped code.
                    const uint64_t& ruiPrev = pDB->uiQueueIndex + 511;
                    pDB->aQueues[ruiPrev & 511].Push(e);
                }
            }
        }
    };
}

class BSMagicShaderParticles {
public:
    ~BSMagicShaderParticles();
    void Remove();

    BSResource::RHandleType<ModelEntry, BSResource::EntryDB<BSModelDB::DBTraits> > spProtoSystem;
    NiPointer<NiNode> spParticlesRoot;
    bool bHasData;
    bool bAttached;
    bool bStopped;
    bool bUseSizeAdjustments;
    void* pFilter;
};

// src: PC_PDB_2019 0x1401cc5b0
BSMagicShaderParticles::~BSMagicShaderParticles() {
    if (bAttached)
        Remove();
    spParticlesRoot = 0;
}
}   // namespace ns_BSMagicShaderParticles_dtor

// @f4 0x1401cd540
namespace ns_NiExtraDataContainer_GetOrCreate_lambda_13df97d2 {
class BSReadWriteLock
{
public:
    void LockForWrite();
    void UnlockWrite();

    uint32_t threadID;      // 00
    volatile int32_t lockCount; // 04
};

void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

struct BSAutoWriteLock
{
    BSReadWriteLock* lock;

    explicit BSAutoWriteLock(BSReadWriteLock* a_lock) : lock(a_lock) { BSReadWriteLock_LockForWrite(lock); }
    ~BSAutoWriteLock()
    {
        if (lock) {
            lock->UnlockWrite();
        }
    }
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

struct Entry;
void* BSXFlags_ctor(void* memory);

struct Map
{
    Entry** entries;  // 00
    uint64_t capacity;          // 08
    uint32_t size;              // 10
    uint32_t flags;             // 14
    BSReadWriteLock lock;       // 18

    Entry* NiExtraDataContainer_GetOrCreate_lambda_13df97d2(const void* key);
};

int NiExtraDataContainer_FindIndex(Map* map, const void* key);
void BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(Map* map, Entry* entry);
void NiExtraDataContainer_CheckLargeSize(Map* map);

Entry* Map::NiExtraDataContainer_GetOrCreate_lambda_13df97d2(const void* key)
{
    BSAutoWriteLock locker(&lock);
    Entry* result;
    int index = NiExtraDataContainer_FindIndex(this, key);
    if (index >= 0) {
        result = entries[(uint32_t)index];
    } else {
        void* memory = GetMemoryManager().Allocate(0x20, 0, false);
        result = memory ? (Entry*)BSXFlags_ctor(memory) : 0;
        if (result) {
            BSTArray_NiPointer_NiExtraData_BSTArrayHeapAllocator_Add_NiExtraData(this, result);
            NiExtraDataContainer_CheckLargeSize(this);
        }
    }
    return result;
}
}   // namespace ns_NiExtraDataContainer_GetOrCreate_lambda_13df97d2

// @f4 0x1401cdd00
namespace ns_NiExtraDataContainer_scalar_deleting_dtor {
class MemoryManager {
protected:
    static void UpdateInitState(char* mem, uint32_t* state);
public:
    void Deallocate(void* ptr, bool aligned);
};

extern "C" char MemoryManager_Instance_cbuffer[];
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

class MemoryManagerHelper : public MemoryManager {
public:
    static __forceinline MemoryManager* Get() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }
};

class BSReadWriteLock {
public:
    void LockForWrite();
    void UnlockWrite();
};

struct BSAutoWriteLock {
    BSReadWriteLock* lk;
    BSAutoWriteLock(BSReadWriteLock* l) : lk(l) { lk->LockForWrite(); }
    ~BSAutoWriteLock() {
        if (lk) lk->UnlockWrite();
    }
};

class NiExtraData;

template <class T>
class NiPointer {
public:
    T* ptr;
};

template <class T, class Alloc = BSTArrayHeapAllocator>
class BSTArray : public Alloc, public BSTArrayBase {
public:
    ~BSTArray();
};

struct ExtraDataHolder {
    BSTArray<NiPointer<NiExtraData>, BSTArrayHeapAllocator> items;
    BSReadWriteLock lock;

    ~ExtraDataHolder() {
        BSAutoWriteLock guard(&lock);
    }
};

ExtraDataHolder* NiExtraDataContainer_scalar_deleting_dtor(ExtraDataHolder* self, uint32_t flags) {
    self->~ExtraDataHolder();
    if (flags & 1) {
        MemoryManagerHelper::Get()->Deallocate(self, false);
    }
    return self;
}
}   // namespace ns_NiExtraDataContainer_scalar_deleting_dtor
