// Functions of shared/extradata/BGSObjectInstanceExtra in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSExtraData.h"
#include "MemoryManager.h"
#include "TESForm.h"
#include <string.h>
#include "Actor.h"
#include "Setting.h"
#include <emmintrin.h>
#include "BSSpinLock.h"

// @f4 0x14003b5c0
namespace ns_BGSObjectInstanceExtra_ctor_BGSMod_Template_Item_TESForm_INSTANCE_FILTER {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

class ScrapHeap;
class TESForm;
class BGSKeyword;
class BSDataBufferHeapAllocator;
struct BSTObjectArenaScrapAlloc;

// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout), f4decomp_symbols.json (Deallocate)
class BSScrapArrayAllocator {
public:
    void Deallocate();

    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::BSTArrayBase, BSTArrayBase::InitialReserve and BSTArrayBase::~BSTArrayBase.  src: f4decomp_symbols.json
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, Unknown_Functor& functor, uint32_t count, uint32_t itemSize);
void BSTArrayBase_dtor(BSTArrayBase* base) throw();

// A BSTArray on the scrap allocator.  src: PC_PDB_2019 BSScrapArray
template <class T>
class BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    BSScrapArray()
    {
        pScrapHeap = nullptr;
        pBuffer = nullptr;
        uiAllocSize = 0;
        BSTArrayBase_ctor(this);
    }
    ~BSScrapArray()
    {
        if (pBuffer) {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

// A BSTTuple<BGSKeyword*, unsigned int>.  src: PC_PDB_2019 (element type)
struct Unknown_KeywordChance {
    BGSKeyword* first;
    uint32_t second;
};

// The level and keyword chances an instance is made for.  src: PC_PDB_2019 INSTANCE_FILTER, f4decomp_symbols.json
struct INSTANCE_FILTER {
    INSTANCE_FILTER() : uiLevelOverride(0), cTierStartLevel(0), cAltLevelsPerTier(0), bEpic(false) {}

    const INSTANCE_FILTER& operator=(const INSTANCE_FILTER& arOther);

    uint32_t uiLevelOverride;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bEpic;
    BSScrapArray<Unknown_KeywordChance> KeywordChanceA;
};

// A data buffer.  src: PC_PDB_2019 BSTDataBuffer
template <int N, class Allocator>
class BSTDataBuffer {
public:
    void* pBuffer;
    uint32_t uiSize;
};

// An arena of objects.  src: PC_PDB_2019 BSTObjectArena
template <class T, class Allocator, unsigned int N>
class BSTObjectArena;

// The base of every extra data entry.  src: PC_PDB_2019 BSExtraData (layout)
class BSExtraData {
public:
    explicit BSExtraData(uint8_t acEtype) : pNext(nullptr), usFlags(0), cEtype(acEtype) {}
    virtual ~BSExtraData();

    BSExtraData* pNext;
    uint16_t usFlags;
    uint8_t cEtype;
};

// A form's name.  src: PC_PDB_2019 TESFullName
class TESFullName {
public:
    virtual ~TESFullName();

    void* sFullName;
};

namespace BGSMod {

namespace Attachment {

struct Instance;

}  // namespace Attachment

// A set of object modifications.  src: PC_PDB_2019 BGSMod::Container, f4decomp_symbols.json (MakeInstance)
class Container : public BSTDataBuffer<2, BSDataBufferHeapAllocator> {
public:
    static BSTDataBuffer<1, BSDataBufferHeapAllocator>* MakeInstance(const BSScrapArray<const Container*>& arContainers, BSTObjectArena<Attachment::Instance, BSTObjectArenaScrapAlloc, 32>* apArena, TESForm* apParentForm, const INSTANCE_FILTER& arFilter);
};

namespace Template {

class Items;

// One template of an object.  src: PC_PDB_2019 BGSMod::Template::Item
class Item : public TESFullName, public Container {
public:
    Items* pParentTemplate;
    BGSKeyword** pNameKeywordA;
    uint16_t usParent;
    uint8_t cLevelMin;
    uint8_t cLevelMax;
    uint8_t cKeywords;
    uint8_t cTierStartLevel;
    uint8_t cAltLevelsPerTier;
    bool bDefault : 1;
    bool bFullNameEditorOnly : 1;
};

// A BSTArray<Item*> on the heap allocator.
class Unknown_ItemArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// The templates of an object.  src: PC_PDB_2019 BGSMod::Template::Items
class Items {
public:
    virtual ~Items();

    Unknown_ItemArray ItemA;
};

}  // namespace Template

}  // namespace BGSMod

// Returns the parent of a template item.  src: f4decomp_symbols.json
void* LookupElement(void* apElement);

// The object modifications of an object instance.  src: PC_PDB_2019 BGSObjectInstanceExtra
class BGSObjectInstanceExtra : public BSExtraData {
public:
    BGSObjectInstanceExtra(const BGSMod::Template::Item* apItem, TESForm* apParentForm, const INSTANCE_FILTER* apFilter);
    virtual ~BGSObjectInstanceExtra();

    const BSTDataBuffer<1, BSDataBufferHeapAllocator>* pValues;
    uint16_t usItemIndex;
};

// Builds the instance data of a template item and its parents.  src: PC_PDB_2019 0x14003b5c0
BGSObjectInstanceExtra::BGSObjectInstanceExtra(const BGSMod::Template::Item* apItem, TESForm* apParentForm, const INSTANCE_FILTER* apFilter)
    : BSExtraData(0x35), pValues(nullptr), usItemIndex(0xffff)
{
    if (apItem) {
        INSTANCE_FILTER filter;
        if (apFilter) {
            filter = *apFilter;
        }
        uint16_t usIndex = 0xffff;
        BGSMod::Template::Items* pItems = apItem->pParentTemplate;
        if (pItems) {
            for (uint16_t i = 0; i < pItems->ItemA.size; ++i) {
                if (static_cast<BGSMod::Template::Item**>(pItems->ItemA.data)[i] == apItem) {
                    usIndex = i;
                    break;
                }
            }
        }
        usItemIndex = usIndex;
        BSScrapArray<const BGSMod::Container*> itemA;
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &itemA;
        BSTArrayBase_InitialReserve(&itemA, functor, 16, sizeof(const BGSMod::Container*));
        do {
            if (filter.uiLevelOverride == 0 && (apItem->cLevelMin || apItem->cLevelMax)) {
                filter.uiLevelOverride = apItem->cLevelMin + (apItem->cLevelMax + apItem->cLevelMin) / 2;
            }
            if (!filter.cTierStartLevel) {
                filter.cTierStartLevel = apItem->cTierStartLevel;
            }
            if (!filter.cAltLevelsPerTier) {
                filter.cAltLevelsPerTier = apItem->cAltLevelsPerTier;
            }
            functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
            functor.allocator = &itemA;
            uint32_t index = itemA.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), itemA.uiAllocSize, sizeof(const BGSMod::Container*));
            functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
            if (index != 0xffffffff) {
                const BGSMod::Container** slot = static_cast<const BGSMod::Container**>(itemA.pBuffer) + index;
                if (slot) {
                    *slot = apItem;
                }
            }
            apItem = static_cast<const BGSMod::Template::Item*>(LookupElement(const_cast<BGSMod::Template::Item*>(apItem)));
        } while (apItem);
        pValues = BGSMod::Container::MakeInstance(itemA, nullptr, apParentForm, filter);
    }
}
}   // namespace ns_BGSObjectInstanceExtra_ctor_BGSMod_Template_Item_TESForm_INSTANCE_FILTER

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
extern __declspec(thread) unsigned etMemContextS_2;
struct MemoryContext {
  unsigned previous;
  MemoryContext(unsigned value) : previous(etMemContextS_2) {
    etMemContextS_2 = value;
  }
  ~MemoryContext() { etMemContextS_2 = previous; }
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
    BaseFormComponent* TESForm_GetFormComponent_TESForm_2(uint32_t auiType) const;
    template <class T> T* GetFormComponent() const { return (T*)TESForm_GetFormComponent_TESForm_2(0x41505041); }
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

extern ModelLoader* BSTSingletonSDMBase_pinstanceS_14;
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
    else if (arRef.pLoadedData || BSTSingletonSDMBase_pinstanceS_14->IsReferenceQueued(&arRef))
    {
        arRef.Set3D(0, true);
        arRef.iFormFlags |= 0x8000000;
        if (arRef.pParentCell && tes_2->IsCellLoaded(arRef.pParentCell, false) && !arRef.Get3D()
            && !BSTSingletonSDMBase_pinstanceS_14->IsReferenceQueued(&arRef) && !arRef.GetDisabled())
        {
            ModelLoader* ploader = BSTSingletonSDMBase_pinstanceS_14;
            ploader->QueueReference(&arRef, tes_2->GetCellPriority(arRef.pParentCell, 0), false);
        }
    }
    return battached;
}
}   // namespace ns_BGSObjectInstanceExtra_AttachModToReference

// @f4 0x14003ce90
namespace ns_BGSObjectInstanceExtra_RemoveModsOnLimb {
class ActorValueInfo;
class BGSBodyPartData;
class NiNode;

namespace BGSMod
{
namespace Attachment
{
class Mod;
}
}

namespace BGSBodyPartDefs
{
enum LIMB_ENUM
{
    LIMB_NONE = -1
};
}

class BSFixedString
{
public:
    const char* data;
};

class NiAVObject
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual NiAVObject* GetObjectByName(const BSFixedString& name);
};

class NiNode : public NiAVObject
{
};

class NiTransform
{
public:
    NiTransform() : scale(1.0f) {}

    float rotate[12];
    float translate[3];
    float scale;
};

class BGSBodyPart
{
public:
    char pad00[0x48];
    BSFixedString partNode;
    char pad50[0x115 - 0x50];
    uint8_t limb;
};

class BGSBodyPartData
{
public:
    BGSBodyPart* GetBodyPart(const ActorValueInfo* actorValue) const;
};

class AIProcess
{
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM limb) const;
};

class Actor
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual NiAVObject* Get3D(bool firstPerson);

    BGSBodyPartData* GetBodyPartData() const;
    void SetupDismembermentGoreTransform(const BGSBodyPart& bodyPart, const NiAVObject& node, float offset, NiTransform& transform);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM limb, NiAVObject* node, const NiTransform& transform);

    char pad008[0x300 - 0x8];
    AIProcess* currentProcess;
};

class BSScrapArrayAllocator
{
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}
    void Deallocate();

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

void BSTArrayBase_ctor(BSTArrayBase* array);
void BSTArrayBase_dtor(BSTArrayBase* array);
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, const BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray(uint32_t initialCapacity)
    {
        BSTArrayBase_ctor(&static_cast<BSTArrayBase&>(*this));
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        BSTArrayBase_InitialReserve(&static_cast<BSTArrayBase&>(*this), functor, initialCapacity, sizeof(T));
    }

    ~BSTArray()
    {
        if (this->data) {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(&static_cast<BSTArrayBase&>(*this));
    }

    bool empty() const { return size == 0; }

    T* begin()
    {
        T* first = static_cast<T*>(this->data);
        if (!size) {
            first = 0;
        }
        return first;
    }
    T* end() { return !size ? 0 : static_cast<T*>(this->data) + size; }

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& target) const;
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray(uint32_t initialCapacity) : BSTArray<T, BSScrapArrayAllocator>(initialCapacity) {}
};

typedef BSScrapArray<const BGSMod::Attachment::Mod*> ModArray;

struct GatherLimbModsFunctor
{
    BGSBodyPart*& bodyPart;
    ModArray& mods;
};

struct HideModGeometryFunctor
{
    const BGSMod::Attachment::Mod*& mod;
};

bool NiNode_ForEachChild_lambda_26eedc1a(NiAVObject* root, GatherLimbModsFunctor& functor);
bool BSFadeNode_ForEachGeometry_lambda_6afe6ea4(NiAVObject* root, HideModGeometryFunctor& functor);

extern Actor* TESObjectREFR_pPlayerRefr;

class BGSObjectInstanceExtra
{
public:
    uint32_t RemoveMod(const BGSMod::Attachment::Mod* mod, uint8_t index);
    bool RemoveModsOnLimb(Actor& actor, const ActorValueInfo& limb, uint32_t& lastIndex, BSScrapArray<const BGSMod::Attachment::Mod*>* removedMods);
};

// src: PC_PDB_2019 0x14003ce90
bool BGSObjectInstanceExtra::RemoveModsOnLimb(Actor& actor, const ActorValueInfo& limb, uint32_t& lastIndex, BSScrapArray<const BGSMod::Attachment::Mod*>* removedMods)
{
    BGSBodyPartData* bodyPartData = actor.GetBodyPartData();
    if (bodyPartData) {
        BGSBodyPart* bodyPart = bodyPartData->GetBodyPart(&limb);
        if (bodyPart) {
            lastIndex = 0xFFFFFFFF;
            ModArray mods(32);
            NiAVObject* root = actor.Get3D(false);
            if (root && bodyPart) {
                GatherLimbModsFunctor gather = { bodyPart, mods };
                NiNode_ForEachChild_lambda_26eedc1a(root, gather);
            }
            if (!mods.empty()) {
                for (const BGSMod::Attachment::Mod* mod : mods) {
                    lastIndex = RemoveMod(mod, 0xFF);
                }
                if (&actor == TESObjectREFR_pPlayerRefr) {
                    root = actor.Get3D(true);
                    if (root) {
                        for (const BGSMod::Attachment::Mod* mod : mods) {
                            if (mod) {
                                HideModGeometryFunctor hide = { mod };
                                BSFadeNode_ForEachGeometry_lambda_6afe6ea4(root, hide);
                            }
                        }
                    }
                }
                NiAVObject* node = 0;
                if (root) {
                    node = root->GetObjectByName(bodyPart->partNode);
                }
                if (!node && actor.currentProcess) {
                    node = actor.currentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(bodyPart->limb));
                }
                if (node) {
                    NiTransform transform;
                    actor.SetupDismembermentGoreTransform(*bodyPart, *node, 0.0f, transform);
                    actor.ExplodeLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(bodyPart->limb), node, transform);
                }
                if (removedMods) {
                    mods.CopyTo(*removedMods);
                }
            }
            return mods.size > 0;
        }
    }
    return false;
}
}   // namespace ns_BGSObjectInstanceExtra_RemoveModsOnLimb

// @f4 0x14003d120
namespace ns_BGSObjectInstanceExtra_UpdateLimbSubsegmentDamage {
class Actor;
class ActorValueInfo;
class AIProcess;
class BGSArtObject;
class BGSExplosion;
class BGSKeyword;
class NiAVObject;
class NiNode;
class TESObjectCELL;
class TESObjectREFR;
class TESRace;
class ScrapHeap;

namespace BGSBodyPartDefs {
enum LIMB_ENUM : int;
}

class TESForm {
public:
    uint8_t formHeader[0x14];
    uint32_t formID;
    uint16_t formFlags;
    uint8_t formType;
};

class BGSKeyword : public TESForm {};

class BSFixedString {
public:
    const char* text;
};

struct NiPoint3 {
    NiPoint3() {}
    explicit NiPoint3(__m128 v) : x(v.m128_f32[0]), y(v.m128_f32[1]), z(v.m128_f32[2]) {}

    float x, y, z;
};

struct NiMatrix3 {
    NiMatrix3() {}
    NiMatrix3(__m128 x, __m128 y, __m128 z) {
        entries[0][0] = x.m128_f32[0];
        entries[0][1] = x.m128_f32[1];
        entries[0][2] = x.m128_f32[2];
        entries[0][3] = x.m128_f32[3];
        entries[1][0] = y.m128_f32[0];
        entries[1][1] = y.m128_f32[1];
        entries[1][2] = y.m128_f32[2];
        entries[1][3] = y.m128_f32[3];
        entries[2][0] = z.m128_f32[0];
        entries[2][1] = z.m128_f32[1];
        entries[2][2] = z.m128_f32[2];
        entries[2][3] = z.m128_f32[3];
    }

    float entries[3][4];
};

class NiTransform {
public:
    NiMatrix3 rotate;
    NiPoint3 translate;
    float scale;

    NiTransform() : scale(1.0f) {}
};

struct __declspec(align(16)) NiWorldTransform {
    __m128 rotation[3];
    __m128 translation;
};

struct SegmentNodeData {
    uint8_t localData[0x70];
    NiWorldTransform world;
};

struct NiAVObjectVTable {
    void* inherited[0x170 / sizeof(void*)];
    NiAVObject* (*GetObjectByName)(NiAVObject*, const BSFixedString&);
};

class NiAVObject {
public:
    NiAVObjectVTable* vtable;

    NiAVObject* GetObjectByName(const BSFixedString& name) { return vtable->GetObjectByName(this, name); }
};

class NiNode : public NiAVObject {};

class NiExtraData {
public:
    uint8_t extraData[0x20];
    SegmentNodeData* transforms;
};

class BGSBodyPart {
public:
    uint8_t partData[0x48];
    BSFixedString nodeName;
    uint8_t fxData[0xb8];
    BGSArtObject* crippleArt;
    uint8_t goreData[5];
    uint8_t limb;
};

class BGSBodyPartData {
public:
    BGSBodyPart* GetBodyPart(const ActorValueInfo*) const;
};

class AIProcess {
public:
    NiNode* GetDamageNode(BGSBodyPartDefs::LIMB_ENUM) const;
};

class TESRace {
public:
    BGSExplosion* GetSubsegmentExplosion() const;
};

struct KeywordForm;
struct KeywordFormVTable {
    void* inherited;
    bool (*HasKeyword)(const KeywordForm*, const BGSKeyword*, const void*);
};

struct KeywordForm {
    KeywordFormVTable* vtable;
    bool HasKeyword(const BGSKeyword* keyword) const { return vtable->HasKeyword(this, keyword, nullptr); }
};

struct ReferenceVTable {
    void* inherited[0x458 / sizeof(void*)];
    NiAVObject* (*Get3D)(const TESObjectREFR*, bool);
    void* between[5];
    TESRace* (*GetRace)(const TESObjectREFR*);
};

class TESObjectREFR {
public:
    ReferenceVTable* vtable;
    uint8_t formData[0x48];
    KeywordForm keywords;
    uint8_t referenceData[0x60];
    TESObjectCELL* parentCell;

    NiAVObject* Get3D(bool firstPerson) const { return vtable->Get3D(this, firstPerson); }
    TESRace* GetRace() const { return vtable->GetRace(this); }
};

class Actor : public TESObjectREFR {
public:
    BGSBodyPartData* GetBodyPartData() const;
    void SetupDismembermentGoreTransform(const BGSBodyPart&, const NiAVObject&, float, NiTransform&);
    void ExplodeLimb(BGSBodyPartDefs::LIMB_ENUM, NiAVObject*, const NiTransform&);

    uint8_t actorState[0x210];
    uint32_t actorFlags;
    bool ExcludesLimbDamage() const { return (static_cast<uint8_t>(actorFlags >> 26) & 1) != 0; }
    uint8_t processState[0x2c];
    AIProcess* currentProcess;
};

class ProcessLists {
public:
    void FinishModelEffect(TESObjectREFR*, BGSArtObject*);
};

struct __declspec(align(16)) SpawnExplosionData {
    SpawnExplosionData(BGSExplosion* explosion,
        __m128 translation, __m128 rowX, __m128 rowY, __m128 rowZ)
        : explosion(explosion), target(nullptr), weapon(nullptr),
          handles(_mm_setzero_si128()), position(translation), rotation(rowX, rowY, rowZ) {}

    BGSExplosion* explosion;
    TESObjectCELL* cell;
    TESObjectREFR* source;
    TESObjectREFR* target;
    TESObjectREFR* owner;
    void* weapon;
    __m128i handles;
    NiPoint3 position;
    __declspec(align(16)) NiMatrix3 rotation;
    float scale;
};

class Explosion {
public:
    static Explosion* SpawnExplosion(SpawnExplosionData&);
};

namespace BSRandom {
float Float0To1();
}

namespace BGSMod {
namespace Attachment {
class Mod : public TESForm {};
}
}

struct LimbSubsegmentDamage {
    const BGSMod::Attachment::Mod* mod;
    const NiExtraData* segmentData;
    bool enabled;
    bool wasEnabled;
    bool lostSegment;
    bool matchedData;
};

class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(nullptr), data(nullptr), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

extern "C" void BSTArrayBase_ctor(BSTArrayBase*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);

template <class T>
class BSScrapArray {
public:
    BSScrapArray() : allocator() { BSTArrayBase_ctor(&base); }
    ~BSScrapArray() {
        if (allocator.data) {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    T* data() const { return static_cast<T*>(allocator.data); }
    uint32_t size() const { return base.size; }

private:
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct ModIndexData {
    uint32_t formID;
    uint8_t attachIndex;
    uint8_t rank;
    bool damaged;
    uint8_t flags;
};

struct ObjectInstanceData {
    struct Section {
        union {
            uint32_t sizeAndType;
            struct {
                uint8_t size[3];
                uint8_t type;
            };
        };
    };

    uint8_t* data;
    uint32_t size;

    uint32_t GetModData(ModIndexData*& mods) const {
        if (data) {
            const Section* sections = reinterpret_cast<const Section*>(data + size);
            if (sections) {
                uint32_t offset = 0;
                for (uint32_t i = 0; i < 1; ++i) {
                    const Section& section = sections[i];
                    if (section.type == 0) {
                        mods = reinterpret_cast<ModIndexData*>(data + offset);
                        return (section.sizeAndType >> 3) & 0x1fffff;
                    }
                    if (section.type == 0xff)
                        break;
                    offset += section.sizeAndType & 0xffffff;
                }
            }
        }
        mods = nullptr;
        return 0;
    }
};

struct SetModDamage {
    const uint32_t& formID;
    const bool& damaged;
};

class BGSObjectInstanceExtra {
public:
    bool UpdateLimbSubsegmentDamage(Actor&, const ActorValueInfo&, float, float);

private:
    uint8_t extraData[0x18];
    ObjectInstanceData* instanceData;
};

extern "C" void DoUpdate_BSScrapArray_ModDamageData_BSFadeNode_BGSBodyPart_float(BSScrapArray<LimbSubsegmentDamage>&, const NiAVObject&, const BGSBodyPart&, float);
extern "C" void BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89(BGSObjectInstanceExtra*, const SetModDamage&);
extern "C" TESForm* ActorPreventSubsegmentDamage_DO_pForm;
extern "C" TESForm* ActorAllowSubsegmentDamage_DO_pForm;
extern "C" BGSExplosion* SubsegmentDefaultExplosion_pForm;
extern "C" ProcessLists* BSTSingletonSDMBase_pinstanceS_15;
extern SettingT<GameSettingCollection> iPartialCrippleAV;

inline BGSKeyword* AsKeyword(TESForm* form) {
    return form && form->formType == 4 ? static_cast<BGSKeyword*>(form) : nullptr;
}

// src: PC_PDB_2019 0x14003d120
bool BGSObjectInstanceExtra::UpdateLimbSubsegmentDamage(Actor& actor, const ActorValueInfo& actorValue, float previousValue, float value) {
    bool changed = false;
    const BGSKeyword* exclusionKeyword = AsKeyword(ActorPreventSubsegmentDamage_DO_pForm);
    const BGSKeyword* inclusionKeyword = AsKeyword(ActorAllowSubsegmentDamage_DO_pForm);
    if (actor.keywords.HasKeyword(inclusionKeyword) ||
        (!actor.ExcludesLimbDamage() && !actor.keywords.HasKeyword(exclusionKeyword))) {
        NiAVObject* const model = actor.Get3D(false);
        if (model) {
            BSScrapArray<LimbSubsegmentDamage> updates;
            BGSBodyPartData* bodyParts = actor.GetBodyPartData();
            if (bodyParts) {
                BGSBodyPart* part = bodyParts->GetBodyPart(&actorValue);
                if (part) {
                    DoUpdate_BSScrapArray_ModDamageData_BSFadeNode_BGSBodyPart_float(updates, *model, *part, value);
                    if (previousValue > value) {
                        const float threshold = static_cast<float>(iPartialCrippleAV.uValue.u);
                        if (previousValue > threshold && !(value > threshold)) {
                            NiAVObject* limbNode = model->GetObjectByName(part->nodeName);
                            if (!limbNode && actor.currentProcess) {
                                limbNode = actor.currentProcess->GetDamageNode(static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->limb));
                            }
                            if (limbNode) {
                                NiTransform transform;
                                actor.SetupDismembermentGoreTransform(*part, *limbNode, 0.0f, transform);
                                actor.ExplodeLimb(static_cast<BGSBodyPartDefs::LIMB_ENUM>(part->limb), limbNode, transform);
                            }
                        }
                    } else {
                        const float threshold = static_cast<float>(iPartialCrippleAV.uValue.u);
                        if (!(previousValue > threshold) && value > threshold && part->crippleArt) {
                            BSTSingletonSDMBase_pinstanceS_15->FinishModelEffect(&actor, part->crippleArt);
                        }
                    }

                    LimbSubsegmentDamage* const data = updates.data();
                    const uint32_t count = updates.size();
                    const NiExtraData* explosionSegment = nullptr;
                    const LimbSubsegmentDamage* begin = !count ? nullptr : data;
                    const LimbSubsegmentDamage* end = !count ? nullptr : data + count;
                    if (begin != end) {
                        bool damaged;
                        uint32_t formID;
                        const SetModDamage setDamage = {formID, damaged};
                        for (const LimbSubsegmentDamage* entry = begin; entry != end; ++entry) {
                            const LimbSubsegmentDamage& update = *entry;
                            if (update.lostSegment) {
                                if (!explosionSegment)
                                    explosionSegment = update.segmentData;
                                else if (!(BSRandom::Float0To1() >= 0.5f))
                                    explosionSegment = update.segmentData;
                            }
                            const BGSMod::Attachment::Mod* mod = update.mod;
                            damaged = false;
                            formID = mod->formID;
                            const bool wasEnabled = update.wasEnabled;
                            if (wasEnabled && !update.enabled) {
                                damaged = true;
                                changed = true;
                                if (instanceData) {
                                    ModIndexData* mod;
                                    const uint32_t modCount = instanceData->GetModData(mod);
                                    for (uint32_t i = 0; i < modCount; ++i, ++mod) {
                                        if (mod->formID == formID) {
                                            mod->damaged = damaged;
                                            break;
                                        }
                                    }
                                }
                            } else if (!update.wasEnabled && update.enabled) {
                                changed = true;
                                BGSObjectInstanceExtra_ForEachModIndexData_lambda_8f9dde89(this, setDamage);
                            }
                        }
                    }

                    if (explosionSegment && actor.parentCell) {
                        const NiWorldTransform& world = explosionSegment->transforms->world;
                        const __m128 rowX = world.rotation[0];
                        const __m128 rowY = world.rotation[1];
                        const __m128 rowZ = world.rotation[2];
                        const __m128 position = world.translation;
                        BGSExplosion* explosion = actor.GetRace()->GetSubsegmentExplosion();
                        TESObjectCELL* const cell = actor.parentCell;
                        SpawnExplosionData spawn(explosion ? explosion : SubsegmentDefaultExplosion_pForm, position, rowX, rowY, rowZ);
                        spawn.scale = 1.0f;
                        spawn.cell = cell;
                        spawn.owner = &actor;
                        spawn.source = &actor;
                        Explosion::SpawnExplosion(spawn);
                    }
                }
            }
        }
    }
    return changed;
}
}   // namespace ns_BGSObjectInstanceExtra_UpdateLimbSubsegmentDamage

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
namespace ns_ExtraDataList_RemoveExtra_u_char {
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
}   // namespace ns_ExtraDataList_RemoveExtra_u_char
#pragma pop_macro("ENGINE_LOCKS_H")
