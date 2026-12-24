// Functions of facegen/TriFileIO in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <vector>
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <stdlib.h>
#include "BSScrapArray.h"
#include <new>

// @f4 0x1429347a0
namespace ns_FffTriFileDataS_GetDiffMorph {
struct Entry_1429347a0 {
    char data[0x38];
};
struct Array {
    Entry_1429347a0* data;  // 00
    char pad08[8];
    uint32_t count;         // 10
};

// Entry index (relative to null when the array is empty).
Entry_1429347a0* FffTriFileDataS_GetDiffMorph(Array* array, void* unused, uint32_t index)
{
    Entry_1429347a0* data = array->count ? array->data : 0;
    return &data[index];
}
}   // namespace ns_FffTriFileDataS_GetDiffMorph

// @f4 0x1429347d0
namespace ns_FffTriFileDataS_AccessDMVBuffer {
struct Entry {
    char pad00[0x10];
    void* value;   // 10
    char pad18[8];
    int32_t used;  // 20
    char pad24[0x14];
};
struct Object {
    Entry* entries;  // 00
    char pad08[8];
    uint32_t count;            // 10
};

// The value of entry index, or null when the entry is unused.
void* FffTriFileDataS_AccessDMVBuffer(Object* object, void* unused, uint32_t index)
{
    Entry* entries = object->count ? object->entries : 0;
    Entry* entry = entries + index;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace ns_FffTriFileDataS_AccessDMVBuffer

// @f4 0x142934800
namespace ns_FffTriFileDataS_AccessDMRunBuffer {
struct Entry {
    char pad00[0x10];
    uint16_t* data;   // 10
    char pad18[8];
    int32_t used;     // 20
    char pad24[8];
    uint32_t index;   // 2C
    char pad30[8];
};
struct Object {
    Entry* entries;  // 00
    char pad08[8];
    uint32_t count;            // 10
};

// The 3-element group index of entry index's data, or null when the entry is unused or empty.
uint16_t* FffTriFileDataS_AccessDMRunBuffer(Object* object, void* unused, uint32_t index)
{
    Entry* entries = object->count ? object->entries : 0;
    Entry* entry = entries + index;
    if (entry && entry->used && entry->data) {
        return entry->data + entry->index * 3;
    }
    return 0;
}
}   // namespace ns_FffTriFileDataS_AccessDMRunBuffer

// @f4 0x142934840
namespace ns_FffTriFileDataS_GetDMVertexCount {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct CompactingStore
{
    struct Accessor
    {
        uint8_t unknown000[0x10];
        Accessor();
        ~Accessor();
    };
};

struct VertexRecord
{
    uint8_t unknown000[0x2c];
    uint32_t vertexCount;
    uint8_t unknown030[0x8];
};

struct FffTriFileDataS
{
    const VertexRecord* base;
    uint8_t unknown008[0x8];
    uint32_t count;
};

unsigned int FffTriFileDataS_GetDMVertexCount(const FffTriFileDataS* object, unsigned int index)
{
    CompactingStore::Accessor accessor;
    unsigned int result = 0;
    const VertexRecord* records = object->count != 0 ? object->base : 0;
    uint64_t vertexIndex = index;
    const VertexRecord* record = records + vertexIndex;
    if (record != 0)
        result = record->vertexCount;
    return result;
}
}   // namespace ns_FffTriFileDataS_GetDMVertexCount

// @f4 0x1429348a0
namespace ns_FffTriFileDataS_GetDMRunCount {
extern "C" void CompactingStore_Accessor_ctor_void(void* self);
extern "C" void CompactingStore_Accessor_dtor(void* self);

struct Accessor {
    Accessor() { CompactingStore_Accessor_ctor_void(this); }
    ~Accessor() { CompactingStore_Accessor_dtor(this); }
    uint8_t pad[0x10];
};
struct Item { uint8_t pad[0x34]; uint32_t runCount; };
struct CSArray { Item* data; uint8_t pad[8]; uint32_t count; };
struct Store { CSArray diffMorphList; uint8_t rest[0x30]; };

// src: PC_PDB_2019 0x1429348a0
uint32_t FffTriFileDataS_GetDMRunCount(Store* self, uint32_t index)
{
    Accessor acc;
    uint32_t result = 0;
    Item* data = self->diffMorphList.count ? self->diffMorphList.data : 0;
    Item* p = (Item*)((uint8_t*)data + (uint64_t)index * 0x38);
    if (p)
        result = p->runCount;
    return result;
}
}   // namespace ns_FffTriFileDataS_GetDMRunCount

// @f4 0x142934900
namespace ns_FffTriFileDataS_GetDMDestVertexCount {
// src: reasoned (a scoped lock on the shared table)
struct TableLock
{
    uint8_t data[0x10];
};

void CompactingStore_Accessor_ctor_void(TableLock* lock) throw(); // locks
void CompactingStore_Accessor_dtor(TableLock* lock) throw(); // unlocks

// src: reasoned (a 56-byte entry with a value at 0x30)
struct Entry
{
    uint8_t  unk00[0x30];
    uint32_t value; // 0x30
    uint32_t unk34;
};

// src: reasoned
struct Table
{
    uint32_t FffTriFileDataS_GetDMDestVertexCount(uint32_t index);

    Entry* data; // 0x00
    uint64_t         unk08;
    uint32_t         size; // 0x10
};

// The value of the entry at the index, read under the lock (0 when there is no entry).
uint32_t Table::FffTriFileDataS_GetDMDestVertexCount(uint32_t index)
{
    TableLock lock;
    CompactingStore_Accessor_ctor_void(&lock);
    uint32_t value = 0;
    Entry* entry = (size ? data : NULL) + index;
    if (entry)
        value = entry->value;
    CompactingStore_Accessor_dtor(&lock);
    return value;
}
}   // namespace ns_FffTriFileDataS_GetDMDestVertexCount

// @f4 0x142934960
namespace ns_FffTriFileDataS_GetDMScale {
struct ScaledEntry
{
    uint8_t unk00[0x28];
    float value;
    uint8_t unk2c[0x0c];
};

struct ScaledHolder
{
    ScaledEntry* data;
    uint8_t unk08[8];
    uint32_t count;
};

struct ScaleGuard
{
    uint8_t unk00[16];
};

void CompactingStore_Accessor_ctor_void(ScaleGuard* guard);
void CompactingStore_Accessor_dtor(ScaleGuard* guard);

float FffTriFileDataS_GetDMScale(ScaledHolder* holder, uint32_t index)
{
    ScaleGuard guard;
    CompactingStore_Accessor_ctor_void(&guard);

    ScaledEntry* base = holder->count != 0 ? holder->data : 0;
    ScaledEntry* entry = base + index;

    float result;
    if (entry != 0)
        result = entry->value;
    else
        result = 0.0f;

    CompactingStore_Accessor_dtor(&guard);
    return result;
}
}   // namespace ns_FffTriFileDataS_GetDMScale

// @f4 0x1429349d0
namespace ns_FffTriFileDataS_GetDMName {
class BSFixedString;

void BSFixedString_ctor_char(BSFixedString* str, const char* text);
void atexit_atonexit(void* arg);

extern uint8_t atexit_BSFixedString_QEmptyString_empty;
extern BSFixedString BSFixedString_QEmptyString_empty;

class BSFixedString
{
public:
    BSFixedString(const char* apText);
    ~BSFixedString();

    void* pData;
};

inline BSFixedString const& BSShaderDataEmptyPath()
{
    static BSFixedString empty("");
    return empty;
}

namespace CompactingStore
{
    struct Accessor
    {
        void* pStoreBlock;
        void* pAddress;
        Accessor();
        ~Accessor();
    };
}

struct FffTriDiffMorphS
{
    BSFixedString name;
    uint8_t pad08[0x30];
};

struct CSArrayFffTriDiffMorphS
{
    FffTriDiffMorphS* data;
    uint8_t pad08[8];
    uint32_t count;
};

class FffTriFileDataS
{
public:
    BSFixedString const& GetDMName(unsigned int auiIndex) const;

    CSArrayFffTriDiffMorphS diffMorphList;
};

// src: PC_PDB_2019 0x1429349d0
BSFixedString const& FffTriFileDataS::GetDMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;

    FffTriDiffMorphS* diffMorph = diffMorphList.count ? diffMorphList.data : nullptr;
    BSFixedString* result = &diffMorph[auiIndex].name;

    if (!result) {
        result = const_cast<BSFixedString*>(&BSShaderDataEmptyPath());
    }

    return *result;
}
}   // namespace ns_FffTriFileDataS_GetDMName

// @f4 0x142934a70
namespace ns_FffTriFileDataS_GetStatMorph {
struct Entry_142934a70 {
    char data[0x30];
};
struct Array {
    char pad00[0x18];
    Entry_142934a70* data;  // 18
    char pad20[8];
    uint32_t count;         // 28
};

// Entry index (relative to null when the array is empty).
Entry_142934a70* FffTriFileDataS_GetStatMorph(Array* array, void* unused, uint32_t index)
{
    Entry_142934a70* data = array->count ? array->data : 0;
    return &data[index];
}
}   // namespace ns_FffTriFileDataS_GetStatMorph

// @f4 0x142934aa0
namespace ns_FffTriFileDataS_AccessSMVBuffer {
struct Entry {
    char pad00[0x18];
    void* value;   // 18
    char pad20[8];
    int32_t used;  // 28
    char pad2c[4];
};
struct Object {
    char pad00[0x18];
    Entry* entries;  // 18
    char pad20[8];
    uint32_t count;            // 28
};

// The value of entry index, or null when the entry is unused.
void* FffTriFileDataS_AccessSMVBuffer(Object* object, void* unused, uint32_t index)
{
    Entry* entries = object->count ? object->entries : 0;
    Entry* entry = entries + index;
    if (entry && entry->used) {
        return entry->value;
    }
    return 0;
}
}   // namespace ns_FffTriFileDataS_AccessSMVBuffer

// @f4 0x142934ae0
namespace ns_FffTriFileDataS_GetSMVertexCount {
// src: reasoned name unknown; kept as the placeholder.
// Reads one 32-bit field of an indexed entry while holding a scoped lock.

struct Lock
{
    void* unk00;
    void* unk08;
};

void CompactingStore_Accessor_ctor_void(Lock* lock);
void CompactingStore_Accessor_dtor(Lock* lock);

struct ScopedLock
{
    Lock lock;

    ScopedLock() { CompactingStore_Accessor_ctor_void(&lock); }
    ~ScopedLock() { CompactingStore_Accessor_dtor(&lock); }
};

struct Entry
{
    uint8_t unk00[0x28];
    uint32_t value;
    uint32_t unk2c;
};

struct Owner
{
    uint8_t unk00[0x18];
    Entry* entries;
    void* unk20;
    uint32_t count;

    uint32_t FffTriFileDataS_GetSMVertexCount(uint32_t index);
};

uint32_t Owner::FffTriFileDataS_GetSMVertexCount(uint32_t index)
{
    ScopedLock guard;
    uint32_t value = 0;
    Entry* entry = &(count ? entries : 0)[index];
    if (entry)
        value = entry->value;
    return value;
}
}   // namespace ns_FffTriFileDataS_GetSMVertexCount

// @f4 0x142934b40
namespace ns_FffTriFileDataS_GetSMFirstVertex {
// CompactingStore::Accessor ctor/dtor are out of line in the original unit.
extern "C" void CompactingStore_Accessor_ctor_void(void* accessor);
extern "C" void CompactingStore_Accessor_dtor(void* accessor);

// Array of stat morph records.  src: PDB 1.10.155 (FffTriFileDataS::statMorphList)
struct MorphArray : BSTArrayHeapAllocator, BSTArrayBase {
};

//  src: PDB 1.10.155 (FffTriFileDataS)
struct FffTriFileDataS {
    MorphArray diffMorphList;
    MorphArray statMorphList;
    MorphArray additionalVertA;
};

//  src: PDB 1.10.155 (FffTriFileDataS::GetSMFirstVertex)
extern "C" __int64 FffTriFileDataS_GetSMFirstVertex(FffTriFileDataS* self, unsigned int index)
{
    void* access[2];
    CompactingStore_Accessor_ctor_void(access);

    unsigned int result = 0;
    char* pBuffer;
    if (self->statMorphList.size != 0)
        pBuffer = static_cast<char*>(self->statMorphList.data);
    else
        pBuffer = nullptr;

    char* entry = pBuffer + 48 * (unsigned __int64)index;
    if (entry != nullptr)
        result = *reinterpret_cast<unsigned int*>(entry + 0x10);

    CompactingStore_Accessor_dtor(access);
    return result;
}
}   // namespace ns_FffTriFileDataS_GetSMFirstVertex

// @f4 0x142934ba0
namespace ns_FffTriFileDataS_GetSMName {
// src: PC_PDB_2019 0x142934ba0
namespace CompactingStore
{
    class Accessor
    {
    public:
        Accessor();
        ~Accessor();

    private:
        // src: reasoned from the lifetime and size of the store access record
        void* store;
        Accessor* previous;
        Accessor* next;
    };
}

template <class T>
struct CSArray
{
    T* pData;
    void* allocation;
    unsigned int uiCount;
};

struct FffTriDiffMorphS;
template <class T> struct FR2Vect3TC;

// src: reasoned from the name at the start of each static morph and its record size
struct FffTriStatMorphS
{
    BSFixedString name;
    CSArray<FR2Vect3TC<float> > vertices;
    void* vertexData;
    unsigned int vertexCount;
};

struct FffTriFileDataS
{
    CSArray<FffTriDiffMorphS> diffMorphList;
    CSArray<FffTriStatMorphS> statMorphList;
    CSArray<FR2Vect3TC<float> > AdditionalVertA;

    const BSFixedString& GetSMName(unsigned int auiIndex) const;
};

static_assert(sizeof(FffTriFileDataS) == 72, "three store arrays");
static_assert(offsetof(FffTriFileDataS, statMorphList) == 24, "static morph array");
static_assert(sizeof(FffTriStatMorphS) == 48, "morph record stride");
static_assert(offsetof(FffTriStatMorphS, name) == 0, "name at start of record");
static_assert(sizeof(CompactingStore::Accessor) == 24, "access scope");

// src: PC_PDB_2019 0x1458d4170
extern BSFixedString BSFixedString_QEmptyString_empty;
extern "C" void atexit_BSFixedString_QEmptyString_empty();
extern BSFixedString* BSFixedString_ctor_char(BSFixedString*, const char*);

// Construct the empty path in its own storage and register its shutdown routine.
// A failed construction must leave initialization available for the next request.
struct EmptyPathRegistration
{
    EmptyPathRegistration()
    {
        BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
        atexit(atexit_BSFixedString_QEmptyString_empty);
    }
};

inline const BSFixedString& BSShaderDataEmptyPath()
{
    static EmptyPathRegistration registration;
    return BSFixedString_QEmptyString_empty;
}

// src: PC_PDB_2019 0x142934ba0
const BSFixedString& FffTriFileDataS::GetSMName(unsigned int auiIndex) const
{
    CompactingStore::Accessor mAccess;
    const FffTriStatMorphS* base = statMorphList.uiCount ? statMorphList.pData : 0;
    // The caller supplies a valid index or asks for slot zero of an empty list.
    const FffTriStatMorphS* entry = base + auiIndex;
    return entry ? entry->name : BSShaderDataEmptyPath();
}
}   // namespace ns_FffTriFileDataS_GetSMName

// @f4 0x1429359e0
namespace ns_BSScrapArray_char_ctor_u_int_u_int {
void BSTArray_char_BSScrapArrayAllocator_ctor_u_int_u_int(void* apThis);

void* BSScrapArray_char_ctor_u_int_u_int(void* apThis)
{
	BSTArray_char_BSScrapArrayAllocator_ctor_u_int_u_int(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_char_ctor_u_int_u_int

// @f4 0x142935a00
namespace ns_BSScrapArray_ShortVert_ctor {
void BSTArray_ShortVert_BSScrapArrayAllocator_ctor(void* apThis);

void* BSScrapArray_ShortVert_ctor(void* apThis)
{
	BSTArray_ShortVert_BSScrapArrayAllocator_ctor(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_ShortVert_ctor

// @f4 0x142935a20
namespace ns_BSScrapArray_FR2Vect3TC_float_ctor {
// Two pointers and a count, then a member at +0x18.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    void* first;
    void* second;
    uint32_t count;
    uint32_t unknown014;
    Member member;

    Holder* BSScrapArray_FR2Vect3TC_float_ctor();
};

void BSTArrayBase_ctor(Member* member);

// Starts empty and constructs the member.
Holder* Holder::BSScrapArray_FR2Vect3TC_float_ctor()
{
    first = 0;
    second = 0;
    count = 0;
    BSTArrayBase_ctor(&member);
    return this;
}
}   // namespace ns_BSScrapArray_FR2Vect3TC_float_ctor

// @f4 0x142935ba0
namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_ctor {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_ctor(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_ctor

// @f4 0x142935bd0
namespace ns_CSArray_short_ctor {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T>
class CSArray : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArray() {}
};

// src: PC_PDB_2019 0x142935bd0
template class CSArray<unsigned int>;
}   // namespace ns_CSArray_short_ctor

// @f4 0x142935c00
namespace ns_CSArray_unsigned_int_ctor {
void BSTArrayBase_ctor(void* pThis);
void BSTArrayHeapAllocator_ctor(void* pThis);

// The heap block base of the array, constructed first and destroyed if a later base throws.
struct ArrayHeapGuard : BSTArrayHeapAllocator
{
    __forceinline ArrayHeapGuard() { BSTArrayHeapAllocator_ctor(this); }
    ~ArrayHeapGuard();
};

// The element count base of the array.
struct ArrayBaseGuard : BSTArrayBase
{
    __forceinline ArrayBaseGuard() { BSTArrayBase_ctor(this); }
};

template <class T>
class CSArrayCopy : public ArrayHeapGuard, public ArrayBaseGuard
{
public:
    CSArrayCopy() {}
};

// src: PC_PDB_2019 0x142935c00
template class CSArrayCopy<unsigned int>;
}   // namespace ns_CSArray_unsigned_int_ctor

// @f4 0x142935c70
namespace ns_FffTriDiffMorphS_ctor {
// src: PC_PDB_2019 0x142935c70


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSFixedString_ctor_void(void* apThis);        // shared base constructor

struct BaseCtor
{
	void BSFixedString_ctor_void();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x07];

	BaseCtor()
	{
		BSFixedString_ctor_void();
		m_ucState = 2;
	}
	~BaseCtor();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor() { BSTArrayHeapAllocator_ctor(); }
	~ArrayCountCtor();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor() { BSTArrayBase_ctor(); }
};

struct ArrayPair
{
	ArrayCountCtor m_count;   // +0x00
	HeapCtor       m_alloc;   // +0x10
};

class C_142935c70 : public BaseCtor
{
public:
	C_142935c70();

	ArrayPair m_arr;        // +0x10
};

C_142935c70::C_142935c70()
{
	m_ucState = 0;
}
}   // namespace ns_FffTriDiffMorphS_ctor

// @f4 0x142935d00
namespace ns_FffTriMorphS_ctor {
struct Object {
    char pad00[8];
    uint8_t kind;  // 08
};
void BSFixedString_ctor_void(Object* object);

// Initializes through BSFixedString_ctor_void and sets the kind at +8 to 2.
Object* FffTriMorphS_ctor(Object* object)
{
    BSFixedString_ctor_void(object);
    object->kind = 2;
    return object;
}
}   // namespace ns_FffTriMorphS_ctor

// @f4 0x142935d20
namespace ns_FffTriStatMorphS_ctor {
// src: PC_PDB_2019 0x142935d20


// Constructor: it runs the shared base constructor, marks the object's state byte, builds the
// element-count and heap allocator of the array member, then clears the state byte.  Neither
// BSTArrayBase constructor is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSFixedString_ctor_void(void* apThis);        // shared base constructor

struct BaseCtor
{
	void BSFixedString_ctor_void();

	unsigned char m_auPad00[0x08];
	unsigned char m_ucState;      // +0x08
	unsigned char m_auPad09[0x0f];

	BaseCtor()
	{
		BSFixedString_ctor_void();
		m_ucState = 2;
	}
	~BaseCtor();     // the base is destructible, so the object needs a cleanup frame
};

struct ArrayCountCtor
{
	void BSTArrayHeapAllocator_ctor();
	int m_iSize;       // +0x00
	int m_iCapacity;   // +0x04
	int m_auPad0[2];   // +0x08
	ArrayCountCtor() { BSTArrayHeapAllocator_ctor(); }
	~ArrayCountCtor();   // destructible: the array member needs its address for cleanup
};

struct HeapCtor
{
	void BSTArrayBase_ctor();
	void*        m_pData;      // +0x00
	unsigned int m_iCapacity;  // +0x08
	unsigned int m_uiPad;      // +0x0c
	HeapCtor() { BSTArrayBase_ctor(); }
};

struct ArrayPair
{
	ArrayCountCtor m_count;   // +0x00
	HeapCtor       m_alloc;   // +0x10
};

class C_142935d20 : public BaseCtor
{
public:
	C_142935d20();

	ArrayPair m_arr;        // +0x18
};

C_142935d20::C_142935d20()
{
	m_ucState = 1;
}
}   // namespace ns_FffTriStatMorphS_ctor

// @f4 0x142935d80
namespace ns_BSScrapArray_ShortVert_dtor {
// src: PC_PDB_2019 0x142935d80


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >()
// TriFileIO.obj
//
// The array's destructor: free the allocator's block (clearing the element count), then run the
// shared BSTArrayBase destructor.  Neither callee is declared in include/BSTArray.h yet, so both are
// called by placeholder, exactly as the header asks.

void BSScrapArrayAllocator_Deallocate(void* apAllocator);   // BSScrapArrayAllocator::Deallocate
void BSTArrayBase_dtor(void* apBase);        // BSTArrayBase destructor

// The element count and the code every element type shares.  Its destructor is declared here and
// defined inline so that the array's own destructor runs it as a subobject destruction.
struct BSTArrayBaseStub
{
	void BSTArrayBase_dtor();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub() { BSTArrayBase_dtor(); }
};

class BSScrapArray
{
public:
	~BSScrapArray();

	unsigned char    m_auPad00[0x08];
	void*            m_pBlock;   // +0x08
	unsigned char    m_auPad10[0x08];
	BSTArrayBaseStub m_base;     // +0x18
};

BSScrapArray::~BSScrapArray()
{
	if (m_pBlock)
	{
		BSScrapArrayAllocator_Deallocate(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace ns_BSScrapArray_ShortVert_dtor

// @f4 0x142935dc0
namespace ns_BSScrapArray_FR2Vect3TC_float_dtor {
struct BSTArrayBase_dtor_ : BSTArrayBase
{
    ~BSTArrayBase_dtor_();
};

template <class T>
class FR2Vect3TC
{
public:
    T x, y, z;
};

template <class T>
class BSScrapArray : public BSScrapArrayAllocator
{
public:
    ~BSScrapArray();

    BSTArrayBase_dtor_ base;    // 0x18
};

// src: PC_PDB_2019 0x142935dc0
template <>
BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray()
{
    if (data)
    {
        Deallocate();
        base.size = 0;
    }
}
}   // namespace ns_BSScrapArray_FR2Vect3TC_float_dtor

// @f4 0x142935e00
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_dtor {
// src: PC_PDB_2019 0x142935e00


// BSScrapArray<FR2Vect3TC<float> >::~BSScrapArray<FR2Vect3TC<float> >() twin at 0x142935e00.
// Frees the allocator's block (clearing the element count), then runs the shared element-count
// destructor.  Neither callee is declared in include/BSTArray.h yet, so both are called by
// placeholder, as that header asks.

void BSScrapArrayAllocator_Deallocate(void* apAllocator);   // BSScrapArrayAllocator::Deallocate

struct BSTArrayBaseStub
{
	void BSTArrayBase_dtor();   // BSTArrayBase destructor (0x141b10fc0)

	int m_iSize;      // +0x18
	int m_iCapacity;  // +0x1c

	~BSTArrayBaseStub() { BSTArrayBase_dtor(); }
};

class BSScrapArray_142935e00
{
public:
	~BSScrapArray_142935e00();

	unsigned char              m_auPad00[0x08];
	void*                      m_pBlock;   // +0x08
	unsigned char              m_auPad10[0x08];
	BSTArrayBaseStub m_base;     // +0x18
};

BSScrapArray_142935e00::~BSScrapArray_142935e00()
{
	if (m_pBlock)
	{
		BSScrapArrayAllocator_Deallocate(this);
		m_base.m_iSize = 0;
	}
}
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_dtor

// @f4 0x142935ef0
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_ShortVert_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_ShortVert_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_Clear

// @f4 0x142935f20
namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear(bool enable);
};

void NiCamera::BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_Clear

// @f4 0x142935f70
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_ConstructDefaultItems {
void BSFixedString_ctor_void(void* name);
void BSTArrayHeapAllocator_ctor(void* allocator);
void BSTArrayBase_ctor(void* base);

// Interned name handle.
struct MorphName {
    MorphName() { BSFixedString_ctor_void(this); }
    void* entry;
};

// Heap block of a morph's vertex array.
struct MorphAllocator : BSTArrayHeapAllocator {
    MorphAllocator() { BSTArrayHeapAllocator_ctor(this); }
    ~MorphAllocator();
};

// Element count of a morph's vertex array.
struct MorphCount : BSTArrayBase {
    MorphCount() { BSTArrayBase_ctor(this); }
    ~MorphCount();
};

// Vertex offsets of one morph.
struct MorphVertexArray : MorphAllocator, MorphCount {
};

// One difference morph read from a tri file.
struct MorphHead {
    MorphHead() : state(2) {}
    ~MorphHead();

    MorphName name;
    uint8_t state;
};

struct FffTriDiffMorphS : MorphHead {
    FffTriDiffMorphS() { state = 0; }

    MorphVertexArray vertices;
    float scale;
    uint32_t vertexCount;
    void* vertexIndices;
};

// Array of difference morphs.
struct FffTriDiffMorphArray : MorphAllocator, MorphCount {
    void ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount);
};

// src: PC_PDB_2019 0x142935f70
void FffTriDiffMorphArray::ConstructDefaultItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    FffTriDiffMorphS* ploc = static_cast<FffTriDiffMorphS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        new (ploc) FffTriDiffMorphS;
        ++ploc;
    }
}
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x142936120
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialReserve {
// src: PC_PDB_2019 0x142936120
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialReserve(unsigned int aiReserveSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class ShortVert
{
	unsigned char m_storage[6];
};

class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	bool InitialReserve(unsigned int reserveSize)
	{
		BSTArrayAllocatorFunctor<A> functor(this);
		try
		{
			return BSTArrayBase_InitialReserve(reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this)
													 + sizeof(BSScrapArrayAllocator)), functor, reserveSize, sizeof(T));
		}
		catch (...)
		{
			throw;
		}
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::InitialReserve(unsigned int);
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialReserve

// @f4 0x142936160
namespace ns_BSTArray_char_BSScrapArrayAllocator_InitialSetup {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
	FunctorScope(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x142936160
// bool BSTArray<char,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSScrapArrayAllocator is not in the shared header. The BSTArrayBase subobject of an array built
// on it is reached with lea rdi, [rcx + 0x18], so the allocator occupies 24 bytes.
class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope<A> scope(this);
		return BSTArrayBase_InitialReserve(base, scope.functor, requested, sizeof(T));
	}

	bool InitialSetup(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && initialSize != 0)
		{
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<char, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace ns_BSTArray_char_BSScrapArrayAllocator_InitialSetup

// @f4 0x1429361d0
namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialSetup {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
	FunctorScope(A* apAllocator) : functor(apAllocator) {}
	~FunctorScope() { functor.allocator = 0; }
	BSTArrayAllocatorFunctor<A> functor;
};

// src: PC_PDB_2019 0x1429361d0
// bool BSTArray<ShortVert,BSScrapArrayAllocator>::InitialSetup(unsigned int aiReserveSize, unsigned int aiInitialSize)


// BSTArrayBase::InitialReserve, 0x141b10d50: not declared in the shared header, so the helper is
// called as a free function on the base subobject.
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, const BSTArrayBase::IAllocatorFunctor& functor,
				   unsigned int reserveSize, unsigned int itemSize);

class ShortVert
{
	unsigned char m_storage[6];
};

class BSScrapArrayAllocator
{
public:
	void Deallocate();

	void* data;
	unsigned int capacity;
	unsigned char m_padding[8];
};

template <class T, class A = BSScrapArrayAllocator>
class BSTArray : public BSScrapArrayAllocator, public BSTArrayBase
{
public:
	// the functor is gone before the result is looked at
	__forceinline bool Reserve(BSTArrayBase* base, unsigned int requested)
	{
		FunctorScope<A> scope(this);
		return BSTArrayBase_InitialReserve(base, scope.functor, requested, sizeof(T));
	}

	bool InitialSetup(unsigned int reserveSize, unsigned int initialSize)
	{
		BSTArrayBase* base = reinterpret_cast<BSTArrayBase*>(reinterpret_cast<char*>(this) + sizeof(A));
		base->size = 0;
		unsigned int requested = reserveSize > initialSize ? reserveSize : initialSize;
		bool reserved = Reserve(base, requested);
		if (reserved && initialSize != 0)
		{
			base->size = initialSize;
		}
		return reserved;
	}
};

template bool BSTArray<ShortVert, BSScrapArrayAllocator>::InitialSetup(unsigned int, unsigned int);
}   // namespace ns_BSTArray_ShortVert_BSScrapArrayAllocator_InitialSetup

// @f4 0x1429362c0
namespace ns_BSTArray_short_BSTArrayHeapAllocator_SetSize {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount,
                   uint32_t backCount, uint32_t itemSize);

// The engine's dynamic array of 16-bit items, built on the shared allocator and base types.
class WordArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void clear()
    {
        if (data)
            size = 0;
    }

    bool BSTArray_short_BSTArrayHeapAllocator_SetSize(uint32_t newSize);
};

// Sets the number of items, growing the block when needed; returns false when it cannot grow.
bool WordArray::BSTArray_short_BSTArrayHeapAllocator_SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0)
    {
        clear();
    }
    else if (newSize == size)
    {
        result = true;
    }
    else if (newSize > capacity)
    {
        if (capacity == 0)
            result = BSTArrayHeapAllocator_Allocate(this, newSize, sizeof(uint16_t));
        else
            result = BSTArrayHeapAllocator_Reallocate(this, newSize, size, 0, 0, sizeof(uint16_t));
    }
    if (result)
        size = newSize;
    return result;
}
}   // namespace ns_BSTArray_short_BSTArrayHeapAllocator_SetSize

// @f4 0x142936350
namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_SetSize {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One difference morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriDiffMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    BSTArray2<unsigned short> kVertices;
    uint64_t uiData28;
    uint64_t uiData30;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936350
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) { pItem->~T(); ++pItem; }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        else bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        if (bResult) ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (bResult) size = aiNewSize;
    return bResult;
}

template bool BSTArray<FffTriDiffMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_FffTriDiffMorphS_BSTArrayHeapAllocator_SetSize

// @f4 0x142936480
namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_SetSize {
// BSTArrayHeapAllocator::Allocate and ::Reallocate (bound in the shared symbol map; not declared in BSTArray.h yet)
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiCount, unsigned int auiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* apAllocator, unsigned int auiMinCount, unsigned int auiFrontCount,
                   unsigned int auiShiftCount, unsigned int auiBackCount, unsigned int auiItemSize);

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator (shared code, called by placeholder as
// BSTArray.h says)
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

// src: PC_PDB_2019 (class name)
class BSFixedString {
public:
    ~BSFixedString();

    const char* pData;
};

// The name as the morph holds it; its destructor only passes on.
struct MorphName {
    BSFixedString sText;

    ~MorphName() {}
};

// The two base destructors of a BSTArray, as real destructors (BSTArray.h does not declare them yet).
struct BSTArrayHeapAllocatorBase : public BSTArrayHeapAllocator {
    ~BSTArrayHeapAllocatorBase() { BSTArrayHeapAllocator_dtor(this); }
};
struct BSTArrayBaseBase : public BSTArrayBase {
    ~BSTArrayBaseBase() { BSTArrayBase_dtor(this); }
};

// src: PC_PDB_2019 (class name)
template <class T>
class BSTArray2 : public BSTArrayHeapAllocatorBase, public BSTArrayBaseBase {
public:
    ~BSTArray2()
    {
        if (data) {
            BSTArrayHeapAllocator::Deallocate();
            size = 0;
        }
    }
};

// One stat morph of a FaceGen tri file.  src: PC_PDB_2019 (class name).  Reasoned fields.
struct FffTriStatMorphS {
    MorphName sName;
    float fScale;
    float fData0C;
    uint64_t uiData10;
    BSTArray2<unsigned short> kVertices;
};

// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool SetSize(unsigned int aiNewSize);

private:
    void ConstructDefaultItems(unsigned int auiStart, unsigned int auiCount);
    void DestructItems(unsigned int auiStart, unsigned int auiCount);
};

// src: PC_PDB_2019 0x142936480
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(unsigned int aiNewSize)
{
    bool bResult = true;
    if (aiNewSize == 0) {
        if (this->data) {
            {
            const unsigned int uiCount = size;
            T* pItem = static_cast<T*>(this->data);
            for (unsigned int i = 0; i < uiCount; ++i) {
                pItem->~T();
                ++pItem;
              }
            }
            this->size = 0;
        }
    } else if (aiNewSize == size) {
        bResult = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            bResult = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            bResult = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (!bResult) {
            goto tail_p2;
        }
        ConstructDefaultItems(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    size = aiNewSize;
    tail_p2:
    return bResult;
}

template bool BSTArray<FffTriStatMorphS, BSTArrayHeapAllocator>::SetSize(unsigned int);
}   // namespace ns_BSTArray_FffTriStatMorphS_BSTArrayHeapAllocator_SetSize

// @f4 0x1429365b0
namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_SetSize {
extern "C" bool BSScrapArrayAllocator_Allocate(void* self, uint32_t count, uint32_t elementSize);
extern "C" bool BSScrapArrayAllocator_Reallocate(void* self, uint32_t count, uint32_t oldCount,
                              uint32_t unused4, uint32_t unused5, uint32_t elementSize);

#pragma pack(push, 4)
// One stored element: a pointer and a 32-bit value.
// src: reasoned name
struct Element {
    uint64_t pointer;  // +0x00
    uint32_t value;    // +0x08
};
#pragma pack(pop)

// A growable array of elements, with the buffer at +0x08.
// src: reasoned name
struct ElementArray {
    void* unknown0;     // +0x00
    Element* data;      // +0x08
    uint32_t capacity;  // +0x10
    uint32_t unknown14; // +0x14
    uint32_t count;     // +0x18
};

// Clears the elements in [first, first + difference).
// src: reasoned name
static inline void ZeroElements(Element* item, uint32_t difference)
{
    if (difference == 0)
        return;
    uint64_t remaining = difference;
    do {
        if (item != NULL) {
            item->pointer = 0;
            item->value = 0;
        }
        ++item;
    } while (--remaining);
}

// Resizes the array to the requested element count, clearing the new elements.
// src: reasoned name
bool SetElementCount(ElementArray* self, uint32_t count)
{
    bool result = true;
    if (count == 0) {
        if (self->data)
            self->count = 0;
    } else if (count == self->count) {
        result = true;
    } else if (count > self->capacity) {
        if (self->capacity == 0)
            result = BSScrapArrayAllocator_Allocate(self, count, sizeof(Element));
        else
            result = BSScrapArrayAllocator_Reallocate(self, count, self->count, 0, 0, sizeof(Element));
        if (!result)
            goto finish;
        ZeroElements(&self->data[self->count], count - self->count);
    } else if (count >= self->count) {
        ZeroElements(&self->data[self->count], count - self->count);
    }
    self->count = count;
finish:
    return result;
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSScrapArrayAllocator_SetSize

// @f4 0x1429366b0
namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_SetSize {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem() : a(0), b(0), c(0) {}
};

struct Arr : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem* p = reinterpret_cast<Elem*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x1429366b0
bool Arr::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace ns_BSTArray_FR2Vect3TC_float_BSTArrayHeapAllocator_SetSize

// @f4 0x142b51000
namespace ns_init_DEG_120_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_42f00000;
extern float DEG_120_TriFileIO;

void init_DEG_120_TriFileIO()
{
	DEG_120_TriFileIO = real_42f00000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_120_TriFileIO

// @f4 0x142b51020
namespace ns_init_DEG_135_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_43070000;
extern float DEG_135_TriFileIO;

void init_DEG_135_TriFileIO()
{
	DEG_135_TriFileIO = real_43070000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_135_TriFileIO

// @f4 0x142b51040
namespace ns_init_DEG_150_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_43160000;
extern float DEG_150_TriFileIO;

void init_DEG_150_TriFileIO()
{
	DEG_150_TriFileIO = real_43160000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_150_TriFileIO

// @f4 0x142b51060
namespace ns_init_DEG_15_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_41700000;
extern float DEG_15_TriFileIO;

void init_DEG_15_TriFileIO()
{
	DEG_15_TriFileIO = real_41700000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_15_TriFileIO

// @f4 0x142b51080
namespace ns_init_DEG_180_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_43340000;
extern float DEG_180_TriFileIO;

void init_DEG_180_TriFileIO()
{
	DEG_180_TriFileIO = real_43340000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_180_TriFileIO

// @f4 0x142b510a0
namespace ns_init_DEG_1_TriFileIO {
extern float DEG_TO_RAD_TriFileIO;
extern float DEG_1_TriFileIO;

void init_DEG_1_TriFileIO()
{
    DEG_1_TriFileIO = DEG_TO_RAD_TriFileIO;
}
}   // namespace ns_init_DEG_1_TriFileIO

// @f4 0x142b510c0
namespace ns_init_DEG_270_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_43870000;
extern float DEG_270_TriFileIO;

void init_DEG_270_TriFileIO()
{
	DEG_270_TriFileIO = real_43870000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_270_TriFileIO

// @f4 0x142b510e0
namespace ns_init_DEG_30_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_41f00000;
extern float DEG_30_TriFileIO;

void init_DEG_30_TriFileIO()
{
	DEG_30_TriFileIO = real_41f00000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_30_TriFileIO

// @f4 0x142b51100
namespace ns_init_DEG_360_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_43b40000;
extern float DEG_360_TriFileIO;

void init_DEG_360_TriFileIO()
{
	DEG_360_TriFileIO = real_43b40000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_360_TriFileIO

// @f4 0x142b51120
namespace ns_init_DEG_45_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_42340000;
extern float DEG_45_TriFileIO;

void init_DEG_45_TriFileIO()
{
	DEG_45_TriFileIO = real_42340000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_45_TriFileIO

// @f4 0x142b51140
namespace ns_init_DEG_5_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_40a00000;
extern float DEG_5_TriFileIO;

void init_DEG_5_TriFileIO()
{
	DEG_5_TriFileIO = real_40a00000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_5_TriFileIO

// @f4 0x142b51160
namespace ns_init_DEG_60_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_42700000;
extern float DEG_60_TriFileIO;

void init_DEG_60_TriFileIO()
{
	DEG_60_TriFileIO = real_42700000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_60_TriFileIO

// @f4 0x142b51180
namespace ns_init_DEG_75_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_42960000;
extern float DEG_75_TriFileIO;

void init_DEG_75_TriFileIO()
{
	DEG_75_TriFileIO = real_42960000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_75_TriFileIO

// @f4 0x142b511a0
namespace ns_init_DEG_90_TriFileIO {
extern float DEG_1_TriFileIO;
extern float real_42b40000;
extern float DEG_90_TriFileIO;

void init_DEG_90_TriFileIO()
{
	DEG_90_TriFileIO = real_42b40000 * DEG_1_TriFileIO;
}
}   // namespace ns_init_DEG_90_TriFileIO

// @f4 0x142c0bee0
namespace ns_atexit_std_Error_objects_int_Generic_object_TriFileIO {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Generic_object;

void atexit_std_Error_objects_int_Generic_object_TriFileIO()
{
    std_Error_objects_int_Generic_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Generic_object_TriFileIO

// @f4 0x142c0bef0
namespace ns_atexit_std_Error_objects_int_Iostream_object_TriFileIO {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_Iostream_object;

void atexit_std_Error_objects_int_Iostream_object_TriFileIO()
{
    std_Error_objects_int_Iostream_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_Iostream_object_TriFileIO

// @f4 0x142c0bf00
namespace ns_atexit_std_Error_objects_int_System_object_TriFileIO {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char std_error_category_vftable;
extern void* std_Error_objects_int_System_object;

void atexit_std_Error_objects_int_System_object_TriFileIO()
{
    std_Error_objects_int_System_object = &std_error_category_vftable;
}
}   // namespace ns_atexit_std_Error_objects_int_System_object_TriFileIO
