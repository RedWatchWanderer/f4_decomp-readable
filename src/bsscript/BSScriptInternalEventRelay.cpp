// Functions of bsscript/BSScriptInternalEventRelay in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <atomic>
#include <intrin.h>
#include <string.h>
#include <new>
#include "MemoryManager.h"

// @f4 0x142795360
namespace ns_BSScript_Internal_EventRelay_RemoveAllRelays {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_Object_dtor(void*);
void BSScript_Object_IncRef(void*);
int BSScript_Object_DecRef(void*);
__declspec(noalias) void BSTScatterTableBase_ConditionalRemoveImpl_BSScript_Internal_EventRelay_RemoveObjectFunctor(void*, void*);

void BSScript_Internal_EventRelay_RemoveAllRelays(void* a, void* b)
{
    void* p = *(void**)b;
    if (p != 0)
    {
        BSScript_Object_IncRef(p);
    }
    BSTScatterTableBase_ConditionalRemoveImpl_BSScript_Internal_EventRelay_RemoveObjectFunctor((uint8_t*)a + 0x10, &p);
    void* q = p;
    if (q != 0)
    {
        int r = BSScript_Object_DecRef(q);
        if (r == 0)
        {
            BSScript_Object_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, q, 0);
        }
    }
}
}   // namespace ns_BSScript_Internal_EventRelay_RemoveAllRelays

// @f4 0x142795620
namespace ns_BSScript_Internal_EventRelay_PreSave {
extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(void* a, void* b);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

struct SaveLoadInterface;

struct SaveLoadInterfaceVtbl {
    uint64_t pad[0xa0 / 8];
    void* (*getScriptObject)(SaveLoadInterface* self);
};

struct SaveLoadInterface {
    SaveLoadInterfaceVtbl* vtbl;
};

struct Relay {
    Table events;
};

void BSScript_Internal_EventRelay_PreSave(const Relay* relay, SaveLoadInterface* arSaveLoadInterface)
{
    TableIterator it = relay->events.begin();
    TableIterator last = relay->events.end();
    while (it != last) {
        SaveLoadInterfaceVtbl* vtbl = arSaveLoadInterface->vtbl;
        void* scriptObject = vtbl->getScriptObject(arSaveLoadInterface);
        BSScript_Internal_WritableStringTable_AddToStringTable(scriptObject, it.cur);
        ++it;
    }
}
}   // namespace ns_BSScript_Internal_EventRelay_PreSave

// @f4 0x1427956d0
namespace ns_BSScript_Internal_EventRelay_Save {
namespace BSStorageDefs {
enum ErrorCode { kSuccess = 0 };
struct StreamBuffer {
  void *pStart;
  void *pEnd;
  char *pCurrent;
};
} // namespace BSStorageDefs
class BSIntrusiveRefCounted {
public:
  unsigned int uiRefCount;
};
class BSStorage {
public:
  virtual ~BSStorage();
  virtual void FUN_vslot1();
  virtual void FUN_vslot2();
  virtual void FUN_vslot3();
  virtual void FUN_vslot4();
  virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiSize, const void *apData);

  BSStorageDefs::ErrorCode WriteData(unsigned __int64 auiSize, const void *apData) {
    BSStorageDefs::ErrorCode eResult;
    if (UseStreamBuffer && upStreamBuffer) {
      eResult = PrepareStreamBuffer(auiSize);
      if (eResult == BSStorageDefs::kSuccess) {
        BSStorageDefs::StreamBuffer *pBuffer = upStreamBuffer;
        *reinterpret_cast<unsigned int *>(pBuffer->pCurrent) = *static_cast<const unsigned int *>(apData);
        pBuffer->pCurrent += auiSize;
      }
    } else {
      eResult = Write(auiSize, apData);
    }
    return eResult;
  }

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);

public:
  BSIntrusiveRefCounted kRefCount;
  BSStorageDefs::StreamBuffer *upStreamBuffer;
  bool UseStreamBuffer;
};

struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer {
public:
  T *pObject;
};
namespace BSScript {
class Object;
class IVirtualMachine;
class IVMSaveLoadInterface {
public:
  virtual ~IVMSaveLoadInterface();
};
} // namespace BSScript

namespace BSContainer {
enum ForEachResult { kStop = 0, kContinue = 1 };
}
template <class Key, class Value> struct BSTScatterTableEntry {
  Key kKey;
  Value kValue;
  BSTScatterTableEntry *pNext;
};
template <class Key> struct BSTScatterTableDefaultHashPolicy {};
struct BSTScatterTableDefaultKVStorage {};
template <class Key, class Value> class BSTScatterTable {
public:
  typedef BSTScatterTableEntry<Key, Value> entry_type;
  class const_iterator {
  public:
    const_iterator(entry_type *apData, unsigned int auiCapacity) : pEntry(0), pEnd(0) {
      if (apData) {
        pEntry = apData;
        pEnd = apData + auiCapacity;
        while (!Done())
          ++pEntry;
      }
    }
    bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
    const_iterator &operator++() {
      do {
        ++pEntry;
      } while (pEntry < pEnd && !pEntry->pNext);
      return *this;
    }
    bool operator!=(const const_iterator &rhs) const { return pEntry != rhs.pEntry; }
    // The end position.
    const_iterator(entry_type *apEntry) : pEntry(apEntry), pEnd(apEntry) {}
    entry_type *pEntry;
    entry_type *pEnd;
  };
  template <class F> __forceinline void ForEach(F &arFunctor) const {
    const_iterator it = begin();
    const_iterator itEnd = end();
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
      eResult = arFunctor(it.pEntry->kKey, it.pEntry->kValue);
  }
  const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
  const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
  unsigned int QSize() const { return uiCapacity - uiFree; }

  unsigned int uiPad00;
  unsigned int uiCapacity;
  unsigned int uiFree;
  unsigned int uiGood;
  entry_type *pSentinel;
  unsigned __int64 uiAllocatorPad;
  entry_type *pEntries;
};
template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTable<Key, Value> {};

namespace BSScript {
namespace Internal {
class EventRelay : public BSIntrusiveRefCounted {
public:
  class TargetList;
  // Writes each event's target list; the result is kept in the functor.
  class SaveRelayFunctor {
  public:
    SaveRelayFunctor(BSStorage &arStorage, const IVMSaveLoadInterface &arSaveLoadInterface)
        : pStorage(&arStorage), pSaveLoadInterface(&arSaveLoadInterface), bResult(true) {}
    BSContainer::ForEachResult operator()(const BSFixedString &arEventName, const BSTSmartPointer<TargetList> &arspTargets);
    bool QResult() const { return bResult; }

  private:
    BSStorage *pStorage;
    const IVMSaveLoadInterface *pSaveLoadInterface;
    bool bResult;
  };

  bool Save(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const;

  BSTHashMap<BSFixedString, BSTSmartPointer<TargetList> > kEvents;
};

// src: PC_PDB_2019 0x1427956d0
bool EventRelay::Save(BSStorage &arkStorage, const IVMSaveLoadInterface &akSaveLoadInterface) const {
  unsigned int uiCount = kEvents.QSize();
  bool bResult = arkStorage.WriteData(4, &uiCount) == BSStorageDefs::kSuccess;
  if (bResult) {
    SaveRelayFunctor kFunctor(arkStorage, akSaveLoadInterface);
    kEvents.ForEach(kFunctor);
    bResult = kFunctor.QResult();
  }
  return bResult;
}
} // namespace Internal
} // namespace BSScript
}   // namespace ns_BSScript_Internal_EventRelay_Save

// @f4 0x142795f70
namespace ns_BSScript_Internal_EventRelay_DumpEventsSentToObj {
struct Params {
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint64_t e;
};

int lambda_035a5b9a_operator_call(Params* p, uint64_t* key, uint64_t* value);

struct Entry {
    uint64_t key;
    uint64_t value;
    Entry* next;
};

struct TableIterator {
    Entry* cur;
    Entry* end;

    TableIterator(Entry* c, Entry* e) : cur(c), end(e) {}

    TableIterator& operator++() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
        return *this;
    }

    bool operator!=(const TableIterator& rhs) const {
        return cur != rhs.cur;
    }
};

struct Table {
    uint32_t pad0[5];
    uint32_t capacity;
    uint32_t pad18[6];
    Entry* entries;

    TableIterator begin() const {
        TableIterator it(0, 0);
        if (entries) {
            it.cur = entries;
            it.end = entries + capacity;
            while (it.cur < it.end ? !it.cur->next : false) {
                ++it.cur;
            }
        }
        return it;
    }

    TableIterator end() const {
        if (!entries) {
            return TableIterator(0, 0);
        }
        Entry* last = entries + capacity;
        return TableIterator(last, last);
    }
};

int BSScript_Internal_EventRelay_DumpEventsSentToObj(Table* table, uint64_t a, uint64_t b, uint64_t c, uint64_t d, uint64_t e)
{
    Params p;
    p.a = a;
    p.b = b;
    p.c = c;
    p.d = d;
    p.e = e;

    TableIterator it = table->begin();
    TableIterator last = table->end();
    int result = 1;
    while (it != last && result == 1) {
        result = lambda_035a5b9a_operator_call(&p, &it.cur->key, &it.cur->value);
        ++it;
    }
    return result;
}
}   // namespace ns_BSScript_Internal_EventRelay_DumpEventsSentToObj

// @f4 0x142796040
namespace ns_BSScript_Internal_EventRelay_RemoveObjectFunctor_operator_call {
struct RemoveHint
{
};

struct SetEntry
{
    const void* key;
    SetEntry* next;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, const void* key, uint32_t seed);

// Scatter-table set of 8-byte keys.
struct KeySet
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    SetEntry* sentinel;
    uint64_t unk18;
    SetEntry* entries;

    bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(SetEntry* table, uint32_t hash, const void* const& key, RemoveHint& hint);
    uint32_t size() const { return capacity - free; }
};

struct KeySetOwner
{
    uint8_t unk00[0x10];
    KeySet keys;
};

int BSScript_Internal_EventRelay_RemoveObjectFunctor_operator_call(const void* const& key, void* unused, KeySetOwner*& owner, bool& empty)
{
    empty = owner == 0;
    if (!empty)
    {
        KeySetOwner* current = owner;
        uint32_t crc;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, key, 0);
        RemoveHint hint;
        current->keys.BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptCombatEventHandler(current->keys.entries, crc, key, hint);
        empty = owner->keys.size() == 0;
    }
    return 1;
}
}   // namespace ns_BSScript_Internal_EventRelay_RemoveObjectFunctor_operator_call

// @f4 0x1427960c0
namespace ns_BSScript_Internal_EventRelay_PreSaveRelayFunctor_operator_call {
class Source {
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
    virtual void* Get();  // slot 20
};
void BSScript_Internal_WritableStringTable_AddToStringTable(void* object, void* argument);

// Passes what slot 20 of the held source returns to BSScript_Internal_WritableStringTable_AddToStringTable; answers 1.
uint32_t BSScript_Internal_EventRelay_PreSaveRelayFunctor_operator_call(Source** holder, void* argument)
{
    BSScript_Internal_WritableStringTable_AddToStringTable((*holder)->Get(), argument);
    return 1;
}
}   // namespace ns_BSScript_Internal_EventRelay_PreSaveRelayFunctor_operator_call

// @f4 0x142796100
namespace ns_BSScript_Internal_EventRelay_SaveRelayFunctor_operator_call {
class BSFixedString {
public:
  const char *data;
};

namespace BSStorageDefs {
enum ErrorCode { kNone = 0 };
}

class BSStorage {
public:
  virtual ~BSStorage();
  virtual unsigned __int64 GetSize() const = 0;
  virtual unsigned __int64 GetPosition() const = 0;
  virtual int Seek(unsigned __int64, int) const = 0;
  virtual int Read(unsigned __int64, unsigned char *) const = 0;
  virtual int Write(unsigned __int64, const unsigned char *) = 0;
  struct Buffer {
    char *start;
    char *end;
    char *cursor;
  };
  unsigned references;
  unsigned char streamFlags[4];
  Buffer *buffer;
  bool buffered;

protected:
  BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 aSize);

public:
  template <class T> BSStorageDefs::ErrorCode Write(T akValue);
  template <class T> int WriteData(T value) {
    int error;
    if (buffered && buffer) {
      error = PrepareStreamBuffer(sizeof(T));
      if (!error) {
        Buffer *active = buffer;
        *reinterpret_cast<T *>(active->cursor) = value;
        active->cursor += sizeof(T);
      }
    } else {
      error = Write(sizeof(T), reinterpret_cast<const unsigned char *>(&value));
    }
    return error;
  }
};

namespace BSContainer {
enum ForEachResult { Stop, Continue };
}

struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> struct BSTSmartPointer {
  T *ptr;
};

namespace BSScript {
class Object;
namespace Internal {
class WritableStringTable {
public:
  bool WriteString(BSStorage &arOutput, const BSFixedString &aString) const;
};
} // namespace Internal

class IVMSaveLoadInterface {
public:
  virtual void s0() = 0;
  virtual void s1() = 0;
  virtual void s2() = 0;
  virtual void s3() = 0;
  virtual void s4() = 0;
  virtual void s5() = 0;
  virtual void s6() = 0;
  virtual void s7() = 0;
  virtual void s8() = 0;
  virtual void s9() = 0;
  virtual void s10() = 0;
  virtual void s11() = 0;
  virtual void s12() = 0;
  virtual void s13() = 0;
  virtual void s14() = 0;
  virtual void s15() = 0;
  virtual void s16() = 0;
  virtual void s17() = 0;
  virtual void s18() = 0;
  virtual Internal::WritableStringTable &GetWritableStringTable() const = 0;
};
} // namespace BSScript

typedef BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> ObjectPtr;

struct TargetEntry {
  ObjectPtr key;
  TargetEntry *next;
};

struct TargetIterator {
  TargetEntry *cur;
  TargetEntry *limit;
};

struct TargetSet {
  __forceinline TargetIterator Begin() const {
    TargetIterator it = {0, 0};
    if (entries) {
      it.limit = entries + capacity;
      it.cur = entries;
      bool found = false;
      while (!found && it.cur < it.limit) {
        if (it.cur->next)
          found = true;
        else
          ++it.cur;
      }
    }
    return it;
  }

  __forceinline TargetIterator End() const {
    TargetIterator it;
    if (entries) {
      it.limit = entries + capacity;
      it.cur = it.limit;
    } else {
      it.cur = 0;
      it.limit = 0;
    }
    return it;
  }

  template <class F> __forceinline void ForEach(F &f) const {
    int result = 1;
    TargetIterator it = Begin();
    TargetIterator end = End();
    while (it.cur != end.cur && result == 1) {
      result = f(it.cur->key);
      do {
        ++it.cur;
      } while (it.cur < it.limit && !it.cur->next);
    }
  }

  uint64_t pad00;
  uint32_t pad08;
  uint32_t capacity;
  uint32_t freeCount;
  uint32_t good;
  void *sentinel;
  void *allocator;
  TargetEntry *entries;
};

namespace BSScript {
namespace Internal {
class EventRelay {
public:
  struct TargetList {
    unsigned references;
    unsigned pad04;
    TargetSet kTargets;
  };

  struct SaveRelayFunctor {
    BSContainer::ForEachResult operator()(const BSFixedString &asEventName,
                                          const BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> &apTargetList);

    BSStorage &rkStorage;
    const IVMSaveLoadInterface &kSaveLoadInterface;
    bool bSuccess;
  };
};

namespace {
struct SaveTargetFunctor;
}
extern int BSScript_Internal_SaveTargetFunctor_operator_call(SaveTargetFunctor *self, const ObjectPtr &akObj);
namespace {
struct SaveTargetFunctor {
  BSStorage *pStorage;
  const IVMSaveLoadInterface *pInterface;
  bool bSuccess;
  BSContainer::ForEachResult operator()(const ObjectPtr &akObj) { return static_cast<BSContainer::ForEachResult>(BSScript_Internal_SaveTargetFunctor_operator_call(this, akObj)); }
};
} // namespace
} // namespace Internal
} // namespace BSScript

// src: PC_PDB_2019 0x142796100
BSContainer::ForEachResult BSScript::Internal::EventRelay::SaveRelayFunctor::operator()(
    const BSFixedString &asEventName, const BSTSmartPointer<TargetList, BSTSmartPointerIntrusiveRefCount> &apTargetList) {
  bSuccess = bSuccess && kSaveLoadInterface.GetWritableStringTable().WriteString(rkStorage, asEventName);
  if (apTargetList.ptr) {
    bSuccess = bSuccess && rkStorage.Write<unsigned int>(apTargetList.ptr->kTargets.capacity - apTargetList.ptr->kTargets.freeCount) == 0;
    SaveTargetFunctor ksaveFunctor;
    ksaveFunctor.pStorage = &rkStorage;
    ksaveFunctor.pInterface = &kSaveLoadInterface;
    ksaveFunctor.bSuccess = true;
    apTargetList.ptr->kTargets.ForEach(ksaveFunctor);
  } else {
    bSuccess = bSuccess && rkStorage.WriteData(0u) == 0;
  }
  return bSuccess ? BSContainer::Continue : BSContainer::Stop;
}
}   // namespace ns_BSScript_Internal_EventRelay_SaveRelayFunctor_operator_call

// @f4 0x1427966f0
namespace ns_lambda_52f4adbe_operator_call {
struct SmartPtr {
    void* object; // +0x0
};

struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual unsigned char s31(__int64, __int64, int, __int64, unsigned char);
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual unsigned char s23(__int64, __int64);
};
struct vc2 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual __int64 s53();
};
struct vc3 {
    virtual void s0();
    virtual void s1();
    virtual unsigned char s2(__int64);
};

static __forceinline unsigned char DoPolicyCall(vc0* policy, SmartPtr* typePtr, void* name, int zero, SmartPtr* args, unsigned char flag)
{
    return policy->s31((__int64)typePtr->object, (__int64)name, zero, (__int64)args->object, flag);
}

extern "C" void (*imp_Xbad_function_call_std_YAXXZ[])();
static __forceinline __declspec(noreturn) void BadFunctionCall()
{
    imp_Xbad_function_call_std_YAXXZ[0]();
}

void BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize(__int64, int);
void BSTArrayBase_ctor(__int64);
void BSTArrayBase_dtor(__int64);
void BSScrapArrayAllocator_Deallocate(__int64);
__int64 BSFixedString_QString(__int64);
void BSScript_ObjectBindPolicy_BindObject(__int64, __int64, __int64);
void BSScript_Variable_FromObject_BSScriptVariable_2(__int64, __int64, __int64);
void BSScript_Variable_Cleanup(__int64);
void BSScript_Variable_Assign(__int64, __int64);

uint8_t lambda_52f4adbe_operator_call(__int64 a0, __int64 a1)
{
    struct { __int64 q[6]; } lframe;
    __int64 v1006;
    unsigned char v1007;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1017;
    __int64 v1026;
    __int64 v1027;
    __int64 v1028;
    __int64 v1029;
    int v1032;
    __int64 v1030;
    __int64 v1031;
    unsigned char v1037;
    __int64 v1046;
    __int64 v1047;
    __int64 v1048;
    __int64 v1049;
    __int64 v1050;
    __int64 v1051;
    __int64 v1052;
    unsigned char v1057;
    __int64 v1066;
    __int64 v1067;
    __int64 v1068;
    __int64 v1069;
    __int64 v1074;
    __int64 v1083;
    __int64 v1084;
    __int64 v1085;
    __int64 v1099;
    __int64 v1100;
    __int64 v1101;
    __int64 v1115;
    __int64 v1116;
    __int64 v1129;
    __int64 v1130;
    unsigned char v1135;
    unsigned int v1144;
    __int64 v1145;
    unsigned int v1146;
    __int64 v1160;
    __int64 v1161;
    __int64 v1162;
    __int64 v1176;
    __int64 v1177;
    unsigned int v1191;
    unsigned int v1192;
    __int64 v1193;
    __int64 v1194;
    __int64 v1195;
    __int64 v1196;
    __int64 v1197;
    __int64 v1198;
    __int64 v1212;
    __int64 v1226;
    unsigned int v1227;
    __int64 v1228;
    __int64 v1229;
    __int64 v1243;
    __int64 v1257;
    __int64 v1271;
    unsigned int v1272;
    __int64 v1273;
    __int64 v1274;
    __int64 v1275;
    __int64 v1276;
    __int64 v_l8;
    __int64 v_w_rsp;
    v1006 = (__int64)(*(__int64*)((char*)((__int64)(a0))));
    v1007 = (unsigned char)0;
    v1008 = (__int64)((__int64)(a1));
    v1009 = (__int64)((__int64)(a0));
    if ((__int64)*(__int64*)((char*)(v1006)) == 0) {
        v1010 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
        v1011 = (__int64)(*(__int64*)((char*)(v1010)));
        v1012 = (__int64)(v1011 + (__int64)16);
        v1017 = (__int64)BSFixedString_QString((__int64)(v1012));
        v1026 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        v1027 = (__int64)(*(__int64*)((char*)(v1009) + 16));
        v1028 = (__int64)(*(__int64*)((char*)(v1026)));
        v1029 = (__int64)((SmartPtr*)(*(void**)((char*)(v1009) + 16)))->object;
        v1030 = (__int64)(v1017);
        v1031 = (__int64)(*(__int64*)((char*)(v1009)));
        v1032 = (int)0;
        v1037 = (unsigned char)DoPolicyCall((vc0*)(v1026), (SmartPtr*)(v1027), (void*)(v1030), (int)(v1032), (SmartPtr*)(v1009), (unsigned char)(v1007));
        if (v1037 != (unsigned char)0) {
            v1046 = (__int64)(*(__int64*)((char*)(v1009)));
            if ((__int64)*(__int64*)((char*)(v1046)) != 0) goto L1427967ac;
        }
        v1047 = (__int64)(*(__int64*)((char*)(v1009) + 24));
        v1048 = (__int64)(*(__int64*)((char*)(v1009) + 8));
        v1049 = (__int64)(*(__int64*)((char*)(v1009)));
        v1050 = (__int64)(*(__int64*)((char*)(v1047)));
        v1051 = (__int64)(*(__int64*)((char*)(v1048)));
        v1052 = (__int64)(v1050 + (__int64)16);
        v1057 = (unsigned char)((vc1*)(v1048))->s23((__int64)(v1052), (__int64)(v1049));
        if (v1057 != (unsigned char)0) {
            v1066 = (__int64)(*(__int64*)((char*)(v1009)));
            if ((__int64)*(__int64*)((char*)(v1066)) != 0) {
                v1067 = (__int64)(*(__int64*)((char*)(v1009) + 8));
                v1068 = (__int64)(*(__int64*)((char*)(v1009) + 16));
                v1069 = (__int64)(*(__int64*)((char*)(v1067)));
                v1074 = (__int64)((vc2*)(v1067))->s53();
                v1083 = (__int64)(*(__int64*)((char*)(v1068)));
                v1084 = (__int64)(v1066);
                v1085 = (__int64)(v1074);
                BSScript_ObjectBindPolicy_BindObject((__int64)(v1085), (__int64)(v1084), (__int64)(v1083));
            }
        }
    }
L1427967ac:;
    v1099 = (__int64)(*(__int64*)((char*)(v1009)));
    if ((__int64)*(__int64*)((char*)(v1099)) != 0) {
        v1100 = (__int64)0;
        v1101 = (__int64)((__int64)&lframe + (__int64)40);
        *(__int64*)((char*)((__int64)&lframe) + 16) = (__int64)(v1100);
        *(__int64*)((char*)((__int64)&lframe) + 24) = (__int64)(v1100);
        *(int*)((char*)((__int64)&lframe) + 32) = (int)((unsigned int)(v1100));
        BSTArrayBase_ctor((__int64)(v1101));
        v1115 = (__int64)(*(__int64*)((char*)(v1009) + 32));
        v1116 = (__int64)(*(__int64*)((char*)(v1115) + 24));
        if (v1116 == (__int64)0) {
            BadFunctionCall();
        }
        v1129 = (__int64)(*(__int64*)((char*)(v1116)));
        v1130 = (__int64)((__int64)&lframe + (__int64)16);
        v1135 = (unsigned char)((vc3*)(v1116))->s2((__int64)(v1130));
        v1007 = (unsigned char)(v1135);
        if (v1135 != (unsigned char)0) {
            v1144 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
            v1145 = (__int64)(v1008);
            v1146 = (unsigned int)(v1144 + (unsigned int)1);
            BSTArray_BSScript_Variable_BSScrapArrayAllocator_SetSize((__int64)(v1145), (int)((int)(v1146)));
            v1160 = (__int64)(*(__int64*)((char*)(v1009) + 24));
            v1161 = (__int64)(*(__int64*)((char*)(v1009)));
            *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1100);
            v1162 = (__int64)((__int64)&lframe);
            *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1100);
            *(int*)((char*)((__int64)&lframe)) = (int)((unsigned int)(v1100));
            BSScript_Variable_FromObject_BSScriptVariable_2((__int64)(v1162), (__int64)(v1161), (__int64)(v1160));
            v1176 = (__int64)(*(__int64*)((char*)(v1008) + 8));
            v1177 = (__int64)((__int64)&lframe);
            BSScript_Variable_Assign((__int64)(v1176), (__int64)(v1177));
            v1191 = (unsigned int)((unsigned int)(v1100));
            if ((unsigned int)*(int*)((char*)((__int64)&lframe) + 40) > v1191) {
                do {
                    v1192 = (unsigned int)(v1191 + (unsigned int)1);
                    v1193 = (unsigned int)(v1191);
                    v1194 = (__int64)(v1193 << (unsigned char)4);
                    v1195 = (unsigned int)(v1192);
                    v1196 = (__int64)(v1194 + (__int64)*(__int64*)((char*)((__int64)&lframe) + 24));
                    v1197 = (__int64)(v1195 << (unsigned char)4);
                    v1198 = (__int64)(v1197 + (__int64)*(__int64*)((char*)(v1008) + 8));
                    BSScript_Variable_Assign((__int64)(v1198), (__int64)(v1196));
                    v1191 = (unsigned int)(v1192);
                } while (v1192 < (unsigned int)*(int*)((char*)((__int64)&lframe) + 40));
            }
            v1212 = (__int64)((__int64)&lframe);
            BSScript_Variable_Cleanup((__int64)(v1212));
        }
        v1226 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 24));
        if (v1226 != (__int64)0) {
            v1227 = (unsigned int)(*(int*)((char*)((__int64)&lframe) + 40));
            if (v1227 != (unsigned int)0) {
                v1228 = (unsigned int)(v1227);
                do {
                    v1229 = (__int64)(v1226);
                    BSScript_Variable_Cleanup((__int64)(v1229));
                    v1226 = (__int64)(v1226 + (__int64)16);
                    v1228 = (__int64)(v1228 - (__int64)1);
                } while (v1228 != (__int64)0);
            }
            v1243 = (__int64)((__int64)&lframe + (__int64)16);
            BSScrapArrayAllocator_Deallocate((__int64)(v1243));
            *(int*)((char*)((__int64)&lframe) + 40) = (int)((unsigned int)(v1100));
        }
        v1257 = (__int64)((__int64)&lframe + (__int64)40);
        BSTArrayBase_dtor((__int64)(v1257));
    }
    v1271 = (__int64)((__int64)&v_l8);
    v1272 = (unsigned int)((unsigned char)(v1007));
    v1273 = (__int64)(*(__int64*)((char*)(v1271) + 16));
    v1274 = (__int64)(*(__int64*)((char*)(v1271) + 24));
    v1275 = (__int64)(*(__int64*)((char*)(v1271) + 32));
    v1276 = (__int64)(*(__int64*)((char*)(v1271) + 40));
    v_w_rsp = (__int64)(v1271);
    return (uint8_t)(v1272);
}
}   // namespace ns_lambda_52f4adbe_operator_call

// @f4 0x142796910
namespace ns_lambda_035a5b9a_operator_call {
enum ForEachResult {
    kAbort = 0,
    kContinue = 1
};

struct ScatterEntry {
    uint64_t value;
    ScatterEntry* next;
};

struct TargetScatterTable {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t capacity;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    ScatterEntry* entries;

    struct iterator {
        ScatterEntry* cur;
        ScatterEntry* end;

        iterator() : cur(0), end(0) {}

        void Start(ScatterEntry* apFirst, ScatterEntry* apLast) {
            cur = apFirst;
            end = apLast;
            bool bFound = false;
            while (!bFound && cur < end) {
                if (cur->next) {
                    bFound = true;
                } else {
                    ++cur;
                }
            }
        }

        iterator& operator++() {
            do {
                ++cur;
            } while (cur < end && !cur->next);
            return *this;
        }

        ScatterEntry& operator*() const {
            return *cur;
        }

        bool operator!=(const iterator& arOther) const {
            return cur != arOther.cur;
        }
    };

    iterator begin() {
        iterator it;
        if (entries) {
            it.Start(entries, entries + capacity);
        }
        return it;
    }

    iterator end() {
        iterator it;
        if (entries) {
            it.cur = entries + capacity;
            it.end = it.cur;
        }
        return it;
    }
};

struct InnerEventFunctor {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;
    void* eventName;

    InnerEventFunctor(void* ap00, void* ap08, void* ap10, void* ap18, void* ap20, void* apEventName)
        : capture00(ap00), capture08(ap08), capture10(ap10), capture18(ap18), capture20(ap20), eventName(apEventName) {}

    ForEachResult operator()(ScatterEntry& arEntry) const;
};

extern "C" ForEachResult lambda_42d55911_operator_call(const InnerEventFunctor* apFunctor, ScatterEntry* apEntry);

inline ForEachResult InnerEventFunctor::operator()(ScatterEntry& arEntry) const {
    return lambda_42d55911_operator_call(this, &arEntry);
}

struct lambda_035a5b9a_operator_call {
    void* capture00;
    void* capture08;
    void* capture10;
    void* capture18;
    void* capture20;

    ForEachResult operator()(void* aEventName, TargetScatterTable** aspTargets) const;
};

// src: PC_PDB_2019 0x142796910
ForEachResult lambda_035a5b9a_operator_call::operator()(void* aEventName, TargetScatterTable** aspTargets) const {
    TargetScatterTable* pTargets = *aspTargets;
    if (pTargets) {
        InnerEventFunctor functor(capture00, capture08, capture10, capture18, capture20, aEventName);
        TargetScatterTable::iterator it = pTargets->begin();
        TargetScatterTable::iterator last = pTargets->end();
        ForEachResult eResult = kContinue;
        for (; it != last && eResult == kContinue; ++it) {
            eResult = functor(*it);
        }
    }
    return kContinue;
}
}   // namespace ns_lambda_035a5b9a_operator_call

// @f4 0x142796a40
namespace ns_lambda_42d55911_operator_call {
extern "C" const void* const BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_vftable[];

struct VirtualTarget {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unkA0() = 0;
    virtual void unkA8() = 0;
    virtual void unkB0() = 0;
    virtual void unkB8() = 0;
    virtual void unkC0() = 0;
    virtual void unkC8() = 0;
    virtual void unkD0() = 0;
    virtual void unkD8() = 0;
    virtual void unkE0() = 0;
    virtual void unkE8() = 0;
    virtual void unkF0() = 0;
    virtual void unkF8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void unk168() = 0;
    virtual void unk170() = 0;
    virtual void unk178() = 0;
    virtual void unk180() = 0;
    virtual void unk188() = 0;
    virtual void* unk190() = 0;
};

struct Param {
    void* unk00;
};

struct Worker {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    VirtualTarget* unk20;
    void* unk28;
};

struct Captured {
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
};

struct Error {
    const void* const* vtable;
    Captured* captured;
};

struct String {
    void* data;
};

struct Frame {
    Error error;
    String str;
    Captured captured;
};

extern "C" void* BSScript_Object_GetHandle(void* value);
extern "C" int BSFixedString_QLength(void* checker);
extern "C" bool BSScript_IsTypeOrParentType(void* checker, void* value);
extern "C" void BSScript_ICachedErrorMessage_ctor(Error* error);
extern "C" void BSFixedString_ctor_void(String* str);
extern "C" void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* target, Error* error, int mode);
extern "C" void BSScript_ICachedErrorMessage_dtor(Error* error);
extern "C" void BSFixedString_dtor(String* str);

int lambda_42d55911_operator_call(Worker* worker, Param* param)
{
    void* first = param->unk00;
    if (first == 0)
        return 1;

    if (BSScript_Object_GetHandle(first) != worker->unk10)
        return 1;

    if (BSFixedString_QLength(worker->unk18) != 0) {
        if (!BSScript_IsTypeOrParentType(worker->unk18, param->unk00))
            return 1;
    }

    Frame frame;

    void* v0 = worker->unk00;
    VirtualTarget* v4 = worker->unk20;
    frame.captured.unk10 = param;
    frame.captured.unk00 = v0;
    void* v1 = worker->unk08;
    frame.captured.unk20 = v4;
    frame.captured.unk08 = v1;
    void* v3 = worker->unk28;
    frame.captured.unk18 = v3;

    void* target = v4->unk190();
    BSScript_ICachedErrorMessage_ctor(&frame.error);
    frame.error.vtable = BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_vftable;
    frame.error.captured = &frame.captured;
    BSFixedString_ctor_void(&frame.str);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(target, &frame.error, 0);
    BSFixedString_dtor(&frame.str);
    BSScript_ICachedErrorMessage_dtor(&frame.error);

    return 1;
}
}   // namespace ns_lambda_42d55911_operator_call

// @f4 0x142796d90
namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_52f4adbe {
void BSCore_CreateThreadScrapFunction_lambda_52f4adbe(void* apThis);

void* BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_52f4adbe(void* apThis)
{
	BSCore_CreateThreadScrapFunction_lambda_52f4adbe(apThis);
	return apThis;
}
}   // namespace ns_BSTThreadScrapFunction_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_lambda_52f4adbe

// @f4 0x142796de0
namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BSScriptInternalEventRelay {
void std_Func_class_Do_alloc_lambda_52f4adbe_BSTThreadScrapSTLAllocator_void(void* result, void* source, void* extra);

// Builds the result from the fourth argument and a scratch value in the third argument's slot.
void* std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BSScriptInternalEventRelay(void* result, void* unused1, void* unused2, void* source)
{
    char scratch;
    std_Func_class_Do_alloc_lambda_52f4adbe_BSTThreadScrapSTLAllocator_void(result, source, &scratch);
    return result;
}
}   // namespace ns_std_function_bool_cdecl_BSScrapArray_BSScript_Variable_ctor_BSScriptInternalEventRelay

// @f4 0x142796e30
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay {
// Pooled key handle: equality compares the pointers; destroyed out of line.  src: reasoned (layout from use)
struct ScatterTableKey {
    bool operator==(const ScatterTableKey& other) const { return data == other.data; }
    const void* data;
};
extern void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(ScatterTableKey* key);

struct ScatterTableEntry
{
    ScatterTableKey key;
    uint64_t value;
    ScatterTableEntry* next;
};

struct ScatterTable
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
};

// src: reasoned name (BSTScatterTable remove keyed by a pooled handle: finds the key in its bucket chain, unlinks and destroys the entry)
bool ScatterTable_Remove(ScatterTable* table, ScatterTableEntry* entries, uint32_t hash, const ScatterTableKey* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    ScatterTableEntry* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(&entry->key);
                    } else {
                        entry->next = 0;
                        BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(&entry->key);
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay

// @f4 0x1427971b0
namespace ns_BSTSetBase_ForEach_lambda_42d55911 {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int lambda_42d55911_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_lambda_42d55911(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = lambda_42d55911_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_lambda_42d55911

// @f4 0x142797250
namespace ns_BSTSetBase_ForEach_lambda_abf463d3 {
// One slot in the object scatter table. A null pNext marks an empty slot.
struct ScriptObjectSetEntry {
    void* value;
    ScriptObjectSetEntry* pNext;
};

// Header of the set's scatter table.
struct ScriptObjectSet {
    char pad0[0xc];
    uint32_t uiSize;
    char pad1[0x18];
    ScriptObjectSetEntry* pTable;
};

int lambda_abf463d3_operator_call(void* functor, ScriptObjectSetEntry* element);

// BSTSetBase<...>::ForEach<lambda> // src: PDB 1.10.155
void BSTSetBase_ForEach_lambda_abf463d3(ScriptObjectSet* aSet, void* aFunctor) {
    ScriptObjectSetEntry* pTable = aSet->pTable;
    ScriptObjectSetEntry* last = nullptr;
    ScriptObjectSetEntry* it = nullptr;
    ScriptObjectSetEntry* end = nullptr;
    if (pTable != nullptr) {
        it = aSet->pTable;
        end = &pTable[aSet->uiSize];
        while (it < end ? it->pNext == nullptr : false)
            ++it;
    }
    if (aSet->pTable != nullptr)
        last = &pTable[aSet->uiSize];
    int keepGoing = 1;
    while (it != last) {
        if (keepGoing != 1)
            break;
        keepGoing = lambda_abf463d3_operator_call(aFunctor, it);
        do
            ++it;
        while (it < end && it->pNext == nullptr);
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_abf463d3

// @f4 0x142797310
namespace ns_BSTSetBase_ForEach_BSScript_Internal_SaveTargetFunctor {
struct Slot {
    uint64_t field_00;
    void* key;
};

static bool IsEmpty(const Slot* current, const Slot* end) { return current < end && current->key == 0; }

struct Table {
    uint64_t field_00;
    uint32_t field_08;
    uint32_t count;
    uint64_t field_10;
    uint64_t field_18;
    uint64_t field_20;
    Slot* slots;
};

extern int BSScript_Internal_SaveTargetFunctor_operator_call(void* context, Slot* slot);
int BSTSetBase_ForEach_BSScript_Internal_SaveTargetFunctor(Table* table, void* context) {
    Slot* begin = table->slots;
    Slot* current = nullptr;
    Slot* end = nullptr;
    if (begin != nullptr) {
        end = begin + table->count;
        current = begin;
        while (IsEmpty(current, end))
            ++current;
    }
    Slot* last = nullptr;
    if (begin != nullptr) {
        last = begin + table->count;
    }
    int result = 1;
    while (current != last && result == 1) {
        result = BSScript_Internal_SaveTargetFunctor_operator_call(context, current);
        do {
            ++current;
        } while (current < end && current->key == 0);
    }
    return result;
}
}   // namespace ns_BSTSetBase_ForEach_BSScript_Internal_SaveTargetFunctor

// @f4 0x1427973b0
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_035a5b9a {
int lambda_035a5b9a_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_lambda_035a5b9a(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = lambda_035a5b9a_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_035a5b9a

// @f4 0x142797450
namespace ns_BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_42d55911_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_42d55911_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay

// @f4 0x1427974f0
namespace ns_BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay_2 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int lambda_abf463d3_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay_2(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = lambda_abf463d3_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay_2

// @f4 0x142797590
namespace ns_BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay_3 {
struct Slot {
    void* key;
    void* next;
};

struct SlotTable {
    uint32_t field_0;
    uint32_t count;
    uint8_t field_8[0x18];
    Slot* slots;
};

static bool IsEmptySlot(const Slot* current, const Slot* limit) { return current < limit && current->next == 0; }

struct SlotIterator {
    Slot* current;
    Slot* limit;

    explicit SlotIterator(const SlotTable* table)
    {
        current = 0;
        limit = 0;
        if (table->slots) {
            current = table->slots;
            limit = table->slots + table->count;
            while (IsEmptySlot(current, limit))
                ++current;
        }
    }

    void advance()
    {
        do {
            ++current;
        } while (current < limit && current->next == 0);
    }
};

extern int BSScript_Internal_SaveTargetFunctor_operator_call(void* context, Slot* slot);

// Calls a function on each occupied slot of a table until one returns something other than 1.
void BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay_3(SlotTable* table, void** context)
{
    SlotIterator iterator(table);
    Slot* end = 0;
    if (table->slots) {
        end = table->slots + table->count;
    }
    int result = 1;
    for (; iterator.current != end && result == 1; iterator.advance()) {
        result = BSScript_Internal_SaveTargetFunctor_operator_call(*context, iterator.current);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScriptInternalEventRelay_3

// @f4 0x142797630
namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_Internal_EventRelay_PreSaveRelayFunctor {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

// One entry of the array: a value plus the object it publishes.  src: reasoned name
struct Entry {
    unsigned char unknown00[0x10];
    void* object;  // +0x10
};

// The array the entries live in.  src: reasoned name
class EntryArray {
public:
    unsigned char unknown00[4];
    uint32_t count;    // +0x04
    unsigned char unknown08[0x18];
    Entry* entries;    // +0x20
};

// The object the entries are handed to; the target is its twentieth virtual
// function.  src: reasoned name
struct EntrySinkVtbl {
    void* pUnk00[0x14];                    // 0x00
    void* (*GetTarget)(void* apSink);      // 0xa0
};

struct EntrySink {
    EntrySinkVtbl* vtbl;  // +0x00
};

struct EntryVisitor {
    EntrySink* sink;  // +0x00
};

extern "C" void BSScript_Internal_WritableStringTable_AddToStringTable(void* apTarget, Entry* apEntry);

// True while there is more of the array to scan and the entry is unset.
// src: reasoned name
inline bool EntryArray_MoreToSkip(Entry* apEntry, Entry* apEnd)
{
    return apEntry < apEnd && !apEntry->object;
}

// Hands every published entry to the visitor's current target.  src: reasoned name
void EntryArray_Publish(EntryArray* self, EntryVisitor* apVisitor)
{
    Entry* end = 0;
    Entry* it = 0;
    Entry* skipEnd = 0;
    if (self->entries)
    {
        it = self->entries;
        skipEnd = self->entries + self->count;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
    if (self->entries)
        end = self->entries + self->count;
    while (it != end)
    {
        BSScript_Internal_WritableStringTable_AddToStringTable(apVisitor->sink->vtbl->GetTarget(apVisitor->sink), it);
        ++it;
        while (EntryArray_MoreToSkip(it, skipEnd))
            ++it;
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_Internal_EventRelay_PreSaveRelayFunctor

// @f4 0x1427976e0
namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_Internal_EventRelay_SaveRelayFunctor {
int BSScript_Internal_EventRelay_SaveRelayFunctor_operator_call(void* context, void* key, void* value);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

static bool IsEmpty(const Entry* current, const Entry* limit) { return current < limit && current->field_10 == 0; }

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    uint64_t field_18;
    Entry* entries;

    Entry* end() const
    {
        return entries ? entries + count : 0;
    }
};

// Calls a function on each occupied entry until it returns something other than one.
void BSTScatterTableBase_ForEachImpl_BSScript_Internal_EventRelay_SaveRelayFunctor(Table* table, void* context)
{
    Entry* current = 0;
    Entry* limit = 0;
    if (table->entries) {
        current = table->entries;
        limit = table->entries + table->count;
        while (IsEmpty(current, limit))
            ++current;
    }
    Entry* end = table->end();
    int result = 1;
    while (current != end && result == 1) {
        result = BSScript_Internal_EventRelay_SaveRelayFunctor_operator_call(context, current, &current->field_08);
        do {
            ++current;
        } while (current < limit && current->field_10 == 0);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_BSScript_Internal_EventRelay_SaveRelayFunctor

// @f4 0x142797780
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay {
struct Value { void* object; };
void BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(Value* destination, Value* source);

struct Entry
{
    const void* key;
    Value value;
    Entry* next;
};

struct ScatterTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    Entry* sentinel;

    Entry* Find(Entry* entries, uint32_t hash, const void* const& key) const
    {
        Entry* found = 0;
        if (entries)
        {
            Entry* entry = entries + (static_cast<size_t>(hash) & (capacity - 1));
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay(Entry* entries, uint32_t hash, const void* const& key, Value* result);
};

bool ScatterTable::BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay(Entry* entries, uint32_t hash, const void* const& key, Value* result)
{
    Entry* entry = Find(entries, hash, key);
    bool found = entry != 0;
    if (found)
        BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(result, &entry->value);
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay

// @f4 0x1427977f0
namespace ns_BSScript_ErrorLogger_PostError_lambda_3a5d9d4f {
extern char BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_vftable;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor_void(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError_lambda_3a5d9d4f(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_vftable;
    message.lambda = lambda;
    BSFixedString_ctor_void(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError_BSScript_ICachedErrorMessage_BSScript_ErrorLogger_Severity(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace ns_BSScript_ErrorLogger_PostError_lambda_3a5d9d4f

// @f4 0x142797870
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay {
struct FixedStr {
    void* pData;
};

struct RefObj {
    volatile long refCount;
};

struct SmartPtr {
    RefObj* ptr;
    __forceinline SmartPtr(const SmartPtr& other) : ptr(other.ptr) {
        if (other.ptr) {
            _InterlockedIncrement(&other.ptr->refCount);
        }
    }
};

extern "C" {
void BSFixedString_ctor_BSFixedString(FixedStr* dst, const FixedStr* src);
void BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(SmartPtr* dst, const SmartPtr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_BSScriptInternalEventRelay(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const SmartPtr* value);

struct ScatterEntry {
    FixedStr key;
    SmartPtr value;
    ScatterEntry* next;

    __forceinline ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const SmartPtr& newValue)
        : value(newValue) {
        BSFixedString_ctor_BSFixedString(&key, &newKey);
        next = nextEntry;
    }
};

struct FixedStrWrap {
    void* pData;
    __forceinline FixedStrWrap(const FixedStrWrap& o) {
        BSFixedString_ctor_BSFixedString((FixedStr*)this, (const FixedStr*)&o);
    }
};

struct ScatterEntryB {
    FixedStrWrap key;
    SmartPtr value;
    ScatterEntryB* next;

    __forceinline ScatterEntryB(ScatterEntryB* nextEntry, const FixedStrWrap& newKey, const SmartPtr& newValue)
        : key(newKey), value(newValue), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntryB* BSTScatterTableKernel_GetNewEntry_BSScriptInternalEventRelay(ScatterTable* table, ScatterEntryB* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntryB* sentinel;
    bool BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value);
};

// src: PC_PDB_2019 0x14133c5b0
bool ScatterTable::BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(ScatterEntryB* entries, uint32_t hash, const FixedStrWrap* key, const SmartPtr* value) {
    bool result = false;
    if (entries) {
        ScatterEntryB* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntryB(sentinel, *key, *value);
            --freeCount;
            result = true;
        } else {
            ScatterEntryB* cur = entry;
            do {
                if (cur->key.pData == key->pData) {
                    BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(&cur->value, value);
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntryB* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptInternalEventRelay(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key.pData, 0);
                    ScatterEntryB* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_BSScriptInternalEventRelay((ScatterEntry*)freeEntry, (ScatterEntry*)entry->next, (const FixedStr*)key, value);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntryB), entry, sizeof(ScatterEntryB));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_BSScriptInternalEventRelay((ScatterEntry*)entry, (ScatterEntry*)sentinel, (const FixedStr*)key, value);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay

// @f4 0x1427979f0
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalEventRelay {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_BSScriptInternalEventRelay(ScatterTable* table);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSScriptInternalEventRelay(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSScriptInternalEventRelay(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalEventRelay

// @f4 0x142797bb0
namespace ns_BSTDefaultScatterTable_ctor_BSScriptInternalEventRelay {
void BSTScatterTableBase_ctor_BSScriptInternalEventRelay(void* apThis);

void* BSTDefaultScatterTable_ctor_BSScriptInternalEventRelay(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptInternalEventRelay(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScatterTable_ctor_BSScriptInternalEventRelay

// @f4 0x142797bd0
namespace ns_BSTHashMap_ctor_BSScriptInternalEventRelay {
void BSTScatterTableBase_ctor_BSScriptInternalEventRelay(void*);

void* BSTHashMap_ctor_BSScriptInternalEventRelay(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptInternalEventRelay(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMap_ctor_BSScriptInternalEventRelay

// @f4 0x142797bf0
namespace ns_BSTHashMapBase_ctor_BSScriptInternalEventRelay {
void BSTScatterTableBase_ctor_BSScriptInternalEventRelay(void*);

void* BSTHashMapBase_ctor_BSScriptInternalEventRelay(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSScriptInternalEventRelay(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptInternalEventRelay

// @f4 0x142797c10
namespace ns_BSTScatterTable_ctor_BSScriptInternalEventRelay {
void BSTScatterTableBase_ctor_BSScriptInternalEventRelay(void* apThis);

void* BSTScatterTable_ctor_BSScriptInternalEventRelay(void* apThis)
{
	BSTScatterTableBase_ctor_BSScriptInternalEventRelay(apThis);
	return apThis;
}
}   // namespace ns_BSTScatterTable_ctor_BSScriptInternalEventRelay

// @f4 0x142797c30
namespace ns_BSTScatterTableBase_ctor_BSScriptInternalEventRelay {
extern char BSTScatterTableKernel_deadbeef_413;
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* manager, void* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

struct Entry {
    uint64_t field_00;
    uint64_t field_08;
    void* field_10;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t capacity;
    uint32_t mask;
    void* field_10;
    uint64_t field_18;
    Entry* entries;
};

// Constructs a table with a power-of-two capacity and an entry array.
Table* BSTScatterTableBase_ctor_BSScriptInternalEventRelay(Table* table, uint32_t requested)
{
    uint32_t capacity;
    if (requested != 0) {
        capacity = 1;
        uint32_t steps = 31;
        while (capacity < requested) {
            if (steps-- == 0)
                break;
            capacity += capacity;
        }
    } else {
        capacity = 0;
    }
    table->count = capacity;
    table->capacity = capacity;
    table->mask = capacity;
    table->field_10 = &BSTScatterTableKernel_deadbeef_413;
    Entry* entries;
    if (requested != 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        entries = static_cast<Entry*>(MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, capacity * sizeof(Entry), 0, false));
    } else {
        entries = 0;
    }
    table->entries = entries;
    if (requested != 0 && entries != 0) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                entry->field_10 = 0;
                --remaining;
                ++entry;
            } while (remaining != 0);
        }
    }
    return table;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSScriptInternalEventRelay

// @f4 0x142797d10
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScriptInternalEventRelay {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

TargetObject* BSTScatterTableDefaultKVStorage_ctor_BSScriptInternalEventRelay(TargetObject* object, void* context, void** source)
{
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    return object;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSScriptInternalEventRelay

// @f4 0x142797d50
namespace ns_BSTScatterTableEntry_ctor_BSScriptInternalEventRelay {
void BSFixedString_ctor_BSFixedString(char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSTScatterTableEntry_ctor_BSScriptInternalEventRelay(char* arg0, char* arg1, char* arg2, char* arg3)
{
    BSFixedString_ctor_BSFixedString(arg0, arg2);
    char* value2 = *reinterpret_cast<char**>(arg3);
    *reinterpret_cast<char**>((arg0 + 0x8)) = value2;
    char* value3 = *reinterpret_cast<char**>(arg3);
    if (value3 != 0) {
        long value4 = _InterlockedIncrement(reinterpret_cast<long*>(value3));
    }
    *reinterpret_cast<char**>((arg0 + 0x10)) = arg1;
    return arg0;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSScriptInternalEventRelay

// @f4 0x142797e50
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_ctor {
extern void* BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_vftable[];
void BSScript_ICachedErrorMessage_ctor(void* apThis);
void BSFixedString_ctor_void(void* apMember);

void** BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_ctor(void** apThis, void* apValue)
{
	BSScript_ICachedErrorMessage_ctor(apThis);
	apThis[1] = apValue;
	*apThis = BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_vftable;
	BSFixedString_ctor_void(apThis + 2);
	return apThis;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_ctor

// @f4 0x142797f70
namespace ns_BSScript_Internal_EventRelay_RemoveObjectFunctor_ctor {
void BSScript_Object_IncRef(void* ptr);

struct RefPtr {
    void* pointee;
};

RefPtr* BSScript_Internal_EventRelay_RemoveObjectFunctor_ctor(RefPtr* self, const RefPtr* rhs)
{
    self->pointee = rhs->pointee;
    if (rhs->pointee)
        BSScript_Object_IncRef(rhs->pointee);
    return self;
}
}   // namespace ns_BSScript_Internal_EventRelay_RemoveObjectFunctor_ctor

// @f4 0x142797ff0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_dtor {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_dtor

// @f4 0x142798040
namespace ns_BSScript_Internal_EventRelay_RemoveObjectFunctor_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

int BSScript_Object_DecRef(void* object);
void BSScript_Object_dtor(void* object);

// Releases the held object (BSScript_Object_DecRef); when that was the last reference, destroys it (BSScript_Object_dtor) and frees it on the engine heap.
void BSScript_Internal_EventRelay_RemoveObjectFunctor_dtor(void** holder)
{
    void* object = *holder;
    if (object && !BSScript_Object_DecRef(object)) {
        BSScript_Object_dtor(object);
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, false);
    }
}
}   // namespace ns_BSScript_Internal_EventRelay_RemoveObjectFunctor_dtor

// @f4 0x1427980a0
namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalEventRelay {
// BSTScatterTableEntry_operator_assign_BSScriptInternalEventRelay: copy-assign a 24-byte record.  The first member is assigned through its
// ref-counted string operator=, the second through its shared-pointer assignment, and the
// trailing 64-bit value is copied directly.

struct RefStringField {
    void BSFixedString_operator_assign_BSFixedString(const RefStringField& other);
    void* data;
};

struct SharedPtrField {
    void BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(const SharedPtrField& other);
    void* ptr;
};

struct Record {
    RefStringField first;    // 0x00
    SharedPtrField second;   // 0x08
    uint64_t third;          // 0x10
};

Record* BSTScatterTableEntry_operator_assign_BSScriptInternalEventRelay(Record* self, const Record* src) {
    self->first.BSFixedString_operator_assign_BSFixedString(src->first);
    self->second.BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(src->second);
    self->third = src->third;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_operator_assign_BSScriptInternalEventRelay

// @f4 0x1427980e0
namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalEventRelay {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler;

struct SharedBlock {
    int32_t refCount;
    int32_t field_04;
    int32_t field_08;
    int32_t field_0c;
    uint8_t payload[1];
};

void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(void* payload, void* info, bool flag);
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Assigns a counted reference, releasing the previous target and freeing it when its count reaches zero.
SharedBlock** BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(SharedBlock** self, SharedBlock** source)
{
    SharedBlock* block = *source;
    SharedBlock* previous = *self;
    if (block != previous) {
        if (block)
            _InterlockedIncrement(reinterpret_cast<long*>(&block->refCount));
        *self = block;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(previous->payload, &BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, previous, 0);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScriptInternalEventRelay

// @f4 0x142798160
namespace ns_BSTSmartPointer_operator_assign_BSScript_Internal_EventRelay_TargetList {
// BSTSmartPointer_operator_assign_BSScript_Internal_EventRelay_TargetList: assigns a raw pointer to a counted pointer: the new object gains a reference first; when the old one
// loses its last reference it is deleted (its destructor empties its table, handing each entry to BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler and
// releasing the entry block; the memory goes back to the heap). The pointer, the object and its table are private
// stand-ins (the count at +0); MemoryManager::Deallocate is bound by name.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

typedef void (*EntryCallback)(void* key, void* value);

void BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler(void* key, void* value);   // destroys one entry

struct EntryTable
{
    void BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(EntryCallback callback, bool release);   // empties the table

    uint8_t unknown000[0x8];
};

struct CountedObject
{
    ~CountedObject() { table.BSTScatterTableBase_KillTable_BGSGameScriptCombatEventHandler(BSTScatterTableKernel_NoOpFunctor_BGSGameScriptCombatEventHandler, true); }

    static void operator delete(void* pointer) { GetMemoryManager().Deallocate(pointer, false); }

    long refCount;
    uint8_t unknown004[0xc];
    EntryTable table;
};

class CountedPointer
{
public:
    CountedPointer& BSTSmartPointer_operator_assign_BSScript_Internal_EventRelay_TargetList(CountedObject* ptr);

    CountedObject* _ptr;
};

CountedPointer& CountedPointer::BSTSmartPointer_operator_assign_BSScript_Internal_EventRelay_TargetList(CountedObject* ptr)
{
    CountedObject* old = _ptr;
    if (ptr != old)
    {
        if (ptr)
            _InterlockedIncrement(&ptr->refCount);
        _ptr = ptr;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return *this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSScript_Internal_EventRelay_TargetList

// @f4 0x142798300
namespace ns_BSScript_Internal_SaveTargetFunctor_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    Object4* m0; // +0x0
    Object3* m8; // +0x8
    uint8_t m10; // +0x10
    unsigned int BSScript_Internal_SaveTargetFunctor_operator_call(Object2* apArg2);
};

struct Object2
{
    void* m0; // +0x0
};

struct Object3
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void* vf8(void*);
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual uint32_t vf5(int, void*);
    uint8_t pad8[0x8];
    Object5* m10; // +0x10
    unsigned char m18; // +0x18
};

struct Object5
{
    uint8_t pad0[0x10];
    Object6* m10; // +0x10
};

struct Object6
{
    void* __restrict m0; // +0x0
};

int BSStorage_PrepareStreamBuffer(void*, int);

unsigned int Object::BSScript_Internal_SaveTargetFunctor_operator_call(Object2* apArg2)
{
    void* tmp;
    int value5;
    Object4* value;
    Object5* value2;
    void* value3;
    if (this->m10 != 0) {
        tmp = this->m8->vf8(apArg2->m0);
        value = this->m0;
        if (value->m18 != 0 && value->m10 != 0)
        {
            if ((BSStorage_PrepareStreamBuffer(value, 8 + 0)) != 0)
            {
                goto L_82;
            }
            value2 = value->m10;
            value3 = value->m10->m10;
            value->m10->m10->m0 = tmp;
            (*(__int64*)&value2->m10) += 8;
            value5 = 1 + 0;
            goto L_84;
        }
        if ((value->vf5(8, &tmp)) != 0)
        {
            goto L_82;
        }
        std::atomic_signal_fence(std::memory_order_seq_cst);
        value5 = 1;
        goto L_84;
    }
    L_82: ;
    value5 = 0;
    L_84: ;
    this->m10 = value5;
    return ((uint8_t)value5 != 0);
}
}   // namespace ns_BSScript_Internal_SaveTargetFunctor_operator_call

// @f4 0x1427983a0
namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalEventRelay {
extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void MemoryManager_Deallocate(void* manager, void* block, bool alignedBlock);
void BSFixedString_dtor(void* string) throw();   // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(void* message);  // BSScript::Internal::CachedErrorMessage destructor

struct BSFixedString
{
    ~BSFixedString() { BSFixedString_dtor(this); }

    const char* data;
};

// src: RTTI. BSScript::Internal::CachedErrorMessage, the base of every CachedErrorMessageImpl<>.
class __declspec(novtable) CachedErrorMessage
{
public:
    virtual ~CachedErrorMessage() { BSScript_ICachedErrorMessage_dtor(this); }

    void* storage;  // 08
};

// src: RTTI. BSScript::Internal::CachedErrorMessageImpl<lambda_3a5d9d4ffdb182da59eac70a88bd4d9a>; the lambda
// captures a single BSFixedString by value.
class CachedErrorMessageImpl_3a5d9d4f : public CachedErrorMessage
{
public:
    CachedErrorMessageImpl_3a5d9d4f* ScalarDeletingDestructor(unsigned int flags);

    static void operator delete(void* block)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }

    BSFixedString capturedName;  // 10
};

// src: RTTI. CachedErrorMessageImpl<lambda_3a5d9d4f...>, virtual slot 0 (scalar deleting destructor).
CachedErrorMessageImpl_3a5d9d4f* CachedErrorMessageImpl_3a5d9d4f::ScalarDeletingDestructor(unsigned int flags)
{
    this->CachedErrorMessageImpl_3a5d9d4f::~CachedErrorMessageImpl_3a5d9d4f();
    if (flags & 1)
        operator delete(this);
    return this;
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_scalar_deleting_dtor_BSScriptInternalEventRelay

// @f4 0x142798410
namespace ns_std_Func_impl_scalar_deleting_dtor_BSScriptInternalEventRelay {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t std_Func_base_vftable_9[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* std_Func_impl_scalar_deleting_dtor_BSScriptInternalEventRelay(void** self, uint32_t flags) {
    *self = std_Func_base_vftable_9;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_std_Func_impl_scalar_deleting_dtor_BSScriptInternalEventRelay

// @f4 0x142798470
namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalEventRelay {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BSScriptInternalEventRelay(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BSScriptInternalEventRelay

// @f4 0x142798540
namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalEventRelay {
struct TargetObject
{
    uint8_t unknown000[0x8];
    void* unknown008;
    void* unknown010;
};

void BSFixedString_ctor_BSFixedString(TargetObject* object, void* context);

extern "C" long _InterlockedIncrement(long* addend);

void BSTScatterTableKernel_ConstructEntry_BSScriptInternalEventRelay(TargetObject* object, void* value, void* context, void** source)
{
    if (object == NULL)
        return;
    BSFixedString_ctor_BSFixedString(object, context);
    object->unknown008 = *source;
    if (*source != NULL)
        _InterlockedIncrement((long*)*source);
    object->unknown010 = value;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BSScriptInternalEventRelay

// @f4 0x142798600
namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay_2 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSScriptInternalEventRelay_2

// @f4 0x142798660
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalEventRelay {
struct HashEntry {
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field_00;
    uint32_t capacity;
    uint64_t field_08;
    HashEntry* sentinel;
    uint64_t field_18;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(void* destination, void* source);

// Looks up a key in a chained hash table and copies the found value to the destination.
bool BSTScatterTableBase_GetAtImpl_BSScriptInternalEventRelay(HashTable* table, uint64_t* key, void* destination)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);

    HashEntry* found = 0;
    if (table->entries) {
        HashEntry* entry = &table->entries[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }

    bool result = found != 0;
    if (result)
        BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(destination, &found->value);
    return result;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptInternalEventRelay

// @f4 0x142798700
namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_GetErrorMsg {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern StringHandle BSFixedString_QEmptyString_empty;
extern char string_2;
extern void atexit_BSFixedString_QEmptyString_empty();

void BSFixedString_ctor_char(StringHandle* handle, const char* text);
void atexit_atonexit(void (*function)());
void lambda_3a5d9d4f_operator_call(void* owner, StringHandle* name);
void* BSFixedString_operator_assign_BSFixedString(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((BSFixedString_QEmptyString_local_static_guard & 1) == 0) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, &string_2);
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    if (object->name.field_0 == BSFixedString_QEmptyString_empty.field_0) {
        lambda_3a5d9d4f_operator_call(object->owner, &object->name);
    }
    return BSFixedString_operator_assign_BSFixedString(destination, &object->name);
}
}   // namespace ns_BSScript_Internal_CachedErrorMessageImpl_lambda_3a5d9d4f_GetErrorMsg

// @f4 0x142798780
namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalEventRelay {
// BSTScatterTableEntry<BSFixedString, BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>>: one slot of the hash table.
struct BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry {
    void* key;
    void* value;
    BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values BSTSmartPointer<BSScript::Internal::EventRelay::TargetList,BSTSmartPointerIntrusiveRefCount>: the counts of a hash table.
struct BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* GetNewEntry(BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntryKernel::GetNewEntry(BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* entries)
{
    BSFixedStringBSTSmartPointerBSScript_Internal_EventRelay_TargetListBSTSmartPointerIntrusiveRefCountEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BSScriptInternalEventRelay

// @f4 0x142798880
namespace ns_BSTScatterTableBase_Rehash_BSScriptInternalEventRelay {
struct MemoryManager
{
	uint8_t unk00[0x10];
};

struct ScatterEntry
{
	void* key;
	void* value;
	ScatterEntry* next;
};

struct ScatterTable
{
	uint32_t unk00;
	uint32_t capacity;
	uint32_t freeCount;
	uint32_t freeOffset;
	ScatterEntry* sentinel;
	void* unk18;
	ScatterEntry* entries;
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);
void BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, ScatterEntry* entry);

// Doubles the table (8 entries when empty) and re-inserts every used entry.
void BSTScatterTableBase_Rehash_BSScriptInternalEventRelay(ScatterTable* table)
{
	uint32_t oldCapacity = table->capacity;
	ScatterEntry* oldEntries = table->entries;
	uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : 8;
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	ScatterEntry* entries = static_cast<ScatterEntry*>(
		MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, newCapacity * sizeof(ScatterEntry), 0, false));
	table->capacity = newCapacity;
	table->freeCount = newCapacity;
	table->entries = entries;
	table->freeOffset = newCapacity;
	if (entries)
	{
		ScatterEntry* slot = entries;
		for (uint32_t n = newCapacity; n != 0; --n)
		{
			slot->next = NULL;
			++slot;
		}
	}
	if (!oldEntries)
		return;
	ScatterEntry* entry = oldEntries;
	uint32_t remaining = oldCapacity;
	while (remaining)
	{
		--remaining;
		if (entry->next)
		{
			uint32_t hash;
			BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, entry->key, 0);
			BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay_2(table, table->entries, hash, entry);
		}
		++entry;
	}
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
}
}   // namespace ns_BSTScatterTableBase_Rehash_BSScriptInternalEventRelay

// @f4 0x142798990
namespace ns_BSTHashMapBase_Remove_BSScriptInternalEventRelay {
struct UnkTable
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner
{
    uint64_t unk00;
    UnkTable table;
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay(UnkTable* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove_BSScriptInternalEventRelay(UnkOwner* owner, uint64_t* key)
{
    UnkTable* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay(table, table->unk20, hash, key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BSScriptInternalEventRelay

// @f4 0x1427989e0
namespace ns_BSTScatterTableKernel_Remove_BSScriptInternalEventRelay {
// Removes a key from the chain of its bucket in a scatter table, for callers that do not want the removed key and
// value back; returns whether the key was there.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

// A BSTScatterTable keyed by 32-bit values; a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Pair
    {
        uint32_t key;
        uint64_t value;
    };

    struct Entry
    {
        Pair pair;
        Entry* next;
    };

    // The last argument receives the removed key and value (this callee does not fill it).
    bool BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay(Entry* table, uint32_t hash, const uint32_t& key, Pair& removed);
    bool BSTScatterTableKernel_Remove_BSScriptInternalEventRelay(Entry* table, uint32_t hash, const uint32_t& key);
};

bool ScatterTable::BSTScatterTableKernel_Remove_BSScriptInternalEventRelay(Entry* table, uint32_t hash, const uint32_t& key)
{
    Pair removed;
    return BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay(table, hash, key, removed);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BSScriptInternalEventRelay

// @f4 0x142798a00
namespace ns_BSTScatterTableBase_RemoveAtImpl_BSScriptInternalEventRelay {
extern "C" {
    void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, int seed);
    void BSFixedString_operator_assign_BSFixedString(void* dst, const void* src);
    void BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(void* dst, const void* src);
    void BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(void* slot);
}

struct Entry {
    uint64_t key;
    uint64_t val;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;
};


struct Table {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    Entry* sentinel;
    uint64_t pad18;
    Entry* entries;

    // src: reasoned name
    Iter ScatterTable_Erase(Iter pos);
};


// Erases an occupied entry from a 24-byte scatter-table and returns the next valid iterator.
Iter Table::ScatterTable_Erase(Iter pos)
{
    Entry* cur = pos.cur;
    if (cur) {
        Entry* next = cur->next;
        if (next) {
            Entry* toFree;
            if (next == sentinel) {
                uint32_t h;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&h, cur->key, 0);
                Entry* bucket = &entries[h & (capacity - 1)];
                if (bucket != cur) {
                    if (bucket->next != cur) {
                        do {
                            bucket = bucket->next;
                        } while (bucket->next != cur);
                    }
                    bucket->next = sentinel;
                }
                toFree = cur;
                ++cur;
            } else {
                BSFixedString_operator_assign_BSFixedString(cur, next);
                BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(&cur->val, &next->val);
                cur->next = next->next;
                if (next < cur) {
                    ++cur;
                }
                toFree = next;
            }
            toFree->next = NULL;
            BSTScatterTableDefaultKVStorage_dtor_BSScriptInternalVirtualMachine_3(toFree);
            ++freeCount;
        }
        bool go = true;
        Entry* end = pos.end;
        while (go) {
            if (cur >= end || cur->next) {
                go = false;
            } else {
                ++cur;
            }
        }
    }
    Iter ret;
    ret.cur = cur;
    ret.end = pos.end;
    return ret;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BSScriptInternalEventRelay

// @f4 0x142798b00
namespace ns_BSTScatterTableBase_RemoveImpl_BSScriptInternalEventRelay {
struct HashMap
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay(HashMap* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl_BSScriptInternalEventRelay(HashMap* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt_BSScriptInternalEventRelay(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BSScriptInternalEventRelay

// @f4 0x142798b80
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSScriptInternalEventRelay {
void BSFixedString_operator_assign_BSFixedString(void* apThis, void* apOther);
void BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set_BSScriptInternalEventRelay(char* apThis, char* apOther)
{
	BSFixedString_operator_assign_BSFixedString(apThis, apOther);
	BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(apThis + 8, apOther + 8);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSScriptInternalEventRelay

// @f4 0x142798bb0
namespace ns_BSTScatterTableDefaultKVStorage_Set_BSScriptInternalEventRelay_2 {
void BSFixedString_operator_assign_BSFixedString(void* apThis, void* apOther);
void BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(void* apThis, void* apOther);

void BSTScatterTableDefaultKVStorage_Set_BSScriptInternalEventRelay_2(char* apThis, void* apA, void* apB)
{
	BSFixedString_operator_assign_BSFixedString(apThis, apA);
	BSTSmartPointer_operator_assign_BSScriptInternalEventRelay(apThis + 8, apB);
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_Set_BSScriptInternalEventRelay_2

// @f4 0x142798bf0
namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay_2 {
struct ScatterEntry
{
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSScriptInternalEventRelay(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSScriptInternalEventRelay(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay_2

// @f4 0x142798d40
namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalEventRelay_2 {
struct ScatterTable;

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(unsigned int* hash, const void* key, unsigned int seed);
extern bool BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(ScatterTable* table, void* entries, unsigned int hash, const void** key,
                          void* value, bool* existed);
extern void BSTScatterTableBase_Rehash_BSScriptInternalEventRelay(ScatterTable* table);

struct ScatterTable {
    char header[0x20];
    void* entries;
};

// src: reasoned name (hash the key, insert, grow the table until the insert succeeds)
void ScatterTable_Insert(ScatterTable* table, const void** key, void* value)
{
    unsigned int hashOut;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashOut, *key, 0);
    unsigned int hash = hashOut;
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BSScriptInternalEventRelay(table, table->entries, hash, key, value, &existed)) {
        BSTScatterTableBase_Rehash_BSScriptInternalEventRelay(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSScriptInternalEventRelay_2

// @f4 0x142798ef0
namespace ns_std_Func_impl_Copy_BSScriptInternalEventRelay {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_207;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_52f4adbe_Copy(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_207;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Copy_BSScriptInternalEventRelay

// @f4 0x142798f90
namespace ns_std_Func_impl_Delete_this_BSScriptInternalEventRelay {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_52f4adbe...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int MemoryManager_Instance_uiinitFence;           // MemoryManager singleton init state
extern char MemoryManager_Instance_cbuffer;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda52f4adbeFuncImpl
{
    virtual Lambda52f4adbeFuncImpl* _Copy(void* where) = 0;
    virtual Lambda52f4adbeFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda52f4adbeFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda52f4adbeFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace ns_std_Func_impl_Delete_this_BSScriptInternalEventRelay

// @f4 0x142798ff0
namespace ns_std_Func_impl_Do_call_BSScriptInternalEventRelay {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_52f4adbe_operator_call(void*);

void std_Func_impl_Do_call_BSScriptInternalEventRelay(Object* apArg1)
{
    lambda_52f4adbe_operator_call(&apArg1->m8);
}
}   // namespace ns_std_Func_impl_Do_call_BSScriptInternalEventRelay

// @f4 0x142799000
namespace ns_std_Callable_base_lambda_52f4adbe_0_Get_BSScriptInternalEventRelay {
struct Holder;

Holder* std_Callable_base_lambda_52f4adbe_0_Get_BSScriptInternalEventRelay(Holder* self)
{
    return self;
}
}   // namespace ns_std_Callable_base_lambda_52f4adbe_0_Get_BSScriptInternalEventRelay

// @f4 0x142799010
namespace ns_std_Callable_base_lambda_52f4adbe_0_Get_BSScriptInternalEventRelay_2 {
void* std_Callable_base_lambda_52f4adbe_0_Get_BSScriptInternalEventRelay_2(void* self) {
    return self;
}
}   // namespace ns_std_Callable_base_lambda_52f4adbe_0_Get_BSScriptInternalEventRelay_2

// @f4 0x142799020
namespace ns_std_Func_impl_Get_BSScriptInternalEventRelay {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_BSScriptInternalEventRelay(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_std_Func_impl_Get_BSScriptInternalEventRelay

// @f4 0x142799030
namespace ns_std_Func_impl_Move_BSScriptInternalEventRelay {
// vtable of the _Func_impl for this lambda
extern const void* const std_Func_impl_vftable_207;

extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate_u_int64_u_int64(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        return ScrapHeap_Allocate_u_int64_u_int64(MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's five captures.
struct ScriptArrayCallbackImpl5 {
    const void* vtable;
    void* capture0;
    void* capture1;
    void* capture2;
    void* capture3;
    void* capture4;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_52f4adbee5e1ab1b20c95afc65b99ad1>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl5* ThreadScrapFunction_52f4adbe_Move(const ScriptArrayCallbackImpl5* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl5* copy = static_cast<ScriptArrayCallbackImpl5*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl5*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl5)));
    }
    if (copy) {
        copy->vtable = &std_Func_impl_vftable_207;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
        copy->capture2 = impl->capture2;
        copy->capture3 = impl->capture3;
        copy->capture4 = impl->capture4;
    }
    return copy;
}
}   // namespace ns_std_Func_impl_Move_BSScriptInternalEventRelay

// @f4 0x1427990d0
namespace ns_std_Func_impl_Target_type_BSScriptInternalEventRelay {
// src: reasoned name

extern unsigned char lambda_52f4adbe_RTTI_Type_Descriptor[];

void* std_Func_impl_Target_type_BSScriptInternalEventRelay()
{
    return lambda_52f4adbe_RTTI_Type_Descriptor;
}
}   // namespace ns_std_Func_impl_Target_type_BSScriptInternalEventRelay

// @f4 0x1427990e0
namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalEventRelay {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate_u_int64_u_int64(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_BSScriptInternalEventRelay(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 56;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    return ScrapHeap_Allocate_u_int64_u_int64(heap, bytes, 8);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_allocate_BSScriptInternalEventRelay

// @f4 0x142799130
namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalEventRelay {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalEventRelay(ScrapAllocator*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace ns_BSTThreadScrapSTLAllocator_deallocate_BSScriptInternalEventRelay

// @f4 0x142b494c0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptInternalEventRelay;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptInternalEventRelay, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay

// @f4 0x142b494f0
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptInternalEventRelay[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptInternalEventRelay, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay

// @f4 0x142b49520
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptInternalEventRelay;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptInternalEventRelay, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay

// @f4 0x142b49550
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptInternalEventRelay;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptInternalEventRelay, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay

// @f4 0x142b49580
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay

// @f4 0x142c07cd0
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptInternalEventRelay;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptInternalEventRelay); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptInternalEventRelay

// @f4 0x142c07ce0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptInternalEventRelay;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptInternalEventRelay); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptInternalEventRelay

// @f4 0x142c07cf0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptInternalEventRelay;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay() { BSFixedString_dtor(&sSelfVarNameC_BSScriptInternalEventRelay); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptInternalEventRelay

// @f4 0x142c07d00
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptInternalEventRelay;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay() { BSFixedString_dtor(&sStateVarNameC_BSScriptInternalEventRelay); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptInternalEventRelay

// @f4 0x142c07d10
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptInternalEventRelay
