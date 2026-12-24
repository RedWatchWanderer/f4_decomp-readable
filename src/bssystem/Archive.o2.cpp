// Functions of bssystem/Archive in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <windows.h>

// @f4 0x141b60000
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_BSHash_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Add

// @f4 0x141b60060
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_AddUninitialized {
struct BSHash;  // BSHash

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSHashPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSHash*));
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141b600a0
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_AddUninitialized {
struct NiPointerArchive;  // NiPointer<Archive>

// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
struct NiPointerArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerArchiveArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<Archive>) */);
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141b60160
namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Clear {
struct BSHash;  // BSHash

// BSTArray<BSHash*, BSTArrayHeapAllocator>
struct BSHashPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSHashPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_BSHash_BSTArrayHeapAllocator_Clear

// @f4 0x141b60190
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Clear {
// The engine's reference-counted base: a vtable, then the count (layout inferred from how this function uses it).
class NiRefObject {
public:
	virtual ~NiRefObject();
	virtual void DeleteThis();

	void DecRefCount()
	{
		uint32_t uiNewRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
		if (uiNewRefCount == 0) {
			DeleteThis();
		}
	}

	uint32_t m_uiRefCount;
};

// A smart pointer that drops its reference when it goes away (layout inferred from how this function uses it).
template <class T>
class NiPointer {
public:
	~NiPointer()
	{
		if (m_pObject) {
			m_pObject->DecRefCount();
		}
	}

	T* m_pObject;
};

// The unknown first base of Archive: polymorphic, 0x1B0 bytes in all including the vtable pointer. Only the size is
// inferred (this function shows that the reference-counted base of Archive starts 0x1B0 bytes in); the type's real
// name, purpose and fields are not known, so the name here is a placeholder.
class ArchiveFirstBase {
public:
	virtual ~ArchiveFirstBase();

	uint8_t unknownData[0x1A8];
};

class Archive : public ArchiveFirstBase, public NiRefObject {
};

// A growable array: the allocator at offset 0, the shared element count after it.
// src: PC_PDB_2019 0x141b60190
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	void Clear(bool abFreeMemory);

	// Runs the destructor of aiCount elements, starting at aiStartIndex.
	void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
	{
		T* item = static_cast<T*>(this->data) + aiStartIndex;
		for (uint32_t i = 0; i < aiCount; ++i, ++item) {
			item->~T();
		}
	}
};

// Destroys every element, frees the block when asked, and empties the array.
// src: PC_PDB_2019 0x141b60190
template <>
void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::Clear(bool abFreeMemory)
{
	if (data) {
		DestructItems(0, size);
		if (abFreeMemory) {
			Deallocate();
		}
		size = 0;
	}
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Clear

// @f4 0x141b602b0
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_DestructItems {
class BSFile {
protected:
    virtual ~BSFile();
    unsigned char fileState[0x1a8];
};

class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0)
            DeleteThis();
    }
private:
    long refCount;
};

class Archive : public BSFile, public NiRefObject {};

template<class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (ptr)
            ptr->DecRefCount();
    }
private:
    T* ptr;
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
};

template<>
// src: PC_PDB_2019 0x141b602b0
void BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    typedef NiPointer<Archive> Item;
    Item* first = static_cast<Item*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i)
        first[i].~Item();
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_DestructItems

// @f4 0x141b60460
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count);
};

void BSTArrayBase_InsertUninitialized(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, void* data, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Changes the array to the count, growing through the allocator.
void Array::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    void* oldData = data;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_InsertUninitialized(this, functor, oldData, oldCapacity, count, 8);
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_InsertUninitialized

// @f4 0x141b604d0
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_MoveItems {
struct NiPointerArchive;  // NiPointer<Archive>

// BSTArray<NiPointer<Archive>, BSTArrayHeapAllocator>
struct NiPointerArchiveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void NiPointerArchiveArray::MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    BSTArrayBase::MoveItems(data, destIndex, srcIndex, count, 8  /* sizeof(NiPointer<Archive>) */);
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_MoveItems

// @f4 0x141b60600
namespace ns_Archive_QLoadStrings {
// True when the object should be skipped: a global switch is on (ArchiveManager_bInvalidateOlderFiles, ArchiveManager_bCheckRuntimeCollisions), its flag bit 7
// (+0x1cc) is set, or one of three mode settings (ArchiveManager_iRetainDirectoryStringTable/dc0/dc4: 1 = follow the object's bit 3/4/5,
// otherwise on/off) says so. Real names unknown.

extern bool ArchiveManager_bInvalidateOlderFiles;
extern bool ArchiveManager_bCheckRuntimeCollisions;
extern int32_t ArchiveManager_iRetainDirectoryStringTable;
extern int32_t ArchiveManager_iRetainFilenameStringTable;
extern int32_t ArchiveManager_iRetainFilenameOffsetTable;

inline bool ModeApplies(int32_t mode, bool objectFlag)
{
    bool applies;
    if (mode == 1)
        applies = objectFlag;
    else
        applies = mode != 0;
    return applies;
}

struct Object
{
    bool IsSkipped() const;
    bool GetFlag(uint32_t bit) const { return (flags >> bit) & 1; }

    char unk000[0x1cc];
    uint32_t flags;   // 1cc
};

bool Object::IsSkipped() const
{
    return ArchiveManager_bInvalidateOlderFiles || ArchiveManager_bCheckRuntimeCollisions || GetFlag(7) || ModeApplies(ArchiveManager_iRetainDirectoryStringTable, GetFlag(3)) ||
           ModeApplies(ArchiveManager_iRetainFilenameStringTable, GetFlag(4)) || ModeApplies(ArchiveManager_iRetainFilenameOffsetTable, GetFlag(5));
}
}   // namespace ns_Archive_QLoadStrings

// @f4 0x141b60680
namespace ns_ArchiveManager_QMasterFilePath {
extern char ArchiveManager_sMasterFilePath;

class BGSProcedureRangeExecState
{
public:
    const void* ArchiveManager_QMasterFilePath() const;
};

const void* BGSProcedureRangeExecState::ArchiveManager_QMasterFilePath() const
{
    return &ArchiveManager_sMasterFilePath;
}
}   // namespace ns_ArchiveManager_QMasterFilePath

// @f4 0x141b60690
namespace ns_BSArchive_QRetainDirectoryNames {
struct Object
{
    uint32_t BSArchive_QRetainDirectoryNames() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 3; // 0x0C
    uint32_t flag : 1;    // bit 3
};

// Returns flag bit 3.
uint32_t Object::BSArchive_QRetainDirectoryNames() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainDirectoryNames

// @f4 0x141b606a0
namespace ns_Archive_QRetainDirectoryStringTable {
extern int32_t ArchiveManager_iRetainDirectoryStringTable;
bool Archive_QRetainDirectoryStringTable(const char* self) {
    if (ArchiveManager_iRetainDirectoryStringTable == 1)
        return (*(const uint32_t*)(self + 0x1CC) & 8) ? true : false;
    return ArchiveManager_iRetainDirectoryStringTable ? true : false;
}
}   // namespace ns_Archive_QRetainDirectoryStringTable

// @f4 0x141b606c0
namespace ns_ArchiveManager_QRetainDirectoryStringTable {
// mov eax, dword ptr [rip -> ArchiveManager_iRetainDirectoryStringTable]. // src: reasoned name

extern "C" { extern int ArchiveManager_iRetainDirectoryStringTable; }

int ArchiveManager_QRetainDirectoryStringTable(void)
{
    return ArchiveManager_iRetainDirectoryStringTable;
}
}   // namespace ns_ArchiveManager_QRetainDirectoryStringTable

// @f4 0x141b606d0
namespace ns_BSArchive_QRetainFileNameOffsets {
struct Object
{
    uint32_t BSArchive_QRetainFileNameOffsets() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 5; // 0x0C
    uint32_t flag : 1;    // bit 5
};

// Returns flag bit 5.
uint32_t Object::BSArchive_QRetainFileNameOffsets() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainFileNameOffsets

// @f4 0x141b606e0
namespace ns_BSArchive_QRetainFileNames {
struct Object
{
    uint32_t BSArchive_QRetainFileNames() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 4; // 0x0C
    uint32_t flag : 1;    // bit 4
};

// Returns flag bit 4.
uint32_t Object::BSArchive_QRetainFileNames() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainFileNames

// @f4 0x141b606f0
namespace ns_Archive_QRetainFilenameOffsetTable {
extern int32_t ArchiveManager_iRetainFilenameOffsetTable;

bool Archive_QRetainFilenameOffsetTable(const char* self) {
    if (ArchiveManager_iRetainFilenameOffsetTable == 1)
        return (*(const uint32_t*)(self + 0x1CC) & 0x20) ? true : false;
    return ArchiveManager_iRetainFilenameOffsetTable ? true : false;
}
}   // namespace ns_Archive_QRetainFilenameOffsetTable

// @f4 0x141b60710
namespace ns_ArchiveManager_QRetainFilenameOffsetTable {
// mov eax, dword ptr [rip -> ArchiveManager_iRetainFilenameOffsetTable]. // src: reasoned name

extern "C" { extern int ArchiveManager_iRetainFilenameOffsetTable; }

int ArchiveManager_QRetainFilenameOffsetTable(void)
{
    return ArchiveManager_iRetainFilenameOffsetTable;
}
}   // namespace ns_ArchiveManager_QRetainFilenameOffsetTable

// @f4 0x141b60720
namespace ns_Archive_QRetainFilenameStringTable {
extern int ArchiveManager_iRetainFilenameStringTable;
// src: PC_PDB_2019 0x141b60720
class Archive {
    char archiveHeader[0x1cc];
    unsigned flags;
public:
    bool QRetainFilenameStringTable();
};

bool Archive::QRetainFilenameStringTable()
{
    const int policy = ArchiveManager_iRetainFilenameStringTable;
    bool result;
    if (policy == 1) result = (static_cast<unsigned char>(flags >> 4) & 1) != 0; else result = policy != 0;
    return result;
}
}   // namespace ns_Archive_QRetainFilenameStringTable

// @f4 0x141b60740
namespace ns_ArchiveManager_QRetainFilenameStringTable {
// mov eax, dword ptr [rip -> ArchiveManager_iRetainFilenameStringTable]. // src: reasoned name

extern "C" { extern int ArchiveManager_iRetainFilenameStringTable; }

int ArchiveManager_QRetainFilenameStringTable(void)
{
    return ArchiveManager_iRetainFilenameStringTable;
}
}   // namespace ns_ArchiveManager_QRetainFilenameStringTable

// @f4 0x141b60750
namespace ns_BSArchive_QRetainStringsDuringStartup {
struct Object
{
    uint32_t BSArchive_QRetainStringsDuringStartup() const;

    uint8_t unk00[0xC];
    uint32_t unkBits : 7; // 0x0C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object::BSArchive_QRetainStringsDuringStartup() const
{
    return flag;
}
}   // namespace ns_BSArchive_QRetainStringsDuringStartup

// @f4 0x141b60760
namespace ns_NiPointer_Archive_Release {
// src: reasoned; an embedded reference-counted part (vtable, then the count)
class Part {
public:
    virtual void Slot00();
    virtual void Release();
    volatile long refCount;  // 08
};

struct Object {
    char unk000[0x1b0];
    Part part;  // 1b0
};

// src: reasoned; drops a reference from the object part and releases it at zero. Name unknown.
void NiPointer_Archive_Release(void* unused, Object* object)
{
    if (object) {
        Part* part = &object->part;
        if (_InterlockedDecrement(&part->refCount) == 0) {
            part->Release();
        }
    }
}
}   // namespace ns_NiPointer_Archive_Release

// @f4 0x141b60780
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove {
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};

// A scene object whose reference-counted base lives at +0x1B0.
class RefSceneObject;

// Counted pointer element (no destructor; released by hand).
struct ObjectPointer {
    RefSceneObject* object;

    void Release()
    {
        if (object) {
            NiRefObject* ref = reinterpret_cast<NiRefObject*>(reinterpret_cast<uint8_t*>(object) + 0x1B0);
            long count = _InterlockedDecrement(&ref->refCount);
            if (count == 0)
                ref->DeleteThis();
        }
    }
};

struct ObjectArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count);
};

// Releases count elements starting at index and closes the gap.
void ObjectArray::BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove(uint32_t index, uint32_t count)
{
    if (count == size) {
        ObjectPointer* items = static_cast<ObjectPointer*>(data);
        if (items) {
            uint32_t total = size;
            for (uint32_t i = 0; i < total; ++i) {
                items->Release();
                ++items;
            }
            size = 0;
        }
    } else {
        ObjectPointer* item = static_cast<ObjectPointer*>(data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            item->Release();
            ++item;
        }
        MoveItems(data, index, index + count, size - index - count, sizeof(ObjectPointer));
        size -= count;
    }
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_Remove

// @f4 0x141b60a00
namespace ns_BSHash_WildCardCompare {
struct SortKey
{
    uint8_t b0;
    uint8_t b1;
    uint8_t group;           // byte 2
    uint8_t b3;              // type in low 7 bits
    uint32_t order;          // +4

    uint8_t Priority() const
    {
        uint8_t key = ((b3 >> 5) & 4) + ((b0 >> 6) & 2) + (b1 >> 7);
        return key;
    }
    int BSHash_WildCardCompare(const SortKey* other) const;
};

int SortKey::BSHash_WildCardCompare(const SortKey* other) const
{
    if ((b3 & 0x7f) == 0x2a)
        return Priority() != other->Priority();
    if (order < other->order)
        return -1;
    if (order > other->order)
        return 1;
    if (group != other->group)
        return 1;
    return Priority() != other->Priority();
}
}   // namespace ns_BSHash_WildCardCompare

// @f4 0x141b60ac0
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_begin {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_begin(Source* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_begin

// @f4 0x141b60ae0
namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_end {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace ns_BSTArray_NiPointer_Archive_BSTArrayHeapAllocator_end
