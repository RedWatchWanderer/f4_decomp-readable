// Functions of bssystem/BSFixedString in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include "BSSpinLock.h"
#include <stdlib.h>
#include <stdio.h>
#include <math.h>
#include <new>
#include "BSTArray.h"

// @f4 0x141b41a60
namespace ns_BSStringPool_InitSDM {
// Does nothing (an empty override or callback).
void BSStringPool_InitSDM()
{
}
}   // namespace ns_BSStringPool_InitSDM

// @f4 0x141b41a70
namespace ns_BSStringPool_IterationCallback_dtor {
// The destructor of BSStringPool::IterationCallback: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace BSStringPool {
// src: RTTI
class IterationCallback {
public:
    virtual ~IterationCallback();
};
}

BSStringPool::IterationCallback::~IterationCallback()
{
}
}   // namespace ns_BSStringPool_IterationCallback_dtor

// @f4 0x141b41a90
namespace ns_BSStringPool_Iterate {
// Walks every string in the pool, bucket by bucket under each bucket's shared lock, handing each entry's text to the
// callback (wide strings to the first slot, narrow ones to the second).

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

namespace BSStringPool
{
    class IterationCallback
    {
    public:
        virtual void VisitWide_(uint16_t ausBucket, void* apString) = 0;
        virtual void Visit_(uint16_t ausBucket, void* apString) = 0;
    };

    struct BucketLock_
    {
        long iState;
        uint32_t uiUnk04;
        uint64_t uiUnk08;
    };

    struct Entry
    {
        enum
        {
            FLAG_EXTERNAL_SHIFT = 14,
            FLAG_WIDE_SHIFT = 15
        };

        Entry* pNext;
        volatile uint32_t uiFlags;   // 0x08
        uint32_t uiUnk0C;
        Entry* pProxy;               // 0x10
        uint8_t ucData;              // 0x18
    };

    struct BucketTable_
    {
        Entry* pBuckets[0x10000];
        BucketLock_ Locks[0x80];
    };

    void Iterate(IterationCallback& aCallback);
}

BSStringPool::BucketTable_* GetBucketTable_void();             // `anonymous namespace'::GetBucketTable
void* BSStringPool_Entry_GetStringC(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (narrow)
void* BSStringPool_Entry_GetStringW(BSStringPool::Entry* apEntry);       // BSStringPool::Entry::GetStringW (wide)

// src: PC_PDB_2019 0x141b41a90
void BSStringPool::Iterate(BSStringPool::IterationCallback& aCallback)
{
    BucketTable_* pTable = GetBucketTable_void();
    Entry** ppBucket = pTable->pBuckets;

    for (uint32_t i = 0; i < 0x10000; ++i, ++ppBucket)
    {
        uint16_t usBucket = static_cast<uint16_t>(i);
        uint32_t uiSpinCount = 0;
        BucketLock_* pLock = &pTable->Locks[usBucket & 0x7f];

        // Take the bucket's lock shared: bump the reader count while no writer holds the top bit.
        long iObserved = pLock->iState;
        long iExpected = iObserved & 0x7fffffffL;
        long iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
        if (iResult != iExpected)
        {
            for (;;)
            {
                if (iResult < 0)
                {
                    unsigned long uiMilliseconds;
                    if (uiSpinCount < 10000)
                    {
                        ++uiSpinCount;
                        uiMilliseconds = 0;
                    }
                    else
                    {
                        uiMilliseconds = 1;
                    }
                    Sleep(uiMilliseconds);
                    iResult = pLock->iState;
                }
                iExpected = iResult & 0x7fffffffL;
                iResult = _InterlockedCompareExchange(&pLock->iState, iExpected + 1, iExpected);
                if (iResult != iExpected)
                    continue;
                break;
            }
        }

        for (Entry* pEntry = *ppBucket; pEntry; pEntry = pEntry->pNext)
        {
            void* pString;
            if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_WIDE_SHIFT) & 1)
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = BSStringPool_Entry_GetStringW(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.VisitWide_(usBucket, pString);
            }
            else
            {
                if (static_cast<uint8_t>(pEntry->uiFlags >> Entry::FLAG_EXTERNAL_SHIFT) & 1)
                    pString = BSStringPool_Entry_GetStringC(pEntry->pProxy);
                else
                    pString = &pEntry->ucData;
                aCallback.Visit_(usBucket, pString);
            }
        }

        _InterlockedDecrement(&pLock->iState);
    }
}
}   // namespace ns_BSStringPool_Iterate

// @f4 0x141b41be0
namespace ns_BSStringPool_KillSDM {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
uint64_t GetBucketTable_void();
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void BSStringPool_KillSDM(void)

{
  char *destination1;
  uint64_t *value2;
  uint64_t *value3;
  uint64_t *destination4;
  int64_t value5;

  destination4 = (uint64_t *)GetBucketTable_void();
  destination1 = (char *)(destination4 + 0x10100);
  if (*destination1 != '\0') {
    value5 = 0x10000;
    do {
      value3 = (uint64_t *)*destination4;
      while (value3 != (uint64_t *)0x0) {
        value2 = (uint64_t *)*value3;
        if (MemoryManager_Instance_uiinitFence != 2) {
          MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
        }
        MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value3),(uint64_t)(0));
        value3 = value2;
      }
      *destination4 = 0;
      destination4 = destination4 + 1;
      value5 = value5 + -1;
    } while (value5 != 0);
    *destination1 = '\0';
  }
  return;
}
}   // namespace ns_BSStringPool_KillSDM

// @f4 0x141b41ca0
namespace ns_BSFixedString_ctor_void {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

extern RefCountedNode* BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern char string_2;
extern uint8_t atexit_BSFixedString_QEmptyString_empty;

void GetEntry_char(RefCountedNode** global, void* data, int zero);
void atexit_atonexit(void* data);

RefCountedNode** BSFixedString_ctor_void(RefCountedNode** handle)
{
    uint32_t flags = BSFixedString_QEmptyString_local_static_guard;
    if ((flags & 1) == 0) {
        BSFixedString_QEmptyString_empty = 0;
        BSFixedString_QEmptyString_local_static_guard = flags | 1;
        GetEntry_char(&BSFixedString_QEmptyString_empty, reinterpret_cast<uint8_t*>(&string_2), 0);
        atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
    }

    RefCountedNode* singleton = BSFixedString_QEmptyString_empty;
    if (singleton != 0) {
        uint32_t observed = singleton->refCount;
        uint32_t expected;
        do {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&singleton->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = singleton;
    return handle;
}
}   // namespace ns_BSFixedString_ctor_void

// @f4 0x141b41d40
namespace ns_BSFixedString_ctor_char {
namespace BSStringPool {
struct Entry;
}

void GetEntry_char(BSStringPool::Entry*& result, const char* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const char* string);

    BSStringPool::Entry* data;
};

// Looks the text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor)
BSFixedString::BSFixedString(const char* string)
    : data(0)
{
    if (string) {
        GetEntry_char(data, string, false);
    }
}
}   // namespace ns_BSFixedString_ctor_char

// @f4 0x141b41d70
namespace ns_BSFixedString_ctor_BSFixedString {
struct Object {
    uint64_t unk00;
    long refCountAndFlags;
};

struct RefPtr {
    Object* object;
};

RefPtr* BSFixedString_ctor_BSFixedString(RefPtr* self, Object** source)
{
    Object* incoming = *source;

    if (incoming != 0) {
        long current = incoming->refCountAndFlags;
        long expected;
        long incremented;
        do {
            expected = current;
            if ((unsigned int)(expected & 0x3fff) >= 0x3fffu) {
                break;
            }

            incremented = expected + 1;
            current = _InterlockedCompareExchange(&incoming->refCountAndFlags, incremented, expected);
        } while (current != expected);
    }

    self->object = incoming;
    return self;
}
}   // namespace ns_BSFixedString_ctor_BSFixedString

// @f4 0x141b41dc0
namespace ns_BSFixedString_ctor_BSFixedStringCS {
struct ChainedEntry;
char* ChainedEntry_GetData(ChainedEntry* entry);

namespace BSStringPool {
class Entry {
public:
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData(chained);
        return data;
    }

    static void Release(Entry*& arEntry);
};
}

class BSFixedStringCS {
public:
    const char* c_str() const { return pData ? pData->GetData() : 0; }

    BSStringPool::Entry* pData;
};

class BSFixedString {
public:
    BSFixedString(const BSFixedStringCS& aRhs);

    BSStringPool::Entry* pData;
};

void GetEntry_char(BSFixedString* result, const char* str, bool abCS);

// src: PC_PDB_2019 0x141b41dc0
BSFixedString::BSFixedString(const BSFixedStringCS& aRhs)
{
    pData = 0;
    const char* str = aRhs.c_str();
    BSStringPool::Entry* old = pData;
    if (str)
        GetEntry_char(this, str, false);
    else
        pData = 0;
    BSStringPool::Entry::Release(old);
}
}   // namespace ns_BSFixedString_ctor_BSFixedStringCS

// @f4 0x141b41e40
namespace ns_BSFixedString_ctor_BSFixedString_2 {
void* BSFixedString_ctor_BSFixedString_2(void* rcx, void* rdx)
{
    void* temp = *static_cast<void**>(rdx);
    *static_cast<void**>(rcx) = temp;
    *static_cast<void**>(rdx) = nullptr;
    return rcx;
}
}   // namespace ns_BSFixedString_ctor_BSFixedString_2

// @f4 0x141b41e60
namespace ns_BSFixedString_dtor {
void BSStringPool_Entry_Release();

void BSFixedString_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace ns_BSFixedString_dtor

// @f4 0x141b41e70
namespace ns_BSFixedString_operator_shl {
namespace BSStringPool {
struct Entry;
}

void GetEntry_char(BSStringPool::Entry*& result, const char* string, bool unk);
void BSStringPool_Entry_Release(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, Ref::Set)
BSFixedString& BSFixedString::operator=(const char* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        GetEntry_char(data, string, false);
    } else {
        data = 0;
    }
    BSStringPool_Entry_Release(&old);
    return *this;
}
}   // namespace ns_BSFixedString_operator_shl

// @f4 0x141b41ed0
namespace ns_BSFixedString_operator_assign_BSFixedString {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void BSStringPool_Entry_Release(RefCountedNode** slot);

RefCountedNode** BSFixedString_operator_assign_BSFixedString(RefCountedNode** handle, RefCountedNode** source)
{
    RefCountedNode* incoming = *source;
    RefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release(&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedString_operator_assign_BSFixedString

// @f4 0x141b41f40
namespace ns_BSFixedString_operator_assign_BSFixedStringCS {
struct ChainedEntry;

char* ChainedEntry_GetData(ChainedEntry* a_entry);

struct PoolEntry
{
	bool IsShallow() const { return ((flags >> 14) & 1) != 0; }

	const char* GetData()
	{
		return IsShallow() ? ChainedEntry_GetData(chained) : reinterpret_cast<const char*>(this + 1);
	}

	PoolEntry*              next;     // 00
	uint32_t                flags;    // 08
	uint32_t                length;   // 0C
	ChainedEntry* chained;  // 10
};

void BSStringPool_Entry_Release(PoolEntry** a_entry);  // release entry

class FixedString
{
public:
	void GetEntry_char(const char* a_string, bool a_caseSensitive);  // set from string
	FixedString& BSFixedString_operator_assign_BSFixedStringCS(const FixedString& a_rhs);

	const char* c_str() const { return data ? data->GetData() : 0; }

	PoolEntry* data;  // 00
};

FixedString& FixedString::BSFixedString_operator_assign_BSFixedStringCS(const FixedString& a_rhs)
{
	const char* string = a_rhs.c_str();
	PoolEntry* old = data;
	if (string)
		GetEntry_char(string, false);
	else
		data = 0;
	BSStringPool_Entry_Release(&old);
	return *this;
}
}   // namespace ns_BSFixedString_operator_assign_BSFixedStringCS

// @f4 0x141b41fc0
namespace ns_BSFixedString_operator_assign_BSFixedString_2 {
extern "C" void* BSFixedString_operator_assign_BSFixedString_2(void* dest, void* src)
{
    void* src_val = *static_cast<void**>(src);
    void* dest_val = *static_cast<void**>(dest);

    if (src_val != dest_val)
    {
        *static_cast<void**>(dest) = src_val;
        *static_cast<void**>(src) = dest_val;
    }

    return dest;
}
}   // namespace ns_BSFixedString_operator_assign_BSFixedString_2

// @f4 0x141b41fe0
namespace ns_BSFixedString_QString {
uint64_t BSStringPool_Entry_GetStringC(uint64_t);

uint64_t BSFixedString_QString(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value1 == 0)) {
        const uint32_t value81 = *reinterpret_cast<const uint32_t*>(value1 + 0x8);
        if (!((static_cast<uint8_t>((value81 >> 14)) & 1) == 0)) {
            const uint64_t value181 = *reinterpret_cast<const uint64_t*>(value1 + 0x10);
            return BSStringPool_Entry_GetStringC(value181);
        } else {
            return value1 + 0x18;
        }
    } else {
        return static_cast<uint64_t>(0);
    }
}
}   // namespace ns_BSFixedString_QString

// @f4 0x141b42010
namespace ns_BSFixedString_operator_not {
struct Object
{
    bool BSFixedString_operator_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::BSFixedString_operator_not() const
{
    return value == NULL;
}
}   // namespace ns_BSFixedString_operator_not

// @f4 0x141b42020
namespace ns_operator_eq_BSFixedString_char {
struct ChainedEntry;
char* ChainedEntry_GetData(ChainedEntry* entry);

struct StringEntry {
    uint8_t pad0[8];
    uint32_t flags;                     // 0x08
    uint32_t pad1;
    ChainedEntry* chained;    // 0x10
    char data[1];                       // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }

    const char* GetData()
    {
        if (IsChained())
            return ChainedEntry_GetData(chained);
        return data;
    }
};

struct FixedString {
    StringEntry* entry;

    const char* c_str() const { return entry ? entry->GetData() : 0; }

    bool operator_eq_BSFixedString_char(const char* other) const;
};

bool FixedString::operator_eq_BSFixedString_char(const char* other) const
{
    bool result = false;
    if (!c_str())
        result = other == 0;
    else if (other)
        result = _stricmp(c_str(), other) == 0;
    return result;
}
}   // namespace ns_operator_eq_BSFixedString_char

// @f4 0x141b42100
namespace ns_operator_ne_BSFixedString_char {
unsigned char operator_eq_BSFixedString_char();

bool operator_ne_BSFixedString_char()
{
    unsigned char result = operator_eq_BSFixedString_char();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedString_char

// @f4 0x141b42120
namespace ns_operator_eq_char_BSFixedString {
// src: reasoned name

void* operator_eq_BSFixedString_char(void*, void*);

void* operator_eq_char_BSFixedString(char* rcx, char* rdx)
{
    return operator_eq_BSFixedString_char(rdx, rcx);
}
}   // namespace ns_operator_eq_char_BSFixedString

// @f4 0x141b42140
namespace ns_operator_ne_char_BSFixedString {
uint8_t operator_eq_BSFixedString_char(void*, void*);

bool operator_ne_char_BSFixedString(void* object, void* object2)
{
    return operator_eq_BSFixedString_char(object2, object) == 0;
}
}   // namespace ns_operator_ne_char_BSFixedString

// @f4 0x141b42170
namespace ns_BSFixedString_QLength {
struct BSFixedString_QLength_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t BSStringPool_Entry_GetLength(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct BSFixedString_QLength_Ref
{
    uint32_t BSFixedString_QLength() const;
    BSFixedString_QLength_Data* data;
};

uint32_t BSFixedString_QLength_Ref::BSFixedString_QLength() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetLength(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace ns_BSFixedString_QLength

// @f4 0x141b421a0
namespace ns_BSFixedStringW_ctor_void {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

extern uint32_t BSFixedStringW_QEmptyString_local_static_guard;
extern RefCountedNode* BSFixedStringW_QEmptyString_empty;
extern uint8_t string_1912;
extern uint8_t atexit_BSFixedStringW_QEmptyString_empty;

void GetEntry_wchar_t(RefCountedNode** slot, const void* source, int arg);
void atexit_atonexit(void* object);

RefCountedNode** BSFixedStringW_ctor_void(RefCountedNode** handle)
{
    uint32_t flags = BSFixedStringW_QEmptyString_local_static_guard;
    if (!(flags & 1))
    {
        flags |= 1;
        BSFixedStringW_QEmptyString_empty = 0;
        BSFixedStringW_QEmptyString_local_static_guard = flags;
        GetEntry_wchar_t(&BSFixedStringW_QEmptyString_empty, &string_1912, 0);
        atexit_atonexit(&atexit_BSFixedStringW_QEmptyString_empty);
    }

    RefCountedNode* ptr = BSFixedStringW_QEmptyString_empty;
    if (ptr != 0)
    {
        uint32_t observed = ptr->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&ptr->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *handle = ptr;
    return handle;
}
}   // namespace ns_BSFixedStringW_ctor_void

// @f4 0x141b42240
namespace ns_BSFixedStringW_ctor_wchar_t {
void GetEntry_wchar_t(void* object, void* source, uint8_t flag);

void* BSFixedStringW_ctor_wchar_t(void* object, void* source)
{
    *static_cast<void**>(object) = nullptr;
    if (source)
        GetEntry_wchar_t(object, source, 0);
    return object;
}
}   // namespace ns_BSFixedStringW_ctor_wchar_t

// @f4 0x141b422c0
namespace ns_BSFixedStringW_ctor_BSFixedStringWCS {
struct ChainedEntry;
char* ChainedEntry_GetData(ChainedEntry* chained) throw();

struct StringEntry
{
    char pad00[8];
    uint32_t flags;                     // 0x08
    char pad0c[4];
    ChainedEntry* chained;    // 0x10
    char chars[1];                      // 0x18

    bool IsChained() const { return (flags >> 14) & 1; }
    const char* GetData() { return IsChained() ? ChainedEntry_GetData(chained) : chars; }
};

// A BSFixedString held in a local; released by BSStringPool_Entry_Release.
class BSFixedString_BSStringPool_Entry_Release
{
public:
    ~BSFixedString_BSStringPool_Entry_Release() throw();

    StringEntry* data;
};

class BSFixedString_141b422c0
{
public:
    StringEntry* data;
};

void GetEntry_wchar_t(BSFixedString_141b422c0* self, const char* string, bool collapse) throw();

BSFixedString_141b422c0* BSFixedStringW_ctor_BSFixedStringWCS(BSFixedString_141b422c0* self, const BSFixedString_141b422c0* source) throw()
{
    self->data = 0;
    const char* string = (const char*)source->data;
    if (string)
    {
        StringEntry* entry = (StringEntry*)string;
        if (entry->IsChained())
            string = ChainedEntry_GetData(entry->chained);
        else
            string = entry->chars;
    }
    BSFixedString_BSStringPool_Entry_Release previous;
    previous.data = self->data;
    if (string)
        GetEntry_wchar_t(self, string, false);
    else
        self->data = 0;
    return self;
}
}   // namespace ns_BSFixedStringW_ctor_BSFixedStringWCS

// @f4 0x141b42370
namespace ns_BSFixedStringW_operator_shl {
extern "C" void GetEntry_wchar_t(void* self, void* ptr, uint32_t flags);
extern "C" void BSStringPool_Entry_Release(void* self);

struct Cls {
    void* ptr;
};

extern "C" Cls* BSFixedStringW_operator_shl(Cls* self, void* ptr)
{
    void* old = self->ptr;
    if (ptr != nullptr) {
        GetEntry_wchar_t(self, ptr, 0);
        BSStringPool_Entry_Release(&old);
    } else {
        self->ptr = nullptr;
        BSStringPool_Entry_Release(&old);
    }
    return self;
}
}   // namespace ns_BSFixedStringW_operator_shl

// @f4 0x141b423d0
namespace ns_BSFixedStringW_operator_assign_BSFixedStringW {
struct RefCountedNode {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};

void BSStringPool_Entry_Release(RefCountedNode** slot);

RefCountedNode** BSFixedStringW_operator_assign(RefCountedNode** handle, RefCountedNode** source)
{
    RefCountedNode* incoming = *source;
    RefCountedNode* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release(&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedStringW_operator_assign_BSFixedStringW

// @f4 0x141b42440
namespace ns_BSFixedStringW_operator_assign_BSFixedStringWCS {
extern "C" const wchar_t* BSStringPool_Entry_GetStringW(void* entry);
extern "C" void GetEntry_wchar_t(void* self, const wchar_t* data, int flag);
extern "C" void BSStringPool_Entry_Release(void** entry);

struct Entry { uint8_t pad[8]; uint32_t flags; uint8_t pad2[4]; void* field10; };
struct Rhs { Entry* entry; };
struct BSFixedStringW { Entry* entry; BSFixedStringW& operator=(const Rhs& rhs); };

// src: PC_PDB_2019 0x141b42440
BSFixedStringW& BSFixedStringW::operator=(const Rhs& rhs)
{
    Entry* e = rhs.entry;
    const wchar_t* s = e ? (((unsigned char)((uint32_t)e->flags >> 14) & 1)
        ? BSStringPool_Entry_GetStringW(e->field10)
        : (const wchar_t*)((uint8_t*)e + 0x18)) : 0;
    Entry* old = this->entry;
    if (s)
    {
        GetEntry_wchar_t(this, s, 0);
        BSStringPool_Entry_Release((void**)&old);
    }
    else
    {
        this->entry = 0;
        BSStringPool_Entry_Release((void**)&old);
    }
    return *this;
}
}   // namespace ns_BSFixedStringW_operator_assign_BSFixedStringWCS

// @f4 0x141b42520
namespace ns_operator_eq_BSFixedStringW_wchar_t {
struct StringPoolEntry;
const wchar_t* BSStringPool_Entry_GetStringW(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? BSStringPool_Entry_GetStringW(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

bool operator_eq_BSFixedStringW_wchar_t(const FixedWideString& left, const wchar_t* other)
{
    return EqualsIgnoringCase(other, left);
}
}   // namespace ns_operator_eq_BSFixedStringW_wchar_t

// @f4 0x141b42600
namespace ns_operator_ne_BSFixedStringW_wchar_t {
unsigned char operator_eq_BSFixedStringW_wchar_t();

bool operator_ne_BSFixedStringW_wchar_t()
{
    unsigned char result = operator_eq_BSFixedStringW_wchar_t();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedStringW_wchar_t

// @f4 0x141b42640
namespace ns_operator_ne_wchar_t_BSFixedStringW {
uint8_t operator_eq_BSFixedStringW_wchar_t(void*, void*);

bool operator_ne_wchar_t_BSFixedStringW(void* object, void* object2)
{
    return operator_eq_BSFixedStringW_wchar_t(object2, object) == 0;
}
}   // namespace ns_operator_ne_wchar_t_BSFixedStringW

// @f4 0x141b426a0
namespace ns_BSFixedStringCS_ctor_void {
struct RefCountedGlobal {
    uint64_t unk00;
    uint32_t refCount;
};

struct ResultSlot {
    RefCountedGlobal* object;
};

extern uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern RefCountedGlobal* BSFixedStringCS_QEmptyString_empty;
extern char string_2;
extern char atexit_BSFixedStringCS_QEmptyString_empty;

void GetEntry_char(RefCountedGlobal** target, const char* name, bool flag);
void atexit_atonexit(void* object);

ResultSlot* BSFixedStringCS_ctor_void(ResultSlot* result)
{
    uint32_t flags = BSFixedStringCS_QEmptyString_local_static_guard;
    if ((flags & 1) == 0)
    {
        flags |= 1;
        BSFixedStringCS_QEmptyString_empty = 0;
        BSFixedStringCS_QEmptyString_local_static_guard = flags;
        GetEntry_char(&BSFixedStringCS_QEmptyString_empty, &string_2, true);
        atexit_atonexit(&atexit_BSFixedStringCS_QEmptyString_empty);
    }

    RefCountedGlobal* object = BSFixedStringCS_QEmptyString_empty;
    if (object != 0)
    {
        uint32_t observed = object->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((expected & 0x3fff) >= 0x3fff)
                break;
            observed = (uint32_t)_InterlockedCompareExchange((long*)&object->refCount, (long)(expected + 1), (long)expected);
        } while (observed != expected);
    }

    result->object = object;
    return result;
}
}   // namespace ns_BSFixedStringCS_ctor_void

// @f4 0x141b42740
namespace ns_BSFixedStringCS_ctor_char {
struct Object
{
    void* unknown000;
};

void GetEntry_char(Object* object, void* source, bool flag);

Object* BSFixedStringCS_ctor_char(Object* object, void* source)
{
    object->unknown000 = NULL;
    if (source != NULL)
        GetEntry_char(object, source, true);
    return object;
}
}   // namespace ns_BSFixedStringCS_ctor_char

// @f4 0x141b42770
namespace ns_BSFixedStringCS_ctor_BSFixedString {
namespace BSStringPool {
struct Entry {
    Entry* next;
    volatile long flags;

    void Acquire()
    {
        long current = flags;
        long expected;
        do {
            expected = current;
            if (static_cast<unsigned long>(current & 0x3fff) >= 0x3fff)
                break;
            current = _InterlockedCompareExchange(&flags, current + 1, expected);
        } while (current != expected);
    }
};
}

class BSFixedStringCS {
public:
    BSFixedStringCS(const BSFixedStringCS& other);

private:
    BSStringPool::Entry* entry;
};

// src: PC_PDB_2019 0x141b42770
BSFixedStringCS::BSFixedStringCS(const BSFixedStringCS& other)
{
    BSStringPool::Entry* value = other.entry;
    if (value)
        value->Acquire();
    entry = value;
}
}   // namespace ns_BSFixedStringCS_ctor_BSFixedString

// @f4 0x141b427c0
namespace ns_BSFixedStringCS_ctor_BSFixedString_2 {
extern "C" void* BSFixedStringCS_ctor_BSFixedString_2(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace ns_BSFixedStringCS_ctor_BSFixedString_2

// @f4 0x141b427e0
namespace ns_BSFixedStringCS_dtor {
void BSStringPool_Entry_Release();

void BSFixedStringCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace ns_BSFixedStringCS_dtor

// @f4 0x141b427f0
namespace ns_BSFixedStringCS_operator_shl {
// src: reasoned name — interns text and stores the resulting handle in *self.
void** GetEntry_char(void** self, const char* text, bool caseSensitive);
// src: reasoned name — releases the handle stored at *slot.
void BSStringPool_Entry_Release(void** slot);

// src: reasoned name — BSFixedString::operator=(const char*): replaces a string
// handle with the interned form of text and releases the previous handle.
void** AssignStringHandle(void** self, const char* text)
{
    void* previous = *self;
    if (text)
        GetEntry_char(self, text, true);
    else
        *self = nullptr;
    BSStringPool_Entry_Release(&previous);
    return self;
}
}   // namespace ns_BSFixedStringCS_operator_shl

// @f4 0x141b42850
namespace ns_BSFixedStringCS_operator_assign_BSFixedString {
struct RefCountedNode_141b41ed0;

struct RefCountedNode_141b42850 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void BSStringPool_Entry_Release(RefCountedNode_141b41ed0**);

RefCountedNode_141b42850** BSFixedStringCS_operator_assign_BSFixedString(RefCountedNode_141b42850** handle, RefCountedNode_141b42850** source)
{
    RefCountedNode_141b42850* incoming = *source;
    RefCountedNode_141b42850* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b42850* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release((RefCountedNode_141b41ed0**)&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedStringCS_operator_assign_BSFixedString

// @f4 0x141b428c0
namespace ns_BSFixedStringCS_operator_assign_BSFixedString_2 {
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringCS_operator_assign_BSFixedString_2(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace ns_BSFixedStringCS_operator_assign_BSFixedString_2

// @f4 0x141b42900
namespace ns_BSFixedStringCS_QString {
// A block whose data is either held inline after its header or reached through another object
// (bit 14 of the flags word says which).
struct DataBlock
{
	void*        m_header;    // 00
	unsigned int m_flags;     // 08
	unsigned int m_unk0C;     // 0C
	void*        m_external;  // 10
	char         m_inline;    // 18 (start of the inline data)

	bool IsExternal() const { return (m_flags >> 14) & 1; }
};

void* BSStringPool_Entry_GetStringC(void* a_external);

struct BlockHandle
{
	DataBlock* m_block;  // 00

	void* BSFixedStringCS_QString();
};

// Returns the block's data: the external object's data when the block is external, else the
// inline data after the header; none without a block.
void* BlockHandle::BSFixedStringCS_QString()
{
	DataBlock* block = m_block;
	if (block)
	{
		if (block->IsExternal())
			return BSStringPool_Entry_GetStringC(block->m_external);
		return &block->m_inline;
	}
	return 0;
}
}   // namespace ns_BSFixedStringCS_QString

// @f4 0x141b42930
namespace ns_BSFixedStringCS_operator_not {
struct Object
{
    bool BSFixedStringCS_operator_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::BSFixedStringCS_operator_not() const
{
    return value == NULL;
}
}   // namespace ns_BSFixedStringCS_operator_not

// @f4 0x141b42940
namespace ns_operator_eq_BSFixedStringCS_char {
struct StringEntry
{
    StringEntry* next;
    uint32_t flags;
    StringEntry* target;
    char text[1];

    bool IsIndirect() const
    {
        return (flags & 0x4000) ? true : false;
    }
};

const char* BSStringPool_Entry_GetStringC(const StringEntry* entry);

struct FixedString
{
    const StringEntry* entry;

    const char* Data() const
    {
        return entry ? (entry->IsIndirect() ? BSStringPool_Entry_GetStringC(entry->target) : entry->text) : 0;
    }
};

__forceinline bool EqualText(const char* text, const FixedString* string)
{
    if (string->Data())
    {
        if (text)
            return _stricmp(string->Data(), text) == 0;
        return false;
    }
    return text == 0;
}

bool operator_eq_BSFixedStringCS_char(const FixedString* string, const char* text)
{
    return EqualText(text, string);
}
}   // namespace ns_operator_eq_BSFixedStringCS_char

// @f4 0x141b42a20
namespace ns_operator_ne_BSFixedStringCS_char {
unsigned char operator_eq_BSFixedStringCS_char();

bool operator_ne_BSFixedStringCS_char()
{
    unsigned char result = operator_eq_BSFixedStringCS_char();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedStringCS_char

// @f4 0x141b42a40
namespace ns_operator_eq_char_BSFixedStringCS {
// src: reasoned name

void* operator_eq_BSFixedStringCS_char(void*, void*);

void* operator_eq_char_BSFixedStringCS(char* rcx, char* rdx)
{
    return operator_eq_BSFixedStringCS_char(rdx, rcx);
}
}   // namespace ns_operator_eq_char_BSFixedStringCS

// @f4 0x141b42a60
namespace ns_operator_ne_char_BSFixedStringCS {
uint8_t operator_eq_BSFixedStringCS_char(void*, void*);

bool operator_ne_char_BSFixedStringCS(void* object, void* object2)
{
    return operator_eq_BSFixedStringCS_char(object2, object) == 0;
}
}   // namespace ns_operator_ne_char_BSFixedStringCS

// @f4 0x141b42a90
namespace ns_BSFixedStringCS_QLength {
struct BSFixedStringCS_QLength_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    union
    {
        uint32_t value;  // 0x10
        void*    source; // 0x10
    };
};

uint32_t BSStringPool_Entry_GetLength(void* source);

// Reasoned: the value, direct or through its source when flagged (bit 14 at 0x08); 0 without data.
struct BSFixedStringCS_QLength_Ref
{
    uint32_t BSFixedStringCS_QLength() const;
    BSFixedStringCS_QLength_Data* data;
};

uint32_t BSFixedStringCS_QLength_Ref::BSFixedStringCS_QLength() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetLength(data->source);
        return data->value;
    }
    return 0;
}
}   // namespace ns_BSFixedStringCS_QLength

// @f4 0x141b42ac0
namespace ns_BSFixedStringWCS_ctor_void {
struct RefCountedNode
{
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
};

extern uint32_t BSFixedStringWCS_QEmptyString_local_static_guard;
extern RefCountedNode* BSFixedStringWCS_QEmptyString_empty;
extern uint8_t string_1912;
extern uint8_t atexit_BSFixedStringWCS_QEmptyString_empty;

void GetEntry_wchar_t(void* destination, void* source, uint8_t flag);
void atexit_atonexit(void* arg);

RefCountedNode** BSFixedStringWCS_ctor_void(RefCountedNode** out)
{
    uint32_t flags = BSFixedStringWCS_QEmptyString_local_static_guard;
    if (!(flags & 1))
    {
        flags |= 1;
        BSFixedStringWCS_QEmptyString_empty = 0;
        BSFixedStringWCS_QEmptyString_local_static_guard = flags;
        GetEntry_wchar_t(&BSFixedStringWCS_QEmptyString_empty, &string_1912, 1);
        atexit_atonexit(&atexit_BSFixedStringWCS_QEmptyString_empty);
    }

    RefCountedNode* node = BSFixedStringWCS_QEmptyString_empty;
    if (node != 0)
    {
        uint32_t observed = node->refCount;
        uint32_t expected;
        do
        {
            expected = observed;
            if ((observed & 0x3fff) >= 0x3fff)
                break;
            observed = _InterlockedCompareExchange((long*)&node->refCount, expected + 1, expected);
        } while (observed != expected);
    }

    *out = node;
    return out;
}
}   // namespace ns_BSFixedStringWCS_ctor_void

// @f4 0x141b42b60
namespace ns_BSFixedStringWCS_ctor_wchar_t {
namespace BSStringPool {
struct Entry;
}

void GetEntry_wchar_t(BSStringPool::Entry*& result, const wchar_t* string, bool unk);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Looks the wide text up in the string pool (empty for a null pointer).  src: modding community (F4SE 0.6.23, Ref::ctor_w)
BSFixedString::BSFixedString(const wchar_t* string)
    : data(0)
{
    if (string) {
        GetEntry_wchar_t(data, string, true);
    }
}
}   // namespace ns_BSFixedStringWCS_ctor_wchar_t

// @f4 0x141b42b90
namespace ns_BSFixedStringWCS_ctor_BSFixedString {
struct BSStringPoolEntry {
    uint8_t pad00[8];
    volatile long refCount;
};

class BSFixedStringWCS
{
public:
    BSStringPoolEntry* pData;
    BSFixedStringWCS(const BSFixedStringWCS& aRhs);
};

// src: PC_PDB_2019 0x141b42b90
BSFixedStringWCS::BSFixedStringWCS(const BSFixedStringWCS& aRhs)
{
    BSStringPoolEntry* entry = aRhs.pData;
    if (entry)
    {
        long count = entry->refCount;
        long originalCount;
        do
        {
            originalCount = count;
            if (((uint32_t)originalCount & 0x3fff) >= 0x3fff)
                break;
            count = _InterlockedCompareExchange(&entry->refCount, originalCount + 1, originalCount);
        } while (count != originalCount);
    }
    pData = entry;
}
}   // namespace ns_BSFixedStringWCS_ctor_BSFixedString

// @f4 0x141b42be0
namespace ns_BSFixedStringWCS_ctor_BSFixedString_2 {
extern "C" void* BSFixedStringWCS_ctor_BSFixedString_2(void* dest, void* src)
{
    *(uint64_t*)dest = *(uint64_t*)src;
    *(uint64_t*)src = 0;

    return dest;
}
}   // namespace ns_BSFixedStringWCS_ctor_BSFixedString_2

// @f4 0x141b42c00
namespace ns_BSFixedStringWCS_dtor {
void BSStringPool_Entry_Release();

void BSFixedStringWCS_dtor(void)
{
    BSStringPool_Entry_Release();
    return;
}
}   // namespace ns_BSFixedStringWCS_dtor

// @f4 0x141b42c10
namespace ns_BSFixedStringWCS_operator_shl {
namespace BSStringPool {
struct Entry;
}

void GetEntry_wchar_t(BSStringPool::Entry*& result, const wchar_t* string, bool unk);
void BSStringPool_Entry_Release(BSStringPool::Entry** entry);

// A pooled string: the pool entry it holds.  src: Fallout 3 twin (BSFixedString), modding community (F4SE StringCache::Ref)
class BSFixedString {
public:
    BSFixedString& operator=(const wchar_t* string);

    BSStringPool::Entry* data;
};

// Points the string at the pooled copy of the wide text (empty for a null pointer), then releases the old entry.  src: modding community (F4SE 0.6.23, SetWideString)
BSFixedString& BSFixedString::operator=(const wchar_t* string)
{
    BSStringPool::Entry* old = data;
    if (string) {
        GetEntry_wchar_t(data, string, true);
    } else {
        data = 0;
    }
    BSStringPool_Entry_Release(&old);
    return *this;
}
}   // namespace ns_BSFixedStringWCS_operator_shl

// @f4 0x141b42c70
namespace ns_BSFixedStringWCS_operator_assign_BSFixedString {
struct RefCountedNode_141b41ed0;

struct RefCountedNode_141b42c70 {
    uint64_t unk00;
    uint32_t refCount;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
};
void BSStringPool_Entry_Release(RefCountedNode_141b41ed0**);

RefCountedNode_141b42c70** BSFixedStringWCS_operator_assign_BSFixedString(RefCountedNode_141b42c70** handle, RefCountedNode_141b42c70** source)
{
    RefCountedNode_141b42c70* incoming = *source;
    RefCountedNode_141b42c70* previous = *handle;

    if (incoming != previous)
    {
        RefCountedNode_141b42c70* oldValue = previous;
        if (incoming != 0)
        {
            uint32_t observed = incoming->refCount;
            uint32_t expected;
            do
            {
                expected = observed;
                if ((observed & 0x3fff) >= 0x3fff)
                    break;
                observed = _InterlockedCompareExchange((long*)&incoming->refCount, expected + 1, expected);
            } while (observed != expected);
        }
        *handle = incoming;
        BSStringPool_Entry_Release((RefCountedNode_141b41ed0**)&oldValue);
    }

    return handle;
}
}   // namespace ns_BSFixedStringWCS_operator_assign_BSFixedString

// @f4 0x141b42ce0
namespace ns_BSFixedStringWCS_operator_assign_BSFixedString_2 {
extern "C" void BSStringPool_Entry_Release(void* self);

extern "C" void* BSFixedStringWCS_operator_assign_BSFixedString_2(void* self, void** other)
{
    void* value = *other;
    if (value != *reinterpret_cast<void**>(self)) {
        BSStringPool_Entry_Release(self);
        *reinterpret_cast<void**>(self) = *other;
        *other = nullptr;
    }
    return self;
}
}   // namespace ns_BSFixedStringWCS_operator_assign_BSFixedString_2

// @f4 0x141b42d20
namespace ns_BSFixedStringWCS_QString {
struct BSFixedStringWCS_QString_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* BSStringPool_Entry_GetStringW(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct BSFixedStringWCS_QString_Ref
{
    void* BSFixedStringWCS_QString() const;
    BSFixedStringWCS_QString_Data* data;
};

void* BSFixedStringWCS_QString_Ref::BSFixedStringWCS_QString() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetStringW(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace ns_BSFixedStringWCS_QString

// @f4 0x141b42d50
namespace ns_BSFixedStringWCS_operator_not {
struct Object
{
    bool BSFixedStringWCS_operator_not() const;

    void* value; // 0x00
};

// Compares the field with zero.
bool Object::BSFixedStringWCS_operator_not() const
{
    return value == NULL;
}
}   // namespace ns_BSFixedStringWCS_operator_not

// @f4 0x141b42d60
namespace ns_operator_eq_BSFixedStringWCS_wchar_t {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

struct StringPoolEntry;
const wchar_t* BSStringPool_Entry_GetStringW(const StringPoolEntry* entry);

struct StringPoolEntry
{
    StringPoolEntry* next;
    uint32_t flags;
    uint32_t length;
    StringPoolEntry* forwardingEntry;
    wchar_t text[1];

    bool IsForwarding() const
    {
        return (flags >> 14) & 1;
    }

    const wchar_t* GetWideText() const
    {
        return IsForwarding() ? BSStringPool_Entry_GetStringW(forwardingEntry) : text;
    }
};

struct FixedWideString
{
    StringPoolEntry* entry;

    const wchar_t* Get() const { return entry ? entry->GetWideText() : 0; }
};

__forceinline bool EqualsIgnoringCase(const wchar_t* other, const FixedWideString& left)
{
    if (left.Get())
    {
        if (other)
            return _wcsicmp(left.Get(), other) == 0;
        return false;
    }
    return other == 0;
}

// operator== in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): operator==)
bool operator_eq_BSFixedStringWCS_wchar_t(const FixedWideString& left, const wchar_t* other)
{
    return EqualsIgnoringCase(other, left);
}
}   // namespace ns_operator_eq_BSFixedStringWCS_wchar_t

// @f4 0x141b42e40
namespace ns_operator_ne_BSFixedStringWCS_wchar_t {
unsigned char operator_eq_BSFixedStringWCS_wchar_t();

bool operator_ne_BSFixedStringWCS_wchar_t()
{
    unsigned char result = operator_eq_BSFixedStringWCS_wchar_t();
    return result == 0;
}
}   // namespace ns_operator_ne_BSFixedStringWCS_wchar_t

// @f4 0x141b42e80
namespace ns_operator_ne_wchar_t_BSFixedStringWCS {
uint8_t operator_eq_BSFixedStringWCS_wchar_t(void*, void*);

bool operator_ne_wchar_t_BSFixedStringWCS(void* object, void* object2)
{
    return operator_eq_BSFixedStringWCS_wchar_t(object2, object) == 0;
}
}   // namespace ns_operator_ne_wchar_t_BSFixedStringWCS

// @f4 0x141b42eb0
namespace ns_BSFixedStringWCS_QLength {
struct Data
{
    char pad00[8];
    uint32_t flags;         // 0x08
    uint32_t pad0c;
    union
    {
        void* ptr;
        uint32_t value;
    };                      // 0x10

    bool IsPtr() const { return (flags >> 14) & 1; }
};

uint32_t BSStringPool_Entry_GetLength(void* ptr);

struct Handle
{
    Data* data;   // 0x00

    uint32_t BSFixedStringWCS_QLength();
};

uint32_t Handle::BSFixedStringWCS_QLength()
{
    Data* d = data;
    if (d)
    {
        if (d->IsPtr())
            return BSStringPool_Entry_GetLength(d->ptr);
        return d->value;
    }
    return 0;
}
}   // namespace ns_BSFixedStringWCS_QLength

// @f4 0x141b42ee0
namespace ns_UnitTestBSFixedString {
// Does nothing (an empty override or callback).
void UnitTestBSFixedString()
{
}
}   // namespace ns_UnitTestBSFixedString

// @f4 0x141b42ef0
namespace ns_GetBucketTable {
extern uint32_t S1_BSFixedString;
extern uint8_t instance_bInitialized;
extern uint8_t instance_Locks_0_uiVal[128 * 16];
extern uint8_t instance_BSFixedString[0x80000];
extern void atexit_anonymous_namespace_GetBucketTable_instance();
extern "C" void* memset(void*, int, size_t);
extern "C" int atexit(void (*)());

namespace A0xa4725341 {
class BucketTable
{
public:
    uint8_t buckets[0x80000];
};
}

namespace {
A0xa4725341::BucketTable& GetBucketTable()
{
    if (!(S1_BSFixedString & 1))
    {
        S1_BSFixedString |= 1;
        int count = 0x7f;
        uint32_t value = 0;
        uint32_t* lock = (uint32_t*)instance_Locks_0_uiVal;
        do
        {
            --count;
            *lock = value;
            lock = (uint32_t*)((uint8_t*)lock + 0x10);
        } while (count >= 0);

        instance_bInitialized = 1;
        memset(instance_BSFixedString, 0, 0x80000);
        atexit(atexit_anonymous_namespace_GetBucketTable_instance);
    }
    return *(A0xa4725341::BucketTable*)instance_BSFixedString;
}
}
}   // namespace ns_GetBucketTable

// @f4 0x141b42fd0
namespace ns_BSStringPool_Entry_Release {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSStringPool {
    class Entry {
    public:
        enum {
            kRefCountMask = 0x3FFF,
            kShallow = 1 << 14
        };

        static void Release(Entry*& arpEntry);
        bool IsShallow() const { return (uiFlags >> 14) & 1; }

    private:
        static void Free(Entry* apEntry);

    public:
        Entry* pLeft;
        volatile unsigned int uiFlags;
        unsigned __int64 uiLengthOrPtr;
    };
};

struct BSSafeSleep {
    BSSafeSleep() : uiAttempts(0) {}
    void Wait() {
        if (uiAttempts < 10000) {
            ++uiAttempts;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    unsigned int uiAttempts;
};

struct BucketLock {
    void Lock() {
        BSSafeSleep sleeper;
        while (_InterlockedCompareExchange(&lLock, (long)0x80000000, 0) != 0) {
            sleeper.Wait();
        }
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
    char pad[12];
};

struct BucketTable {
    BSStringPool::Entry* pBuckets[0x10000];
    BucketLock Locks[0x80];
    bool bInitialized;
};

extern BucketTable& GetBucketTable_void();

// src: PC_PDB_2019 0x141b42fd0
void BSStringPool::Entry::Release(Entry*& arpEntry) {
    if (arpEntry) {
        BucketTable& table = GetBucketTable_void();
        if (table.bInitialized) {
            bool bFreed = false;
            unsigned int uiFlags = arpEntry->uiFlags;
            bool bDone;
            do {
                unsigned int uiExpected = uiFlags;
                if ((uiExpected & kRefCountMask) == 1) {
                    unsigned __int64 uiIndex = (unsigned short)(uiFlags >> 16);
                    BSAutoLock<BucketLock> lock(table.Locks[uiIndex & 0x7F]);
                    uiExpected = arpEntry->uiFlags;
                    if ((uiExpected & kRefCountMask) == 1) {
                        Entry** ppEntry = &table.pBuckets[uiIndex];
                        while (!bFreed && *ppEntry) {
                            if (*ppEntry == arpEntry) {
                                *ppEntry = (*ppEntry)->pLeft;
                                bFreed = true;
                            } else {
                                ppEntry = &(*ppEntry)->pLeft;
                            }
                        }
                        bDone = true;
                    } else {
                        uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                        bDone = uiFlags == uiExpected;
                    }
                } else {
                    if ((uiExpected & kRefCountMask) >= kRefCountMask) {
                        break;
                    }
                    uiFlags = _InterlockedCompareExchange((long*)&arpEntry->uiFlags, uiExpected - 1, uiExpected);
                    bDone = uiFlags == uiExpected;
                }
            } while (!bDone);

            if (bFreed) {
                if (arpEntry->IsShallow()) {
                    Entry* premoteEntry = (Entry*)arpEntry->uiLengthOrPtr;
                    Release(premoteEntry);
                }
                Free(arpEntry);
            }
        }
    }
    arpEntry = 0;
}
}   // namespace ns_BSStringPool_Entry_Release

// @f4 0x141b43190
namespace ns_BSStringPool_Entry_Create {
extern "C" __declspec(dllimport) int memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

class BSStringPool
{
public:
    class Entry;
};

class BSStringPool::Entry
{
public:
    static void Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar);

private:
    static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

public:
    Entry* pLeft;
    volatile unsigned int uiFlags;
    unsigned int pad;
    unsigned __int64 uiLengthOrPtr;
    char data[1];
};

BSStringPool::Entry** GetBucketTable_void();

// src: PC_PDB_2019 0x141b43190
void BSStringPool::Entry::Create(Entry*& apResult, const void* apString, unsigned short ausCRC, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* pEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength)
        memcpy_s(pEntry->data, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    pEntry->uiFlags = ((((unsigned int)ausCRC << 1) | (unsigned int)abIsWChar) << 15) | 1;
    Entry** ppBucket = GetBucketTable_void() + ausCRC;
    pEntry->pLeft = *ppBucket;
    *ppBucket = pEntry;
    apResult = pEntry;
}
}   // namespace ns_BSStringPool_Entry_Create

// @f4 0x141b43230
namespace ns_BSStringPool_Entry_CreateAfter {
class BSStringPool
{
public:
    class Entry
    {
    public:
        static void CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                unsigned int auiStringLength, unsigned int auiLenInBytesWithNull,
                                bool abIsWChar);
        static Entry* Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

        Entry* pLeft;
        volatile unsigned int uiFlags;
        uint32_t pad0c;
        unsigned __int64 uiLengthOrPtr;
    };
};

// src: PC_PDB_2019 0x141b43230
void BSStringPool::Entry::CreateAfter(Entry*& apResult, Entry* apPrevEntry, const void* apString,
                                      unsigned int auiStringLength,
                                      unsigned int auiLenInBytesWithNull, bool abIsWChar)
{
    Entry* newEntry = Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(newEntry + 1, auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
    }

    // Keep the previous entry's high flag bits and start the new entry with a reference count of one.
    unsigned int uiFlags = ((apPrevEntry->uiFlags / 65536u) * 65536u) | 1u;
    if (apPrevEntry != nullptr) {
        uiFlags |= static_cast<unsigned int>(abIsWChar) << 15;
    }
    newEntry->uiFlags = uiFlags;
    newEntry->pLeft = apPrevEntry->pLeft;
    apResult = apPrevEntry->pLeft = newEntry;
}
}   // namespace ns_BSStringPool_Entry_CreateAfter

// @f4 0x141b432d0
namespace ns_BSStringPool_Entry_CreateIndirect {
struct StringEntry
{
    StringEntry* next;    // 0x00
    volatile uint32_t flags;            // 0x08
    uint32_t pad0c;
    StringEntry* source;  // 0x10
};

StringEntry* BSStringPool_Entry_Allocate(void* a, uint32_t b);
StringEntry** GetBucketTable_void();

void BSStringPool_Entry_CreateIndirect(StringEntry** out, StringEntry* src, uint16_t length)
{
    StringEntry* entry = BSStringPool_Entry_Allocate(0, 0);
    uint32_t packed = ((src->flags >> 15) & 1) | (length * 2);
    entry->flags = (packed << 15) | 0x4001;
    entry->source = src;
    uint32_t old = src->flags;
    uint32_t seen;
    do
    {
        seen = old;
        if ((old & 0x3fff) >= 0x3fff)
            break;
        old = _InterlockedCompareExchange((long*)&src->flags, old + 1, old);
    } while (old != seen);

    StringEntry** table = GetBucketTable_void();
    if (length == (uint16_t)(src->flags >> 16))
    {
        entry->next = src->next;
        src->next = entry;
    }
    else
    {
        entry->next = table[length];
        table[length] = entry;
    }
    *out = entry;
}
}   // namespace ns_BSStringPool_Entry_CreateIndirect

// @f4 0x141b43460
namespace ns_BSStringPool_Entry_CreateNoLink {
// BSStringPool::Entry  // src: PDB 1.10.155
struct BSStringPoolEntry {
    BSStringPoolEntry* pLeft;
    unsigned int uiFlags;
    unsigned __int64 uiLengthOrPtr;
};

// BSStringPool::Entry::Allocate  // src: PDB 1.10.155
extern "C" BSStringPoolEntry* BSStringPool_Entry_Allocate(unsigned int auiStringLength, unsigned int auiLenInBytesWithNull);

// BSStringPool::Entry::CreateNoLink  // src: PDB 1.10.155
void BSStringPool_Entry_CreateNoLink(BSStringPoolEntry** apResult, const void* apString, unsigned int auiStringLength, unsigned int auiLenInBytesWithNull)
{
    BSStringPoolEntry* entry = BSStringPool_Entry_Allocate(auiStringLength, auiLenInBytesWithNull);
    if (auiStringLength != 0) {
        memcpy_s(&entry[1], auiLenInBytesWithNull, apString, auiLenInBytesWithNull);
        *apResult = entry;
    } else {
        *apResult = entry;
    }
}
}   // namespace ns_BSStringPool_Entry_CreateNoLink

// @f4 0x141b434e0
namespace ns_BSStringPool_Entry_Free {
// BSStringPool::Entry  // src: PDB 1.10.155
struct BSStringPoolEntry
{
    BSStringPoolEntry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned __int64 uiLengthOrPtr;  // 0x10
};

extern unsigned char MemoryManager_Instance_cbuffer[];  // MemoryManager cbuffer
extern unsigned MemoryManager_Instance_uiinitFence;         // MemoryManager initFence

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);       // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern "C" void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero);  // MemoryManager::Deallocate  // src: PDB 1.10.155
extern "C" unsigned int BSStringPool_Entry_GetLength(BSStringPoolEntry* entry);    // BSStringPool::Entry::GetLength  // src: PDB 1.10.155

// BSStringPool::Entry::Free  // src: PDB 1.10.155
void BSStringPool_Entry_Free(BSStringPoolEntry* apEntry)
{
    unsigned char flagByte = (unsigned char)(apEntry->uiFlags >> 14);
    if ((flagByte & 1u) == 0)
    {
        flagByte = (unsigned char)(apEntry->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            BSStringPool_Entry_GetLength((BSStringPoolEntry*)apEntry->uiLengthOrPtr);
        (void)apEntry->uiFlags;
    }
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apEntry, false);
}
}   // namespace ns_BSStringPool_Entry_Free

// @f4 0x141b43570
namespace ns_GenerateCaseInsensitiveCRC_u_short_char {
extern "C" __declspec(dllimport) uint64_t tolower(...);

extern uint8_t usCRCTable_BSFixedString;

int GenerateCaseInsensitiveCRC_u_short_char(uint16_t *a1,char *a2)
{
    char v1;
    int v2;
    uint32_t v3;
    int v4;

    v1 = *a2;
    v3 = 0;
    v4 = 0;
    if (v1 != '\0') {
        do {
            a2 = a2 + 1;
            v2 = (int)(tolower((int)v1));
            v3 = (uint32_t)*(uint16_t *)(&usCRCTable_BSFixedString + (uint64_t)(((int)(char)v2 ^ v3) & 0xff) * 2) ^ v3 >> 8;
            v4 = v4 + 1;
            v1 = *a2;
        } while (v1 != '\0');
        *a1 = (short)v3;
    }
    else {
        *a1 = 0;
    }
    return v4;
}
}   // namespace ns_GenerateCaseInsensitiveCRC_u_short_char

// @f4 0x141b43600
namespace ns_GenerateCaseSensitiveCRC_u_short_char {
extern const unsigned short usCRCTable_BSFixedString[256];

// src: PC_PDB_2019 0x141b43600 (nonymous namespace'::GenerateCaseSensitiveCRC; ?A0x namespace hash cannot be reproduced)
unsigned int GenerateCaseSensitiveCRC_u_short_char(unsigned short& ausCRC, const char* apString)
{
    unsigned int crc = 0;
    unsigned int i = 0;
    for (const char* p = apString; *p; ++p, ++i)
        crc = usCRCTable_BSFixedString[(crc ^ *p) & 0xFF] ^ (crc >> 8);
    ausCRC = (unsigned short)crc;
    return i;
}
}   // namespace ns_GenerateCaseSensitiveCRC_u_short_char

// @f4 0x141b43670
namespace ns_GenerateCaseInsensitiveCRC_u_short_wchar_t {
extern "C" {
__declspec(dllimport) unsigned short towlower(unsigned short aChar); // msvcr110.dll!towlower
}

extern const unsigned short usCRCTable_BSFixedString[256];

// anonymous namespace::GenerateCaseInsensitiveCRC  // src: PDB 1.10.155
unsigned int GenerateCaseInsensitiveCRC_u_short_wchar_t(unsigned short* ausCRC, const wchar_t* apString)
{
    unsigned short character = *apString;
    const wchar_t* cursor = apString;
    unsigned int crc = 0;
    unsigned int length = 0;

    if (*apString != 0)
    {
        do
        {
            ++cursor;
            unsigned short lowered = towlower(character);
            length++;
            unsigned int index = (crc ^ lowered) & 0xff;
            unsigned int mixed = (crc >> 8) ^ usCRCTable_BSFixedString[index];
            unsigned int t0 = mixed;
            crc = (t0 >> 8) ^ usCRCTable_BSFixedString[(mixed ^ lowered >> 8) & 0xff];
            character = *cursor;
        } while (*cursor != 0);

        *ausCRC = (unsigned short)crc;
    }
    else
    {
        *ausCRC = 0;
    }
    return length;
}
}   // namespace ns_GenerateCaseInsensitiveCRC_u_short_wchar_t

// @f4 0x141b43720
namespace ns_GenerateCaseSensitiveCRC_u_short_wchar_t {
extern const unsigned short usCRCTable_BSFixedString[256];   // usCRCTable

// `anonymous namespace'::GenerateCaseSensitiveCRC (BSSystem/BSFixedString.cpp); the anonymous namespace
// decoration is unit-specific, so the target keeps its placeholder name.
// src: PC_PDB_2019 0x141b43720
unsigned int GenerateCaseSensitiveCRC_u_short_wchar_t(unsigned short& ausCRC, const wchar_t* apString)
{
    unsigned int uiCRC = 0;
    unsigned int uiLength = 0;
    while (*apString) {
        wchar_t c = *apString++;
        uiCRC = usCRCTable_BSFixedString[(uiCRC ^ c) & 0xff] ^ (uiCRC >> 8);
        uiCRC = usCRCTable_BSFixedString[(uiCRC ^ (c >> 8)) & 0xff] ^ (uiCRC >> 8);
        ++uiLength;
    }
    ausCRC = (unsigned short)uiCRC;
    return uiLength;
}
}   // namespace ns_GenerateCaseSensitiveCRC_u_short_wchar_t

// @f4 0x141b437f0
namespace ns_lambda_bef22a03_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create. Name unknown.
void lambda_bef22a03_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace ns_lambda_bef22a03_operator_call

// @f4 0x141b43880
namespace ns_lambda_b0e97e04_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create and marks it done. Name unknown.
void lambda_b0e97e04_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace ns_lambda_b0e97e04_operator_call

// @f4 0x141b43940
namespace ns_lambda_40be333a_operator_call {
extern "C" {
    void BSStringPool_Entry_CreateAfter(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void lambda_40be333a_operator_call(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    BSStringPool_Entry_CreateAfter(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}
}   // namespace ns_lambda_40be333a_operator_call

// @f4 0x141b439c0
namespace ns_lambda_8d622647_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create. Name unknown.
void lambda_8d622647_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
}
}   // namespace ns_lambda_8d622647_operator_call

// @f4 0x141b43a50
namespace ns_lambda_dec0f289_operator_call {
void BSStringPool_Entry_Create(void* target, void* data, unsigned short kind, unsigned int a, unsigned int b, bool c);

// src: reasoned; a queued request (target, data, kind, two values, a flag, a done marker)
struct Request {
    void* target;          // 00
    void* data;            // 08
    unsigned short kind;   // 10
    unsigned short unk12;  // 12
    unsigned int a;        // 14
    unsigned int b;        // 18
    bool c;                // 1c
    char unk1d[3];
    bool* done;            // 20
};

// src: reasoned; performs the request through BSStringPool_Entry_Create and marks it done. Name unknown.
void lambda_dec0f289_operator_call(Request* request)
{
    BSStringPool_Entry_Create(request->target, request->data, request->kind, request->a, request->b, request->c);
    *request->done = true;
}
}   // namespace ns_lambda_dec0f289_operator_call

// @f4 0x141b43b10
namespace ns_lambda_01813361_operator_call {
extern "C" {
    void BSStringPool_Entry_CreateAfter(void* param_rcx, void* param_rdx, uint64_t param_r8, uint32_t param_r9, uint32_t param_r10, uint8_t param_rsp_28);
}

void lambda_01813361_operator_call(void* param_rcx)
{
    struct TargetStruct {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        uint32_t unk18;
        uint32_t unk1c;
        uint8_t unk20;
    };

    TargetStruct* self = static_cast<TargetStruct*>(param_rcx);
    void* next_rcx = reinterpret_cast<void*>(self->unk00);
    void* param_rdx = reinterpret_cast<void*>(self->unk08);
    uint64_t param_r8 = self->unk10;
    uint32_t param_r9 = self->unk18;
    uint32_t param_r10 = self->unk1c;
    uint8_t param_rsp_28 = self->unk20;

    BSStringPool_Entry_CreateAfter(
        next_rcx,
        param_rdx,
        param_r8,
        param_r9,
        param_r10,
        param_rsp_28
    );
}
}   // namespace ns_lambda_01813361_operator_call

// @f4 0x141b43b50
namespace ns_FindEntry_char {
struct ChainedEntry {
    ChainedEntry* next;
    volatile long flags;
    void* extData;
    char inlineStr[1];

    bool IsNarrow() const { return (~((uint32_t)flags >> 15)) & 1; }
    bool IsChained() const { return ((uint32_t)flags >> 14) & 1; }
};

extern "C" {
ChainedEntry** GetBucketTable_void();
char* BSStringPool_Entry_GetStringC(void*);
__declspec(dllimport) int __cdecl _stricmp(const char*, const char*);
}

extern "C" bool FindEntry_char(ChainedEntry** outEntry, const char* str, uint16_t bucketIdx, bool caseSensitive) {
    ChainedEntry** table = GetBucketTable_void();
    ChainedEntry* e = table[bucketIdx];
    if (caseSensitive) {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? BSStringPool_Entry_GetStringC(e->extData) : e->inlineStr;
                if (strcmp(s, str) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    } else {
        while (e) {
            if (e->IsNarrow()) {
                const char* s = e->IsChained() ? BSStringPool_Entry_GetStringC(e->extData) : e->inlineStr;
                if (_stricmp(s, str) == 0) {
                    break;
                }
            }
            e = e->next;
        }
    }
    *outEntry = e;
    if (e) {
        uint32_t cur = (uint32_t)e->flags;
        uint32_t prev;
        do {
            prev = cur;
            if ((prev & 0x3fff) >= 0x3fff) {
                break;
            }
            cur = (uint32_t)_InterlockedCompareExchange(&e->flags, (long)(prev + 1), (long)prev);
        } while (cur != prev);
    }
    return e != 0;
}
}   // namespace ns_FindEntry_char

// @f4 0x141b43c80
namespace ns_FindEntry_wchar_t {
// src: PC_PDB_2019 0x141b43c80
// `anonymous namespace'::FindEntry<wchar_t>  (BSSystem/BSFixedString.cpp)

class BSStringPool
{
public:
    class Entry
    {
    public:
        Entry* pLeft;                   // +0x00
        volatile unsigned int uiFlags;  // +0x08
        unsigned __int64 uiLengthOrPtr; // +0x10
        wchar_t str[1];                 // +0x18

        bool HasString() const
        {
            unsigned int shifted = uiFlags >> 15;
            return (shifted & 1) != 0;
        }

        const wchar_t* GetData() const;
    };
};

extern "C" BSStringPool::Entry** GetBucketTable_void();
extern "C" const wchar_t* BSStringPool_Entry_GetStringW(const void* apEntry);

const wchar_t* BSStringPool::Entry::GetData() const
{
    unsigned int shifted = uiFlags >> 14;
    if ((shifted & 1) != 0)
        return BSStringPool_Entry_GetStringW((const void*)uiLengthOrPtr);
    return str;
}

namespace {
bool FindEntry(BSStringPool::Entry*& apResult, const wchar_t* apString,
               unsigned short ausCRC, bool abCaseSensitive)
{
    BSStringPool::Entry* pEntry = GetBucketTable_void()[ausCRC];

    if (abCaseSensitive)
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (wcscmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }
    else
    {
        while (pEntry)
        {
            if (pEntry->HasString())
            {
                if (_wcsicmp(pEntry->GetData(), apString) == 0)
                    break;
            }
            pEntry = pEntry->pLeft;
        }
    }

    apResult = pEntry;
    if (pEntry)
    {
        unsigned int uiFlags = pEntry->uiFlags;
        unsigned int uiOld;
        do
        {
            uiOld = uiFlags;
            if ((uiFlags & 0x3fff) >= 0x3fff)
                break;
            uiFlags = (unsigned int)_InterlockedCompareExchange(
                (long*)&pEntry->uiFlags, (long)(uiOld + 1), (long)uiOld);
        } while (uiFlags != uiOld);
    }
    return pEntry != 0;
}
}
}   // namespace ns_FindEntry_wchar_t

// @f4 0x141b44ab0
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361 {
// BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361: tries once to run a job under a state word. When the word goes from 1 to its busy bit (0x80000000) in
// one compare-exchange, the job's six values are handed to BSStringPool_Entry_CreateAfter between two memory fences and the word is
// cleared; otherwise the word is decremented and the caller's spin count decides the sleep (0 ms for the first 10000
// tries, then 1 ms). The answer is whether the job ran. The job is a private stand-in in own words.

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct Job
{
    void* unknown000;
    void* unknown008;
    void* unknown010;
    uint32_t unknown018;
    uint32_t unknown01c;
    bool unknown020;
};

void BSStringPool_Entry_CreateAfter(void* first, void* second, void* third, uint32_t fourth, uint32_t fifth, bool sixth);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361(long* state, uint32_t* spinCount, const Job* job)
{
    bool acquired = _InterlockedCompareExchange(state, static_cast<long>(0x80000000), 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_CreateAfter(job->unknown000, job->unknown008, job->unknown010, job->unknown018, job->unknown01c,
                      job->unknown020);
        _mm_mfence();
        _InterlockedExchange(state, 0);
    }
    else
    {
        _InterlockedDecrement(state);
        if (*spinCount < 10000)
        {
            ++*spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_01813361

// @f4 0x141b44bd0
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_40be333a {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct StringPool;
struct StringKey;

struct InsertRequest
{
    StringPool* pool;
    const StringKey* key;
    const void* characters;
    uint32_t characterCount;
    uint32_t byteCount;
    bool wide;
};

void BSStringPool_Entry_CreateAfter(StringPool* pool, const StringKey* key, const void* characters,
                   uint32_t characterCount, uint32_t byteCount, bool wide);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_40be333a(long* lock, uint32_t& retries, const InsertRequest& request)
{
    const bool acquired = _InterlockedCompareExchange(lock, static_cast<long>(0x80000000u), 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_CreateAfter(request.pool, request.key, request.characters, request.characterCount,
                      request.byteCount, request.wide);
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    }
    else
    {
        _InterlockedDecrement(lock);
        if (retries < 10000)
        {
            ++retries;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_40be333a

// @f4 0x141b44c70
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b56faa54 {
// src: reasoned name. One attempt at running a job under a shared/exclusive spin lock: when this thread is the only
// holder (count 1) it upgrades to exclusive (0x80000000), runs BSStringPool_Entry_CreateIndirect between full fences and releases the
// lock; otherwise it drops its share and backs off (Sleep(0) for the first 10000 tries, then Sleep(1)).

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct LockedJobArgs
{
    void* first;      // 00
    void* second;     // 08
    uint16_t count;   // 10
};

void BSStringPool_Entry_CreateIndirect(void* first, void* second, uint16_t count);

bool TryRunLockedJob(volatile long* lock, uint32_t* spinCount, const LockedJobArgs& args)
{
    bool acquired = _InterlockedCompareExchange(lock, (long)0x80000000, 1) == 1;
    if (acquired) {
        _mm_mfence();
        BSStringPool_Entry_CreateIndirect(args.first, args.second, args.count);
        _mm_mfence();
        _InterlockedExchange(lock, 0);
    } else {
        _InterlockedDecrement(lock);
        if (*spinCount < 10000) {
            ++*spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b56faa54

// @f4 0x141b44cf0
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_dec0f289 {
// Windows import: a plain prototype gives a direct call, so declare it dllimport.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

struct LockWord {
    long state;
};

struct WorkDesc {
    void* first;        // +0x00
    void* second;       // +0x08
    uint16_t word;      // +0x10
    uint32_t dword14;   // +0x14
    uint32_t dword18;   // +0x18
    uint8_t byte1c;     // +0x1c
    uint8_t* flag;      // +0x20
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t word, uint32_t dword14, uint32_t dword18, uint8_t byte1c);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_dec0f289(LockWord* lock, uint32_t* spinCount, WorkDesc* work)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, (long)0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(work->first, work->second, work->word, work->dword14, work->dword18, work->byte1c);
        *work->flag = 1;
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (*spinCount < 10000)
        {
            ++*spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_dec0f289

// @f4 0x141b44da0
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_8d622647 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TaskArguments
{
    void* first;
    void* second;
    uint16_t kind;
    uint32_t value14;
    uint32_t value18;
    bool flag;
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t kind, uint32_t value14, uint32_t value18, bool flag);

struct ExclusiveLock
{
    long state;
};

// Takes the lock exclusively when it is held once (1 -> 0x80000000), runs the task and releases the lock;
// otherwise drops the hold and backs off.
bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_8d622647(ExclusiveLock* lock, uint32_t& spinCount, const TaskArguments& arguments)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, 0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(arguments.first, arguments.second, arguments.kind, arguments.value14, arguments.value18, arguments.flag);
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_8d622647

// @f4 0x141b44e40
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b0e97e04 {
// Windows import: a plain prototype gives a direct call, so declare it dllimport.
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned int milliseconds);

struct LockWord {
    long state;
};

struct WorkDesc {
    void* first;        // +0x00
    void* second;       // +0x08
    uint16_t word;      // +0x10
    uint32_t dword14;   // +0x14
    uint32_t dword18;   // +0x18
    uint8_t byte1c;     // +0x1c
    uint8_t* flag;      // +0x20
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t word, uint32_t dword14, uint32_t dword18, uint8_t byte1c);

bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b0e97e04(LockWord* lock, uint32_t* spinCount, WorkDesc* work)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, (long)0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(work->first, work->second, work->word, work->dword14, work->dword18, work->byte1c);
        *work->flag = 1;
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (*spinCount < 10000)
        {
            ++*spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_b0e97e04

// @f4 0x141b44ef0
namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_bef22a03 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct TaskArguments
{
    void* first;
    void* second;
    uint16_t kind;
    uint32_t value14;
    uint32_t value18;
    bool flag;
};

void BSStringPool_Entry_Create(void* first, void* second, uint16_t kind, uint32_t value14, uint32_t value18, bool flag);

struct ExclusiveLock
{
    long state;
};

// Takes the lock exclusively when it is held once (1 -> 0x80000000), runs the task and releases the lock;
// otherwise drops the hold and backs off.
bool BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_bef22a03(ExclusiveLock* lock, uint32_t& spinCount, const TaskArguments& arguments)
{
    bool acquired = _InterlockedCompareExchange(&lock->state, 0x80000000, 1) == 1;
    if (acquired)
    {
        _mm_mfence();
        BSStringPool_Entry_Create(arguments.first, arguments.second, arguments.kind, arguments.value14, arguments.value18, arguments.flag);
        _mm_mfence();
        _InterlockedExchange(&lock->state, 0);
    }
    else
    {
        _InterlockedDecrement(&lock->state);
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
            Sleep(1);
    }
    return acquired;
}
}   // namespace ns_BucketTable_AlignedLock_WithTryPromoteToWrite_lambda_bef22a03

// @f4 0x141b44fa0
namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockReadLockPolicy_ctor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct ReadGuard
{
    volatile long* lock;        // 0x00
};

ReadGuard* BSAutoLock_BucketTable_AlignedLock_BSAutoLockReadLockPolicy_ctor(ReadGuard* guard, volatile long* lock)
{
    guard->lock = lock;
    uint32_t spins = 0;
    long expected = *lock & 0x7fffffff;
    long seen = _InterlockedCompareExchange(lock, expected + 1, expected);
    while (seen != expected)
    {
        if (seen < 0)
        {
            if (spins < 10000)
            {
                ++spins;
                Sleep(0);
            }
            else
            {
                Sleep(1);
            }
            seen = *lock;
        }
        expected = seen & 0x7fffffff;
        seen = _InterlockedCompareExchange(lock, expected + 1, expected);
    }
    return guard;
}
}   // namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockReadLockPolicy_ctor

// @f4 0x141b45010
namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockWriteLockPolicy_ctor {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// A lock word whose top bit is set while a writer holds it.
struct WriteLockWord {
    // Takes the lock for writing, giving up the processor between tries: without sleeping for the first 10000
    // tries, then one millisecond at a time.
    void LockForWrite()
    {
        uint32_t attempts = 0;
        while (_InterlockedCompareExchange(&state, 0x80000000, 0) != 0) {
            if (attempts < 10000) {
                ++attempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
    }

    long state;
};

// Holds a lock for writing for as long as it lives.
struct WriteLockGuard {
    WriteLockGuard(WriteLockWord* lock);

    WriteLockWord* lock;
};

WriteLockGuard::WriteLockGuard(WriteLockWord* lock) : lock(lock)
{
    lock->LockForWrite();
}
}   // namespace ns_BSAutoLock_BucketTable_AlignedLock_BSAutoLockWriteLockPolicy_ctor

// @f4 0x141b450b0
namespace ns_BucketTable_ctor {
struct StringEntry;

struct PoolLock
{
    uint32_t owner;
    uint32_t count;
    void* waiters;
};

struct StringPool
{
    static const size_t BucketCount = 65536;
    static const int StripeCount = 128;

    StringEntry* buckets[BucketCount];
    PoolLock locks[StripeCount];
    bool initialized;

    StringPool* BucketTable_ctor();
};

StringPool* StringPool::BucketTable_ctor()
{
    PoolLock* lock = locks;
    for (int remaining = StripeCount - 1; remaining >= 0; --remaining)
    {
        lock->owner = 0;
        ++lock;
    }

    initialized = true;
    memset(buckets, 0, sizeof(buckets));
    return this;
}
}   // namespace ns_BucketTable_ctor

// @f4 0x141b45160
namespace ns_BucketTable_dtor {
// Does nothing (an empty override or callback).
void BucketTable_dtor()
{
}
}   // namespace ns_BucketTable_dtor

// @f4 0x141b45170
namespace ns_BSFixedStringW_operator_cast_wchar_t {
struct BSFixedStringW_operator_cast_wchar_t_Data
{
    bool IsIndirect() const { return indirect ? true : false; }
    uint64_t unk00;
    uint32_t unkLow : 14;
    uint32_t indirect : 1;
    uint32_t unkHigh : 17;
    uint32_t unk0c;
    void*    source; // 0x10
    uint8_t  value[8]; // 0x18
};

void* BSStringPool_Entry_GetStringW(void* source);

// Reasoned: the value storage, direct (0x18) or through its source when flagged (bit 14 at 0x08); none without data.
struct BSFixedStringW_operator_cast_wchar_t_Ref
{
    void* BSFixedStringW_operator_cast_wchar_t() const;
    BSFixedStringW_operator_cast_wchar_t_Data* data;
};

void* BSFixedStringW_operator_cast_wchar_t_Ref::BSFixedStringW_operator_cast_wchar_t() const
{
    if (data)
    {
        if (data->IsIndirect())
            return BSStringPool_Entry_GetStringW(data->source);
        return data->value;
    }
    return NULL;
}
}   // namespace ns_BSFixedStringW_operator_cast_wchar_t

// @f4 0x141b451a0
namespace ns_BSFixedStringWCS_operator_cast_wchar_t {
// BSStringPool::Entry                                       // src: PDB 1.10.155
struct BSStringPoolEntry
{
    BSStringPoolEntry* pLeft;        // 0x00
    volatile unsigned int uiFlags;   // 0x08
    unsigned int pad0C;              // 0x0C
    unsigned __int64 uiLengthOrPtr;  // 0x10
    wchar_t characters[1];           // 0x18
};

// BSFixedStringWCS                                          // src: PDB 1.10.155
struct BSFixedStringWCS
{
    BSStringPoolEntry* pData;  // 0x00
};

extern "C" wchar_t const* BSStringPool_Entry_GetStringW(unsigned __int64 lengthOrPtr);

// BSFixedStringWCS::operator wchar_t const *               // src: PDB 1.10.155
wchar_t const* BSFixedStringWCS_operator_cast_wchar_t(BSFixedStringWCS* self)
{
    BSStringPoolEntry* pData = self->pData;
    if (pData != nullptr)
    {
        unsigned char flagByte = (unsigned char)(pData->uiFlags >> 14);
        if ((flagByte & 1u) != 0)
            return BSStringPool_Entry_GetStringW(pData->uiLengthOrPtr);
        return pData->characters;
    }
    return nullptr;
}
}   // namespace ns_BSFixedStringWCS_operator_cast_wchar_t

// @f4 0x141b451d0
namespace ns_BSStringPool_IterationCallback_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSStringPool_IterationCallback_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSStringPool_IterationCallback_scalar_deleting_dtor(void** self, uint32_t flags) {
    *self = BSStringPool_IterationCallback_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSStringPool_IterationCallback_scalar_deleting_dtor

// @f4 0x141b45220
namespace ns_BucketTable_AlignedLock_AcquireRead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// Acquires the lock word by atomically incrementing it while the busy bit is clear;
// backs off with Sleep when the lock is held. src: modding community (BSSpinLock)
void BucketTable_AlignedLock_AcquireRead(uint32_t* lock, uint32_t* spinCount) {
    long* p = (long*)lock;
    long old = *p;
    long cleared = old & 0x7FFFFFFF;
    old = _InterlockedCompareExchange(p, cleared + 1, cleared);
    if (old == cleared)
        return;
    for (;;) {
        if (old < 0) {
            uint32_t c = *spinCount;
            if (c < 10000) {
                *spinCount = c + 1;
                Sleep(0);
            } else {
                Sleep(1);
            }
            old = *p;
        }
        cleared = old & 0x7FFFFFFF;
        old = _InterlockedCompareExchange(p, cleared + 1, cleared);
        if (old == cleared)
            break;
    }
}
}   // namespace ns_BucketTable_AlignedLock_AcquireRead

// @f4 0x141b452b0
namespace ns_BSStringPool_Entry_GetLength {
struct ChainedEntry
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry* next;

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

unsigned int BSStringPool_Entry_GetLength(ChainedEntry* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the dword at +0x10)
unsigned int ChainedEntry_GetValue(ChainedEntry* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetLength(entry->next);
    return *(unsigned int*)&entry->next;
}
}   // namespace ns_BSStringPool_Entry_GetLength

// @f4 0x141b452d0
namespace ns_BucketTable_GetLock {
// src: reasoned; a 16-byte entry
struct Entry {
    void* unk[2];
};

// src: reasoned; address of entry 0x8000 + the low seven bits of the index. Name unknown.
Entry* BucketTable_GetLock(Entry* table, unsigned short index)
{
    return &table[(unsigned long long)(index & 0x7f) + 0x8000];
}
}   // namespace ns_BucketTable_GetLock

// @f4 0x141b452f0
namespace ns_BSStringPool_Entry_GetSizeInBytes {
// The object holding the flags and the value/slot at +0x10.  src: reasoned name
struct Object
{
    uint8_t  pad8[8];
    uint32_t field8;    // +0x08
    uint8_t  pad0c[4];
    uint64_t field10;   // +0x10
};

// Resolves the value slot.  src: reasoned name
extern "C" uint32_t BSStringPool_Entry_GetLength(void* p);

// Computes the shifted value.  src: reasoned name
uint64_t BSStringPool_Entry_GetSizeInBytes(Object* self)
{
    uint32_t value;
    bool flag = ((self->field8 >> 14) & 1) != 0;
    if (flag)
        value = BSStringPool_Entry_GetLength((void*)self->field10);
    else
        value = (uint32_t)self->field10;

    uint8_t shift = (uint8_t)((self->field8 >> 15) & 1);
    return (uint64_t)(value + 1) << shift;
}
}   // namespace ns_BSStringPool_Entry_GetSizeInBytes

// @f4 0x141b45330
namespace ns_BSStringPool_Entry_GetStringC {
struct ChainedEntry
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* BSStringPool_Entry_GetStringC(ChainedEntry* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData(ChainedEntry* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetStringC(entry->next);
    return entry->data;
}
}   // namespace ns_BSStringPool_Entry_GetStringC

// @f4 0x141b45350
namespace ns_BSStringPool_Entry_GetStringW {
struct ChainedEntry
{
    char reserved[8];
    unsigned int flags;
    unsigned int reserved0C;
    ChainedEntry* next;
    char data[8];

    bool IsForwarded() const { return (flags >> 14) & 1; }
};

char* BSStringPool_Entry_GetStringW(ChainedEntry* entry);

// src: reasoned name (follows the forwarding link at +0x10 while flag bit 14 is set, then returns the data at +0x18)
char* ChainedEntry_GetData(ChainedEntry* entry)
{
    if (entry->IsForwarded())
        return BSStringPool_Entry_GetStringW(entry->next);
    return entry->data;
}
}   // namespace ns_BSStringPool_Entry_GetStringW

// @f4 0x141b45370
namespace ns_BSAutoLockReadLockPolicy_BucketTable_AlignedLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Lock {
    volatile long raw;
};

void target(Lock* self) {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)self->raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = self->raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    }
}
}   // namespace ns_BSAutoLockReadLockPolicy_BucketTable_AlignedLock_Lock

// @f4 0x141b453d0
namespace ns_BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct WriteLock
{
    long state;
    void BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock();
};

void WriteLock::BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock()
{
    const long writerHeld = static_cast<long>(0x80000000u);
    uint32_t attempts = 0;
    while (_InterlockedCompareExchange(&state, writerHeld, 0) != 0)
    {
        unsigned long delay;
        if (attempts < 10000)
        {
            ++attempts;
            delay = 0;
        }
        else
        {
            delay = 1;
        }
        Sleep(delay);
    }
}
}   // namespace ns_BSAutoLockWriteLockPolicy_BucketTable_AlignedLock_Lock

// @f4 0x141b45430
namespace ns_BucketTable_AlignedLock_LockForRead {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct Lock {
    volatile long raw;
};

void BucketTable_AlignedLock_LockForRead(Lock* self) {
    uint32_t spins = 0;
    long expected = (long)((uint32_t)self->raw & 0x7FFFFFFFu);
    long prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    while (prev != expected) {
        if (prev < 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
            prev = self->raw;
        }
        expected = (long)((uint32_t)prev & 0x7FFFFFFFu);
        prev = _InterlockedCompareExchange(&self->raw, expected + 1, expected);
    }
}
}   // namespace ns_BucketTable_AlignedLock_LockForRead

// @f4 0x141b45490
namespace ns_BucketTable_AlignedLock_LockForWrite {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Read/write lock word: bit 31 is the writer, the low bits count readers.
struct ReadWriteLock
{
    long lockWord;

    void BucketTable_AlignedLock_LockForWrite();
};

// Takes the lock for writing, spinning (then sleeping) until no reader or writer holds it.
void ReadWriteLock::BucketTable_AlignedLock_LockForWrite()
{
    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange(&lockWord, (long)0x80000000, 0) != 0)
    {
        if (spinCount < 10000)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
}
}   // namespace ns_BucketTable_AlignedLock_LockForWrite

// @f4 0x141b45500
namespace ns_BSFixedStringW_QEmptyString {
extern int BSFixedStringW_QEmptyString_local_static_guard;
extern unsigned char string_1912[];
extern void* BSFixedStringW_QEmptyString_empty;
void GetEntry_wchar_t(void*, void*, int);
void atexit_atonexit(void (*)());
void atexit_BSFixedStringW_QEmptyString_empty();

void* BSFixedStringW_QEmptyString()
{
    if ((BSFixedStringW_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringW_QEmptyString_empty = 0;
        BSFixedStringW_QEmptyString_local_static_guard = BSFixedStringW_QEmptyString_local_static_guard | 1;
        GetEntry_wchar_t(&BSFixedStringW_QEmptyString_empty, string_1912, 0);
        atexit_atonexit(atexit_BSFixedStringW_QEmptyString_empty);
    }
    return &BSFixedStringW_QEmptyString_empty;
}
}   // namespace ns_BSFixedStringW_QEmptyString

// @f4 0x141b45560
namespace ns_BSFixedStringWCS_QEmptyString {
extern int BSFixedStringWCS_QEmptyString_local_static_guard;
extern unsigned char string_1912[];
extern void* BSFixedStringWCS_QEmptyString_empty;
void GetEntry_wchar_t(void*, void*, unsigned char);
void atexit_atonexit(void (*)());
void atexit_BSFixedStringWCS_QEmptyString_empty();

void* BSFixedStringWCS_QEmptyString()
{
    if ((BSFixedStringWCS_QEmptyString_local_static_guard & 1) == 0)
    {
        BSFixedStringWCS_QEmptyString_empty = 0;
        BSFixedStringWCS_QEmptyString_local_static_guard = BSFixedStringWCS_QEmptyString_local_static_guard | 1;
        GetEntry_wchar_t(&BSFixedStringWCS_QEmptyString_empty, string_1912, 1);
        atexit_atonexit(atexit_BSFixedStringWCS_QEmptyString_empty);
    }
    return &BSFixedStringWCS_QEmptyString_empty;
}
}   // namespace ns_BSFixedStringWCS_QEmptyString

// @f4 0x142bfdd20
namespace ns_atexit_BSFixedStringW_QEmptyString_empty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFixedStringW_QEmptyString_empty;
void BSStringPool_Entry_Release(void *object);

void atexit_BSFixedStringW_QEmptyString_empty() { BSStringPool_Entry_Release(&BSFixedStringW_QEmptyString_empty); }
}   // namespace ns_atexit_BSFixedStringW_QEmptyString_empty

// @f4 0x142bfdd30
namespace ns_atexit_BSFixedStringWCS_QEmptyString_empty {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char BSFixedStringWCS_QEmptyString_empty;
void BSStringPool_Entry_Release(void *object);

void atexit_BSFixedStringWCS_QEmptyString_empty() { BSStringPool_Entry_Release(&BSFixedStringWCS_QEmptyString_empty); }
}   // namespace ns_atexit_BSFixedStringWCS_QEmptyString_empty

// @f4 0x142bfdd40
namespace ns_atexit_anonymous_namespace_GetBucketTable_instance {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char instance_BSFixedString;
void BucketTable_dtor(void *object);

void atexit_anonymous_namespace_GetBucketTable_instance() { BucketTable_dtor(&instance_BSFixedString); }
}   // namespace ns_atexit_anonymous_namespace_GetBucketTable_instance
