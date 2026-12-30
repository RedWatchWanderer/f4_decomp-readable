// Functions of game/interface/InventoryUserUIInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "types/ExtraDataList.h"
#include "types/ScrapHeap.h"

// @f4 0x140aecc40
namespace ns_InventoryUserUIInterfaceEntry_DropItem {
class InventoryUserUIInterfaceEntry {
public:
    void InventoryUserUIInterfaceEntry_DropItem(unsigned int value);
};

// The entry found for a key; its first field is handed on.
struct BGSInventoryItem {
    uint64_t pObject;
};

class LocalUnknown;
extern LocalUnknown* BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
BGSInventoryItem* BGSInventoryInterface_RequestInventoryItem(LocalUnknown* table, InventoryUserUIInterfaceEntry* key);

// A reference-counted object whose count sits at 0x08.
class TBO_InstanceData {
public:
    virtual void DeleteThis(uint32_t flags);

    int32_t uiRefCount;
};

// A value built from an entry; holds a reference at 0x08.
struct BGSObjectInstance {
    ~BGSObjectInstance()
    {
        TBO_InstanceData* held = unk08;
        if (held && !_InterlockedDecrement(reinterpret_cast<long*>(&held->uiRefCount))) {
            held->DeleteThis(1);
        }
    }

    uint64_t pObject;
    TBO_InstanceData* unk08;
};

void BGSObjectInstance_ctor_TESForm(BGSObjectInstance* value, uint64_t source, int32_t flags);

// The heap block of a small array: kept inline while the local bit is set.
struct Unknown_Allocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    void* data;
    uint64_t unk10;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_Allocator* allocator);

// A small array kept on the stack.
struct Unknown_Array {
    Unknown_Array()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown_Array()
    {
        if (allocator.local || allocator.data) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    Unknown_Allocator allocator;
    BSTArrayBase base;
};

// Points at the array being collected into.
struct Unknown_Collector {
    Unknown_Array* array;
};

// The arguments of the visit at 0x140af6c80.
struct Unknown_Visit {
    InventoryUserUIInterfaceEntry* key;
    int32_t* unk08;
    int32_t* unk10;
    Unknown_Collector* collector;
};

void BGSInventoryItem_ForEachStack_lambda_fcae2324(BGSInventoryItem* entry, Unknown_Visit* visit);

// The object at pPlayer_2; the class is not identified yet.
class UnknownCopy {
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual void Unk2b8();
    virtual void Unk2c0();
    virtual void Unk2c8();
    virtual void Unk2d0();
    virtual void Unk2d8();
    virtual void Unk2e0();
    virtual void Unk2e8();
    virtual void Unk2f0();
    virtual void Unk2f8();
    virtual void Unk300();
    virtual void Unk308();
    virtual void Unk310();
    virtual void Unk318();
    virtual void Unk320();
    virtual void Unk328();
    virtual void Unk330();
    virtual void Unk338();
    virtual void Unk340();
    virtual void Unk348();
    virtual void Unk350();
    virtual void Unk358();
    virtual void Unk360();
    virtual void Unk368();
    virtual void Unk370();
    virtual void Unk378();
    virtual void Unk380();
    virtual void Unk388();
    virtual void Unk390();
    virtual void Unk398();
    virtual void Unk3a0();
    virtual void Unk3a8();
    virtual void Unk3b0();
    virtual void Unk3b8();
    virtual void Unk3c0();
    virtual void Unk3c8();
    virtual void Unk3d0();
    virtual void Unk3d8();
    virtual void Unk3e0();
    virtual void Unk3e8();
    virtual void Unk3f0();
    virtual void Unk3f8();
    virtual void Unk400();
    virtual void Unk408();
    virtual void Unk410();
    virtual void Unk418();
    virtual void Unk420();
    virtual void Unk428();
    virtual void Unk430();
    virtual void Unk438();
    virtual void Unk440();
    virtual void Unk448();
    virtual void Unk450();
    virtual void Unk458();
    virtual void Unk460();
    virtual void Unk468();
    virtual void Unk470();
    virtual void Unk478();
    virtual void Unk480();
    virtual void Unk488();
    virtual void Unk490();
    virtual void Unk498();
    virtual void Unk4a0();
    virtual void Unk4a8();
    virtual void Unk4b0();
    virtual void Unk4b8();
    virtual void Unk4c0();
    virtual void Unk4c8();
    virtual void Unk4d0();
    virtual void Unk4d8();
    virtual void Unk4e0();
    virtual void Unk4e8();
    virtual void Unk4f0();
    virtual void Unk4f8();
    virtual void Unk500();
    virtual void Unk508();
    virtual void Unk510();
    virtual void Unk518();
    virtual void Unk520();
    virtual void Unk528();
    virtual void Unk530();
    virtual void Unk538();
    virtual void Unk540();
    virtual void Unk548();
    virtual void Unk550();
    virtual void Unk558();
    virtual void Unk560();
    virtual void Unk568();
    virtual void Unk570();
    virtual void Unk578();
    virtual void Unk580();
    virtual void Unk588();
    virtual void Unk590();
    virtual void Unk598();
    virtual void Unk5a0();
    virtual void Unk5a8();
    virtual void Unk5b0();
    virtual void Unk5b8();
    virtual void Unk5c0();
    virtual void Unk5c8();
    virtual void Unk5d0();
    virtual void Unk5d8();
    virtual void Unk5e0();
    virtual void Unk5e8();
    virtual void Unk5f0();
    virtual void Unk5f8();
    virtual void Unk600();
    virtual void Unk608();
    virtual void Unk610();
    virtual void Unk618();
    virtual void Unk620();
    virtual void Unk628();
    virtual void Unk630();
    virtual void Unk638();
    virtual void Unk640();
    virtual void Unk648();
    virtual void Unk650();
    virtual void Unk658();
    virtual void Unk660();
    virtual void Unk668();
    virtual void Unk670();
    virtual void Unk678();
    virtual void Unk680();
    virtual void Unk688();
    virtual void Unk690();
    virtual void Unk698();
    virtual void Unk6a0();
    virtual void Unk6a8();
    virtual void Unk6b0();
    virtual void Unk6b8();
    virtual void Unk6c0();
    virtual void Unk6c8();
    virtual void Unk6d0();
    virtual void Unk6d8();
    virtual void Unk6e0();
    virtual void Unk6e8();
    virtual void Unk6f0();
    virtual void Unk6f8();
    virtual void Unk700();
    virtual void Unk708();
    virtual void Unk710();
    virtual void Unk718();
    virtual void Unk720();
    virtual void Unk728();
    virtual void Unk730();
    virtual void Unk738();
    virtual void Unk740();
    virtual void Unk748();
    virtual void Unk750();
    virtual void Unk758(uint32_t* result, BGSObjectInstance* value, Unknown_Array* array, int32_t unk20, void* unk28, void* unk30);
};

extern UnknownCopy* pPlayer_2;

// Collects what the key's entry holds into a small array and hands it to the object at pPlayer_2.
void InventoryUserUIInterfaceEntry::InventoryUserUIInterfaceEntry_DropItem(unsigned int auiDropAmount)
{
    InventoryUserUIInterfaceEntry* key = this;
    int32_t first;
    int32_t second;
    BGSInventoryItem* entry = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key);
    if (entry) {
        Unknown_Array stackDataA;
        Unknown_Collector collector;
        collector.array = &stackDataA;
        BGSInventoryItem* found = BGSInventoryInterface_RequestInventoryItem(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, key);
        if (found) {
            first = 0;
            second = 0;
            Unknown_Visit visit;
            visit.key = key;
            visit.unk08 = &first;
            visit.unk10 = &second;
            visit.collector = &collector;
            BGSInventoryItem_ForEachStack_lambda_fcae2324(found, &visit);
        }
        BGSObjectInstance built;
        BGSObjectInstance_ctor_TESForm(&built, entry->pObject, 0);
        uint32_t result;
        pPlayer_2->Unk758(&result, &built, &stackDataA, auiDropAmount, nullptr, nullptr);
    }
}
}   // namespace ns_InventoryUserUIInterfaceEntry_DropItem

// @f4 0x140af4380
namespace ns_InventoryUserUIInterface_lambda_35531029_operator_call {
// BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and
// BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable[];
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// A BSTSmartPointer<ExtraDataList>.
class Unknown_ExtraPtr {
public:
    ExtraDataList& operator*() const { return *pObject; }
    ExtraDataList* operator->() const { return pObject; }

    ExtraDataList* pObject;
};

class TESBoundObject;

// An inventory item: the form and its stacks.  src: PC_PDB_2019 BGSInventoryItem
class BGSInventoryItem {
public:
    // One stack of the item.  src: PC_PDB_2019 BGSInventoryItem::Stack
    class Stack {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* spNextStack;
        Unknown_ExtraPtr spExtra;
        uint32_t uiCount;
        uint16_t usFlags;
    };

    const Stack* GetStackAt(uint32_t auiIndex) const;

    TESBoundObject* pObject;
    Stack* spStackData;
};

// src: f4decomp_symbols.json (InventoryUserUIUtils::IsValidItem)
namespace InventoryUserUIUtils {
bool IsValidItem(const BGSInventoryItem& arItem, const BGSInventoryItem::Stack* apStack);
}
// The block of a BSTSmallArrayHeapAllocator<8>: kept in place while the local bit is set.
// src: f4decomp_symbols.json (BSTSmallArrayHeapAllocatorCore::Deallocate)
struct Unknown_SmallAllocator {
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        uint16_t* heap;
        uint8_t localData[8];
    };
};

// A BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<8> >, its vtable set by hand.
struct Unknown_SmallFunctor {
    const void* const* vtable;
    Unknown_SmallAllocator* allocator;
};

// The scrap-heap block of a BSScrapArray.  src: f4decomp_symbols.json (BSScrapArrayAllocator)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pHeap;
    void* pBuffer;
    uint32_t uiBufferSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_ScrapFunctor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

class Unknown_Indices;

// src: f4decomp_symbols.json (BSTArrayBase::BSTArrayBase, BSTArrayBase::~BSTArrayBase,
// BSTSmallArrayHeapAllocatorCore::Deallocate, BSTArray<unsigned short,BSTSmallArrayHeapAllocator<8> > copy constructor)
void BSTArrayBase_ctor(BSTArrayBase* base) throw();
void BSTArrayBase_dtor(BSTArrayBase* base) throw();
void BSTSmallArrayHeapAllocatorCore_Deallocate(Unknown_SmallAllocator* allocator) throw();
void BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(Unknown_Indices* array, const Unknown_Indices* other) throw();

// A BSTSmallArray<unsigned short,4>: the indices of the stacks that share one entry.
// src: PC_PDB_2019 BSTSmallArray<unsigned short,4>
class Unknown_Indices {
public:
    Unknown_Indices()
    {
        allocator.capacity = 0;
        allocator.local = 1;
        BSTArrayBase_ctor(&base);
    }
    Unknown_Indices(const Unknown_Indices& other) { BSTArray_unsigned_short_BSTSmallArrayHeapAllocator_8_ctor_HUDQuickContainerDataModel(this, &other); }
    ~Unknown_Indices()
    {
        if (allocator.local || allocator.heap) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(&allocator);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    uint16_t* GetData()
    {
        uint16_t* pData;
        if (allocator.local) {
            pData = reinterpret_cast<uint16_t*>(allocator.localData);
        } else {
            pData = allocator.heap;
        }
        return pData;
    }

    void Add(const uint16_t& value)
    {
        Unknown_SmallFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_8_vftable;
        functor.allocator = &allocator;
        uint32_t at = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, sizeof(uint16_t));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (at != 0xffffffff) {
            new (GetData() + at) uint16_t(value);
        }
    }

    Unknown_SmallAllocator allocator;
    BSTArrayBase base;
};

// A stack and the indices of the stacks that show as one entry.
// src: PC_PDB_2019 BSTTuple<BGSInventoryItem::Stack const *,BSTSmallArray<unsigned short,4> >
struct Unknown_Entry {
    Unknown_Entry() {}
    Unknown_Entry(const Unknown_Entry& other) : first(other.first), second(other.second) {}

    const BGSInventoryItem::Stack* first;
    Unknown_Indices second;
};

// A position in the entry array.
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(Unknown_Entry* item) : item(item) {}
    Unknown_Entry& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++item;
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    Unknown_Entry* item;
};

// A BSScrapArray of entries.
class Unknown_Array : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    Unknown_Entry* begin()
    {
        Unknown_Entry* first;
        if (size == 0) {
            first = nullptr;
        } else {
            first = static_cast<Unknown_Entry*>(pBuffer);
        }
        return first;
    }
    Unknown_Entry* end()
    {
        Unknown_Entry* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<Unknown_Entry*>(pBuffer) + size;
        }
        return last;
    }

    void Add(const Unknown_Entry& item)
    {
        Unknown_ScrapFunctor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t at = AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), uiBufferSize, sizeof(Unknown_Entry));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (at != 0xffffffff) {
            new (static_cast<Unknown_Entry*>(pBuffer) + at) Unknown_Entry(item);
        }
    }
};

enum ForEachResult {
    FOR_EACH_STOP,
    FOR_EACH_CONTINUE
};

// Whether the item has a form and the stack at auiIndex is one the menu shows.
inline bool IsValidStack(const BGSInventoryItem& arItem, uint32_t auiIndex)
{
    return arItem.pObject && arItem.spStackData && InventoryUserUIUtils::IsValidItem(arItem, arItem.GetStackAt(auiIndex));
}

// The lambda: adds the stack's index to every entry that shows the same, or gives a valid stack an entry of its own.
struct Unknown {
    // src: PC_PDB_2019 0x140af4380 (a lambda's operator())
    ForEachResult InventoryUserUIInterface_lambda_35531029_operator_call(const BGSInventoryItem::Stack& arStack) const;

    Unknown_Array& entries;
    uint16_t& index;
    void* unk10;
    const BGSInventoryItem& item;
};

ForEachResult Unknown::InventoryUserUIInterface_lambda_35531029_operator_call(const BGSInventoryItem::Stack& arStack) const
{
    bool found = false;
    for (auto& entry : entries) {        if (!arStack.spExtra->CompareListForUI(*entry.first->spExtra)) {
            entry.second.Add(index);
            found = true;
        }
    }
    if (!found) {
        const BGSInventoryItem& rItem = item;
        if (IsValidStack(rItem, index)) {
            Unknown_Entry newEntryInfo;
            newEntryInfo.first = &arStack;
            newEntryInfo.second.Add(index);
            entries.Add(newEntryInfo);
        }
    }    ++index;
    return FOR_EACH_CONTINUE;
}
}   // namespace ns_InventoryUserUIInterface_lambda_35531029_operator_call

// @f4 0x140af4d80
namespace ns_BSTArray_ConditionalRemove_lambda_af13aa08 {
class TESBoundObject {
public:
  char formHeader[0x1a];
  unsigned char formType;
};
class BGSInventoryInterface;
extern BGSInventoryInterface *BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface;
extern TESBoundObject *BGSInventoryInterface_GetObjectA(const BGSInventoryInterface *,
                                     const unsigned &);
struct InvInterfaceStateChangeEvent {
  unsigned change, index;
};
extern void BSTEventSource_InvInterfaceStateChangeEvent_Notify(void *, const InvInterfaceStateChangeEvent &);
extern void BSTArrayBase_dtor(BSTArrayBase *);

template <class T, unsigned N> class BSTSmallArrayHeapAllocator {
protected:
  unsigned capacity : 31;
  unsigned local : 1;
  union {
    T stack[N];
    T *heap;
  };
  T *GetBuffer() { return local ? stack : heap; }
  void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template <class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>,
                      public BSTArrayBase {
public:
  ~BSTSmallArray() {
    if (this->GetBuffer()) {
      this->BSTSmallArrayHeapAllocatorCore_Deallocate();
      size = 0;
    }
    BSTArrayBase_dtor(this);
  }
};

class InventoryInterface {
public:
  class Handle {
  public:
    unsigned uiID;
    void InventoryInterface_Handle_dtor();
    ~Handle() { InventoryInterface_Handle_dtor(); }
  };
};

class InventoryUserUIInterfaceEntry {
public:
  InventoryInterface::Handle hInvHandle;
  BSTSmallArray<unsigned short, 4> usStackIndexA;
};

struct ObjectList : BSTArrayHeapAllocator, BSTArrayBase {
  bool contains(const TESBoundObject *object) const {
    unsigned index = -1;
    unsigned count = size;
    for (unsigned i = 0; i < count && index == -1; ++i)
      if (static_cast<TESBoundObject **>(data)[i] == object)
        index = i;
    return index != -1;
  }
};
struct InventoryFilter {
  ObjectList *objects;
  bool *excludeWeapons;
  bool *excludeArmor;
};
enum VisitAction { Stop, Continue };
struct RemoveInventoryEntries {
  InventoryFilter *filter;
  unsigned *index;
  void *eventSource;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
  T *values() const { return static_cast<T *>(data); }
  struct Iterator {
    T *entry;
    Iterator(BSTArray &array, unsigned index) {
      entry = !array.size ? 0 : array.values() + index;
    }
    Iterator(const Iterator &other) : entry(other.entry) {}
    ~Iterator() {}
    Iterator &operator=(const Iterator &rhs) {
      if (this != &rhs)
        entry = rhs.entry;
      return *this;
    }
    bool operator!=(const Iterator &rhs) const { return entry != rhs.entry; }
  };

public:
  template <class F>
  void ConditionalRemove(const F &aFunctor, bool abRemoveFast);
  void Remove(unsigned index, unsigned count);
};

typedef BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>
    InventoryArray;
// src: PC_PDB_2019 0x140af4d80
template <>
template <>
void InventoryArray::ConditionalRemove<RemoveInventoryEntries>(
    const RemoveInventoryEntries &aFunctor, bool abRemoveFast) {
  Iterator it(*this, 0);
  VisitAction action = Continue;
  while (action == Continue && it != Iterator(*this, size)) {
    bool remove;
    {
      const InventoryUserUIInterfaceEntry &entry = *it.entry;
      InventoryFilter &filter = *aFunctor.filter;
      ObjectList &list = *filter.objects;
      bool skipArmor = *filter.excludeArmor,
           skipWeapons = *filter.excludeWeapons;
      TESBoundObject *object =
          BGSInventoryInterface_GetObjectA(BSTSingletonSDMBase_pinstanceS_BGSInventoryInterface, entry.hInvHandle.uiID);
      bool valid = object && (!skipWeapons || object->formType != 0x2B) &&
                   (!skipArmor || object->formType != 0x1D) &&
                   list.contains(object);
      (void)valid;
      remove = list.contains(object);
      if (remove) {
        unsigned index = *aFunctor.index;
        InvInterfaceStateChangeEvent event = {1, index};
        BSTEventSource_InvInterfaceStateChangeEvent_Notify(aFunctor.eventSource, event);
      } else
        ++*aFunctor.index;
    }
    if (remove) {
      if (abRemoveFast) {
        unsigned index = static_cast<unsigned>(it.entry - values());
        unsigned remaining = size - index - 1, moved = 1;
        if (remaining < moved)
          moved = remaining;
        values()[index].~InventoryUserUIInterfaceEntry();
        MoveItems(values(), index, size - moved, moved,
                  sizeof(InventoryUserUIInterfaceEntry));
        --size;
        it = Iterator(*this, index);
      } else {
        unsigned index = static_cast<unsigned>(it.entry - values());
        Remove(index, 1);
        it = Iterator(*this, index);
      }
    } else {
      ++it.entry;
    }
  }
}
}   // namespace ns_BSTArray_ConditionalRemove_lambda_af13aa08

// @f4 0x140af80e0
namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove {
extern void BSTArrayBase_dtor(BSTArrayBase*);

template<class T, unsigned N>
class BSTSmallArrayHeapAllocator {
protected:
    unsigned capacity : 31;
    unsigned local : 1;
    union {
        T stack[N];
        T* heap;
    };
    T* GetBuffer() { return local ? stack : heap; }
    void BSTSmallArrayHeapAllocatorCore_Deallocate();
};

template<class T, unsigned N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<T, N>, public BSTArrayBase {
public:
    ~BSTSmallArray()
    {
        if (this->GetBuffer()) {
            this->BSTSmallArrayHeapAllocatorCore_Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

class InventoryInterface {
public:
    class Handle {
        unsigned uiID;
        void InventoryInterface_Handle_dtor();
    public:
        ~Handle() { InventoryInterface_Handle_dtor(); }
    };
};

class InventoryUserUIInterfaceEntry {
    InventoryInterface::Handle hInvHandle;
    BSTSmallArray<unsigned short, 4> usStackIndexA;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void Remove(unsigned aiIndex, unsigned aiHowMany);
};

extern void BSTArray_DestructItems_InventoryUserUIInterfaceEntry(void *self, unsigned int aiStartIndex, unsigned int aiCount);

template <>
// src: PC_PDB_2019 0x140af80e0
void BSTArray<InventoryUserUIInterfaceEntry, BSTArrayHeapAllocator>::Remove(unsigned aiIndex, unsigned aiHowMany)
{
    if (aiHowMany == size) {
        InventoryUserUIInterfaceEntry* item = static_cast<InventoryUserUIInterfaceEntry*>(data);
        if (item) {
            unsigned count = size;
            for (unsigned i = 0; i < count; ++i, ++item)
                item->~InventoryUserUIInterfaceEntry();
            size = 0;
        }
    } else {
        BSTArray_DestructItems_InventoryUserUIInterfaceEntry(this, aiIndex, aiHowMany);
        MoveItems(data, aiIndex, aiIndex + aiHowMany, size - aiIndex - aiHowMany, sizeof(InventoryUserUIInterfaceEntry));
        size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_InventoryUserUIInterfaceEntry_BSTArrayHeapAllocator_Remove
