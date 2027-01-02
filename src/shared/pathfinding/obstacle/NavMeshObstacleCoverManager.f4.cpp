// Functions of shared/pathfinding/obstacle/NavMeshObstacleCoverManager in the original source (src: PDB 1.10.155).
#define BSFIXEDSTRING_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "NewOverloads.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include "BSTSingletonImplicit.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include "shared/NoOpPreviousValueFunctor.h"
#include "NiPointer.h"
#include "types/BSNavmeshCoverEdge.h"
#include "CHUNK_ID.h"

// @f4 0x1402868e0  shared/pathfinding/obstacle/NavMeshObstacleCoverManager.cpp:25
class BGSLoadFormBuffer;
class BGSSaveFormBuffer;
class BSFixedString;
class BaseFormComponent;
enum CHUNK_ID;
enum ENUM_FORM_ID;
struct FORM;
struct FORM_GROUP;
class TBO_InstanceData;
class TESBoundObject;
class TESFile;
class TESForm;
class TESObjectREFR;
namespace ns_NavMeshObstacleCoverManager_ctor {
class TESForm
{
public:
	TESForm();
	virtual ~TESForm();
	virtual unsigned int GetFormComponentType() const;
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent(TESForm*);
	virtual void CopyComponent(BaseFormComponent*);
	virtual void CopyComponent(BaseFormComponent*, TESForm*);
	virtual void InitializeData();
	virtual void ClearData();
	virtual bool Load(TESFile*);
	virtual bool LoadPartial(TESFile*);
	virtual bool LoadEdit(TESFile*);
	virtual TESForm* CreateDuplicateForm(bool, BSTHashMap<TESForm*,TESForm*,BSTDefaultScatterTable>*);
	virtual bool AddChange(int);
	virtual void RemoveChange(int);
	virtual bool FindInFileFast(TESFile*);
	virtual bool CheckSaveGame(BGSSaveFormBuffer*) const;
	virtual void SaveGame(BGSSaveFormBuffer*);
	virtual void LoadGame(BGSLoadFormBuffer*);
	virtual void InitLoadGame(BGSLoadFormBuffer*);
	virtual void FinishLoadGame(BGSLoadFormBuffer*);
	virtual void Revert(BGSLoadFormBuffer*);
	virtual void InitItemImpl();
	virtual TESFile* GetRevertFile() const;
	virtual TESFile* GetDescriptionOwnerFile() const;
	virtual ENUM_FORM_ID GetSavedFormType() const;
	virtual void GetFormDetailedString(char*, unsigned int) const;
	virtual bool GetKnown() const;
	virtual bool GetRandomAnim() const;
	virtual bool GetPlayable(const TBO_InstanceData*) const;
	virtual bool IsHeadingMarker() const;
	virtual bool IsHeadtrackMarker() const;
	virtual bool GetDangerous() const;
	virtual bool QHasCurrents() const;
	virtual bool GetObstacle() const;
	virtual bool QIsLODLandObject() const;
	virtual bool GetOnLocalMap() const;
	virtual bool GetMustUpdate() const;
	virtual void SetOnLocalMap(bool);
	virtual bool GetIgnoredBySandbox() const;
	virtual void SetDelete(bool);
	virtual void SetAltered(bool);
	virtual void SaveObjectBound();
	virtual void LoadObjectBound(TESFile*);
	virtual void SavePreviewTransform(CHUNK_ID);
	virtual void LoadPreviewTransform(TESFile*);
	virtual bool IsBoundObject() const;
	virtual bool IsObject() const;
	virtual bool IsMagicItem() const;
	virtual bool IsWater() const;
	virtual TESObjectREFR* IsReference();
	virtual const TESObjectREFR* IsReference() const;
	virtual unsigned int GetRefCount() const;
	virtual const char* GetTextForParsedSubTag(const BSFixedString&) const;
	virtual void Copy(TESForm*);
	virtual bool BelongsInGroup(FORM*, bool, bool);
	virtual void CreateGroupData(FORM*, FORM_GROUP*);
	virtual unsigned int GetFormEditorIDLength() const;
	virtual const char* GetFormEditorID() const;
	virtual bool SetFormEditorID(const char*);
	virtual bool IsParentForm();
	virtual bool IsParentFormTree();
	virtual bool IsFormTypeChild(unsigned char);
	virtual bool LoopingActivate(TESObjectREFR*, TESObjectREFR*);
	virtual bool Activate(TESObjectREFR*, TESObjectREFR*, TESBoundObject*, int);
	virtual void SetFormID(unsigned int auiID, bool abUpdateFile);

	unsigned char pad08[0x1a - 8];
	unsigned char cFormType;
	unsigned char pad1b[0x20 - 0x1b];
};



class BSNavmeshObstacleCoverDataArray;

// The shared end-of-chain sentinel for scatter tables (no symbol yet).
extern const void* const BSTScatterTableKernel_deadbeef_BSNavmeshObstacleCoverDataArray;

// Layout of BSTHashMap<BSFixedString, NiPointer<BSNavmeshObstacleCoverDataArray>, BSTDefaultScatterTable>.
class ObstacleCoverMap
{
public:
	ObstacleCoverMap() :
		uiSize(0),
		uiFree(0),
		uiLastFree(0),
		pSentinel(&BSTScatterTableKernel_deadbeef_BSNavmeshObstacleCoverDataArray),
		pTable(0)
	{
	}

	unsigned __int64 pad00;
	unsigned int pad08;
	unsigned int uiSize;
	unsigned int uiFree;
	unsigned int uiLastFree;
	const void* pSentinel;
	unsigned __int64 pad20;
	void* pTable;
};

class NavMeshObstacleCoverManager : public TESForm, public BSTSingletonImplicit<NavMeshObstacleCoverManager>
{
public:
    virtual void ClearData();
    virtual bool Load(TESFile*);
	NavMeshObstacleCoverManager();

	ObstacleCoverMap ObstacleCoverMap;
};

// src: PC_PDB_2019 0x1402868e0
NavMeshObstacleCoverManager::NavMeshObstacleCoverManager()
{
	cFormType = NOCM_ID;
	TESForm::SetFormID(0x26, true);
}
}   // namespace ns_NavMeshObstacleCoverManager_ctor

// @f4 0x140286a20  shared/pathfinding/obstacle/NavMeshObstacleCoverManager.cpp:41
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

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead() {}
  virtual bool DoRead(bool&) = 0;
  virtual bool DoRead(char&) = 0;
  virtual bool DoRead(unsigned char&) = 0;
  virtual bool DoRead(short&) = 0;
  virtual bool DoRead(unsigned short&) = 0;
  virtual bool DoRead(int&) = 0;
  virtual bool DoRead(unsigned int&) = 0;
  virtual bool DoRead(__int64&) = 0;
  virtual bool DoRead(unsigned __int64&) = 0;
  virtual bool DoRead(float&) = 0;
  virtual bool DoReadNumericID(unsigned &, bool &);
};

class PathingStreamMasterFileRead : public BSPathingStreamRead {
public:
  char *pPointer;
  TESFile *pFile;
  PathingStreamMasterFileRead(char *p, TESFile *file) : pPointer(p), pFile(file) {}
  virtual bool DoRead(bool&);
  virtual bool DoRead(char&);
  virtual bool DoRead(unsigned char&);
  virtual bool DoRead(short&);
  virtual bool DoRead(unsigned short&);
  virtual bool DoRead(int&);
  virtual bool DoRead(unsigned int&);
  virtual bool DoRead(__int64&);
  virtual bool DoRead(unsigned __int64&);
  virtual bool DoRead(float&);
  virtual bool DoReadNumericID(unsigned &, bool &);
};
class BSNavmeshObstacleCoverData : public NiRefObject {
public:
  BSTArray<BSNavmeshCoverEdge, BSTArrayHeapAllocator> CoverEdgeArray;
  unsigned uiFlags;
  BSNavmeshObstacleCoverData();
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
extern bool TESFile_GetChunkData_uint(TESFile *self, void *apData, unsigned int auiMaxSize);
extern void BSNavmeshCoverEdge_Read(BSNavmeshCoverEdge *self, class BSPathingStreamRead &arStream);
extern void BSNavmeshObstacleCoverData_AddCoverEdge(BSNavmeshObstacleCoverData *self, unsigned int auiEdgeIndex,
                          class BSNavmeshCoverEdge const &arCoverEdge);
extern void BSCRC32_GenerateCRC_uint64(unsigned int &aiCRC, unsigned __int64 auiData,
                          unsigned int aInitialValue);

extern bool TESFile_NextChunk(TESFile *self);

typedef NiPointer<BSNavmeshObstacleCoverDataArray> CoverPtr;
struct BSTScatterTableEntry {
  BSFixedString Key;
  CoverPtr Value;
  BSTScatterTableEntry *pNext;
  BSTScatterTableEntry(const BSFixedString &k, const CoverPtr &v, BSTScatterTableEntry *n)
      : Key(k), Value(v), pNext(n) {}
};
struct CoverKernel {
  unsigned flags, capacity, freeCount, freeIndex;
  BSTScatterTableEntry *sentinel;
  void *allocator;
  BSTScatterTableEntry *table;
  void insert(const BSFixedString &key, const CoverPtr &value);
};
// The kernel is the first argument of both table operations.
extern BSTScatterTableEntry *BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(CoverKernel *, BSTScatterTableEntry *);
extern void BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray(CoverKernel *);
// ConstructEntry receives the destination, link and both source references.
// @f4-second-body 0x1402881a0
void BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray(BSTScatterTableEntry *dest, BSTScatterTableEntry *next, const BSFixedString &key,
                   const CoverPtr &value) {
  new (dest) BSTScatterTableEntry(key, value, next);
}
// SetAt passes the kernel first and the storage pointer second.
// @f4-second-body 0x140287470
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(CoverKernel *self, BSTScatterTableEntry *apTable, unsigned auiHashValue,
                   const BSFixedString &aKey, const CoverPtr &aValue,
                   NoOpPreviousValueFunctor &arPreviousValueHandler) {
  bool result = false;
  if (apTable) {
    BSTScatterTableEntry *slot = &apTable[(self->capacity - 1) & size_t(auiHashValue)];
    if (!slot->pNext) {
      new (slot) BSTScatterTableEntry(aKey, aValue, self->sentinel);
      --self->freeCount;
      result = true;
    } else {
      BSTScatterTableEntry *current = slot;
      do {
        if (current->Key.pData == aKey.pData) {
          current->Value = aValue;
          result = true;
          break;
        }
        current = current->pNext;
      } while (current != self->sentinel);
      if (!result) {
        BSTScatterTableEntry *available = BSTScatterTableKernel_GetNewEntry_BSNavmeshObstacleCoverDataArray(self, apTable);
        if (available) {
          unsigned hash;
          BSCRC32_GenerateCRC_uint64(hash, reinterpret_cast<size_t>(slot->Key.pData), 0);
          BSTScatterTableEntry *head = &apTable[(self->capacity - 1) & size_t(hash)];
          if (slot == head) {
            BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray(available, slot->pNext, aKey, aValue);
            slot->pNext = available;
          } else {
            while (head->pNext != slot)
              head = head->pNext;
            memcpy_s(available, sizeof(BSTScatterTableEntry), slot, sizeof(BSTScatterTableEntry));
            head->pNext = available;
            BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray(slot, self->sentinel, aKey, aValue);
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
  BSCRC32_GenerateCRC_uint64(crc, reinterpret_cast<size_t>(key.pData), 0);
  const unsigned hash = crc;
  NoOpPreviousValueFunctor ignore;
  while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_NiPointer_NavMeshObstacleCoverManager(this, table, hash, key, value, ignore))
    BSTScatterTableBase_Rehash_BSNavmeshObstacleCoverDataArray(this);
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
  if (TESFile_GetTESForm(apFile) != NOCM_ID) {
    loaded = false;
  } else {
    TESForm_LoadForm(this, apFile);
    TESForm_SetInitialized(this, false);
    NiPointer<BSNavmeshObstacleCoverDataArray> spcoverDataArray =
        new BSNavmeshObstacleCoverDataArray;

    CHUNK_ID chunkid = TESFile_GetTESChunk(apFile);
    while (chunkid) {
      switch (chunkid) {
      case 'XDNI':
        BSTArray_Add_BSNavmeshObstacleCoverData(spcoverDataArray.m_pObject, new BSNavmeshObstacleCoverData);
        break;
      case 'VTNI': {
        unsigned uiflags = 0;
        TESFile_GetChunkData_uint(apFile, &uiflags, sizeof(uiflags));
        spcoverDataArray.m_pObject->back()->uiFlags = uiflags;
        break;
      }
      case 'ATAD': {
        MemoryManager::AutoScrapBuffer autoBuffer(apFile->m_actualChunkSize, 8);
        TESFile_GetChunkData_uint(apFile, autoBuffer.pPtr, apFile->m_actualChunkSize);
        PathingStreamMasterFileRead readBuffer(static_cast<char *>(autoBuffer.pPtr), apFile);
        BSNavmeshCoverEdge coverEdge;
        BSNavmeshCoverEdge_Read(&coverEdge, readBuffer);
        BSNavmeshObstacleCoverData_AddCoverEdge(spcoverDataArray.m_pObject->back(), 0, coverEdge);
        break;
      }
      case '1MAN': {
        char pmodel[1000];
        TESFile_GetChunkData_uint(apFile, pmodel, sizeof(pmodel));
        ObstacleCoverMap.kernel.insert(BSFixedString(pmodel), spcoverDataArray);
        spcoverDataArray = new BSNavmeshObstacleCoverDataArray;
        break;
      }
      }
      if (!TESFile_NextChunk(apFile))
        break;
      chunkid = TESFile_GetTESChunk(apFile);
    }
  }
  TESForm_SetInitialized(this, false);
  return loaded;
}
}   // namespace ns_NavMeshObstacleCoverManager_Load
#pragma pop_macro("BSFIXEDSTRING_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1402881a0  bscore/BSTScatterTable.h:209
namespace ns_BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray {

struct BSNavmeshObstacleCoverDataArray {
    uint8_t unk00[0x18];
    volatile long m_uiRefCount;
};

struct NiPointer_BSNavmeshObstacleCoverDataArray {
    NiPointer_BSNavmeshObstacleCoverDataArray(const NiPointer_BSNavmeshObstacleCoverDataArray& other) : m_pObject(other.m_pObject) {
        BSNavmeshObstacleCoverDataArray* held = other.m_pObject;
        if (held) {
            _InterlockedIncrement(&held->m_uiRefCount);
        }
        m_pObject = held;
    }

    BSNavmeshObstacleCoverDataArray* m_pObject;
};

struct BSTScatterTableEntry {
    BSTScatterTableEntry(const BSFixedString& name, const NiPointer_BSNavmeshObstacleCoverDataArray& target, void* value) : Key(name), Value(target), pNext(value) {}

    BSFixedString Key;
    NiPointer_BSNavmeshObstacleCoverDataArray Value;
    void* pNext;
};

// Constructs a binding in place.
void BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray(BSTScatterTableEntry* apEntry, void* apNext, const BSFixedString& aKey, const NiPointer_BSNavmeshObstacleCoverDataArray& aValue) {
    if (apEntry) {
        new (apEntry) BSTScatterTableEntry(aKey, aValue, apNext);
    }
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSNavmeshObstacleCoverDataArray
