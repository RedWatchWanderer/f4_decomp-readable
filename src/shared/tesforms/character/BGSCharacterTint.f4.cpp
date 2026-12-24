// Functions of shared/tesforms/character/BGSCharacterTint in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x1402a4bc0
namespace ns_BGSCharacterTint_Entries_Sort {
template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
  T *begin() const { return size == 0 ? 0 : static_cast<T *>(data); }
  T *end() const { return size == 0 ? 0 : static_cast<T *>(data) + size; }
};

struct BSTScatterTableDefaultKVStorage {};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class K, class V, class S> struct BSTScatterTableEntry {
  K key;
  V value;
  BSTScatterTableEntry *next;
};
template <class E> class BSTScatterTableScrapAllocator {
public:
  ScrapHeap *pScrapHeap;
};
template <class K, class V, class S, class H, class A, unsigned N>
struct BSTScatterTableTraits {
  typedef A Allocator;
};
extern char BSTScatterTableKernel_deadbeef_59;
namespace BGSCharacterTint {
struct PositionMap;
}
template <class Traits> class BSTScatterTableBase {
public:
  BSTScatterTableBase() {
    uiSize = 0;
    uiFree = 0;
    uiLastFree = 0;
    pTerminator = &BSTScatterTableKernel_deadbeef_59;
    allocator.pScrapHeap = MemoryManager::Instance().GetThreadScrapHeap();
    pTable = 0;
  }
  unsigned uiPad;
  unsigned uiSize, uiFree, uiLastFree;
  void *pTerminator;
  typename Traits::Allocator allocator;
  void *pTable;

protected:
  ~BSTScatterTableBase();
  friend struct BGSCharacterTint::PositionMap;
};

namespace BGSCharacterTint {
class Entry;
namespace Template {
class Groups;
}

typedef BSTScatterTableBase<BSTScatterTableTraits<
    Entry *, unsigned, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<Entry *>,
    BSTScatterTableScrapAllocator<BSTScatterTableEntry<
        Entry *, unsigned, BSTScatterTableDefaultKVStorage> >,
    8> >
    PositionTable;

struct PositionMap {
  void *policy;
  PositionTable table;
};

struct PositionFinder {
  Entry **ppEntry;
  PositionMap *pMap;
  unsigned *pCursor;
};
}

extern void BSTArray_ForEach_lambda_0fa61855(const BGSCharacterTint::Template::Groups *self,
                          BGSCharacterTint::PositionFinder *functor);

namespace {
struct PositionSorter {
  BGSCharacterTint::PositionMap *pMap;
};
}

typedef BSTArray<BGSCharacterTint::Entry *, BSTArrayHeapAllocator> EntryArray;

extern unsigned ArrayPartitionRecursive_BGSCharacterTint(EntryArray &, const PositionSorter &, unsigned,
                              unsigned);
extern void ArrayQuickSortRecursive_BGSCharacterTint(EntryArray &, const PositionSorter &, unsigned,
                          unsigned);

namespace BGSCharacterTint {
class Entries {
public:
  EntryArray EntriesA;
  void Sort(const Template::Groups *apTemplate);
};

// src: PC_PDB_2019 0x1402a4bc0
void Entries::Sort(const Template::Groups *apTemplate) {
  if (!apTemplate)
    return;
  PositionMap positionInTemplateMap;
  Entry *const *it = EntriesA.begin();
  Entry *const *end = EntriesA.end();
  for (; it != end; ++it) {
    Entry *pentry = *it;
    unsigned uicursor = 0;
    PositionFinder finder = {&pentry, &positionInTemplateMap, &uicursor};
    BSTArray_ForEach_lambda_0fa61855(apTemplate, &finder);
  }
  {
    PositionSorter sorter = {&positionInTemplateMap};
    if (EntriesA.size > 1) {
    unsigned last = EntriesA.size - 1;
    if (last > 0) {
      unsigned pivot = ArrayPartitionRecursive_BGSCharacterTint(EntriesA, sorter, 0, last);
      if (pivot)
        ArrayQuickSortRecursive_BGSCharacterTint(EntriesA, sorter, 0, pivot - 1);
      if (pivot < EntriesA.size - 1)
        ArrayQuickSortRecursive_BGSCharacterTint(EntriesA, sorter, pivot + 1, last);
    }
    }
  }
}
}
}   // namespace ns_BGSCharacterTint_Entries_Sort

// @f4 0x1402a5330
namespace ns_BGSCharacterTint_Entry_Create {
class MemoryManager;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence);  // MemoryManager::UpdateInitState
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired);  // MemoryManager::Allocate

namespace BGSCharacterTint {

enum EntrySlot {
    kForeheadMask,
    kEyesMask,
    kNoseMask,
    kEarsMask,
    kCheeksMask,
    kMouthMask,
    kNeckMask,
    kLipColor,
    kCheekColor,
    kEyeliner,
    kEyeSocketUpper,
    kEyeSocketLower,
    kSkinTone,
    kPaint,
    kLaughLines,
    kCheekColorLower,
    kNose,
    kChin,
    kNeck,
    kForehead,
    kDirt,
    kScars,
};

enum EntryType {
    kMask,
    kPalette,
    kTextureSet,
};

namespace Template {
class Entry {
public:
    virtual ~Entry();
    char pad08[0x10];
    EntrySlot eSlot;
    const uint16_t usIDLink;
    int8_t cFlags;

    EntryType GetType() const
    {
        if (eSlot < kLipColor)
            return kMask;
        if (eSlot < kScars)
            return kPalette;
        return kTextureSet;
    }
};
}

class __declspec(novtable) Entry {
public:
    Entry(uint16_t ausIDLink) : pTemplate(0), usIDLink(ausIDLink), cTintingValue(0) {}
    virtual ~Entry();
    virtual void Slot01();
    virtual void Slot02();
    virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);

    static void* operator new(size_t aSize)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer), aSize, 0, false);
    }
    static void operator delete(void* apMem);

    static Entry* Create(const Template::Entry& arTemplate);

    Template::Entry* pTemplate;
    const uint16_t usIDLink;
    uint8_t cTintingValue;
};

class MaskEntry : public Entry {
public:
    MaskEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink) {}
    virtual ~MaskEntry();
};

class PaletteEntry : public Entry {
public:
    PaletteEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink), uiColor(0xffffffff), usColorID(0xffff) {}
    virtual ~PaletteEntry();
    virtual void SetFromTemplateDefault(const Template::Entry& arTemplate);

    uint32_t uiColor;
    uint16_t usColorID;
};

class TextureSetEntry : public Entry {
public:
    TextureSetEntry(const Template::Entry& arTemplate) : Entry(arTemplate.usIDLink) {}
    virtual ~TextureSetEntry();
};

// src: PC_PDB_2019 0x1402a5330
Entry* Entry::Create(const Template::Entry& arTemplate)
{
    Entry* pentry = 0;
    switch (arTemplate.GetType()) {
    case kMask:
        pentry = new MaskEntry(arTemplate);
        break;
    case kPalette:
        pentry = new PaletteEntry(arTemplate);
        break;
    case kTextureSet:
        pentry = new TextureSetEntry(arTemplate);
        break;
    }
    if (pentry)
        pentry->SetFromTemplateDefault(arTemplate);
    return pentry;
}

}
}   // namespace ns_BGSCharacterTint_Entry_Create

// @f4 0x1402a5c40
namespace ns_BGSCharacterTint_Template_Groups_AddGroup {
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* initState);

void BGSLocalizedString_ctor_void(void* object);
void BGSLocalizedString_SetString(void* object, void* source);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* arrayBase);

// Returns the heap, setting it up on first use.
inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// The 0x28-byte entry this function creates.
struct EntryBase {
    EntryBase() { BGSLocalizedString_ctor_void(this); }
    void* header;
};

struct Entry : EntryBase {
    static void* operator new(size_t size) { return GetMemoryManager().Allocate(size, 0, false); }

    Entry() : index(-1), count(0) {}

    int32_t index;
    uint32_t count;
    struct Items {
        Items()
        {
            BSTArrayHeapAllocator_ctor(&allocator);
            BSTArrayBase_ctor(&base);
        }
        BSTArrayHeapAllocator allocator;
        BSTArrayBase base;
    } items;
};

// An array of entry pointers.
struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry* BGSCharacterTint_Template_Groups_AddGroup(void* source);
};

// Creates an entry, copies it from source when one is given, and appends it.
Entry* EntryList::BGSCharacterTint_Template_Groups_AddGroup(void* source)
{
    Entry* entry = new Entry;
    if (source) {
        BGSLocalizedString_SetString(entry, source);
    }
    uint32_t index = base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&allocator), allocator.capacity, sizeof(Entry*));
    if (index != 0xFFFFFFFF) {
        new (&static_cast<Entry**>(allocator.data)[index]) Entry*(entry);
    }
    return entry;
}
}   // namespace ns_BGSCharacterTint_Template_Groups_AddGroup

// @f4 0x1402a7fa0
namespace ns_BSTArray_ConditionalRemove_lambda_40579570_bool {
namespace BGSCharacterTint {
namespace Template {
class Entry;
class Group;
}

class Entry
{
public:
    virtual ~Entry();
    virtual void VFunc08();
    virtual void VFunc10();
    virtual void VFunc18();
    virtual bool IsInvalid(Template::Entry* apTemplateEntry);

    uint64_t unk08;
    uint16_t usUniqueID;
};
}

struct FindEntryFunctor
{
    uint16_t* pID;
    BGSCharacterTint::Template::Entry** ppFound;
};

struct GroupForEachFunctor
{
    FindEntryFunctor* pInner;
};

void BSTArray_ForEach_lambda_e19177ee(void* apGroups, const GroupForEachFunctor& aFunctor);

struct GroupContainer
{
    void* pGroups;

    BGSCharacterTint::Template::Entry* GetEntryByUniqueID(uint16_t aUniqueID) const
    {
        BGSCharacterTint::Template::Entry* pFound = 0;
        void* groups = pGroups;
        FindEntryFunctor inner = { &aUniqueID, &pFound };
        GroupForEachFunctor outer = { &inner };
        BSTArray_ForEach_lambda_e19177ee(groups, outer);
        return pFound;
    }
};

struct RemoveInvalidFunctor
{
    GroupContainer* pContainer;

    bool operator()(BGSCharacterTint::Entry* apEntry) const
    {
        BGSCharacterTint::Template::Entry* pFound = pContainer->GetEntryByUniqueID(apEntry->usUniqueID);
        return pFound == 0 || apEntry->IsInvalid(pFound);
    }
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    class iterator
    {
    public:
        iterator(T* apPtr) : pPtr(apPtr) {}
        ~iterator() {}

        T& operator*() const { return *pPtr; }
        iterator& operator++() { ++pPtr; return *this; }
        bool operator!=(const iterator& aRhs) const { return pPtr != aRhs.pPtr; }

        T* pPtr;
    };

    iterator begin()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data));
    }

    iterator end()
    {
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + this->size);
    }

    void Clear()
    {
        if (this->data)
        {
            this->size = 0;
        }
    }

    void RemoveFast(uint32_t auiIndex, uint32_t auiCount)
    {
        uint32_t moveCount = auiCount;
        uint32_t tail = this->size - auiIndex - auiCount;
        if (tail < moveCount)
            moveCount = tail;
        this->MoveItems(this->data, auiIndex, this->size - moveCount, moveCount, sizeof(T));
        this->size -= auiCount;
    }

    void Remove(uint32_t auiIndex, uint32_t auiCount)
    {
        if (auiCount == this->size)
        {
            Clear();
        }
        else
        {
            this->MoveItems(this->data, auiIndex, auiIndex + auiCount, this->size - auiIndex - auiCount, sizeof(T));
            this->size -= auiCount;
        }
    }

    iterator EraseFast(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        RemoveFast(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    iterator Erase(iterator aIter)
    {
        uint32_t index = static_cast<uint32_t>(aIter.pPtr - static_cast<T*>(this->data));
        Remove(index, 1);
        return iterator(this->size == 0 ? static_cast<T*>(0) : static_cast<T*>(this->data) + index);
    }

    void ConditionalRemove(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast);
};

// src: PC_PDB_2019 0x1402a7fa0
template <class T, class Allocator>
void BSTArray<T, Allocator>::ConditionalRemove(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast)
{
    iterator it = begin();
    while (this != 0 && it != end())
    {
        if (aFunctor(*it))
        {
            if (abRemoveFast)
                it = EraseFast(it);
            else
                it = Erase(it);
        }
        else
        {
            ++it;
        }
    }
}

template void BSTArray<BGSCharacterTint::Entry*, BSTArrayHeapAllocator>::ConditionalRemove(const RemoveInvalidFunctor& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_lambda_40579570_bool

// @f4 0x1402a9db0
namespace ns_BGSCharacterTint_Template_Group_dtor {
// src: PC_PDB_2019 0x1402a9db0
// BGSCharacterTint::Template::Group::~Group() (Shared/TESForms/Character/BGSCharacterTint.cpp): frees the entry list,
// then the localized name.

// BSTArrayBase / BSTArrayHeapAllocator destructors (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// Storage access and allocator teardown for each allocator kind.
inline void* GetArrayBuffer(const BSTArrayHeapAllocator& arAllocator)
{
    return arAllocator.data;
}

template <unsigned int N>
inline void* GetArrayBuffer(const BSTSmallArrayHeapAllocator<N>& arAllocator)
{
    return arAllocator.GetBuffer();
}

inline void DestroyAllocator(BSTArrayHeapAllocator* apAllocator)
{
    BSTArrayHeapAllocator_dtor(apAllocator);
}

template <unsigned int N>
inline void DestroyAllocator(BSTSmallArrayHeapAllocator<N>*)
{
}

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (GetArrayBuffer(*this)) {
            unsigned int count = this->size;
            T* items = (T*)GetArrayBuffer(*this);
            for (unsigned int i = 0; i < count; ++i) {
                items->~T();
                ++items;
            }
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
        DestroyAllocator(this);
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

// src: symbol map (~BSFixedStringCS is bound)
class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* data;
};

// src: PC_PDB_2019 (BGSLocalizedString)
class BGSLocalizedString
{
public:
    BSFixedStringCS kString;
};

// src: PC_PDB_2019 (BGSCharacterTint)
class BGSCharacterTint
{
public:
    class Template
    {
    public:
        class Entry;

        // src: PC_PDB_2019 (BGSCharacterTint::Template::Group)
        class Group
        {
        public:
            ~Group();

            BGSLocalizedString Name;                                    // 00
            unsigned int ID;                                            // 08
            unsigned int ChargenIndex;                                  // 0c
            BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;           // 10
        };
    };
};

BGSCharacterTint::Template::Group::~Group()
{
}
}   // namespace ns_BGSCharacterTint_Template_Group_dtor

// @f4 0x1402aa110
namespace ns_BSContainer_ArrayElementDeleter_operator_call_BGSCharacterTint_Template_Group {
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

void MemoryManager_UpdateInitState(MemoryManager* apManager, unsigned int* apFence);

extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class BSFixedStringCS
{
public:
    ~BSFixedStringCS();

    const char* pData;
};

class BGSLocalizedString : public BSFixedStringCS
{
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };

    template <class T>
    struct ArrayElementDeleter
    {
        ForEachResult operator()(T* apThing);
    };
}

namespace BGSCharacterTint
{
    class Template
    {
    public:
        class Entry;

        class Group
        {
        public:
            static void operator delete(void* apMemory)
            {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                MemoryManager_Instance_cbuffer.Deallocate(apMemory, false);
            }

            BGSLocalizedString Name;
            unsigned int ID;
            unsigned int ChargenIndex;
            BSTArray<Entry*> EntriesA;
        };
    };
}

// src: PC_PDB_2019 0x1402aa110
template <>
BSContainer::ForEachResult BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Group>::operator()(BGSCharacterTint::Template::Group* apThing)
{
    delete apThing;
    return kContinue;
}
}   // namespace ns_BSContainer_ArrayElementDeleter_operator_call_BGSCharacterTint_Template_Group
