// Functions of shared/pathfinding/obstacle/NavMeshObstacleCoverManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"
#include <new>
#include <string.h>

// @f4 0x140286a20
#pragma push_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_NavMeshObstacleCoverManager_Load {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSFIXEDSTRING_SPECIAL_MEMBERS


class TESFile {
public:
  char fileState[0x2b8];
  unsigned m_actualChunkSize;
};

class BSNavmeshCoverEdge {
public:
  unsigned short usVertexArray[2];
  unsigned uiData;
};
class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead() {}
  virtual bool DoReadNumericID(unsigned &, bool &);
};

class PathingStreamMasterFileRead : public BSPathingStreamRead {
public:
  char *pPointer;
  TESFile *pFile;
  PathingStreamMasterFileRead(char *p, TESFile *file) : pPointer(p), pFile(file) {}
  virtual bool DoReadNumericID(unsigned &, bool &);
};
class BSNavmeshObstacleCoverData : public NiRefObject {
public:
  BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
  unsigned uiFlags;
  BSNavmeshObstacleCoverData();
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
};
template <class T> class NiPointer {
public:
  T *m_pObject;
  NiPointer(T *p) : m_pObject(p) {
    if (m_pObject)
      _InterlockedIncrement(&m_pObject->refCount);
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    T *p = rhs.m_pObject;
    if (p)
      _InterlockedIncrement(&p->refCount);
    m_pObject = p;
  }
  __forceinline NiPointer &operator=(const NiPointer &rhs) {
    T *old = m_pObject;
    T *p = rhs.m_pObject;
    if (old != p) {
      if (p)
        _InterlockedIncrement(&p->refCount);
      m_pObject = p;
      if (old) {
        long count = _InterlockedDecrement(&old->refCount);
        if (!count)
          delete old;
      }
    }
    return *this;
  }
  ~NiPointer() {
    if (m_pObject && !_InterlockedDecrement(&m_pObject->refCount))
      delete m_pObject;
  }
  __forceinline void operator=(T *next) {
    if (m_pObject != next) {
      T *old = m_pObject;
      if (next)
        _InterlockedIncrement(&next->refCount);
      m_pObject = next;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
  }
};

template <class T, class Allocator> class BSTArrayRefCounted : public BSTArray<T, Allocator> {
public:
  long refCount;
  BSTArrayRefCounted() : refCount(0) {}
  ~BSTArrayRefCounted();
};
class BSNavmeshObstacleCoverDataArray
    : public BSTArrayRefCounted<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator> {
public:
  static void *operator new(size_t n) { return MemoryManager::Instance().Allocate(n, 0, false); }
  static void operator delete(void *p) { MemoryManager::Instance().Deallocate(p, false); }
  BSNavmeshObstacleCoverData *back() const {
    return static_cast<NiPointer<BSNavmeshObstacleCoverData> *>(data)[size - 1].m_pObject;
  }
};
// The form check compares only the low byte of the returned form ID.
extern unsigned char TESFile_GetTESForm(TESFile *self);
extern void TESForm_LoadForm(TESForm *self, class TESFile *apFile);
extern void TESForm_SetInitialized(TESForm *self, bool abInit);
extern CHUNK_ID TESFile_GetTESChunk(TESFile *self);
// Add receives the array base at the start of the reference-counted object.
extern unsigned int
BSTArray_Add_BSNavmeshObstacleCoverData(BSTArray<NiPointer<BSNavmeshObstacleCoverData>, BSTArrayHeapAllocator> *self,
              BSNavmeshObstacleCoverData *coverData);
extern bool TESFile_GetChunkData_void_u_int(TESFile *self, void *apData, unsigned int auiMaxSize);
extern void BSNavmeshCoverEdge_Read(BSNavmeshCoverEdge *self, class BSPathingStreamRead &arStream);
extern void BSNavmeshObstacleCoverData_AddCoverEdge(BSNavmeshObstacleCoverData *self, unsigned int auiEdgeIndex,
                          class BSNavmeshCoverEdge const &arCoverEdge);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);

extern bool TESFile_NextChunk(TESFile *self);

typedef NiPointer<BSNavmeshObstacleCoverDataArray> CoverPtr;
struct CoverEntry {
  BSFixedString key;
  CoverPtr value;
  CoverEntry *next;
  CoverEntry(const BSFixedString &k, const CoverPtr &v, CoverEntry *n)
      : key(k), value(v), next(n) {}
};
struct NoOpPreviousValueFunctor {};
struct CoverKernel {
  unsigned flags, capacity, freeCount, freeIndex;
  CoverEntry *sentinel;
  void *allocator;
  CoverEntry *table;
  void insert(const BSFixedString &key, const CoverPtr &value);
};
// The kernel is the first argument of both table operations.
extern CoverEntry *BSTScatterTableKernel_GetNewEntry_NavMeshObstacleCoverManager(CoverKernel *, CoverEntry *);
extern void BSTScatterTableBase_Rehash_NavMeshObstacleCoverManager(CoverKernel *);
// ConstructEntry receives the destination, link and both source references.
// @f4-second-body 0x1402881a0
void BSTScatterTableKernel_ConstructEntry_NavMeshObstacleCoverManager(CoverEntry *dest, CoverEntry *next, const BSFixedString &key,
                   const CoverPtr &value) {
  new (dest) CoverEntry(key, value, next);
}
// SetAt passes the kernel first and the storage pointer second.
// @f4-second-body 0x140287470
bool BSTScatterTableKernel_SetAt_NavMeshObstacleCoverManager(CoverKernel *self, CoverEntry *apTable, unsigned auiHashValue,
                   const BSFixedString &aKey, const CoverPtr &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    CoverEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->next) {
      new (slot) CoverEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      CoverEntry *current = slot;
      do {
        if (current->key.pData == aKey.pData) {
          current->value = aValue;
          result = true;
          break;
        }
        current = current->next;
      } while (current != self->sentinel);
      if (!result) {
        CoverEntry *available = BSTScatterTableKernel_GetNewEntry_NavMeshObstacleCoverManager(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, reinterpret_cast<size_t>(slot->key.pData), 0);
          CoverEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            BSTScatterTableKernel_ConstructEntry_NavMeshObstacleCoverManager(available, slot->next, aKey, aValue);
            slot->next = available;
          } else {
            while (head->next != slot)
              head = head->next;
            memcpy_s(available, sizeof(CoverEntry), slot, sizeof(CoverEntry));
            head->next = available;
            BSTScatterTableKernel_ConstructEntry_NavMeshObstacleCoverManager(slot, self->sentinel, aKey, aValue);
          }
          result = true;
        }
      }
    }
  }
  return result;
}
__forceinline void CoverKernel::insert(const BSFixedString &key, const CoverPtr &value) {
  unsigned crc;
  BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, reinterpret_cast<size_t>(key.pData), 0);
  const unsigned hash = crc;
  NoOpPreviousValueFunctor ignore;
  while (!BSTScatterTableKernel_SetAt_NavMeshObstacleCoverManager(this, table, hash, key, value, ignore))
    BSTScatterTableBase_Rehash_NavMeshObstacleCoverManager(this);
}
struct CoverMap {
  void *header;
  CoverKernel kernel;
};
class NavMeshObstacleCoverManager : public TESForm,
                                    public BSTSingletonImplicit<NavMeshObstacleCoverManager> {
public:
  CoverMap ObstacleCoverMap;
  virtual bool Load(TESFile *);
};
// src: PC_PDB_2019 0x140286a20
bool NavMeshObstacleCoverManager::Load(TESFile *apFile) {
  bool loaded = true;
  if (TESFile_GetTESForm(apFile) != 0x9a) {
    loaded = false;
  } else {
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    NiPointer<BSNavmeshObstacleCoverDataArray> spcoverDataArray =
        new BSNavmeshObstacleCoverDataArray;

    int chunk = TESFile_GetTESChunk(apFile);
    while (chunk) {
      switch (chunk) {
      case 'XDNI':
        BSTArray_Add_BSNavmeshObstacleCoverData(spcoverDataArray.m_pObject, new BSNavmeshObstacleCoverData);
        break;
      case 'VTNI': {
        unsigned uiflags = 0;
        TESFile_GetChunkData_void_u_int(apFile, &uiflags, sizeof(uiflags));
        spcoverDataArray.m_pObject->back()->uiFlags = uiflags;
        break;
      }
      case 'ATAD': {
        MemoryManager::AutoScrapBuffer autoBuffer(apFile->m_actualChunkSize, 8);
        TESFile_GetChunkData_void_u_int(apFile, autoBuffer.pPtr, apFile->m_actualChunkSize);
        PathingStreamMasterFileRead readBuffer(static_cast<char *>(autoBuffer.pPtr), apFile);
        BSNavmeshCoverEdge coverEdge;
        BSNavmeshCoverEdge_Read(&coverEdge, readBuffer);
        BSNavmeshObstacleCoverData_AddCoverEdge(spcoverDataArray.m_pObject->back(), 0, coverEdge);
        break;
      }
      case '1MAN': {
        char pmodel[1000];
        TESFile_GetChunkData_void_u_int(apFile, pmodel, sizeof(pmodel));
        ObstacleCoverMap.kernel.insert(BSFixedString(pmodel), spcoverDataArray);
        spcoverDataArray = new BSNavmeshObstacleCoverDataArray;
        break;
      }
      }
      if (!TESFile_NextChunk(apFile))
        break;
      chunk = TESFile_GetTESChunk(apFile);
    }
  }
  TESForm_SetInitialized(this, false);
  return loaded;
}
}   // namespace ns_NavMeshObstacleCoverManager_Load
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
