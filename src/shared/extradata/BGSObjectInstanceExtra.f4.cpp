// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include "Actor.h"
#include "BSScrapArray.h"
#include "BaseFormComponent.h"
#include "BSSpinLock.h"

// @f4 0x14003bae0
namespace ns_BGSObjectInstanceExtra_Attach3D {
class NiNode;
class NiAVObject {
public:
  virtual ~NiAVObject();
  virtual void DeleteThis();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual NiNode *IsNode();
  long refCount;
  char pad[0xfc];
  uint64_t flags;
  bool GetFlagBit14() const { return ((flags >> 14) & 1) != 0; }
};
class NiNode : public NiAVObject {};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  NiPointer(T *p) : ptr(p) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~NiPointer() {
    T *held = ptr;
    if (held) {
      unsigned newRefCount = _InterlockedDecrement(&held->refCount);
      if (newRefCount == 0)
        held->DeleteThis();
    }
  }
};
namespace BSModelDB {
struct DBTraits {
  struct ArgsType;
};
class HandleListHead;
} // namespace BSModelDB
class TESObjectREFR {
public:
  char pad[0xf0];
  BSModelDB::HandleListHead *handles;
};
class Loaded3DHolder {
public:
  char pad[0x310];
  NiAVObject *p3D;
};
struct QueueData {
  TESObjectREFR *pRef;
  Loaded3DHolder *pHolder;
  const BSModelDB::DBTraits::ArgsType *pArgs;
};
struct ModelLoadData {
  const BSModelDB::DBTraits::ArgsType &args;
  NiPointer<NiAVObject> nodes[100];
  BSModelDB::HandleListHead *handles;
  TESObjectREFR *owner;
  NiPointer<NiNode> parent;
  unsigned count, flags;
  ModelLoadData(const BSModelDB::DBTraits::ArgsType &args,
                BSModelDB::HandleListHead *handles, TESObjectREFR *owner,
                NiNode *parent)
      : args(args), handles(handles), owner(owner), parent(parent), count(0),
        flags(0) {}
};
struct LoadMod {
  QueueData &data;
  unsigned &reqIndex;
  ModelLoadData &loadData;
};
struct AttachMod {
  unsigned &attached;
  ModelLoadData &data;
};
template <class T> struct ModVisitor {
  const T &visitor;
};
class BGSObjectInstanceExtra;
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5bf1ea7d(const BGSObjectInstanceExtra *,
                          const ModVisitor<LoadMod> &);
extern void BGSObjectInstanceExtra_ForEachModIndexData_lambda_69012f56(const BGSObjectInstanceExtra *,
                          const ModVisitor<AttachMod> &);
class BGSObjectInstanceExtra {
public:
  char extraData[24];
  const void *pValues;
  unsigned short usItemIndex;
  unsigned Attach3D(QueueData &arData) const;
};

// src: PC_PDB_2019 0x14003bae0
unsigned BGSObjectInstanceExtra::Attach3D(QueueData &arData) const {
  unsigned uiattached = 0;
  if (arData.pArgs) {
    NiAVObject *p3D = arData.pHolder->p3D;
    if (p3D) {
      ModelLoadData loadData(*arData.pArgs, arData.pRef->handles, arData.pRef,
                             p3D->GetFlagBit14() ? p3D->IsNode() : 0);
      unsigned uireqIndex = 0;
      {
        LoadMod load = {arData, uireqIndex, loadData};
        ModVisitor<LoadMod> loader = {load};
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_5bf1ea7d(this, loader);
      }
      AttachMod attach = {uiattached, loadData};
      ModVisitor<AttachMod> attacher = {attach};
      BGSObjectInstanceExtra_ForEachModIndexData_lambda_69012f56(this, attacher);
    }
  }
  return uiattached;
}
}   // namespace ns_BGSObjectInstanceExtra_Attach3D

// @f4 0x14003bf70
namespace ns_BGSObjectInstanceExtra_AddMod {
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContext() { etMemContextS = previous; }
};
class BGSKeyword {
public:
  enum KeywordType { kAttachPoint = 2 };
  static BGSKeyword *GetTypedKeywordByIndex(KeywordType aeType,
                                            unsigned short aIndex);
};
template <int Type> class BGSTypedKeywordValue {
public:
  unsigned short KeywordIndex;
};
extern TESForm *TESForm_GetFormByNumericID(unsigned aiSearchID);
namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {
public:
  char modData[0xc0 - sizeof(TESForm)];
  BGSTypedKeywordValue<2> pAttachPoint;
  bool HasFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
  BGSKeyword *GetAttachPoint() const {
    return BGSKeyword::GetTypedKeywordByIndex(BGSKeyword::kAttachPoint,
                                              pAttachPoint.KeywordIndex);
  }
};
} // namespace Attachment
struct ObjectIndexData {
  unsigned uiObjectID;
  unsigned char ucIndex, ucRank, bDisabled;
};
} // namespace BGSMod
typedef BGSMod::Attachment::Mod Mod;
typedef BGSMod::ObjectIndexData ObjectIndexData;

class BSDataBufferHeapAllocator;
template <unsigned N, class Allocator> class BSTDataBuffer {
  void _AllocateBuffer(unsigned);
  char *_AllocateBlock(unsigned char, unsigned);

protected:
  void FreeBuffer();

public:
  struct Block {
    unsigned size : 24;
    unsigned id : 8;
    Block() : size(0), id(0xff) {}
  };
  char *pBuffer;
  unsigned uiSize;
  static void *operator new(size_t bytes) {
    return MemoryManager::Instance().Allocate(bytes, 0, false);
  }
  static void operator delete(void *memory) {
    MemoryManager::Instance().Deallocate(memory, false);
  }
  BSTDataBuffer(unsigned bytes) : pBuffer(0), uiSize(0) {
    _AllocateBuffer(bytes);
  }
  // The first record has a fixed size, so its allocation and block setup are
  // inline.
  __forceinline BSTDataBuffer() : pBuffer(0), uiSize(sizeof(ObjectIndexData)) {
    pBuffer = static_cast<char *>(MemoryManager::Instance().Allocate(
        sizeof(ObjectIndexData) + N * sizeof(Block), 0, false));
    Block *end = pBuffer ? reinterpret_cast<Block *>(pBuffer + uiSize) : 0;
    for (unsigned i = 0; i < N; ++i)
      if (end)
        new (end + i) Block;
  }
  ~BSTDataBuffer() { FreeBuffer(); }
  ObjectIndexData *AllocateMods(unsigned bytes) {
    return reinterpret_cast<ObjectIndexData *>(_AllocateBlock(0, bytes));
  }
  template <class T>
  unsigned FindBlock(unsigned char id, const T *&mods) const {
    const Block *header =
        pBuffer ? reinterpret_cast<const Block *>(pBuffer + uiSize) : 0;
    if (header) {
      unsigned offset = 0;
      for (unsigned i = 0; i < N; ++i, ++header) {
        if (header->id == id) {
          mods = reinterpret_cast<const T *>(pBuffer + offset);
          return header->size / sizeof(T);
        }
        if (header->id == 0xff)
          break;
        offset += header->size;
      }
    }
    mods = 0;
    return 0;
  }
};
typedef BSTDataBuffer<1, BSDataBufferHeapAllocator> ModBuffer;
class BGSObjectInstanceExtra : public BSExtraData {
public:
  const ModBuffer *pValues;
  unsigned short usItemIndex;
  void AddMod(const Mod &arNewMod, unsigned char ucAttachIndex,
              unsigned char aucRank, bool abRemoveInvalidMods);
  unsigned GetMods(const ObjectIndexData *&mods) const {
    return pValues->FindBlock(0, mods);
  }
  unsigned RemoveMod(const Mod *apMod, unsigned char aucAttachIndex);
};

// src: PC_PDB_2019 0x14003bf70
void BGSObjectInstanceExtra::AddMod(const Mod &arNewMod,
                                    unsigned char ucAttachIndex,
                                    unsigned char aucRank,
                                    bool abRemoveInvalidMods) {
  MemoryContext context(0x5e);
  BGSKeyword *attachPoint = arNewMod.GetAttachPoint();
  if (pValues && abRemoveInvalidMods) {
    const ObjectIndexData *mods;
    unsigned count = GetMods(mods);
    for (unsigned i = 0; i < count;) {
      if (!pValues)
        break;
      const ObjectIndexData &entry = mods[i];
      TESForm *form = TESForm_GetFormByNumericID(entry.uiObjectID);
      const Mod *mod =
          form && form->cFormType == 0x90 ? static_cast<const Mod *>(form) : 0;
      if (mod && mod->GetAttachPoint() == attachPoint &&
          ucAttachIndex == entry.ucIndex && !mod->HasFlag(7)) {
        RemoveMod(mod, entry.ucIndex);
        if (pValues) {
          i = 0;
          count = GetMods(mods);
        }
      } else {
        ++i;
      }
    }
  }
  if (pValues) {
    const ObjectIndexData *mods;
    unsigned count = GetMods(mods);
    const unsigned newCount = count + 1;
    unsigned bytes = newCount * sizeof(ObjectIndexData);
    ModBuffer *next = new ModBuffer(bytes);
    ObjectIndexData *data = next->AllocateMods(bytes);
    memcpy_s(data, bytes, mods, count * sizeof(ObjectIndexData));
    data[newCount - 1].ucRank = aucRank;
    data[newCount - 1].ucIndex = ucAttachIndex;
    data[newCount - 1].uiObjectID = arNewMod.GetFormID();
    data[newCount - 1].bDisabled = 0;
    delete pValues;
    pValues = next;
  } else {
    ModBuffer *next = new ModBuffer;
    ObjectIndexData *data = next->AllocateMods(sizeof(ObjectIndexData));
    data->ucRank = aucRank;
    data->ucIndex = ucAttachIndex;
    data->uiObjectID = arNewMod.GetFormID();
    data->bDisabled = 0;
    pValues = next;
  }
}
}   // namespace ns_BGSObjectInstanceExtra_AddMod

// @f4 0x14003c3f0
namespace ns_BGSObjectInstanceExtra_RemoveMod {
// src: PC_PDB_2019 0x14003c3f0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BSDataBufferHeapAllocator;

template <int TBufferKind, class TBufferAllocator>
class BSTDataBuffer
{
public:
    static void* operator new(size_t size) { return MemoryManager::Instance().Allocate(size, 0, false); }
    static void operator delete(void* pMemory) { MemoryManager::Instance().Deallocate(pMemory, false); }

    BSTDataBuffer(unsigned int auiSize) : pBuffer(0), uiSize(0) { _AllocateBuffer(auiSize); }
    ~BSTDataBuffer() { FreeBuffer(); }

    char* pBuffer;
    unsigned int uiSize;

private:
    char* _AllocateBlock(unsigned char aucType, unsigned int auiSize);
    void _AllocateBuffer(unsigned int auiSize);
    friend class BGSObjectInstanceExtra;

protected:
    void FreeBuffer();
};

class TESForm;

namespace BGSMod
{
    // src: PDB 1.10.155 (struct ObjectIndexData: its members)
    struct ObjectIndexData
    {
        unsigned int uiObjectID;
        unsigned char ucIndex;
        unsigned char ucRank;
        unsigned char bDisabled;
    };

    namespace Attachment
    {
        class Mod;

    }
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures, in their order and kind)
struct RemoveModVisit
{
    const BGSMod::Attachment::Mod*& apMod;
    unsigned char& aucAttachIndex;
    bool& bfound;
    unsigned int& uimodindex;
    unsigned int& uivalueindex;
};

// The wrapper lambda of ForEachModIndexData, written out as the closure the compiler generates, because the checker binds only placeholders.
struct lambda_8d96bcf017e00c69370ef7d2412a590f
{
    RemoveModVisit& finder;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    unsigned int RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex);

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    unsigned short usItemIndex;
};

// BGSObjectInstanceExtra::ForEachModIndexData over the wrapper lambda (src: PDB 1.10.155): the shared map's name at this address is a placeholder-kind name, so the instance goes under its FUN_ name.
void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(const BGSObjectInstanceExtra* apThis, const lambda_8d96bcf017e00c69370ef7d2412a590f& arFunctor);

// src: PC_PDB_2019 0x14003c3f0
unsigned int BGSObjectInstanceExtra::RemoveMod(const BGSMod::Attachment::Mod* apMod, unsigned char aucAttachIndex)
{
    if (pValues)
    {
        unsigned int uivalueindex = 0;
        unsigned int uimodindex = 0;
        bool bfound = false;
        RemoveModVisit finder = { apMod, aucAttachIndex, bfound, uimodindex, uivalueindex };
        lambda_8d96bcf017e00c69370ef7d2412a590f functor = { finder };
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_8d96bcf0(this, functor);
        if (bfound)
        {
            const BGSMod::ObjectIndexData* pIndexData;
            unsigned int uicount;
            const char* pdata = pValues->pBuffer;
            if (pdata)
            {
                const unsigned int* pheader = reinterpret_cast<const unsigned int*>(pdata + pValues->uiSize);
                if (pheader)
                {
                    unsigned int uioffset = 0;
                    for (unsigned int i = 0; i < 1; ++i, ++pheader)
                    {
                        unsigned char uctype = reinterpret_cast<const unsigned char*>(pheader)[3];
                        if (uctype == 0)
                        {
                            pIndexData = reinterpret_cast<const BGSMod::ObjectIndexData*>(pdata + uioffset);
                            uicount = (*pheader & 0xffffff) / sizeof(BGSMod::ObjectIndexData);
                            goto copyMods;
                        }
                        if (uctype == 0xff)
                            break;
                        uioffset += *pheader & 0xffffff;
                    }
                }
            }
            pIndexData = 0;
            uicount = 0;

        copyMods:
            unsigned int uinewcount = uicount - 1;
            unsigned int uinewsize = uinewcount * sizeof(BGSMod::ObjectIndexData);
            BSTDataBuffer<1, BSDataBufferHeapAllocator>* pnewvalues = 0;
            if (uinewsize)
            {
                pnewvalues = new BSTDataBuffer<1, BSDataBufferHeapAllocator>(uinewsize);
                char* pNewBuffer = pnewvalues->_AllocateBlock(0, uinewsize);
                if (uinewcount)
                {
                    char* pdest = pNewBuffer;
                    if (uimodindex)
                    {
                        memcpy_s(pdest, uinewsize, pIndexData, uimodindex * sizeof(BGSMod::ObjectIndexData));
                        pdest += uimodindex * sizeof(BGSMod::ObjectIndexData);
                    }
                    if (uimodindex < uinewcount)
                        memcpy_s(pdest,
                                 uinewsize - uimodindex * sizeof(BGSMod::ObjectIndexData), &pIndexData[uimodindex + 1],
                                 (uinewcount - uimodindex) * sizeof(BGSMod::ObjectIndexData));
                }
            }

            delete const_cast<BSTDataBuffer<1, BSDataBufferHeapAllocator>*>(pValues);
            pValues = pnewvalues;
            return uinewcount;
        }
        return -1;
    }
    return -1;
}
}   // namespace ns_BGSObjectInstanceExtra_RemoveMod

// @f4 0x14003c640
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BGSObjectInstanceExtra_RemoveInvalidMods {
// BGSObjectInstanceExtra::RemoveInvalidMods
// src: PC_PDB_2019 0x14003c640

#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

class BGSKeyword;

// src: PC_PDB_2019 (layout)
struct BGSTypedKeywordValueArrayBase {
    void* array;
    uint32_t size;
};

// src: PC_PDB_2019 (layout)
class BGSAttachParentArray : public BaseFormComponent {
public:
    BGSTypedKeywordValueArrayBase attachPoints;
};

// src: PC_PDB_2019 (layout)
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray() : BSScrapArrayAllocator(), BSTArrayBase() {}
    ~BSScrapArray() {
        if (QBuffer()) {
            Deallocate();
            size = 0;
        }
    }
};

extern "C" {
    extern uint8_t BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray;
    void BSTScatterTableBase_dtor_BGSKeyword_BGSAttachParentArray(void* tableBase);
    void BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596(const BGSTypedKeywordValueArrayBase* attachPoints, const void* functor);
    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(void* self, const void* functor);
    int BGSObjectInstanceExtra_lambda_77bb5691_operator_call(const void* functor, const void* indexData);
}

// src: PC_PDB_2019 (BSTScatterTableBase<BGSKeyword*, const BGSAttachParentArray*> layout)
struct AttachParentMapBase {
    uint32_t pad00;
    uint32_t size;
    uint32_t freeCount;
    uint32_t freeOffset;
    const void* sentinel;
    ScrapHeap* scrapHeap;
    void* entries;

    AttachParentMapBase()
        : size(0)
        , freeCount(0)
        , freeOffset(0)
        , sentinel(&BSTScatterTableKernel_deadbeef_BGSKeyword_BGSAttachParentArray)
        , scrapHeap(MemoryManager::Instance().GetThreadScrapHeap())
        , entries(0)
    {}

    ~AttachParentMapBase() {
        BSTScatterTableBase_dtor_BGSKeyword_BGSAttachParentArray(this);
    }
};

// src: PC_PDB_2019 (BSTScrapHashMap<BGSKeyword*, const BGSAttachParentArray*> layout)
struct AttachParentMap {
    uint64_t pad00;
    AttachParentMapBase base;
};

// src: PC_PDB_2019 (BGSObjectInstanceExtra::ModIndexData layout)
struct ModIndexData {
    uint32_t objectID;
    uint16_t index;
    uint8_t rank;
    uint8_t disabled;
};

// src: PC_PDB_2019 (BGSMod::Template::Items header entry)
struct ModDataHeader {
    uint32_t size : 24;
    uint32_t type : 8;
};

// src: PC_PDB_2019 (BGSMod::Template::Items data buffer)
struct ModDataBuffer {
    char* buffer;
    uint32_t size;
};

static inline void GetIndexData(const ModDataBuffer* values, const ModIndexData*& outData, uint32_t& outCount) {
    char* buf = values->buffer;
    if (buf) {
        const ModDataHeader* hdr = reinterpret_cast<const ModDataHeader*>(buf + values->size);
        if (hdr) {
            uint32_t offset = 0;
            for (uint32_t i = 0; i < 1; ++i) {
                uint8_t type = static_cast<uint8_t>(hdr->type);
                if (type == 0) {
                    outData = reinterpret_cast<const ModIndexData*>(buf + offset);
                    outCount = hdr->size / sizeof(ModIndexData);
                    return;
                }
                if (type == 0xFF) {
                    break;
                }
                offset += hdr->size;
                ++hdr;
            }
        }
    }
    outData = 0;
    outCount = 0;
}

// src: PC_PDB_2019 (layout)
class BGSObjectInstanceExtra : public BSExtraData {
public:
    ModDataBuffer* values;

    unsigned int RemoveInvalidMods(const BGSAttachParentArray* apBaseParents);
};

struct CollectParentsFunctor {
    BSScrapArray<BGSKeyword*>& keywords;
    const BGSAttachParentArray*& currentParent;
    AttachParentMap& parentMap;
};

struct VisitModFunctor {
    const BGSAttachParentArray** currentParent;
    CollectParentsFunctor* collectFunctor;
};

struct VisitModWrapper {
    VisitModFunctor& inner;
};

struct RemoveInvalidFunctor {
    BSScrapArray<BGSKeyword*>& keywords;
    BGSObjectInstanceExtra* self;
    unsigned int& removedCount;
    bool& removedAny;
    AttachParentMap& parentMap;
};

// Removes invalid object mods whose attach parents are no longer satisfied.
// src: PC_PDB_2019 0x14003c640
unsigned int BGSObjectInstanceExtra::RemoveInvalidMods(const BGSAttachParentArray* apBaseParents)
{
    unsigned int removedCount = 0;
    bool removedAny = true;
    VisitModFunctor visitModFunctor;
    const VisitModWrapper visitModWrapper = { visitModFunctor };

    while (removedAny) {
        removedAny = false;
        BSScrapArray<BGSKeyword*> keywords;
        AttachParentMap parentMap;
        const BGSAttachParentArray* currentParent = 0;

        CollectParentsFunctor collectFunctor = { keywords, currentParent, parentMap };
        if (apBaseParents) {
            currentParent = apBaseParents;
            BGSTypedKeywordValueArray_2_ForEachKeyword_lambda_c646a596(&apBaseParents->attachPoints, &collectFunctor);
            currentParent = 0;
        }

        visitModFunctor.currentParent = &currentParent;
        visitModFunctor.collectFunctor = &collectFunctor;
        BGSObjectInstanceExtra_ForEachModIndexData_lambda_2ce7cdb6(this, &visitModWrapper);

        RemoveInvalidFunctor removeFunctor = { keywords, this, removedCount, removedAny, parentMap };
        if (values) {
            const ModIndexData* items;
            uint32_t count;
            GetIndexData(values, items, count);
            for (uint32_t i = 0; i < count; ++i) {
                if (!BGSObjectInstanceExtra_lambda_77bb5691_operator_call(&removeFunctor, &items[i])) {
                    break;
                }
            }
        }
    }

    return removedCount;
}
}   // namespace ns_BGSObjectInstanceExtra_RemoveInvalidMods
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x14003ca50
namespace ns_BGSObjectInstanceExtra_AttachModToReference {
class TESBoundObject;
class TBO_InstanceData;
class NiPoint3;
class BGSAttachParentArray;
class BaseFormComponent;
class TESObjectREFR;
struct AttachModFunctor;

namespace BGSMod { namespace Attachment { class Mod; } }

enum IO_TASK_PRIORITY {};

class BSReadWriteLock
{
public:
    void LockForRead();
    void UnlockRead();
    void LockForWrite();
    void UnlockWrite();

    volatile int32_t iWriterThread;
    volatile uint32_t uiLockValue;
};

class BSAutoReadLock
{
public:
    BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }

    BSReadWriteLock* pLock;
};

class BSAutoWriteLock
{
public:
    BSAutoWriteLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForWrite(); }
    ~BSAutoWriteLock() { if (pLock) pLock->UnlockWrite(); }

    BSReadWriteLock* pLock;
};

class BSExtraData
{
public:
    BSExtraData(uint8_t aeType) : pNext(0), usFlags(0), eType(aeType) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t eType;
};

class BaseExtraList
{
public:
    BSExtraData* AddExtra(BSExtraData* apNewExtra);
    bool RemoveExtra(uint8_t aeType);
    BSExtraData* GetExtraData(uint8_t aeType) const;

    BSExtraData* pHead;
    BSExtraData** ppTail;
    uint8_t* pFlags;
};

class ExtraDataList
{
public:
    BSExtraData* GetByType(uint8_t aeType)
    {
        BSAutoReadLock lock(&ExtraReadWriteLock);
        return ExtraData.GetExtraData(aeType);
    }
    BSExtraData* AddExtra(BSExtraData* apNewExtra)
    {
        BSAutoWriteLock lock(&ExtraReadWriteLock);
        return ExtraData.AddExtra(apNewExtra);
    }
    bool RemoveExtra(uint8_t aeType)
    {
        BSAutoWriteLock lock(&ExtraReadWriteLock);
        return ExtraData.RemoveExtra(aeType);
    }
    TBO_InstanceData* CreateInstanceData(TESBoundObject* apObject, bool abGenerateName);

    void* pVTable;
    BaseExtraList ExtraData;
    BSReadWriteLock ExtraReadWriteLock;
};

class BGSObjectInstanceExtra : public BSExtraData
{
public:
    BGSObjectInstanceExtra() : BSExtraData(0x35), pValues(0) {}
    virtual ~BGSObjectInstanceExtra();

    void* operator new(size_t aSize) { return MemoryManager::Instance().Allocate(aSize, 0, false); }
    void operator delete(void* apMem) { MemoryManager::Instance().Deallocate(apMem, false); }

    static bool AttachModToReference(TESObjectREFR& arRef, BGSMod::Attachment::Mod& arNewMod, unsigned int uiAttachIndex, unsigned int auiRank);
    void AddMod(const BGSMod::Attachment::Mod& arMod, uint8_t aucAttachIndex, uint8_t aucRank, bool abRemoveInvalid);
    uint32_t RemoveInvalidMods(const BGSAttachParentArray* apParents);
    void BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(AttachModFunctor** apFunctor) const;

    const void* pValues;
    uint16_t usItemIndex;
};

class TESForm
{
public:
    BaseFormComponent* TESForm_GetFormComponent_2(uint32_t auiType) const;
    template <class T> T* GetFormComponent() const { return (T*)TESForm_GetFormComponent_2(0x41505041); }
};

class TESBoundObject : public TESForm {};

class TESObjectREFR
{
public:
    virtual void Vf000(); virtual void Vf008(); virtual void Vf010(); virtual void Vf018();
    virtual void Vf020(); virtual void Vf028(); virtual void Vf030(); virtual void Vf038();
    virtual void Vf040(); virtual void Vf048(); virtual void Vf050(); virtual void Vf058();
    virtual void Vf060(); virtual void Vf068(); virtual void Vf070(); virtual void Vf078();
    virtual void Vf080(); virtual void Vf088(); virtual void Vf090(); virtual void Vf098();
    virtual void Vf0a0(); virtual void Vf0a8(); virtual void Vf0b0(); virtual void Vf0b8();
    virtual void Vf0c0(); virtual void Vf0c8(); virtual void Vf0d0(); virtual void Vf0d8();
    virtual void Vf0e0(); virtual void Vf0e8(); virtual void Vf0f0(); virtual void Vf0f8();
    virtual void Vf100(); virtual void Vf108(); virtual void Vf110(); virtual void Vf118();
    virtual void Vf120(); virtual void Vf128(); virtual void Vf130(); virtual void Vf138();
    virtual void Vf140(); virtual void Vf148(); virtual void Vf150(); virtual void Vf158();
    virtual void Vf160(); virtual void Vf168(); virtual void Vf170(); virtual void Vf178();
    virtual void Vf180(); virtual void Vf188(); virtual void Vf190(); virtual void Vf198();
    virtual void Vf1a0(); virtual void Vf1a8(); virtual void Vf1b0(); virtual void Vf1b8();
    virtual void Vf1c0(); virtual void Vf1c8(); virtual void Vf1d0(); virtual void Vf1d8();
    virtual void Vf1e0(); virtual void Vf1e8(); virtual void Vf1f0(); virtual void Vf1f8();
    virtual void Vf200(); virtual void Vf208(); virtual void Vf210(); virtual void Vf218();
    virtual void Vf220(); virtual void Vf228(); virtual void Vf230(); virtual void Vf238();
    virtual void Vf240(); virtual void Vf248(); virtual void Vf250(); virtual void Vf258();
    virtual void Vf260(); virtual void Vf268(); virtual void Vf270(); virtual void Vf278();
    virtual void Vf280(); virtual void Vf288(); virtual void Vf290(); virtual void Vf298();
    virtual void Vf2a0(); virtual void Vf2a8(); virtual void Vf2b0(); virtual void Vf2b8();
    virtual void Vf2c0(); virtual void Vf2c8(); virtual void Vf2d0(); virtual void Vf2d8();
    virtual void Vf2e0(); virtual void Vf2e8(); virtual void Vf2f0(); virtual void Vf2f8();
    virtual void Vf300(); virtual void Vf308(); virtual void Vf310(); virtual void Vf318();
    virtual void Vf320(); virtual void Vf328(); virtual void Vf330(); virtual void Vf338();
    virtual void Vf340(); virtual void Vf348(); virtual void Vf350(); virtual void Vf358();
    virtual void Vf360(); virtual void Vf368(); virtual void Vf370(); virtual void Vf378();
    virtual void Vf380(); virtual void Vf388(); virtual void Vf390(); virtual void Vf398();
    virtual void Vf3a0(); virtual void Vf3a8(); virtual void Vf3b0();
    virtual void Reset3D(uint32_t auiFlags);
    virtual void Vf3c0(); virtual void Vf3c8(); virtual void Vf3d0(); virtual void Vf3d8();
    virtual void Vf3e0(); virtual void Vf3e8(); virtual void Vf3f0(); virtual void Vf3f8();
    virtual void Vf400(); virtual void Vf408(); virtual void Vf410(); virtual void Vf418();
    virtual void Vf420(); virtual void Vf428(); virtual void Vf430(); virtual void Vf438();
    virtual void Set3D(void* apNode, bool abQueue3DTasks);
    virtual void Vf448(); virtual void Vf450(); virtual void Vf458();
    virtual void* Get3D() const;

    bool GetDisabled() const { return (iFormFlags >> 11) & 1; }

    uint64_t unk08;
    uint32_t iFormFlags;
    uint32_t iFormID;
    uint16_t usInGameFormFlags;
    uint8_t cFormType;
    uint8_t unk1b;
    uint8_t unk1c[0xb8 - 0x1c];
    TESObjectCELL* pParentCell;
    uint8_t unkc0[0x20];
    TESBoundObject* pObjectReference;
    uint8_t unke8[0x8];
    void* pLoadedData;
    void* pInventoryList;
    ExtraDataList* spExtraList;
    uint16_t usRefScale;
    uint8_t eModelState;
    bool bPredestroyed;
};

class ModelLoader
{
public:
    bool ModelLoader_IsReferenceQueued(const TESObjectREFR* apRef);
    bool IsReferenceQueued(const TESObjectREFR* apRef) { return ModelLoader_IsReferenceQueued(apRef); }
    void QueueReference(TESObjectREFR* apRef, IO_TASK_PRIORITY aePriority, bool abForce);
};

class TES
{
public:
    bool IsCellLoaded(TESObjectCELL* apCell, bool abIgnoreBuffered);
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos);
};

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_ModelLoader;
extern TES* tes_2;

struct AttachModFunctor
{
    bool* pbAttached;
    BGSMod::Attachment::Mod* pMod;
};

bool BGSObjectInstanceExtra::AttachModToReference(TESObjectREFR& arRef, BGSMod::Attachment::Mod& arNewMod, unsigned int uiAttachIndex, unsigned int auiRank)
{
    TESBoundObject* pbaseObject = arRef.pObjectReference;
    BGSObjectInstanceExtra* pinstanceExtra = (BGSObjectInstanceExtra*)arRef.spExtraList->GetByType(0x35);
    if (!pinstanceExtra)
    {
        pinstanceExtra = new BGSObjectInstanceExtra;
        arRef.spExtraList->AddExtra(pinstanceExtra);
    }
    {
        BSAutoWriteLock lock(&arRef.spExtraList->ExtraReadWriteLock);
        pinstanceExtra->AddMod(arNewMod, (uint8_t)uiAttachIndex, (uint8_t)auiRank, true);
        pinstanceExtra->RemoveInvalidMods(pbaseObject->GetFormComponent<BGSAttachParentArray>());
    }
    bool battached = false;
    AttachModFunctor functor;
    functor.pbAttached = &battached;
    functor.pMod = &arNewMod;
    AttachModFunctor* pfunctor = &functor;
    pinstanceExtra->BGSObjectInstanceExtra_ForEachModIndexData_lambda_5b40e9bd(&pfunctor);
    arRef.spExtraList->RemoveExtra(0xba);
    arRef.spExtraList->CreateInstanceData(pbaseObject, true);
    Actor* pactor = arRef.cFormType == 0x41 ? (Actor*)&arRef : 0;
    if (pactor)
    {
        arRef.Reset3D(0x37);
    }
    else if (arRef.pLoadedData || BSTSingletonSDMBase_pinstanceS_ModelLoader->IsReferenceQueued(&arRef))
    {
        arRef.Set3D(0, true);
        arRef.iFormFlags |= 0x8000000;
        if (arRef.pParentCell && tes_2->IsCellLoaded(arRef.pParentCell, false) && !arRef.Get3D()
            && !BSTSingletonSDMBase_pinstanceS_ModelLoader->IsReferenceQueued(&arRef) && !arRef.GetDisabled())
        {
            ModelLoader* ploader = BSTSingletonSDMBase_pinstanceS_ModelLoader;
            ploader->QueueReference(&arRef, tes_2->GetCellPriority(arRef.pParentCell, 0), false);
        }
    }
    return battached;
}
}   // namespace ns_BGSObjectInstanceExtra_AttachModToReference

// @f4 0x14003ff50
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_ModDamageData_DataForMod_BSScrapArray_ModDamageData {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x14003ff50 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; untouched ranges are gaps named by their offset)

class BSConnectPoint
{
public:
    class ChildOrigin;
};

namespace BGSMod
{
    namespace Attachment
    {
        class Mod;
    }
}

// src: PDB 1.10.155 (class BSTArrayIterator: the pointer member, the dereference, the increment and the comparison)
template <class T>
class BSTArrayIterator
{
    template <class TElement, class TArrayAllocator>
    friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    bool operator!=(const BSTArrayIterator& arOther) const { return pCurrent != arOther.pCurrent; }
    T& operator*() const { return *pCurrent; }
    BSTArrayIterator& operator++()
    {
        ++pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apItem) : pCurrent(apItem) {}

    T* pCurrent;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: begin, end, operator[] and AddUninitialized)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }
};

// src: PDB 1.10.155 (class BSScrapArray over the kit's scrap allocator)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
};

namespace
{
    // src: PDB 1.10.155 (struct ModDamageData: its constructor, its members and the member template DataForMod)
    struct ModDamageData
    {
        ModDamageData(BGSMod::Attachment::Mod* apMod, const BSConnectPoint::ChildOrigin* apOrigin)
            : pMod(apMod), pOrigin(apOrigin), bIsVisible(false), bWasVisible(false), bExplode(false), bSomethingVisible(false)
        {
        }

        template <class TContainer>
        static ModDamageData& DataForMod(TContainer& arContainer, BGSMod::Attachment::Mod* apMod,
                                         const BSConnectPoint::ChildOrigin* apOrigin);

        BGSMod::Attachment::Mod* pMod;                    // 00
        const BSConnectPoint::ChildOrigin* pOrigin;       // 08
        bool bIsVisible;                                  // 10
        bool bWasVisible;                                 // 11
        bool bExplode;                                    // 12
        bool bSomethingVisible;                           // 13
    };
}

// src: PC_PDB_2019 0x14003ff50
template <>
ModDamageData& ModDamageData::DataForMod<BSScrapArray<ModDamageData>>(BSScrapArray<ModDamageData>& arContainer,
                                                                       BGSMod::Attachment::Mod* apMod,
                                                                       const BSConnectPoint::ChildOrigin* apOrigin)
{
    for (BSTArrayIterator<ModDamageData> iter = arContainer.begin(), iterEnd = arContainer.end(); iter != iterEnd; ++iter)
    {
        if ((*iter).pMod == apMod) return *iter;
    }

    const unsigned int uiIndex = arContainer.AddUninitialized();
    if (uiIndex != 0xffffffff)
    {
        new (&arContainer[uiIndex]) ModDamageData(apMod, apOrigin);
    }
    return arContainer[uiIndex];
}
}   // namespace ns_ModDamageData_DataForMod_BSScrapArray_ModDamageData
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x1400436a0
namespace ns_ExtraDataList_GetExtraData {
struct BSExtraData;
struct BaseExtraList {
    BSExtraData* head;
    BSExtraData* tail;
    uint8_t* presence;
};
struct BSReadWriteLock {
    uint32_t writeThread;
    uint32_t lockState;
};
extern void BSReadWriteLock_LockForRead(BSReadWriteLock* lock);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock);
extern BSExtraData* BaseExtraList_GetExtraData(BaseExtraList* list, uint8_t type);

class ExtraDataList {
public:
    uint32_t referenceCount;
    BaseExtraList list;
    BSReadWriteLock lock;
    BSExtraData* GetByType(uint8_t type);
};

class ExtraDataReadGuard {
public:
    explicit ExtraDataReadGuard(BSReadWriteLock* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ExtraDataReadGuard() { if (lock) BSReadWriteLock_UnlockRead(lock); }
private:
    BSReadWriteLock* lock;
};

// src: reasoned name; obtains the extra-data entry of the requested type under a read lock.
BSExtraData* ExtraDataList::GetByType(uint8_t type)
{
    ExtraDataReadGuard guard(&lock);
    return BaseExtraList_GetExtraData(&list, type);
}
}   // namespace ns_ExtraDataList_GetExtraData

// @f4 0x140043ea0
#pragma push_macro("ENGINE_LOCKS_H")
namespace ns_ExtraDataList_RemoveExtra_uchar {
// engine-locks.h: the engine's scoped locks, written as the inline helpers the game's compiler expanded.
// Our own code, written to the layouts and names in the 2019 PC development build's symbols.
//
// What each part gives under VC2012 x64 /O2:
//   BSAutoLock<BSSpinLock>              lea rbx,[obj+off]; mov rcx,rbx; xor edx,edx; call 1400244d0 ... test rbx,rbx; je;
//                                       then BSSpinLock::Unlock inline (mov e?x,[rbx+4]; lea e?x,[r?x-1]; ... lock dec)
//   BSAutoReadLock / BSAutoWriteLock    call 141b10930 / 141b109b0 ... test reg,reg; je; call 141b10bf0 / 141b10c00
//   BSAutoLock<BSNonReentrantSpinLock>  CAS 0->1, Sleep(0) for up to 0x2710 tries then Sleep(1), mfence ...
//                                       test reg,reg; je; mfence; xchg [reg],zero
//   LockWord / UnlockWord               the bool try-lock spin (lock cmpxchg; sete cl; test cl,cl; je back), mfence ...
//                                       mfence; xor edx,edx; mov eax,1; lock cmpxchg [l],edx
// The `test reg,reg; je` before every unlock is BSAutoLock's destructor testing its pointer. Keep the guard a local
// object; a hand-written Lock()/Unlock() pair loses that test.
//
// Spelling rules found while proving it:
//   - BSSpinLock comes from the shared BSSpinLock.h (standards Q5); its inline Unlock is the release.
//   - Construct the guard from the lock object (reference): there is no null test before the lock call.
//   - When the lock is the first member (offset 0), read the guarded data through an inline accessor, as the game's
//     code did (map.size(), not map.capacity - map.free): read field by field in the same function, the compiler
//     proves the pointer non-null and drops the destructor's test.
//   - A try-lock must keep its result in a named bool (bool got = CAS == 0; return got;) to keep the game's sete.
//   - BSReadWriteLock is a class; the policies are struct templates over the mutex, and BSAutoLock takes the policy
//     as a template template argument, so BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> mangles as the
//     symbols' ?$BSAutoLock@VBSReadWriteLock@@UBSAutoLockReadLockPolicy@@.
#ifndef ENGINE_LOCKS_H
#define ENGINE_LOCKS_H


extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);   // __imp_Sleep 0x142c175b8

// 8 bytes: the writing thread's id, then the reader count with the write flag 0x80000000. All four are calls.
class BSReadWriteLock {
public:
    void LockForRead();     // 0x141b10930
    void LockForWrite();    // 0x141b109b0
    void UnlockRead();      // 0x141b10bf0
    void UnlockWrite();     // 0x141b10c00

    uint32_t writerThread;
    uint32_t lockState;
};

// 4 bytes, one word: 0 free, 1 taken. Both halves are inline in the game; Lock below is byte for byte the
// out-of-line copy at 0x140004c90.
class BSNonReentrantSpinLock {
public:
    void Lock() {
        uint32_t tries = 0;
        while (_InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) != 0) {
            if (tries < 10000) {
                ++tries;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(reinterpret_cast<long*>(&word), 0);
    }

    uint32_t word;
};

// The scoped guard BSAutoLock<T, Policy> and its BSAutoLockDefaultPolicy come from the shared BSSpinLock.h (kit
// 2026-11-23.3; Q5 refuses private copies). Its reference constructor locks without a test, its pointer constructor
// locks only a non-null lock, and its destructor unlocks only a non-null lock: the `test reg,reg; je` before every
// unlock. Construct from the lock object (reference) where the game shows no test before the lock call.
//
// The read and write policies over BSReadWriteLock (BSAutoLock*Policy<M>::Lock in the symbols) are ours.
template <class M>
struct BSAutoLockReadLockPolicy {
    static void Lock(M& m) { m.LockForRead(); }
    static void Unlock(M& m) { m.UnlockRead(); }
};

template <class M>
struct BSAutoLockWriteLockPolicy {
    static void Lock(M& m) { m.LockForWrite(); }
    static void Unlock(M& m) { m.UnlockWrite(); }
};

typedef BSAutoLock<BSSpinLock> BSSpinLockGuard;
typedef BSAutoLock<BSNonReentrantSpinLock> BSNonReentrantSpinLockGuard;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> BSAutoReadLock;
typedef BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> BSAutoWriteLock;

// A plain lock word spun on through a bool try (BSTCommonMessageQueue<T>'s lock at +8). The named bool is what
// keeps the game's `sete cl; test cl,cl`: `return CAS(...) == 0;` folds into a jne and moves the base register.
inline bool TryLockWord(uint32_t& word) {
    bool got = _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 1, 0) == 0;
    return got;
}
inline void LockWord(uint32_t& word) {
    while (!TryLockWord(word)) {
    }
    _mm_mfence();
}
inline void UnlockWord(uint32_t& word) {
    _mm_mfence();
    _InterlockedCompareExchange(reinterpret_cast<long*>(&word), 0, 1);
}

#endif

// ExtraDataList (2019 PC symbols): BSIntrusiveRefCounted at +0, BaseExtraList at +8, BSReadWriteLock at +0x20.
class BaseExtraList {
public:
    bool HasExtra(uint8_t type) const;      // 0x140080710
    bool RemoveExtra(uint8_t type);         // 0x1400804c0

    void* head;
    void* tail;
    uint8_t* presence;
};

class ExtraDataList {
public:
    bool HasExtra(uint8_t acType) const;
    bool RemoveExtra(uint8_t acType);

    uint32_t refCount;
    BaseExtraList ExtraData;
    mutable BSReadWriteLock ExtraRWLock;
};


// src: PC_PDB_2019 0x140043ea0
bool ExtraDataList::RemoveExtra(uint8_t acType)
{
    BSAutoWriteLock lock(ExtraRWLock);
    return ExtraData.RemoveExtra(acType);
}
}   // namespace ns_ExtraDataList_RemoveExtra_uchar
#pragma pop_macro("ENGINE_LOCKS_H")
