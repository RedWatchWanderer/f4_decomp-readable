// Functions of bsscript/BSScriptBoundScript in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "BSIntrusiveRefCounted.h"
#include <stdint.h>
#include "BSScrapArray.h"
#include <string.h>
#include <stdlib.h>
#include <intrin.h>
#include <stddef.h>
#include "MemoryManager.h"

// @f4 0x1426fd2f0
namespace ns_BSScript_BoundScript_SimpleValue_ctor_BSScript_TypeInfo_RawType {
extern "C" void* BSFixedString_QEmptyString();
extern "C" void BSFixedString_ctor_BSFixedString(void* self, void* ptr);

struct Cls {
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    void* unk08;
    void* unk10;
};

extern "C" Cls* BSScript_BoundScript_SimpleValue_ctor_BSScript_TypeInfo_RawType(Cls* self, uint32_t mode)
{
    self->unk00 = static_cast<uint16_t>(mode);
    self->unk02 = 1;
    if (mode == 2) {
        void** slot = &self->unk08;
        if (slot != nullptr) {
            void* p = BSFixedString_QEmptyString();
            BSFixedString_ctor_BSFixedString(slot, p);
        }
    } else {
        self->unk10 = nullptr;
        self->unk08 = nullptr;
    }
    return self;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_ctor_BSScript_TypeInfo_RawType

// @f4 0x1426fd350
namespace ns_BSScript_BoundScript_SimpleValue_dtor {
// src: PC_PDB_2019 0x1426fd350
namespace BSScript
{
    class BoundScript
    {
    public:
        enum DiffType : unsigned int;

        class SimpleValue
        {
        public:
            ~SimpleValue();

        private:
            void DestructValue();

            unsigned int eType : 16;
            DiffType eDiffType : 16;
            __int64 data[2];
        };
    };
}

// src: PC_PDB_2019 0x1426fd350
BSScript::BoundScript::SimpleValue::~SimpleValue()
{
    DestructValue();
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_dtor

// @f4 0x1426fd5f0
namespace ns_BSScript_BoundScript_SimpleValue_operator_assign {
void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void*, void*);
void BSScript_BoundScript_SimpleValue_DestructValue(void*, void*);

void* BSScript_BoundScript_SimpleValue_operator_assign(void* apArg1, void* apArg2)
{
    if (apArg2 != apArg1)
    {
        BSScript_BoundScript_SimpleValue_DestructValue(apArg1, apArg2);
        if (apArg1 != 0)
        {
            BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(apArg1, apArg2);
        }
    }
    return apArg1;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_operator_assign

// @f4 0x1426fd680
namespace ns_BSScript_BoundScript_SimpleValue_FromNone {
struct Object {
    uint16_t kind;  // 00
};
void BSScript_BoundScript_SimpleValue_DestructValue(Object* object);

// Releases the contents (BSScript_BoundScript_SimpleValue_DestructValue) and resets the kind to 0.
void BSScript_BoundScript_SimpleValue_FromNone(Object* object)
{
    BSScript_BoundScript_SimpleValue_DestructValue(object);
    object->kind = 0;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_FromNone

// @f4 0x1426fd6a0
namespace ns_BSScript_BoundScript_SimpleValue_FromObjectHandle {
extern "C" {
    void BSScript_BoundScript_SimpleValue_DestructValue(void* self, void* arg);
}

struct TargetObject {
    uint16_t flags;
    uint8_t unk02[6];
    void* volatile unk08;
};

void BSScript_BoundScript_SimpleValue_FromObjectHandle(TargetObject* self, void* arg_rdx) {
    void* rdi = arg_rdx;
    TargetObject* rbx = self;

    BSScript_BoundScript_SimpleValue_DestructValue(rbx, rdi);

    rbx->flags = 1;
    rbx->unk08 = rdi;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_FromObjectHandle

// @f4 0x1426fd6e0
namespace ns_BSScript_BoundScript_SimpleValue_FromInt {
namespace BSScript
{
    class Variable
    {
    public:
        uint16_t type;
        uint16_t unk02;
        uint32_t unk04;
        union
        {
            int32_t i;
            uint32_t u;
            float f;
            bool b;
            void* p;
        } value;

        void BSScript_BoundScript_SimpleValue_DestructValue();

        void BSScript_BoundScript_SimpleValue_FromInt(int32_t newValue);
    };
}

// Releases the current contents, then holds an integer.
void BSScript::Variable::BSScript_BoundScript_SimpleValue_FromInt(int32_t newValue)
{
    BSScript_BoundScript_SimpleValue_DestructValue();
    type = 3;
    value.i = newValue;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_FromInt

// @f4 0x1426fd710
namespace ns_BSScript_BoundScript_SimpleValue_FromFloat {
struct Object;

struct Object
{
	unsigned short u0;
	char pad02[0x6];
	float f8;
};

void BSScript_BoundScript_SimpleValue_DestructValue();

void BSScript_BoundScript_SimpleValue_FromFloat(Object* apThis, float afArg1)
{
	BSScript_BoundScript_SimpleValue_DestructValue();
	apThis->f8 = afArg1;
	apThis->u0 = 4;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_FromFloat

// @f4 0x1426fd750
namespace ns_BSScript_BoundScript_SimpleValue_FromString {
// A pointer-sized slot holding an intrusive reference-counted object.
struct RefHandleSlot {
    void* object;
};

void BSFixedString_operator_assign_BSFixedString(RefHandleSlot* dst, RefHandleSlot* src);
void BSFixedString_ctor_BSFixedString(RefHandleSlot* dst, RefHandleSlot* src);
void BSScript_BoundScript_SimpleValue_DestructValue(void* value);

// A tagged value whose type-2 alternative is a reference-counted handle.
struct TaggedValue {
    uint16_t type;
    uint16_t unk02;
    uint32_t unk04;
    RefHandleSlot handle;

    // src: reasoned - assigns the type-2 handle alternative of a tagged value.
    void SetHandle(RefHandleSlot* src);
};

void TaggedValue::SetHandle(RefHandleSlot* src) {
    if (this->type == 2) {
        BSFixedString_operator_assign_BSFixedString(&this->handle, src);
    } else {
        BSScript_BoundScript_SimpleValue_DestructValue(this);
        RefHandleSlot* slot = &this->handle;
        if (slot) {
            BSFixedString_ctor_BSFixedString(slot, src);
        }
    }
    this->type = 2;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_FromString

// @f4 0x1426fd7c0
namespace ns_BSScript_BoundScript_SimpleValue_FromBool {
// BSScript_BoundScript_SimpleValue_FromBool: 44 bytes.
// Tagged object initializer: runs the base initializer
// BSScript_BoundScript_SimpleValue_DestructValue on the object, then stamps the tag word at
// offset 0 with 5 and records the caller's flag byte at
// offset 8. Only the fields written are modelled; the shared
// headers do not define the enclosing class yet.

struct TaggedObject
{
    unsigned short tag;
    char reserved[6];
    unsigned char flagByte;
};

void BSScript_BoundScript_SimpleValue_DestructValue(TaggedObject* object);

void BSScript_BoundScript_SimpleValue_FromBool(TaggedObject* object, unsigned char flag)
{
    BSScript_BoundScript_SimpleValue_DestructValue(object);
    object->tag = 5;
    object->flagByte = flag;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_FromBool

// @f4 0x1426fdc30
namespace ns_BSScript_BoundScript_SimpleValue_AsObjectHandle {
struct Variant {
    uint16_t type;  // 00
    char pad02[6];
    void* value;    // 08
};

// The pointer when the variant holds type 1, otherwise null.
void BSScript_BoundScript_SimpleValue_AsObjectHandle(const Variant* variant, void** result)
{
    if (variant->type == 1) {
        *result = variant->value;
        return;
    }
    *result = 0;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_AsObjectHandle

// @f4 0x1426fdc50
namespace ns_BSScript_BoundScript_SimpleValue_AsInt {
struct Variant {
    uint16_t type;   // 00
    char pad02[6];
    uint32_t value;  // 08
};

// The value when the variant holds type 3, otherwise 0.
void BSScript_BoundScript_SimpleValue_AsInt(const Variant* variant, uint32_t* result)
{
    if (variant->type == 3) {
        *result = variant->value;
        return;
    }
    *result = 0;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_AsInt

// @f4 0x1426fdc70
namespace ns_BSScript_BoundScript_SimpleValue_AsFloat {
// Reasoned: a typed value (16-bit type at 0x00); reads its float payload (0 unless the type is 4).
struct BSScript_BoundScript_SimpleValue_AsFloat_Value
{
    void BSScript_BoundScript_SimpleValue_AsFloat(float* out) const;

    uint16_t type;   // 0x00
    uint8_t  unk02[6];
    float    value;  // 0x08
};

void BSScript_BoundScript_SimpleValue_AsFloat_Value::BSScript_BoundScript_SimpleValue_AsFloat(float* out) const
{
    *out = type == 4 ? value : 0.0f;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_AsFloat

// @f4 0x1426fdc90
namespace ns_BSScript_BoundScript_SimpleValue_AsString {
extern uint64_t BSFixedString_QEmptyString_empty;
extern int BSFixedString_QEmptyString_local_static_guard;
extern char atexit_BSFixedString_QEmptyString_empty;
extern void BSFixedString_ctor_char(uint64_t*, const char*);
extern void atexit_atonexit(char*);
extern void* BSFixedString_operator_assign_BSFixedString(void*, void*);

// Stand-in for the cache owner (Q5 flagged until include/ has the class).
class Cache {
public:
    uint16_t w00;      // +0x00
    uint16_t unk02;    // +0x02
    uint32_t unk04;    // +0x04
    void* slot08;      // +0x08

    void* BSScript_BoundScript_SimpleValue_AsString(void* a2);
};

void* Cache::BSScript_BoundScript_SimpleValue_AsString(void* a2)
{
    void* p;
    if (w00 == 2) {
        p = &slot08;
    } else {
        unsigned g = BSFixedString_QEmptyString_local_static_guard;
        p = &BSFixedString_QEmptyString_empty;
        if ((g & 1) == 0) {
            BSFixedString_QEmptyString_local_static_guard = g | 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
    }
    return BSFixedString_operator_assign_BSFixedString(a2, p);
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_AsString

// @f4 0x1426fdd00
namespace ns_BSScript_BoundScript_SimpleValue_AsBool {
struct Variant {
    uint16_t type;  // 00
    char pad02[6];
    bool value;     // 08
};

// True when the variant holds type 5 with a set flag.
void BSScript_BoundScript_SimpleValue_AsBool(const Variant* variant, bool* result)
{
    if (variant->type == 5 && variant->value) {
        *result = true;
        return;
    }
    *result = false;
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_AsBool

// @f4 0x1426fdf70
namespace ns_BSScript_BoundScript_SimpleValue_AsStruct {
class BSFixedString
{
public:
    ~BSFixedString();

    const char* pData;
};

class ScrapHeap
{
public:
    void Deallocate(void* apMem);
};

struct BSTScatterTableDefaultKVStorage;
template <class K> struct BSTScatterTableDefaultHashPolicy;

template <class K, class V, class S>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class E>
class BSTScatterTableScrapAllocator;

template <class K, class V, class S, class H, class A, unsigned int N>
struct BSTScatterTableTraits
{
    typedef K key_type;
    typedef V mapped_type;
    typedef BSTScatterTableEntry<K, V, S> entry_type;
};

template <class K, class V>
struct BSTTuple
{
    K first;
    V second;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_BoundScript_SimpleValue(void* apKey, void* apValue);

template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;
    typedef typename Traits::entry_type entry_type;

protected:
    void ReserveImpl(unsigned int auiCount);
    bool SetAtImpl(const key_type& aKey, const mapped_type& aValue);

public:
    uint32_t uiPad00;
    uint32_t uiCapacity;
    uint32_t uiFree;
    uint32_t uiLastFree;
    entry_type* pEndOfList;
    ScrapHeap* pScrapHeap;
    entry_type* pEntries;
};

template <class Traits>
class BSTHashMapBase : public BSTScatterTableBase<Traits>
{
public:
    void reserve(unsigned int auiCount) { this->ReserveImpl(auiCount); }
    bool insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue) { return this->SetAtImpl(aKey, aValue); }
};

template <class K, class V>
class BSTScrapHashMap
{
public:
    void* pPad00;
    BSTHashMapBase<BSTScatterTableTraits<K, V, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<K>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> >, 8> > Table;
};

namespace BSScript
{
    namespace BoundScript
    {
        enum DiffType { kDiffNone };

        class SimpleValue
        {
        public:
            ~SimpleValue() { DestructValue(); }

            void AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValue) const;

        private:
            void DestructValue();

        public:
            unsigned int eType : 16;
            DiffType eDiffType : 16;
            __int64 data[2];
        };
    }
}

// src: PC_PDB_2019 0x1426fdf70
void BSScript::BoundScript::SimpleValue::AsStruct(BSTScrapHashMap<BSFixedString, SimpleValue>& arValue) const
{
    BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
        BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage> >, 8> >& kTable = arValue.Table;
    if (kTable.pEntries)
    {
        BSTScatterTableEntry<BSFixedString, SimpleValue, BSTScatterTableDefaultKVStorage>* pEntry = kTable.pEntries;
        for (uint32_t i = kTable.uiCapacity; i != 0;)
        {
            --i;
            if (pEntry->pNext)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_BoundScript_SimpleValue(&pEntry->key, &pEntry->value);
                pEntry->pNext = 0;
                pEntry->value.~SimpleValue();
                pEntry->key.~BSFixedString();
            }
            ++pEntry;
        }
        kTable.pScrapHeap->Deallocate(kTable.pEntries);
        kTable.pEntries = 0;
        kTable.uiCapacity = 0;
    }
    else
    {
        kTable.uiCapacity = 0;
    }
    kTable.uiFree = 0;
    kTable.uiLastFree = 0;
    if (eType == 7)
    {
        const BSTTuple<BSFixedString, SimpleValue>* pMembers = reinterpret_cast<const BSTTuple<BSFixedString, SimpleValue>*>(data[1]);
        if (pMembers)
        {
            uint32_t uiCount = static_cast<uint32_t>(data[0]);
            arValue.Table.reserve(uiCount);
            for (uint32_t i = 0; i < uiCount; ++i)
            {
                const BSTTuple<BSFixedString, SimpleValue>* pCur = reinterpret_cast<const BSTTuple<BSFixedString, SimpleValue>*>(data[1]);
                arValue.Table.insert(pCur[i].first, pCur[i].second);
            }
        }
    }
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_AsStruct

// @f4 0x1426fea70
namespace ns_BSScript_BoundScript_Create_BSScriptBoundScript_4 {
extern "C" long _InterlockedIncrement(long volatile *);
extern "C" long _InterlockedDecrement(long volatile *);

extern __declspec(thread) int etMemContextS_2;
extern uint32_t MemoryManager_Instance_uiinitFence;
class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(MemoryManager *, uint32_t *) throw();
extern void *BSScript_BoundScript_scalar_deleting_dtor(void *, unsigned) throw();

class MemoryManager {
public:
  static MemoryManager &Instance() throw() {
    if (MemoryManager_Instance_uiinitFence != 2)
      MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
  }
  void *Allocate(size_t size, uint32_t alignment, bool aligned) throw();
};

class BSFixedString {
public:
  const char *data;
  BSFixedString() throw();
  BSFixedString(const BSFixedString &) throw();
  BSFixedString &operator=(const BSFixedString &) throw();
};

namespace BSScript {
class BoundScript {
public:
  enum DiffType { Unchanged, Modified, Inherited, Added };
  class SimpleValue {
  public:
    unsigned eType : 16;
    unsigned eDiffType : 16;
    __int64 data[2];
    __forceinline SimpleValue() throw() : eType(0), eDiffType(1) {
      data[1] = 0;
      data[0] = 0;
    }
    SimpleValue(const SimpleValue &arOther) throw();
    __forceinline SimpleValue &operator=(const SimpleValue &rhs) throw() {
      if (&rhs != this) {
        DestructValue();
        new (this) SimpleValue(rhs);
      }
      return *this;
    }

  private:
    void DestructValue() throw();
  };
  struct PropertySetting {
    BSFixedString name;
    SimpleValue value;
  };
  volatile long refCount;
  BSFixedString sType;
  DiffType eDiffType : 3;
  unsigned uiPropertyCount : 29;

  __forceinline BoundScript(const BSFixedString &asType, DiffType aeDiff,
                            unsigned count) throw()
      : refCount(0), sType(asType), eDiffType(aeDiff), uiPropertyCount(count) {
    for (unsigned i = 0; i < uiPropertyCount; ++i)
      new (&properties()[i]) PropertySetting();
  }
  __forceinline PropertySetting *properties() throw() {
    return reinterpret_cast<PropertySetting *>(this + 1);
  }
  static void Create(struct BoundScriptPtr &arOutResult,
                     const BSFixedString &asType, DiffType aeDiffType,
                     const struct ScrapMap &arMap) throw();
};

struct BoundScriptPtr {
  BoundScript *p;
};

struct MapEntry {
  BSFixedString key;
  BoundScript::SimpleValue value;
  void *next;
};
struct ScrapMap {
  void *vtable;
  unsigned policy, capacity, freeSlots, freeIndex;
  void *sentinel, *heap;
  MapEntry *entries;
};

static __forceinline bool IsEmpty(const MapEntry *cur, const MapEntry *end) throw() {
  return cur < end && cur->next == 0;
}

struct MemoryContext {
  __forceinline explicit MemoryContext(int c) throw() : saved(etMemContextS_2) {
    etMemContextS_2 = c;
  }
  __forceinline ~MemoryContext() throw() { etMemContextS_2 = saved; }
  int saved;
};

// src: PC_PDB_2019 0x1426fea70
void BoundScript::Create(BoundScriptPtr &arOutResult, const BSFixedString &asType,
                         DiffType aeDiffType, const ScrapMap &arMap) throw() {
  MemoryContext scope(0x16);
  unsigned count = arMap.capacity - arMap.freeSlots;
  void *mem = MemoryManager::Instance().Allocate(((unsigned __int64)count << 5) + 0x18, 0, false);
  BoundScript *script = mem ? new (mem) BoundScript(asType, aeDiffType, count) : 0;
  BoundScript *old = arOutResult.p;
  if (script != old) {
    if (script)
      _InterlockedIncrement(&script->refCount);
    arOutResult.p = script;
    if (old && _InterlockedDecrement(&old->refCount) == 0)
      BSScript_BoundScript_scalar_deleting_dtor(old, 1);
  }
  MapEntry *it = 0, *last = 0;
  if (arMap.entries) {
    it = arMap.entries;
    last = it + arMap.capacity;
    while (IsEmpty(it, last))
      ++it;
  }
  MapEntry *end = arMap.entries ? arMap.entries + arMap.capacity : 0;
  unsigned idx = 0;
  while (it != end) {
    PropertySetting &dst = *reinterpret_cast<PropertySetting *>(
        reinterpret_cast<char *>(arOutResult.p) + (((unsigned __int64)idx++ << 5) + 0x18));
    SimpleValue &value = dst.value;
    if (it) {
      dst.name = it->key;
      value = it->value;
    }
    do {
      ++it;
    } while (it < last && !it->next);
  }
}
}
}   // namespace ns_BSScript_BoundScript_Create_BSScriptBoundScript_4

// @f4 0x1426ff040
namespace ns_BSScript_BoundScript_operator_eq {
namespace BSScript {
class BoundScript : public BSIntrusiveRefCounted {
public:
    enum DiffType { TypeOnly = 3 };
    class SimpleValue {
    public:
        unsigned eType : 16;
        DiffType eDiffType : 16;
        __int64 data[2];
        bool operator==(const SimpleValue& arOther) const;
    };
    struct PropertySetting {
        BSFixedString name;
        SimpleValue value;
    };

    BSFixedString sType;
    DiffType eDiffType : 3;
    unsigned uiPropertyCount : 29;

    const PropertySetting* properties() const {
        return reinterpret_cast<const PropertySetting*>(this + 1);
    }
    bool operator==(const BoundScript& arOther) const;
};

// src: PC_PDB_2019 0x1426ff040
bool BoundScript::operator==(const BoundScript& arOther) const
{
    bool skipValues = false;
    bool equal = sType.pData == arOther.sType.pData && uiPropertyCount == arOther.uiPropertyCount;
    if (equal && eDiffType != arOther.eDiffType) {
        equal = eDiffType != TypeOnly && arOther.eDiffType != TypeOnly;
    } else if (equal && eDiffType == TypeOnly) {
        skipValues = true;
    }

    if (!skipValues) {
        const unsigned count = uiPropertyCount;
        for (unsigned i = 0; equal && i < count; ++i) {
            bool found = false;
            const PropertySetting& property = properties()[i];
            for (unsigned j = 0; !found && j < count; ++j) {
                const PropertySetting& other = arOther.properties()[j];
                if (property.name.pData == other.name.pData) {
                    found = true;
                    equal = property.value == other.value;
                }
            }
            if (!found)
                equal = false;
        }
    }
    return equal;
}
}
}   // namespace ns_BSScript_BoundScript_operator_eq

// @f4 0x1426ff170
namespace ns_BSScript_BoundScript_RemoveProperty {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x10];
    int m10;
    uint8_t pad14[0x4];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

struct Object3
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned char m20;
};

void* BSFixedString_dtor(void*);
void* BSFixedString_operator_assign_BSFixedString(void*, void*, int);
void* BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void*, void*);
void* BSScript_BoundScript_SimpleValue_DestructValue(void*);

void BSScript_BoundScript_RemoveProperty(Object* apArg1, int apArg2)
{
    if ((unsigned int)apArg2 < ((unsigned int)((unsigned int)apArg1->m10 >> 3)))
    {
        if (((unsigned int)(apArg2 + 1)) < ((unsigned int)((unsigned int)apArg1->m10 >> 3)))
        {
            Object2* sub = (Object2*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5));
            Object3* sub2 = (Object3*)((uint8_t*)apArg1 + (((unsigned __int64)(unsigned int)apArg2) << 5));
            BSFixedString_operator_assign_BSFixedString(&sub2->m18, &sub->m18, apArg2);
            void* p1 = &sub->m20;
            void* p2 = &sub2->m20;
            if (p1 != p2)
            {
                BSScript_BoundScript_SimpleValue_DestructValue(p2);
                if (p2 != 0)
                {
                    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(p2, p1);
                }
            }
            unsigned __int64 value6 = ((unsigned __int64)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5;
            BSScript_BoundScript_SimpleValue_DestructValue((uint8_t*)&apArg1->m20 + (((unsigned __int64)(((unsigned int)apArg1->m10 >> 3) - 1)) << 5));
            BSFixedString_dtor((uint8_t*)&apArg1->m18 + value6);
        }
        apArg1->m10 = (((unsigned int)apArg1->m10 >> 3) * 8 - 8) | (apArg1->m10 & 7);
    }
}
}   // namespace ns_BSScript_BoundScript_RemoveProperty

// @f4 0x1426ff240
namespace ns_BSScript_BoundScript_ReplaceProperty {
struct BoundScript;
struct Object2;
struct Object3;

struct BoundScript
{
    uint8_t pad0[0x10];
    int m10;
};

struct Object2
{
    uint8_t pad0[0x18];
    unsigned char m18;
    uint8_t pad19[0x7];
    unsigned short m20;
    short m22;
    uint8_t pad24[0x4];
    void* m28;
    void* m30;
};

struct Object3
{
    unsigned short m0;
    unsigned short m2;
    uint8_t pad4[0x4];
    void* m8;
    void* m10;
};

void BSFixedString_operator_assign_BSFixedString(void*, void*, void*, void*);
void BSScript_BoundScript_SimpleValue_DestructValue(void*);

unsigned char BSScript_BoundScript_ReplaceProperty(BoundScript* apThis, int auiPropToReplaceIndex, void* asNewPropName, Object3* aNewPropValue)
{
    bool value10 = ((unsigned int)auiPropToReplaceIndex < ((unsigned int)((unsigned int)apThis->m10 >> 3)));
    if (value10 != 0)
    {
        Object2* sub = (Object2*)((uint8_t*)apThis + (((unsigned __int64)(unsigned int)auiPropToReplaceIndex) << 5));
        BSFixedString_operator_assign_BSFixedString(&sub->m18, asNewPropName, asNewPropName, aNewPropValue);
        int value3 = sub->m20;
        sub->m20 = aNewPropValue->m0;
        int value4 = aNewPropValue->m2;
        aNewPropValue->m0 = value3;
        int value5 = sub->m22;
        sub->m22 = value4;
        aNewPropValue->m2 = value5;
        void* value6 = (&aNewPropValue->m8)[0];
        aNewPropValue->m8 = sub->m28;
        sub->m28 = value6;
        void* value8 = aNewPropValue->m10;
        aNewPropValue->m10 = (&sub->m30)[0];
        sub->m30 = value8;
    }
    BSScript_BoundScript_SimpleValue_DestructValue(aNewPropValue);
    return value10;
}
}   // namespace ns_BSScript_BoundScript_ReplaceProperty

// @f4 0x1426ff320
namespace ns_BSScript_BoundScript_ClearProperties {
// src: reasoned name. Destroys the named entries stored inline after the header (count in the upper 29 bits of the
// word at +0x10) and sets the count to zero, keeping the low flag bits.

class BSFixedString
{
public:
    ~BSFixedString() throw();

    const char* data;
};

struct EntryValue;
void BSScript_BoundScript_SimpleValue_DestructValue(EntryValue* value) throw();   // value destructor

struct EntryValue
{
    ~EntryValue() { BSScript_BoundScript_SimpleValue_DestructValue(this); }

    void* data;
};

struct NamedEntry
{
    BSFixedString name;          // 00
    EntryValue value;   // 08
    char unk10[0x20 - 0x10];
};

struct NamedEntryList
{
    void Clear();

    char unk00[0x10];
    uint32_t flags : 3;          // 10
    uint32_t count : 29;
    uint32_t pad14;
    NamedEntry entries[1];   // 18
};

void NamedEntryList::Clear()
{
    uint32_t n = count;
    for (uint32_t i = 0; i < n; ++i)
        entries[i].~NamedEntry();
    count = 0;
}
}   // namespace ns_BSScript_BoundScript_ClearProperties

// @f4 0x1426ff390
namespace ns_BSScript_BoundScript_GetProperties {
struct TargetDetail
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t ref;
};

struct TargetEntry
{
    uint64_t unk00;
    TargetDetail detail;
};

struct TargetArray
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    TargetEntry* data;
};

struct Target
{
    uint64_t unk00;
    TargetArray array;
};

struct SourceDetail
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

struct SourceElement
{
    void* text;
    SourceDetail detail;
};

struct Source
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t count;
    uint32_t unk14;
    SourceElement elements[1];
};

struct KeyLocal
{
    uint32_t hash;
};

struct LookupResult
{
    uint64_t value;
};

struct NoOpFunctor
{
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_BoundScript_SimpleValue(TargetEntry* entry, TargetDetail* detail);
void BSScript_BoundScript_SimpleValue_DestructValue(TargetDetail* detail);
void BSFixedString_dtor(void* object);
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* text, uint32_t flags);
bool BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_3(TargetArray* array, TargetEntry* data, uint32_t hash, SourceElement* element, SourceDetail* detail, NoOpFunctor* functor);
void BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_3(TargetArray* array);

void BSScript_BoundScript_GetProperties(Source* source, Target* target, bool clear)
{
    if (clear)
    {
        TargetEntry* entry = target->array.data;
        if (entry != 0)
        {
            uint32_t remaining = target->array.count;
            if (remaining != 0)
            {
                while (remaining--)
                {
                    TargetDetail* detail = &entry->detail;
                    uint64_t zero = 0;
                    if (detail->ref != zero)
                    {
                        BSTScatterTableKernel_NoOpFunctor_BSFixedString_BSScript_BoundScript_SimpleValue(entry, detail);
                        detail->ref = zero;
                        BSScript_BoundScript_SimpleValue_DestructValue(detail);
                        BSFixedString_dtor(entry);
                    }
                    ++entry;
                }
            }
        }
        else
        {
            target->array.count = 0;
        }
        target->array.unk08 = target->array.count;
        target->array.unk0c = target->array.count;
    }

    uint32_t count = source->count >> 3;
    if (count != 0)
    {
        TargetArray* array = &target->array;
        NoOpFunctor functor;
        KeyLocal key;
        for (uint32_t i = 0; i < count; ++i)
        {
            SourceElement* element = &source->elements[i];
            BSCRC32_GenerateCRC_u_int_u_int64_u_int(&key.hash, element->text, 0);
            uint32_t hash = key.hash;
            while (!BSTScatterTableKernel_SetAt_BSScriptObjectBindPolicy_3(array, array->data, hash, element, &element->detail, &functor))
            {
                BSTScatterTableBase_Rehash_BSScriptObjectBindPolicy_3(array);
            }
        }
    }
}
}   // namespace ns_BSScript_BoundScript_GetProperties

// @f4 0x1426ff4c0
namespace ns_BSScript_BoundScript_ctor {
extern "C" {
void BSFixedString_ctor_void(void* dst);
void BSFixedString_ctor_BSFixedString(void* dst, const void* src);
void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void* dst, const void* src);
}

// A 32-byte record: a shared handle followed by a value and two spare slots.
struct Record {
    void* handle;
    uint32_t kind;
    uint32_t padding0C;
    uint64_t slot10;
    uint64_t slot18;
};

struct EntryList {
    uint32_t first;
    uint32_t padding04;
    void* handle08;
    uint32_t flags : 3;
    uint32_t count : 29;
    Record records[1];
};

EntryList* BSScript_BoundScript_ctor(EntryList* self, const void* source, uint32_t flags, uint32_t count, Record* copyFrom)
{
    self->first = 0;
    BSFixedString_ctor_BSFixedString(&self->handle08, source);
    self->flags = flags;
    self->count = count;

    if (copyFrom) {
        for (uint32_t i = 0; i < self->count; ++i) {
            Record* record = &self->records[i];
            if (record) {
                BSFixedString_ctor_BSFixedString(record, &copyFrom[i]);
                BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(&record->kind, &copyFrom[i].kind);
            }
        }
    } else {
        for (uint32_t i = 0; i < self->count; ++i) {
            Record* record = &self->records[i];
            if (record) {
                BSFixedString_ctor_void(record);
                record->kind = 0x10000;
                record->slot18 = 0;
                record->slot10 = 0;
            }
        }
    }
    return self;
}
}   // namespace ns_BSScript_BoundScript_ctor

// @f4 0x1426ff5d0
namespace ns_BSScript_MergedBoundScript_GetType {
struct TargetObject
{
    void* vtable;
    void* unk08;
};

extern "C" void* BSFixedString_QEmptyString(void* self);

extern "C" void* BSScript_MergedBoundScript_GetType(TargetObject* self)
{
    void* vtable = self->vtable;

    if (vtable != nullptr)
    {
        return (void*)((uintptr_t)vtable + 8);
    }

    if (self->unk08 != nullptr)
    {
        return (void*)((uintptr_t)self->unk08 + 8);
    }

    return BSFixedString_QEmptyString(self);
}
}   // namespace ns_BSScript_MergedBoundScript_GetType

// @f4 0x1426ff600
namespace ns_BSScript_MergedBoundScript_GetDiffType {
struct Entry
{
    uint8_t unknown000[0x10];
    uint32_t flags;
};

struct Container
{
    Entry* first;
    Entry* second;
};

int32_t BSScript_MergedBoundScript_GetDiffType(Container* object)
{
    Entry* first = object->first;
    int32_t result = 3;
    if (first != NULL && object->second != NULL)
    {
        return (int32_t)(first->flags << 29) >> 29;
    }
    Entry* second = object->second;
    if (second != NULL)
    {
        if ((second->flags & 7) != result)
            return 2;
    }
    else if (first != NULL)
    {
        if (((uint8_t)first->flags & 7) != result)
            result = 0;
    }
    return result;
}
}   // namespace ns_BSScript_MergedBoundScript_GetDiffType

// @f4 0x1426ff660
namespace ns_BSScript_MergedBoundScript_GetProperties {
struct Object {
    void* first;   // 00
    void* second;  // 08
};
void BSScript_MergeScripts(void* first, void* second, void* argument);

// Calls BSScript_MergeScripts with the object's two pointers and the argument.
void BSScript_MergedBoundScript_GetProperties(Object* object, void* argument)
{
    BSScript_MergeScripts(object->first, object->second, argument);
}
}   // namespace ns_BSScript_MergedBoundScript_GetProperties

// @f4 0x1426ff680
namespace ns_BSScript_MergedBoundScript_GetPropertyCount {
// src: modding community
class BSFixedString {
    const char* entry;
};

// src: reasoned names based on the two inline tables and the temporary search tree
struct ScriptTableEntry {
    const char* name;
    const void* type;
    uint64_t value;
    uint64_t flags;
};

struct ScriptEntryTable {
    const void* owner;
    const void* metadata;
    uint32_t unitCount;
    // First entry in the trailing storage.
    ScriptTableEntry entries[1];
};

struct ScriptEntryTables {
    const ScriptEntryTable* base;
    const ScriptEntryTable* overrides;
};

struct ScriptSearchNode {
    BSFixedString keys[6];
    ScriptSearchNode* next;
    const void* values[6];
    uint32_t count;
};

struct ScriptSearchTree {
    void* allocator;
    uint32_t count;
    uint32_t capacity;
    ScriptSearchNode* head;
    ScriptSearchNode* freeNodes;
};

struct ScriptStringMatch {
    BSFixedString name;
    const void* value;
};

struct ScriptMatchList {
    uint16_t* indices;
    uint32_t count;
};

void BSTObjectArenaScrapAllocBase_ctor(ScriptSearchTree* tree);
void BSFixedString_ctor_void(BSFixedString* string);
void BSFixedString_ctor_BSFixedString(BSFixedString* string, const BSFixedString& source);
void BSFixedString_dtor(BSFixedString* string);
ScriptSearchNode* BSTObjectArenaScrapAlloc_Allocate(ScriptSearchTree* tree, size_t size);
void BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString(ScriptSearchTree* tree, const ScriptTableEntry* first, const ScriptTableEntry* last);
void BSTBTreePolicy_InsertEntry_BSScriptBoundScript(ScriptSearchTree* tree, ScriptSearchNode* node, uint32_t* addNode,
                  ScriptStringMatch* match, const ScriptTableEntry* first, const ScriptTableEntry* last,
                  ScriptMatchList* matches, bool includeExisting);
void BSTBTreePolicy_dtor_BSScriptBoundScript(ScriptSearchTree* tree);

// src: reasoned name from the table traversal and accumulated match count
uint32_t CountScriptEntryMatches(const ScriptEntryTables* tables)
{
    ScriptSearchTree tree;
    BSTObjectArenaScrapAllocBase_ctor(&tree);
    tree.count = 0;
    tree.capacity = 6;
    tree.head = nullptr;
    tree.freeNodes = nullptr;

    ScriptSearchNode* root = BSTObjectArenaScrapAlloc_Allocate(&tree, 0x80);
    root->count = 0;
    root->next = nullptr;
    tree.head = root;

    if (tables->base) {
        for (uint32_t index = 0; index < (tables->base->unitCount >> 3); ++index) {
            const ScriptTableEntry* entry = &tables->base->entries[index];
            BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString(&tree, entry, entry);
        }
    }

    if (tables->overrides) {
        for (uint32_t index = 0; index < (tables->overrides->unitCount >> 3); ++index) {
            const ScriptTableEntry* entry = &tables->overrides->entries[index];
            if (!tree.head) {
                ScriptSearchNode* node = tree.freeNodes;
                if (node) {
                    tree.freeNodes = node->next;
                } else {
                    node = BSTObjectArenaScrapAlloc_Allocate(&tree, 0x80);
                    tree.capacity += 6;
                }
                node->count = 0;
                tree.head = node;
                node->next = nullptr;
            }

            ScriptStringMatch match;
            BSFixedString_ctor_void(&match.name);
            match.value = nullptr;
            uint32_t addNode = 0;
            uint16_t matchIndex;
            ScriptMatchList matches;
            matches.indices = &matchIndex;
            matches.count = 1;
            ScriptSearchNode* head = tree.head;
            BSTBTreePolicy_InsertEntry_BSScriptBoundScript(&tree, head, &addNode, &match, entry, entry, &matches, false);

            if (addNode) {
                ScriptSearchNode* node = tree.freeNodes;
                if (node) {
                    tree.freeNodes = node->next;
                } else {
                    node = BSTObjectArenaScrapAlloc_Allocate(&tree, 0x80);
                    tree.capacity += 6;
                }
                node->count = 1;
                node->next = head;
                BSFixedString_ctor_BSFixedString(&node->keys[0], match.name);
                node->values[0] = match.value;
                tree.head = node;
            }
            tree.count += matches.count;
            BSFixedString_dtor(&match.name);
        }
    }

    const uint32_t count = tree.count;
    BSTBTreePolicy_dtor_BSScriptBoundScript(&tree);
    return count;
}
}   // namespace ns_BSScript_MergedBoundScript_GetPropertyCount

// @f4 0x1426ff890
namespace ns_BSScript_MergedBoundScript_GetMaxPropertyCount {
struct Part {
    char pad00[0x10];
    uint32_t bits;  // 10
};
struct Pair {
    Part* first;
    Part* second;
};

// The combined size in bytes (bits / 8) of both parts.
uint32_t BSScript_MergedBoundScript_GetMaxPropertyCount(const Pair* pair)
{
    uint32_t first = pair->first ? pair->first->bits >> 3 : 0;
    uint32_t second = pair->second ? pair->second->bits >> 3 : 0;
    return second + first;
}
}   // namespace ns_BSScript_MergedBoundScript_GetMaxPropertyCount

// @f4 0x1426ffca0
namespace ns_lambda_ed52ef63_operator_call {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object3* m0; // +0x0
    Object2* m8; // +0x8
};

struct Object2
{
    int m0; // +0x0
};

struct Object3
{
    void* m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct BSFixedString26ff
{
    void* data;
};

struct Entry26ff
{
    BSFixedString26ff name;   // +0x00
    unsigned char value[16];  // +0x08
};

void BSFixedString_ctor_BSFixedString(void*, void*, void*);
void BSFixedString_ctor_BSFixedString_2(void*, void*);
void BSFixedString_dtor(void*);
void BSFixedString_operator_assign_BSFixedString_2(void*, void*);
void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void*, void*);
void BSScript_BoundScript_SimpleValue_DestructValue(void*);
void BSSwap_BSScript_BoundScript_SimpleValue(void*, void*);

int lambda_ed52ef63_operator_call(Object* apArg1, void* apArg2, void* apArg3)
{
    Entry26ff entry;
    BSFixedString_ctor_BSFixedString(&entry.name, apArg2, apArg3);
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(entry.value, apArg3);
    Object4* value = (Object4*)((uint8_t*)apArg1->m0->m0 + (((unsigned __int64)(unsigned int)apArg1->m8->m0) << 5));
    BSFixedString26ff tmp3;
    BSFixedString_ctor_BSFixedString_2(&tmp3, &entry.name);
    BSFixedString_operator_assign_BSFixedString_2(&entry.name, value);
    BSFixedString_operator_assign_BSFixedString_2(value, &tmp3);
    BSFixedString_dtor(&tmp3);
    BSSwap_BSScript_BoundScript_SimpleValue(&value->m8, entry.value);
    BSScript_BoundScript_SimpleValue_DestructValue(entry.value);
    BSFixedString_dtor(&entry.name);
    ++apArg1->m8->m0;
    return 1;
}
}   // namespace ns_lambda_ed52ef63_operator_call

// @f4 0x1426ffd60
namespace ns_BSSwap_BSFixedString {
uint64_t BSFixedString_ctor_BSFixedString_2(uint64_t);
uint64_t BSFixedString_operator_assign_BSFixedString_2(uint64_t, uint64_t);
uint64_t BSFixedString_dtor(uint64_t);

uint64_t BSSwap_BSFixedString(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    BSFixedString_ctor_BSFixedString_2(reinterpret_cast<uintptr_t>(&outputValue1));
    BSFixedString_operator_assign_BSFixedString_2(arg2, arg1);
    BSFixedString_operator_assign_BSFixedString_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    const uint64_t callResult4 = BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    return callResult4;
}
}   // namespace ns_BSSwap_BSFixedString

// @f4 0x1426ffdb0
namespace ns_BSSwap_BSScript_BoundScript_SimpleValue {
// src: PC_PDB_2019 0x1426ffdb0

// Private stand-ins until include/ has the types.

// src: PDB 1.10.155 (BSSwap with its parameters); the body of the primary template is ours
template <class T>
void BSSwap(T& at1, T& at2)
{
    T temp = at1;
    at1 = at2;
    at2 = temp;
}

namespace BSScript
{
namespace BoundScript
{
// src: PDB 1.10.155 (the enumeration; the value used is the one the move constructor leaves behind)
enum DiffType
{
    DIFF_TYPE_ZERO = 0,
    DIFF_TYPE_ONE = 1
};

// src: PDB 1.10.155 (members, the move constructor, the destructor and the move assignment with their parameters); the
// bodies are ours, written from the game's own copies (0x1426fd5b0, 0x1426fd350, 0x1426fd630): the move constructor
// takes the type, the diff type and the data (element by element) and leaves the source empty, the move assignment
// exchanges them, and the destructor destructs the value through the private DestructValue
class SimpleValue
{
public:
    SimpleValue(SimpleValue&& aValue) : eType(aValue.eType), eDiffType(aValue.eDiffType)
    {
        aValue.eType = 0;
        aValue.eDiffType = DIFF_TYPE_ONE;
        data[0] = aValue.data[0];
        aValue.data[0] = 0;
        data[1] = aValue.data[1];
        aValue.data[1] = 0;
    }

    ~SimpleValue() { DestructValue(); }

    SimpleValue& operator=(SimpleValue&& aValue)
    {
        unsigned int uiType = eType;
        eType = aValue.eType;
        aValue.eType = uiType;
        DiffType eDiff = eDiffType;
        eDiffType = aValue.eDiffType;
        aValue.eDiffType = eDiff;
        BSSwap(aValue.data[0], data[0]);
        BSSwap(aValue.data[1], data[1]);
        return *this;
    }

private:
    void DestructValue();

    unsigned int eType : 16;
    DiffType eDiffType : 16;
    __int64 data[2];
};
}
}

// src: PDB 1.10.155
template <>
void BSSwap<BSScript::BoundScript::SimpleValue>(BSScript::BoundScript::SimpleValue& at1, BSScript::BoundScript::SimpleValue& at2)
{
    BSScript::BoundScript::SimpleValue temp(static_cast<BSScript::BoundScript::SimpleValue&&>(at2));
    at2 = static_cast<BSScript::BoundScript::SimpleValue&&>(at1);
    at1 = static_cast<BSScript::BoundScript::SimpleValue&&>(temp);
}
}   // namespace ns_BSSwap_BSScript_BoundScript_SimpleValue

// @f4 0x1426ffe90
namespace ns_BSTBTreePolicy_ClearEachImpl_BSScriptBoundScript {
extern void BSTBTreePolicy_ClearNode_BSScriptBoundScript(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_BSScriptBoundScript(void* self, void* arg, bool freeNodes)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_BSScriptBoundScript(self, base + 0x10, arg, freeNodes);
    if (freeNodes) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_BSScriptBoundScript

// @f4 0x1426ffef0
namespace ns_BSTBTreePolicy_ClearNode_BSScriptBoundScript {
void BSFixedString_dtor(BSFixedString* name);

struct TreeNode
{
    BSFixedString keys[6];       // +0x00
    TreeNode* children[7];       // +0x30
    uint32_t count;              // +0x68
};

struct NodeTree
{
    void* allocator;             // +0x00
    uint32_t unk08;              // +0x08
    uint32_t freeCount;          // +0x0C
    void* unk10;                 // +0x10
    TreeNode* freeList;          // +0x18

    void BSTObjectArenaScrapAlloc_Deallocate(TreeNode* node);
    void BSTBTreePolicy_ClearNode_BSScriptBoundScript(TreeNode** slot, void* context, bool release);
};

// Releases a node and its whole subtree: each child before its key, then the last child; the node
// itself is either freed or pushed onto the tree's free list. The slot is cleared afterwards.
void NodeTree::BSTBTreePolicy_ClearNode_BSScriptBoundScript(TreeNode** slot, void* context, bool release)
{
    TreeNode* node = *slot;
    if (node)
    {
        uint32_t count = node->count;
        if (count)
        {
            BSFixedString* key = node->keys;
            TreeNode** child = node->children;
            do
            {
                BSTBTreePolicy_ClearNode_BSScriptBoundScript(child, context, release);
                BSFixedString_dtor(key);
                ++child;
                ++key;
            } while (--count);
            BSTBTreePolicy_ClearNode_BSScriptBoundScript(child, context, release);
        }
        if (release)
        {
            BSTObjectArenaScrapAlloc_Deallocate(node);
            freeCount -= 6;
        }
        else
        {
            node->children[0] = freeList;
            node->count = 0;
            freeList = node;
        }
    }
    *slot = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_BSScriptBoundScript

// @f4 0x1426fffe0
namespace ns_BSTArray_ConstructItems_u_int_u_int_BSScript_BoundScript_PropertySetting {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other) throw();
    ~BSFixedString() throw();

    const char* data;
};

void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void* dst, const void* src) throw();

struct Value
{
    char data[0x18];
};

struct Entry
{
    Entry(const Entry& other) throw() : name(other.name)
    {
        BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(&value, &other.value);
    }

    BSFixedString name;     // 0x00
    Value value;  // 0x08
};

struct EntryArray
{
    void* unknown00;
    Entry* data;  // 0x08
};

void BSTArray_ConstructItems_u_int_u_int_BSScript_BoundScript_PropertySetting(EntryArray* array, uint32_t index, uint32_t count, const Entry* source)
{
    Entry* dest = array->data + index;
    for (uint32_t i = 0; i < count; ++i)
    {
        new (dest) Entry(*source);
        ++dest;
    }
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_BSScript_BoundScript_PropertySetting

// @f4 0x142700150
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ed52ef63 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->pData); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->pData) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace BSScript {
// A script bound to an object.  src: modding community (Buffout 4 PDB, name)
class BoundScript {
public:
    // A property value.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (0x18 bytes)
    struct SimpleValue {
        uint64_t data[3];
    };
};
}

// A hash table: property names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PropertyTable {
public:
    struct Entry {
        BSFixedString key;
        BSScript::BoundScript::SimpleValue value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_ed52ef639a81ab429eb20fc90f4a2884_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_ed52ef63(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_ed52ef639a81ab429eb20fc90f4a2884_: the work done on each property (its type has no name in C++).
struct Worked52ef63 {
    // _lambda_ed52ef639a81ab429eb20fc90f4a2884_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_ed52ef63_operator_call(BSFixedString& key, BSScript::BoundScript::SimpleValue& value);

    BSContainer::ForEachResult operator()(BSFixedString& key, BSScript::BoundScript::SimpleValue& value) { return lambda_ed52ef63_operator_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void PropertyTable::BSTScatterTableBase_ForEachImpl_lambda_ed52ef63<Worked52ef63>(Worked52ef63& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_ed52ef63

// @f4 0x142700670
namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSScriptBoundScript {
struct Node {
    char field_00[0x30];
    Node* next;
    char field_38[0x30];
    uint32_t field_68;
};

struct Pool {
    char field_00[0xc];
    uint32_t count;
    Node* root;
    Node* freeList;
};

Node* BSTObjectArenaScrapAlloc_Allocate(Pool* pool, uint32_t size);
bool BSTBTreePolicy_InsertEntry_BSScriptBoundScript_2(Pool* pool, Node** slot, void* first, void* second, void* third, bool flag);

// Creates the root node from the free list (or a fresh allocation) when absent, then forwards the arguments.
bool BSTBTreePolicy_InsertEntryAtRoot_BSScriptBoundScript(Pool* pool, void* first, void* second, void* third, bool flag)
{
    if (!pool->root) {
        Node* node = pool->freeList;
        if (node) {
            pool->freeList = node->next;
        } else {
            node = BSTObjectArenaScrapAlloc_Allocate(pool, 0x80);
            pool->count += 6;
        }
        node->field_68 = 0;
        pool->root = node;
        node->next = 0;
    }
    return BSTBTreePolicy_InsertEntry_BSScriptBoundScript_2(pool, &pool->root, first, second, third, flag);
}
}   // namespace ns_BSTBTreePolicy_InsertEntryAtRoot_BSScriptBoundScript

// @f4 0x142700710
namespace ns_BSTBTreePolicy_SetAtImpl_BSScriptBoundScript {
struct Arg;
void BSTBTreePolicy_InsertEntryAtRoot_BSScriptBoundScript(Arg* a, Arg* b, Arg* c, Arg* d, bool flag);

// Forwards the call with the flag off.
void BSTBTreePolicy_SetAtImpl_BSScriptBoundScript(Arg* a, Arg* b, Arg* c, Arg* d)
{
    BSTBTreePolicy_InsertEntryAtRoot_BSScriptBoundScript(a, b, c, d, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSScriptBoundScript

// @f4 0x142700760
namespace ns_BSScrapArray_BSScript_BoundScript_PropertySetting_ctor {
// The scrap heap a scratch array takes its blocks from.
class ScrapHeap;

void* BSTArrayBase_ctor(uint32_t* size);
bool BSTArrayBase_InitialReserve(uint32_t* size, BSTArrayBase::IAllocatorFunctor* functor,
                   uint32_t capacity, uint32_t itemSize);

// An array of 32-byte records taken from a scrap heap.
class RecordScrapArray : public BSScrapArrayAllocator, public BSTArrayBase
{
};

// Builds an empty array with room for the requested number of items and returns it.
RecordScrapArray* BSScrapArray_BSScript_BoundScript_PropertySetting_ctor(RecordScrapArray* array, uint32_t capacity)
{
    array->heap = nullptr;
    array->data = nullptr;
    array->capacity = 0;
    BSTArrayBase_ctor(&array->size);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(array);
    BSTArrayBase_InitialReserve(&array->size, &functor, capacity, 0x20);
    return array;
}
}   // namespace ns_BSScrapArray_BSScript_BoundScript_PropertySetting_ctor

// @f4 0x1427007d0
namespace ns_BSTArray_BSScript_BoundScript_PropertySetting_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
class BSScript_BoundScript_PropertySettingScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BSScript_BoundScript_PropertySettingScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BSScript_BoundScript_PropertySettingScrapBSTArray* BSScript_BoundScript_PropertySettingScrapBSTArray::BSTArray(uint32_t count)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, count, 32  /* sizeof(BSScript::BoundScript::PropertySetting) */);
    return this;
}
}   // namespace ns_BSTArray_BSScript_BoundScript_PropertySetting_BSScrapArrayAllocator_ctor

// @f4 0x142700840
namespace ns_BSTBTree_ctor_BSScriptBoundScript {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTree_ctor_BSScriptBoundScript(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTree_ctor_BSScriptBoundScript

// @f4 0x142700890
namespace ns_BSTBTreePolicy_ctor_BSScriptBoundScript {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTBTreePolicy_ctor_BSScriptBoundScript(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTBTreePolicy_ctor_BSScriptBoundScript

// @f4 0x1427008e0
namespace ns_BSTHashMapBase_ctor_BSScriptBoundScript {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTHashMapBase_ctor_BSScriptBoundScript(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTHashMapBase_ctor_BSScriptBoundScript

// @f4 0x142700930
namespace ns_BSTScrapSet_BSFixedString_ctor_void {
struct TreeBlock
{
	uint8_t unk00[0x30];
	TreeBlock* parent;
	uint8_t unk38[0x30];
	uint32_t count;
};

struct BlockTree
{
	void* allocator;
	uint32_t size;
	uint32_t depth;
	TreeBlock* root;
	TreeBlock* cursor;
};

void BSTObjectArenaScrapAllocBase_ctor(BlockTree* tree);
TreeBlock* BSTObjectArenaScrapAlloc_Allocate(BlockTree* tree, uint32_t blockSize);

// Sets up an empty tree with one root block.
BlockTree* BSTScrapSet_BSFixedString_ctor_void(BlockTree* tree)
{
	BSTObjectArenaScrapAllocBase_ctor(tree);
	tree->depth = 6;
	tree->size = 0;
	tree->root = NULL;
	tree->cursor = NULL;
	TreeBlock* root = BSTObjectArenaScrapAlloc_Allocate(tree, 0x80);
	root->count = 0;
	root->parent = NULL;
	tree->root = root;
	return tree;
}
}   // namespace ns_BSTScrapSet_BSFixedString_ctor_void

// @f4 0x142700990
namespace ns_BSTScrapSet_Entry_ctor_BSTScrapSet_BSFixedString_Entry {
void BSFixedString_ctor_BSFixedString(void* apThis);

void* BSTScrapSet_Entry_ctor_BSTScrapSet_BSFixedString_Entry(void* apThis)
{
	BSFixedString_ctor_BSFixedString(apThis);
	return apThis;
}
}   // namespace ns_BSTScrapSet_Entry_ctor_BSTScrapSet_BSFixedString_Entry

// @f4 0x1427009b0
namespace ns_BSTScrapSet_Entry_ctor_BSScriptBoundScript {
void BSFixedString_ctor_void(void* apThis);

void* BSTScrapSet_Entry_ctor_BSScriptBoundScript(void* apThis)
{
	BSFixedString_ctor_void(apThis);
	return apThis;
}
}   // namespace ns_BSTScrapSet_Entry_ctor_BSScriptBoundScript

// @f4 0x1427009d0
namespace ns_BSTBTreePolicy_EntryAccum_ctor_BSScriptBoundScript {
void BSFixedString_ctor_void(void*);

void* BSTBTreePolicy_EntryAccum_ctor_BSScriptBoundScript(void* apArg1)
{
    BSFixedString_ctor_void(apArg1);
    *reinterpret_cast<uintptr_t*>(reinterpret_cast<uint8_t*>(apArg1) + 8) = 0;
    return apArg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_ctor_BSScriptBoundScript

// @f4 0x1427009f0
namespace ns_BSScript_BoundScript_PropertySetting_ctor_BSScript_BoundScript_PropertySetting {
struct Object {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_BSFixedString(Object* object);
void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void* value, void* source);

// Copy-constructs the object: its head through BSFixedString_ctor_BSFixedString, its value at +8 through BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue.
Object* BSScript_BoundScript_PropertySetting_ctor(Object* object, Object* other)
{
    BSFixedString_ctor_BSFixedString(object);
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(object->value, other->value);
    return object;
}
}   // namespace ns_BSScript_BoundScript_PropertySetting_ctor_BSScript_BoundScript_PropertySetting

// @f4 0x142700a20
namespace ns_BSScript_BoundScript_PropertySetting_ctor_void {
// Stand-in for the leading string member; its default constructor is BSFixedString_ctor_void.
class Name_BSFixedString_ctor_void
{
public:
    Name_BSFixedString_ctor_void();

    const char* data;
};

class Entry : public Name_BSFixedString_ctor_void
{
public:
    Entry();

    uint16_t low;              // 0x08
    uint16_t high;             // 0x0a
    void* first;               // 0x10
    void* second;              // 0x18
};

Entry::Entry()
{
    low = 0;
    high = 1;
    second = 0;
    first = 0;
}
}   // namespace ns_BSScript_BoundScript_PropertySetting_ctor_void

// @f4 0x142700a50
namespace ns_BSScript_StructElement_ctor_BSFixedString_BSScript_BoundScript_SimpleValue {
struct Object {
    char head[8];
    char value[1];  // 08
};
void BSFixedString_ctor_BSFixedString(Object* object);
void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(void* value, void* source);

// Constructs the object (BSFixedString_ctor_BSFixedString) with its value at +8 built from the source.
Object* BSScript_StructElement_ctor_BSFixedString_BSScript_BoundScript_SimpleValue(Object* object, void* unused, void* source)
{
    BSFixedString_ctor_BSFixedString(object);
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(object->value, source);
    return object;
}
}   // namespace ns_BSScript_StructElement_ctor_BSFixedString_BSScript_BoundScript_SimpleValue

// @f4 0x142700a80
namespace ns_BSScript_StructElement_ctor_void {
struct Object
{
    uint8_t unknown000[0x8];
    uint16_t unknown008;
    uint16_t unknown00a;
    uint8_t unknown00c[0x4];
    void* unknown010;
    void* unknown018;
};

void BSFixedString_ctor_void(Object* object);

Object* BSScript_StructElement_ctor_void(Object* object)
{
    BSFixedString_ctor_void(object);
    object->unknown008 = 0;
    object->unknown00a = 1;
    object->unknown018 = nullptr;
    object->unknown010 = nullptr;
    return object;
}
}   // namespace ns_BSScript_StructElement_ctor_void

// @f4 0x142700ac0
namespace ns_BSTArray_BSScript_BoundScript_PropertySetting_BSScrapArrayAllocator_dtor {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void BSTArrayBase_dtor(BSTArrayBase*) throw();

struct Value {
    uint8_t bytes[0x18];
};
void BSScript_BoundScript_SimpleValue_DestructValue(Value*) throw();

struct Element {
    BSFixedString name;             // 0x00
    Value value;          // 0x08
};

struct Array : BSScrapArrayAllocator {
    BSTArrayBase base;              // 0x18

    void BSTArray_BSScript_BoundScript_PropertySetting_BSScrapArrayAllocator_dtor() throw();
};

void Array::BSTArray_BSScript_BoundScript_PropertySetting_BSScrapArrayAllocator_dtor() throw()
{
    Element* e = (Element*)data;
    if (e) {
        uint32_t n = base.size;
        if (n != 0) {
            uint64_t i = n;
            do {
                BSScript_BoundScript_SimpleValue_DestructValue(&e->value);
                e->name.~BSFixedString();
                ++e;
                --i;
            } while (i != 0);
        }
        Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_BSScript_BoundScript_PropertySetting_BSScrapArrayAllocator_dtor

// @f4 0x142700b40
namespace ns_BSTBTreePolicy_dtor_BSScriptBoundScript {
class BSFixedString {
public:
    ~BSFixedString() throw();

    const char* pData;
};

template <class T>
class BSTScrapSet {
public:
    struct Entry {
        T key;
    };
};

struct BSTObjectArenaScrapAllocBase {
    ~BSTObjectArenaScrapAllocBase() throw();

    void* pAllocator;
};

struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    void Deallocate(void* pBlock) const throw();
};

template <class Key, class Value, class Entry, class Allocator, uint32_t AllocSize, uint32_t MinSize>
class BSTBTreePolicy : public Allocator {
public:
    struct NoOpFunctor {};

    struct Node {
        Entry aEntries[6];
        Node* pChildren[7];
        uint32_t uiEntryCount;
    };

    ~BSTBTreePolicy();

private:
    template <class Functor>
    void ClearNode(Node** ppNode, Functor& rFunctor, bool bFree) throw();

    uint32_t uiActiveEntry;
    uint32_t uiAllocatedSize;
    Node* pRoot;
    Node* pAvailNodes;
};

// src: PC_PDB_2019 0x142700b40
template <>
BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry, BSTObjectArenaScrapAlloc, 128, 0>::~BSTBTreePolicy() {
    Node** ppRoot = &pRoot;
    Node* pNode = *ppRoot;
    if (pNode) {
        uint32_t uiCount = pNode->uiEntryCount;
        if (uiCount > 0) {
            NoOpFunctor kFunctor;
            Node** ppChild = pNode->pChildren;
            BSTScrapSet<BSFixedString>::Entry* pEntry = pNode->aEntries;
            do {
                ClearNode(ppChild, kFunctor, true);
                pEntry->key.~BSFixedString();
                ++ppChild;
                ++pEntry;
                --uiCount;
            } while (uiCount != 0);
            ClearNode(ppChild, kFunctor, true);
        }
        BSTObjectArenaScrapAlloc::Deallocate(pNode);
        uiAllocatedSize -= 6;
    }
    *ppRoot = 0;
    for (Node* pAvail = pAvailNodes; pAvail; ) {
        Node* pCur = pAvail;
        pAvail = pAvail->pChildren[0];
        BSTObjectArenaScrapAlloc::Deallocate(pCur);
    }
    uiActiveEntry = 0;
}
}   // namespace ns_BSTBTreePolicy_dtor_BSScriptBoundScript

// @f4 0x142700c40
namespace ns_BSScript_BoundScript_PropertySetting_dtor {
struct FixedString {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);
// Destructor of the member at +8.
void BSScript_BoundScript_SimpleValue_DestructValue(void* member);

// A named entry: the name, then its data.
struct NamedEntry {
    FixedString name;  // 00
    char data[8];               // 08

    void BSScript_BoundScript_PropertySetting_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry::BSScript_BoundScript_PropertySetting_dtor()
{
    BSScript_BoundScript_SimpleValue_DestructValue(data);
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSScript_BoundScript_PropertySetting_dtor

// @f4 0x142700c60
namespace ns_BSScript_StructElement_dtor {
struct FixedString {
    const char* data;
};
// BSFixedString destructor.
void BSFixedString_dtor(FixedString* string);
// Destructor of the member at +8.
void BSScript_BoundScript_SimpleValue_DestructValue(void* member);

// A named entry: the name, then its data.
struct NamedEntry {
    FixedString name;  // 00
    char data[8];               // 08

    void BSScript_StructElement_dtor();
};

// Destructor: destroy the data, then the name.
void NamedEntry::BSScript_StructElement_dtor()
{
    BSScript_BoundScript_SimpleValue_DestructValue(data);
    BSFixedString_dtor(&name);
}
}   // namespace ns_BSScript_StructElement_dtor

// @f4 0x142700c80
namespace ns_BSScript_BoundScript_operator_new {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)

// Allocates base + count 32-byte entries on the engine heap.
void* BSScript_BoundScript_operator_new(size_t base, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, base + (static_cast<size_t>(count) << 5), 0, false);
}
}   // namespace ns_BSScript_BoundScript_operator_new

// @f4 0x142700cf0
namespace ns_BSTScrapSet_Entry_operator_assign_BSTScrapSet_BSFixedString_Entry {
void BSFixedString_operator_assign_BSFixedString(void* apThis);

void* BSTScrapSet_Entry_operator_assign_BSTScrapSet_BSFixedString_Entry(void* apThis)
{
	BSFixedString_operator_assign_BSFixedString(apThis);
	return apThis;
}
}   // namespace ns_BSTScrapSet_Entry_operator_assign_BSTScrapSet_BSFixedString_Entry

// @f4 0x142700d10
namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSScriptBoundScript {
void BSFixedString_operator_assign_BSFixedString(void*);
void* BSTBTreePolicy_EntryAccum_operator_assign_BSScriptBoundScript(void* apArg1, void* apArg2)
{
    BSFixedString_operator_assign_BSFixedString(apArg1);
    void* value = *(void**)((uintptr_t)apArg2 + 8);
    *(void**)((uintptr_t)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_operator_assign_BSScriptBoundScript

// @f4 0x142700d50
namespace ns_BSScript_BoundScript_PropertySetting_operator_assign {
struct BSFixedString
{
    uint8_t data[8];
};

namespace BSScript {
namespace BoundScript {

struct SimpleValue
{
};

struct PropertySetting
{
    BSFixedString name;
    SimpleValue value;

    PropertySetting& operator=(const PropertySetting& __that);
};

}
}

extern "C" BSFixedString& BSFixedString_operator_assign_BSFixedString(BSFixedString* thisObj, const BSFixedString* other);
extern "C" void BSScript_BoundScript_SimpleValue_DestructValue(BSScript::BoundScript::SimpleValue* value);
extern "C" BSScript::BoundScript::SimpleValue* BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(BSScript::BoundScript::SimpleValue* thisObj, const BSScript::BoundScript::SimpleValue* other);

// src: PC_PDB_2019 0x142700d50
BSScript::BoundScript::PropertySetting& BSScript::BoundScript::PropertySetting::operator=(BSScript::BoundScript::PropertySetting const& __that)
{
    BSFixedString_operator_assign_BSFixedString(&name, &__that.name);
    const BSScript::BoundScript::SimpleValue* otherValuePtr = (const BSScript::BoundScript::SimpleValue*)((uint8_t*)&__that + 8);
    BSScript::BoundScript::SimpleValue* valuePtr = &value;
    if (otherValuePtr != valuePtr) {
        BSScript_BoundScript_SimpleValue_DestructValue(valuePtr);
        if (valuePtr) {
            BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(valuePtr, otherValuePtr);
        }
    }
    return *this;
}
}   // namespace ns_BSScript_BoundScript_PropertySetting_operator_assign

// @f4 0x142700db0
namespace ns_BSScript_StructElement_operator_assign_BSScriptBoundScript {
uint64_t BSFixedString_ctor_BSFixedString_2(uint64_t);
uint64_t BSFixedString_operator_assign_BSFixedString_2(uint64_t, uint64_t);
uint64_t BSFixedString_dtor(uint64_t);
uint64_t BSSwap_BSScript_BoundScript_SimpleValue(uint64_t, uint64_t);

uint64_t BSScript_StructElement_operator_assign(uint64_t arg1, uint64_t arg2)
{
    uint64_t outputValue1;
    BSFixedString_ctor_BSFixedString_2(reinterpret_cast<uintptr_t>(&outputValue1));
    BSFixedString_operator_assign_BSFixedString_2(arg2, arg1);
    BSFixedString_operator_assign_BSFixedString_2(arg1, reinterpret_cast<uintptr_t>(&outputValue1));
    BSFixedString_dtor(reinterpret_cast<uintptr_t>(&outputValue1));
    BSSwap_BSScript_BoundScript_SimpleValue(arg1 + 0x8, arg2 + 0x8);
    return arg1;
}
}   // namespace ns_BSScript_StructElement_operator_assign_BSScriptBoundScript

// @f4 0x142700e10
namespace ns_BSScript_StructElement_operator_assign_BSScriptBoundScript_2 {
// Stand-ins for the engine types; the shared headers do not define them yet.
struct NameString {
    unsigned char bytes[8];
};

struct SimpleValue {
    unsigned char bytes[8];
};

void BSFixedString_operator_assign_BSFixedString(NameString* self, const NameString* other);
void BSScript_BoundScript_SimpleValue_DestructValue(SimpleValue* self);
void BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(SimpleValue* self, const SimpleValue* other);

namespace BSScript {
namespace {
struct StructElement {
    NameString name;
    SimpleValue value;
    StructElement& operator=(const StructElement& other);
};

// src: PC_PDB_2019 0x142700e10
StructElement& StructElement::operator=(const StructElement& other) {
    BSFixedString_operator_assign_BSFixedString(&name, &other.name);
    SimpleValue* src = const_cast<SimpleValue*>(&other.value);
    SimpleValue* dst = &value;
    if (src != dst) {
        BSScript_BoundScript_SimpleValue_DestructValue(dst);
        if (dst != nullptr)
            BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(dst, src);
    }
    return *this;
}
} // namespace
} // namespace BSScript
}   // namespace ns_BSScript_StructElement_operator_assign_BSScriptBoundScript_2

// @f4 0x142700e70
namespace ns_BSScript_StructElement_operator_eq {
struct Key {
    void* type;     // 00
    char rest[1];   // 08
};
bool BSScript_BoundScript_SimpleValue_operator_eq(void* a, void* b);

// True when both keys have the same type and BSScript_BoundScript_SimpleValue_operator_eq says their rests are equal.
bool BSScript_StructElement_operator_eq(Key* a, Key* b)
{
    if (a->type == b->type && BSScript_BoundScript_SimpleValue_operator_eq(a->rest, b->rest)) {
        return true;
    }
    return false;
}
}   // namespace ns_BSScript_StructElement_operator_eq

// @f4 0x142700ed0
namespace ns_BSScript_BoundScript_SimpleValue_vector_deleting_dtor {
// src: PC_PDB_2019 0x140042ca0
// Shared/ExtraData/BGSObjectInstanceExtra.cpp: SimpleValue::`vector deleting destructor'

class MemoryManager
{
public:
    static MemoryManager& GetSingleton();
    void Deallocate(void* pvMem, bool bAligned);

protected:
    static void UpdateInitState(char* pcInstance, unsigned int* puiState);
};

// The global memory manager and its initialization state.
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

class TESForm;
struct ContainerItemExtra;

namespace BSScript {
namespace BoundScript {
struct SimpleValue
{
public:
    static void Destroy(SimpleValue* p) { p->DestructValue(); }
private:
    void DestructValue();
public:

    TESForm* pForm;
    ContainerItemExtra* pItemExtra;
    unsigned short sCount;
    unsigned short sLevel;
    unsigned char cChanceNone;
};

// Destroys one SimpleValue, or (flag 2) an array of them whose element count is stored just before the first.
void* BSScript_BoundScript_SimpleValue_vector_deleting_dtor(SimpleValue* pObject, unsigned int uiFlags)
{
    if (uiFlags & 2)
    {
        unsigned __int64* puiBlock = reinterpret_cast<unsigned __int64*>(pObject) - 1;
        int iCount = *reinterpret_cast<int*>(puiBlock);
        SimpleValue* pElement = pObject + iCount;
        while (--iCount >= 0)
            SimpleValue::Destroy(--pElement);
        if (uiFlags & 1)
            MemoryManager::GetSingleton().Deallocate(puiBlock, false);
        return puiBlock;
    }

    SimpleValue::Destroy(pObject);
    if (uiFlags & 1)
        MemoryManager::GetSingleton().Deallocate(pObject, false);
    return pObject;
}
}
}
}   // namespace ns_BSScript_BoundScript_SimpleValue_vector_deleting_dtor

// @f4 0x142700fb0
namespace ns_BSScript_StructElement_vector_deleting_dtor {
struct Scratch;

struct StringSlot {
    void* unk00;
};

struct Element {
    StringSlot unk00;
    StringSlot unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct CountHeader {
    int32_t count;
    int32_t unk04;
};

void BSScript_BoundScript_SimpleValue_DestructValue(StringSlot* slot);
void BSFixedString_dtor(Scratch*);
void MemoryManager_Deallocate(void*,void*,bool);
void MemoryManager_UpdateInitState(void*,int*);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

static inline void releaseBlock(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate((void*)(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer)), block, 0);
}

void* BSScript_StructElement_vector_deleting_dtor(Element* data, int flags)
{
    if (flags & 2)
    {
        int32_t remaining = reinterpret_cast<const CountHeader*>(data)[-1].count;
        Element* end = data + remaining;
        while (--remaining >= 0)
        {
            --end;
            BSScript_BoundScript_SimpleValue_DestructValue(&end->unk08);
            BSFixedString_dtor((Scratch*)&end->unk00);
        }
        if (flags & 1)
            releaseBlock(reinterpret_cast<CountHeader*>(data) - 1);
        return reinterpret_cast<CountHeader*>(data) - 1;
    }
    BSScript_BoundScript_SimpleValue_DestructValue(&data->unk08);
    BSFixedString_dtor((Scratch*)&data->unk00);
    if (flags & 1)
        releaseBlock(data);
    return data;
}
}   // namespace ns_BSScript_StructElement_vector_deleting_dtor

// @f4 0x1427010b0
namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSScriptBoundScript {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*, int);

void* BSTScrapSet_Entry_scalar_deleting_dtor_BSScriptBoundScript(void* apArg1, int apArg2)
{
    BSFixedString_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScrapSet_Entry_scalar_deleting_dtor_BSScriptBoundScript

// @f4 0x142701110
namespace ns_BSScript_BoundScript_PropertySetting_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_BoundScript_SimpleValue_DestructValue(void*, int);
void BSFixedString_dtor(void*);

void* BSScript_BoundScript_PropertySetting_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_BoundScript_SimpleValue_DestructValue((char*)apArg1 + 8, apArg2);
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_BoundScript_PropertySetting_scalar_deleting_dtor

// @f4 0x142701180
namespace ns_BSScript_StructElement_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSScript_BoundScript_SimpleValue_DestructValue(void*, int);
void BSFixedString_dtor(void*);

void* BSScript_StructElement_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSScript_BoundScript_SimpleValue_DestructValue((char*)apArg1 + 8, apArg2);
    BSFixedString_dtor(apArg1);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSScript_StructElement_scalar_deleting_dtor

// @f4 0x1427012b0
namespace ns_BSTArray_AddUninitialized_BSScriptBoundScript {
struct BSScript_BoundScript_PropertySetting;  // BSScript::BoundScript::PropertySetting
class ScrapHeap;

// BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
struct BSScript_BoundScript_PropertySettingArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSScript_BoundScript_PropertySettingArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSScript::BoundScript::PropertySetting) */);
}
}   // namespace ns_BSTArray_AddUninitialized_BSScriptBoundScript

// @f4 0x1427012f0
namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSScriptBoundScript {
class BSFixedString
{
public:
    ~BSFixedString();
    uint8_t unknown000[8];
};

struct Entry
{
    BSFixedString name;
    uint64_t value;
};

struct Source
{
    BSFixedString names[6];
    uint64_t values[1];
};

void BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSScriptBoundScript(Entry* entry, Source* source, uint32_t index)
{
    entry->name.~BSFixedString();
    const size_t size = sizeof(BSFixedString);
    memcpy_s(&entry->name, size, &source->names[index], size);
    entry->value = source->values[index + 1];
}
}   // namespace ns_BSTBTreePolicy_EntryAccum_AdoptNodeEntry_BSScriptBoundScript

// @f4 0x142701380
namespace ns_BSTArray_Clear_BSScriptBoundScript {
// src: Bethesda's BSFixedString (destructor is an import)
class BSFixedString
{
public:
    ~BSFixedString();
    void* data;
};

struct BSTArray_Clear_BSScriptBoundScript_Value
{
    void BSScript_BoundScript_SimpleValue_DestructValue(); // destructor
    uint8_t data[0x18];
};

// A named value (32 bytes).
struct BSTArray_Clear_BSScriptBoundScript_Entry
{
    BSFixedString       name;  // 0x00
    BSTArray_Clear_BSScriptBoundScript_Value value; // 0x08
};

// Reasoned: a BSTArray of named values.
struct BSTArray_Clear_BSScriptBoundScript_Array
{
    void BSScrapArrayAllocator_Deallocate(); // frees the storage
    void BSTArray_Clear_BSScriptBoundScript(bool freeMemory);

    uint64_t             unk00;
    BSTArray_Clear_BSScriptBoundScript_Entry* data;     // 0x08
    uint32_t             capacity; // 0x10
    uint32_t             unk14;
    uint32_t             size;     // 0x18
};

// Destroys the entries; frees the storage too when asked.
void BSTArray_Clear_BSScriptBoundScript_Array::BSTArray_Clear_BSScriptBoundScript(bool freeMemory)
{
    BSTArray_Clear_BSScriptBoundScript_Entry* entry = data;
    if (entry)
    {
        if (size)
        {
            uint64_t remaining = size;
            do
            {
                entry->value.BSScript_BoundScript_SimpleValue_DestructValue();
                entry->name.~BSFixedString();
                ++entry;
            } while (--remaining);
        }
        if (freeMemory)
            BSScrapArrayAllocator_Deallocate();
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_BSScriptBoundScript

// @f4 0x142701420
namespace ns_BSTBTreePolicy_ClearImpl_BSScriptBoundScript {
class BSFixedString;

// A scrap-set entry container.  src: PC_PDB_2019
template <class T>
class BSTScrapSet
{
public:
    struct Entry
    {
        char m_pad000[0x20];
    };
};

// A scrap-arena allocator base.  src: PC_PDB_2019
struct BSTObjectArenaScrapAlloc
{
public:
    void Deallocate(void* apMemory) const;
    char m_pad000[8];
};

// The B-tree policy of a scrap set.  src: PC_PDB_2019
template <class Key, class Value, class Entry, class Alloc, int N, int M>
class BSTBTreePolicy : public Alloc
{
public:
    struct Node
    {
        char m_pad000[0x30];
        Node* m_pNext;   // 0x30
    };

    struct NoOpFunctor
    {
    };

    uint32_t uiActiveEntry;      // 0x08
    uint32_t uiAllocatedSize;    // 0x0c
    Node* pRoot;                 // 0x10
    Node* pAvailNodes;           // 0x18

    template <class F>
    void ClearNode(Node** appNode, F& aFunctor, bool abFreeMemory);

    void ClearImpl(bool abFreeMemory);
};

typedef BSTBTreePolicy<BSFixedString, BSFixedString, BSTScrapSet<BSFixedString>::Entry,
                       BSTObjectArenaScrapAlloc, 128, 0> Policy;

extern "C" void BSTBTreePolicy_ClearNode_BSScriptBoundScript(void* apThis, void** appNode, void* apFunctor, bool abFreeMemory);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(const void* apThis, void* apMemory);

// src: PC_PDB_2019 0x142701420
template <class Key, class Value, class Entry, class Alloc, int N, int M>
void BSTBTreePolicy<Key, Value, Entry, Alloc, N, M>::ClearImpl(bool abFreeMemory)
{
    NoOpFunctor kFunctor;
    BSTBTreePolicy_ClearNode_BSScriptBoundScript(this, (void**)&pRoot, &kFunctor, abFreeMemory);

    if (abFreeMemory)
    {
        Node* pNode = pAvailNodes;
        while (pNode != NULL)
        {
            Node* pCur = pNode;
            pNode = pCur->m_pNext;
            BSTObjectArenaScrapAlloc_Deallocate(this, pCur);
        }
    }
    uiActiveEntry = 0;
}

template void Policy::ClearImpl(bool abFreeMemory);
}   // namespace ns_BSTBTreePolicy_ClearImpl_BSScriptBoundScript

// @f4 0x142701490
namespace ns_BSTBTreePolicy_DeleteNode_BSScriptBoundScript {
void BSTObjectArenaScrapAlloc_Deallocate(void);

void BSTBTreePolicy_DeleteNode_BSScriptBoundScript(void* apArg1, void* apArg2, uint8_t apArg3)
{
    void* obj = apArg1;
    if (apArg3 != 0)
    {
        BSTObjectArenaScrapAlloc_Deallocate();
        *((int32_t*)((uintptr_t)obj + 0xc)) -= 6;
    }
    else
    {
        void* value = *((void**)((uintptr_t)obj + 0x18));
        *((int32_t*)((uintptr_t)apArg2 + 0x68)) = 0;
        *((void**)((uintptr_t)apArg2 + 0x30)) = value;
        *((void**)((uintptr_t)obj + 0x18)) = apArg2;
    }
}
}   // namespace ns_BSTBTreePolicy_DeleteNode_BSScriptBoundScript

// @f4 0x1427014d0
namespace ns_BSTArray_DestructItems_BSScriptBoundScript {
class BSFixedString { const void* entry; };

namespace BSScript {
    class BoundScript {
    public:
        struct PropertySetting {
            BSFixedString name;
            struct Value {
                unsigned short type;
                unsigned char payload[22];
            } value;
        };
    };
}

class ScrapHeap;
extern void BSScript_BoundScript_SimpleValue_DestructValue(BSScript::BoundScript::PropertySetting::Value* value);
extern void BSFixedString_dtor(BSFixedString* string);

template <class T, class Allocator> class BSTArray;
template <> class BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>
    : public BSScrapArrayAllocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x1427014d0
void BSTArray<BSScript::BoundScript::PropertySetting, BSScrapArrayAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSScript::BoundScript::PropertySetting Element;
    Element* first = static_cast<Element*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        BSScript_BoundScript_SimpleValue_DestructValue(&first[i].value);
        BSFixedString_dtor(&first[i].name);
    }
}
}   // namespace ns_BSTArray_DestructItems_BSScriptBoundScript

// @f4 0x142701550
namespace ns_BSTHashMapBase_GetAt_BSScriptBoundScript {
uint64_t BSFixedString_operator_assign_BSFixedString(uint64_t, uint64_t);
uint64_t BSScript_BoundScript_SimpleValue_DestructValue(uint64_t);
uint64_t BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(uint64_t, uint64_t);

void BSTHashMapBase_GetAt_BSScriptBoundScript(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return;
    }
    BSFixedString_operator_assign_BSFixedString(arg3, value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value3 + 8) == arg4) {
        return;
    }
    BSScript_BoundScript_SimpleValue_DestructValue(arg4);
    if (arg4 == 0) {
        return;
    }
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(arg4, (value3 + 8));
    return;
}
}   // namespace ns_BSTHashMapBase_GetAt_BSScriptBoundScript

// @f4 0x1427015a0
namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptBoundScript {
uint64_t BSFixedString_operator_assign_BSFixedString(uint64_t, uint64_t);
uint64_t BSScript_BoundScript_SimpleValue_DestructValue(uint64_t);
uint64_t BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_BSScriptBoundScript(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    if (value1 == 0) {
        return;
    }
    BSFixedString_operator_assign_BSFixedString(arg3, value1);
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    if ((value3 + 8) == arg4) {
        return;
    }
    BSScript_BoundScript_SimpleValue_DestructValue(arg4);
    if (arg4 == 0) {
        return;
    }
    BSScript_BoundScript_SimpleValue_ctor_BSScript_BoundScript_SimpleValue(arg4, (value3 + 8));
    return;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BSScriptBoundScript

// @f4 0x1427015f0
namespace ns_BSTArray_InitialReserve_BSScriptBoundScript {
// BSTArray_InitialReserve_BSScriptBoundScript: passes a count to the BSTArrayBase operation BSTArrayBase_InitialReserve for an array of 32-byte items, with a functor
// that lets it grow or free the array's BSScrapArrayAllocator block.
// src: reasoned (the shape of a BSTArray member; BSTArrayBase and BSTArrayAllocatorFunctor from the shared header)

uint32_t BSTArrayBase_InitialReserve(BSTArrayBase* a_base, BSTArrayBase::IAllocatorFunctor& a_allocator, uint32_t a_count, uint32_t a_itemSize);

struct Array {
    void BSTArray_InitialReserve_BSScriptBoundScript(uint32_t a_count);

    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;  // 18
};

void Array::BSTArray_InitialReserve_BSScriptBoundScript(uint32_t a_count)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, a_count, 32);
}
}   // namespace ns_BSTArray_InitialReserve_BSScriptBoundScript

// @f4 0x142701630
namespace ns_BSTBTreePolicy_MoveToNode_BSScriptBoundScript {
// Copies a run of elements to the destination, then the matching run seven elements further on.
void BSTBTreePolicy_MoveToNode_BSScriptBoundScript(uint64_t* destination, uint32_t destinationIndex, const uint64_t* source, uint32_t sourceIndex, uint32_t count)
{
    if (count != 0) {
        size_t bytes = count * sizeof(uint64_t);
        size_t to = destinationIndex;
        size_t from = sourceIndex;
        memcpy_s(&destination[to], bytes, &source[from], bytes);
        memcpy_s(&destination[to + 7], bytes, &source[from + 7], bytes);
    }
}
}   // namespace ns_BSTBTreePolicy_MoveToNode_BSScriptBoundScript

// @f4 0x1427016b0
namespace ns_BSTBTreePolicy_NewNode_BSScriptBoundScript {
extern void* BSTObjectArenaScrapAlloc_Allocate(void* pool, uint32_t size);

void* BSTBTreePolicy_NewNode_BSScriptBoundScript(void* pool)
{
    uint8_t* node = *reinterpret_cast<uint8_t**>(static_cast<uint8_t*>(pool) + 0x18);
    if (node != nullptr) {
        *reinterpret_cast<void**>(static_cast<uint8_t*>(pool) + 0x18) =
            *reinterpret_cast<void**>(node + 0x30);
    } else {
        node = static_cast<uint8_t*>(BSTObjectArenaScrapAlloc_Allocate(pool, 0x80));
        *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(pool) + 0xc) += 6;
    }
    *reinterpret_cast<void**>(node + 0x30) = nullptr;
    *reinterpret_cast<uint32_t*>(node + 0x68) = 0;
    return node;
}
}   // namespace ns_BSTBTreePolicy_NewNode_BSScriptBoundScript

// @f4 0x142701790
namespace ns_BSTScatterTableBase_ReserveImpl_BSScriptBoundScript {
struct Heap;
struct Entry
{
    uint64_t key;
    uint64_t value;
    uint64_t hash;
    uint64_t state;
    Entry* next;
};

struct HashTable
{
    uint32_t size;
    uint32_t capacity;
    uint32_t available;
    uint32_t freeHint;
    Entry* sentinel;
    Heap* heap;
    Entry* entries;
};

void* ScrapHeap_Allocate_u_int64_u_int64(Heap* heap, size_t bytes, uint32_t alignment);

void BSTScatterTableBase_ReserveImpl_BSScriptBoundScript(HashTable* table, uint32_t requestedCapacity)
{
    if (requestedCapacity == 0)
        return;
    if (table->entries == 0 && table->capacity == 0)
    {
        uint32_t capacity = 1;
        uint32_t steps = 31;
        while (capacity < requestedCapacity && steps--)
            capacity *= 2;

        table->entries = static_cast<Entry*>(ScrapHeap_Allocate_u_int64_u_int64(table->heap, sizeof(Entry) * capacity, 16));
        if (table->entries)
        {
            table->capacity = capacity;
            table->available = capacity;
            table->freeHint = capacity;
            Entry* entry = table->entries;
            for (; capacity != 0; --capacity, ++entry)
                entry->next = 0;
        }
    }
}
}   // namespace ns_BSTScatterTableBase_ReserveImpl_BSScriptBoundScript

// @f4 0x142701850
namespace ns_BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString {
// BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString: inserts a key and its value into a block-based map: when the map has no root block yet, one is taken
// from the spare chain or allocated (BSTObjectArenaScrapAlloc_Allocate, 0x80 bytes, counting 6 more units), emptied and made the root;
// then BSTBTreePolicy_InsertEntry_BSScriptBoundScript_2 inserts from the root. The map and its blocks are private stand-ins in own words.

struct MapBlock
{
    uint8_t unknown000[0x30];
    MapBlock* next;
    uint8_t unknown038[0x30];
    uint32_t count;
    uint8_t unknown06c[0x14];
};

struct InsertResult;

struct BlockMap
{
    void BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString(void* key, void* value);
    MapBlock* BSTObjectArenaScrapAlloc_Allocate(uint32_t size);   // allocates a block
    void BSTBTreePolicy_InsertEntry_BSScriptBoundScript_2(MapBlock** root, void* key, void* value, InsertResult** result, bool replace);

    uint8_t unknown000[0xc];
    int32_t units;
    MapBlock* root;
    MapBlock* spare;
};

void BlockMap::BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString(void* key, void* value)
{
    if (!root)
    {
        MapBlock* block = spare;
        if (block)
        {
            spare = block->next;
        }
        else
        {
            block = BSTObjectArenaScrapAlloc_Allocate(sizeof(MapBlock));
            units += 6;
        }
        block->count = 0;
        root = block;
        block->next = 0;
    }
    InsertResult* result;
    BSTBTreePolicy_InsertEntry_BSScriptBoundScript_2(&root, key, value, &result, false);
}
}   // namespace ns_BSTBTreePolicy_SetAtImpl_BSFixedString_BSFixedString

// @f4 0x1427018e0
namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSScriptBoundScript {
void BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

void BSTBTreePolicy_Node_SetFromAccum_BSScriptBoundScript(int64_t argument1,uint32_t argument2,int64_t argument3)

{
  int64_t value1;

  value1 = argument1 + (uint64_t)argument2 * 8;
  if (value1 != 0) {
    BSFixedString_ctor_BSFixedString((uint64_t)(value1),(uint64_t)(argument3));
  }
  *(uint64_t *)(argument1 + 0x30 + (uint64_t)(argument2 + 1) * 8) = *(uint64_t *)(argument3 + 8);
  return;
}
}   // namespace ns_BSTBTreePolicy_Node_SetFromAccum_BSScriptBoundScript

// @f4 0x142701960
namespace ns_BSTBTreePolicy_ShiftRight_BSScriptBoundScript {
// Shifts the slots above index up by one in both 64-bit arrays.
void BSTBTreePolicy_ShiftRight_BSScriptBoundScript(uint64_t* items, uint32_t index, uint32_t last)
{
    uint32_t count = last - index;
    if (count == 0)
        return;

    memmove_s(items + index + 1, count * sizeof(uint64_t), items + index, count * sizeof(uint64_t));
    memmove_s(items + index + 8, count * sizeof(uint64_t), items + index + 7, count * sizeof(uint64_t));
}
}   // namespace ns_BSTBTreePolicy_ShiftRight_BSScriptBoundScript

// @f4 0x142b47ae0
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript {
class BSFixedString;

extern BSFixedString sBaseObjectNameC_BSScriptBoundScript;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BSScriptBoundScript, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript

// @f4 0x142b47b10
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript {
extern unsigned char string_2[];
extern unsigned char sEmptyStateNameC_BSScriptBoundScript[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript();

void init_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript()
{
    BSFixedString_ctor_char(sEmptyStateNameC_BSScriptBoundScript, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript

// @f4 0x142b47b40
namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript {
class BSFixedString;

extern BSFixedString sSelfVarNameC_BSScriptBoundScript;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BSScriptBoundScript, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript

// @f4 0x142b47b70
namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptBoundScript {
class BSFixedString;

extern BSFixedString sStateVarNameC_BSScriptBoundScript;
extern void BSFixedString_ctor_char(BSFixedString* value, const char* text);
extern void atexit_BSScript_Constants_sStateVarNameC_BSScriptBoundScript();
extern int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BSScriptBoundScript()
{
    BSFixedString_ctor_char(&sStateVarNameC_BSScriptBoundScript, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BSScriptBoundScript);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BSScriptBoundScript

// @f4 0x142b47ba0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BSScriptBoundScript[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BSScriptBoundScript, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript

// @f4 0x142c07490
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_BSScriptBoundScript;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript() { BSFixedString_dtor(&sBaseObjectNameC_BSScriptBoundScript); }
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BSScriptBoundScript

// @f4 0x142c074a0
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_BSScriptBoundScript;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript() { BSFixedString_dtor(&sEmptyStateNameC_BSScriptBoundScript); }
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BSScriptBoundScript

// @f4 0x142c074b0
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_BSScriptBoundScript;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript() { BSFixedString_dtor(&sSelfVarNameC_BSScriptBoundScript); }
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BSScriptBoundScript

// @f4 0x142c074c0
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptBoundScript {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_BSScriptBoundScript;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sStateVarNameC_BSScriptBoundScript() { BSFixedString_dtor(&sStateVarNameC_BSScriptBoundScript); }
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BSScriptBoundScript

// @f4 0x142c074d0
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_BSScriptBoundScript;
void BSFixedString_dtor(void *object);

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BSScriptBoundScript); }
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BSScriptBoundScript
