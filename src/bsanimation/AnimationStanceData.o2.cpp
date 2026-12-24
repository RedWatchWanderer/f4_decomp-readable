// Functions of bsanimation/AnimationStanceData in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSSpinLock.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <xmmintrin.h>

// @f4 0x1416b2040
namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_LoadBinary {
// The MemoryManager singleton state used by array allocations.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// BSTPoint2<char, BSTPointDefaultOps<char>>::ZERO // src: PDB 1.10.155
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;

void MemoryManager_UpdateInitState(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155

template <class T, class Ops>
struct BSTPoint2 {   // src: PDB 1.10.155
    T x;
    T y;
};

// src: F4SE (vtable order), PDB 1.10.155 (DoRead, m_uiAbsoluteCurrentPos)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetOffset();
    virtual int64_t Unk_04(void* argument);
    virtual uint64_t DoRead(void* buffer, unsigned int bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    // Reads through the stream's virtual reader and advances the absolute position.
    void Read(void* buffer, unsigned int bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }
};

struct AnimationBoneTransform {   // src: PDB 1.10.155 (name and size; fields reasoned)
    float translate[3];
    float rotation[4];

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<int, BSTPointDefaultOps> GridStart;
    BSTPoint2<int, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PDB 1.10.155
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T discarded;   // the single element is read only to advance the stream
            arStream->Read(&discarded, sizeof(T));
            GridExtents.x = BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
            GridExtents.y = BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<AnimationBoneTransform>;
}   // namespace ns_AnimationStanceFireLocationData_AnimationBoneTransform_LoadBinary

// @f4 0x1416b21f0
namespace ns_AnimationStanceFireLocationData_NiPoint3_LoadBinary {
// The MemoryManager singleton state used by array allocations.
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
// BSTPoint2<char, BSTPointDefaultOps<char> >::ZERO // src: PDB 1.10.155
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
extern unsigned char BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;

void MemoryManager_UpdateInitState(void* bInitialized, void* uiinitFence);   // MemoryManager::UpdateInitState // src: PDB 1.10.155
void* MemoryManager_Allocate(void* memoryManager, uint64_t byteCount, unsigned int alignment,
                    bool zeroFill);                          // MemoryManager::Allocate // src: PDB 1.10.155

struct BSTPointDefaultOps {};   // src: PDB 1.10.155

template <class T, class Ops>
struct BSTPoint2 {   // src: PDB 1.10.155
    T x;
    T y;
};

// src: F4SE (vtable order), PDB 1.10.155 (DoRead, m_uiAbsoluteCurrentPos)
class NiBinaryStream {
public:
    virtual ~NiBinaryStream();
    virtual bool IsValid();
    virtual void Seek(int64_t offset);
    virtual uint64_t GetOffset();
    virtual int64_t Unk_04(void* argument);
    virtual uint64_t DoRead(void* buffer, unsigned int bytes);

    uint64_t m_uiAbsoluteCurrentPos;

    // Reads through the stream's virtual reader and advances the absolute position.
    void Read(void* buffer, unsigned int bytes) { m_uiAbsoluteCurrentPos += DoRead(buffer, bytes); }
};

struct NiPoint3 {   // src: PDB 1.10.155
    float x;
    float y;
    float z;

    // Array allocations go through the game's memory manager.
    static void* operator new[](size_t byteCount) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, byteCount, 0, false);
    }
};

template <class T>
class AnimationStanceFireLocationData : public T {   // src: PDB 1.10.155
public:
    BSTPoint2<char, BSTPointDefaultOps> GridExtents;
    BSTPoint2<float, BSTPointDefaultOps> GridStart;
    BSTPoint2<float, BSTPointDefaultOps> GridSize;
    T* pFireLocationGridArray;

    // LoadBinary // src: PC_PDB_2019 0x1416b21f0
    void LoadBinary(NiBinaryStream* arStream);
};

template <class T>
void AnimationStanceFireLocationData<T>::LoadBinary(NiBinaryStream* arStream)
{
    arStream->Read(this, sizeof(T));
    arStream->Read(&GridExtents.x, 1);
    arStream->Read(&GridExtents.y, 1);
    arStream->Read(&GridStart.x, 4);
    arStream->Read(&GridStart.y, 4);
    arStream->Read(&GridSize.x, 4);
    arStream->Read(&GridSize.y, 4);

    unsigned int count = GridExtents.x * GridExtents.y;
    if (count > 1) {
        pFireLocationGridArray = new T[count];
        for (unsigned int i = 0; i < count; ++i)
            arStream->Read(pFireLocationGridArray + i, sizeof(T));
    } else {
        if (count != 0) {
            T discarded;   // the single element is read only to advance the stream
            arStream->Read(&discarded, sizeof(T));
            GridExtents.x = BSTPoint2_char_BSTPointDefaultOps_char_ZERO;
            GridExtents.y = BSTPoint2_char_BSTPointDefaultOps_char_ZERO_y;
        }
        pFireLocationGridArray = nullptr;
    }
}

template class AnimationStanceFireLocationData<NiPoint3>;
}   // namespace ns_AnimationStanceFireLocationData_NiPoint3_LoadBinary

// @f4 0x1416b23a0
namespace ns_AnimationStanceNodeLocationData_AnimationBoneTransform_LoadBinary {
struct CountingRecordStream {
  void **vtable;
  uint64_t transferred;
};

// src: reasoned transfer of three consecutive 28-byte records.
void TransferThreeRecords(void *records, CountingRecordStream *stream) {
  uint8_t *record = static_cast<uint8_t *>(records);
  uint64_t remaining = 3;
  do {
    typedef uint64_t (*Transfer)(CountingRecordStream *, void *, uint64_t);
    uint64_t transferred =
        reinterpret_cast<Transfer>(stream->vtable[5])(stream, record, 0x1C);
    record += 0x1C;
    stream->transferred += transferred;
  } while (--remaining);
}
}   // namespace ns_AnimationStanceNodeLocationData_AnimationBoneTransform_LoadBinary

// @f4 0x1416b23f0
namespace ns_AnimationStanceNodeLocationData_NiPoint3_LoadBinary {
// The stream's vtable, addressed by the read slot.  src: reasoned name
struct StreamVtable {
    void* pad00[5];
    size_t (*read)(void* self, void* dest, size_t size);   // +0x28
};

// The stream being read.  src: reasoned name
struct Stream {
    StreamVtable* vtable;   // +0x00
    char* position;         // +0x08
};

// Reads three twelve-byte records into the destination.
void AnimationStanceNodeLocationData_NiPoint3_LoadBinary(char* dest, Stream* stream)
{
    int64_t count = 3;
    do {
        size_t size = stream->vtable->read(stream, dest, 12);
        dest += 12;
        stream->position += size;
    } while (--count != 0);
}
}   // namespace ns_AnimationStanceNodeLocationData_NiPoint3_LoadBinary

// @f4 0x1416b24f0
namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_IAnimationStanceData {
struct Arg;

// An object with a member at +0x08.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[8];
    Member member;

    bool BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_IAnimationStanceData(Arg* first, Arg* second);
};

void BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAnimationStanceData(Member* member, Arg* first, Arg** second);

// Hands both arguments to the member; always succeeds.
bool Holder::BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_IAnimationStanceData(Arg* first, Arg* second)
{
    BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAnimationStanceData(&member, first, &second);
    return true;
}
}   // namespace ns_BSTFactoryManager_RegisterFactory_BSFixedString_IBSTCreator_IAnimationStanceData

// @f4 0x1416b2510
namespace ns_BSTScatterTableBase_Rehash_AnimationStanceData {
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);
extern void BSTScatterTableKernel_SetAt_AnimationStanceData_2(void* table, void* entries, uint32_t hash, void* entry);

void BSTScatterTableBase_Rehash_AnimationStanceData(void* self)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    uint32_t oldCap = *reinterpret_cast<uint32_t*>(base + 0x4);
    uint8_t* oldEntries = *reinterpret_cast<uint8_t**>(base + 0xd8);
    uint32_t newCap = (oldCap != 0) ? (oldCap * 2) : 0x8;
    uint8_t* newEntries = base + 0x18;
    *reinterpret_cast<uint32_t*>(base + 0x4) = newCap;
    *reinterpret_cast<uint32_t*>(base + 0x8) = newCap;
    *reinterpret_cast<uint8_t**>(base + 0xd8) = newEntries;
    *reinterpret_cast<uint32_t*>(base + 0xc) = newCap;
    if (newEntries != nullptr && newCap != 0) {
        uint8_t* p = newEntries + 0x10;
        uint32_t n = newCap;
        do {
            *reinterpret_cast<void**>(p) = nullptr;
            p += 0x18;
            --n;
        } while (n != 0);
    }
    if (oldEntries != nullptr && oldCap != 0) {
        uint32_t n = oldCap;
        do {
            --n;
            if (*reinterpret_cast<void**>(oldEntries + 0x10) != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *reinterpret_cast<uint64_t*>(oldEntries), 0);
                BSTScatterTableKernel_SetAt_AnimationStanceData_2(self, *reinterpret_cast<void**>(base + 0xd8), hash, oldEntries);
            }
            oldEntries += 0x18;
        } while (n != 0);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_AnimationStanceData

// @f4 0x1416b25d0
namespace ns_BSTScatterTableKernel_SetAt_AnimationStanceData_2 {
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

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_AnimationStanceData(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_AnimationStanceData_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_AnimationStanceData(table, entries);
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
}   // namespace ns_BSTScatterTableKernel_SetAt_AnimationStanceData_2

// @f4 0x1416b2720
namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAnimationStanceData {
struct Result {
    unsigned char flag;
};

struct Hash {
    unsigned int value;
};

struct Container {
    char padding[0xd8];
    void* field_d8;
};

extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(Hash* out, void* value, int flag);
extern bool BSTScatterTableKernel_SetAt_AnimationStanceData(Container* self, void* table, unsigned int hash, void** key, void* extra, Result* result);
extern void BSTScatterTableBase_Rehash_AnimationStanceData(Container* self);

// Looks a key up, refreshing the container until the lookup succeeds.
bool BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAnimationStanceData(Container* self, void** key, void* extra)
{
    Hash hashed;
    Result result;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hashed, *key, 0);
    unsigned int hash = hashed.value;
    bool found = BSTScatterTableKernel_SetAt_AnimationStanceData(self, self->field_d8, hash, key, extra, &result);
    while (!found) {
        BSTScatterTableBase_Rehash_AnimationStanceData(self);
        found = BSTScatterTableKernel_SetAt_AnimationStanceData(self, self->field_d8, hash, key, extra, &result);
    }
    return found;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSFixedString_IBSTCreator_IAnimationStanceData

// @f4 0x1416b27b0
namespace ns_BSTArray_SetSize_AnimationStanceData {
// BSTArrayHeapAllocator::Allocate (0x141b10ff0) and ::Reallocate (0x141b11070) are not declared on the allocator in
// the shared BSTArray.h yet, so they are called through their address placeholders.
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A point in space.  src: PC_PDB_2019 (class name)
class NiPoint3
{
public:
    float x;
    float y;
    float z;
};

// The positions of the stance nodes.  src: PC_PDB_2019 (class layout)
template <class T>
class AnimationStanceNodeLocationData
{
public:
    // The engine declares this empty destructor (0x1416afed0); the array code is built around it.
    ~AnimationStanceNodeLocationData() {}

    T NodeLocationArray[3];
};

// src: PC_PDB_2019 (class name)
template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            new (&items[i]) T;
        }
    }

    void DestructItems(uint32_t index, uint32_t count)
    {
        T* items = static_cast<T*>(this->data) + index;
        for (uint32_t i = 0; i < count; ++i) {
            items[i].~T();
        }
    }
};

template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool result = true;
    if (aiNewSize == 0) {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        // Already the requested size; the game sets the flag here as well.
        result = true;
    } else if (aiNewSize > this->capacity) {
        if (this->capacity == 0) {
            result = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
        } else {
            result = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
        }
        if (result) {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        DestructItems(aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItems(size, aiNewSize - size);
    }
    if (result) {
        size = aiNewSize;
    }
    return result;
}

// src: PC_PDB_2019 0x1416b27b0
template bool BSTArray<BSTTuple<uint32_t, AnimationStanceNodeLocationData<NiPoint3> >, BSTArrayHeapAllocator>::SetSize(uint32_t);
}   // namespace ns_BSTArray_SetSize_AnimationStanceData
