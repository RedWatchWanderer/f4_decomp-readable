// Functions of game/ai/ActorValueStorage in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <xmmintrin.h>

// @f4 0x140e257e0
namespace ns_Modifiers_ctor_void {
void** Modifiers_ctor_void(void** apThis)
{
	apThis[0] = 0;
	*reinterpret_cast<int*>(apThis + 1) = 0;
	return apThis;
}
}   // namespace ns_Modifiers_ctor_void

// @f4 0x140e25800
namespace ns_Modifiers_ctor_Modifiers {
uint32_t *Modifiers_ctor_Modifiers(uint32_t *destination, const uint32_t *source) {
  destination[0] = source[0];
  destination[1] = source[1];
  destination[2] = source[2];
  return destination;
}
}   // namespace ns_Modifiers_ctor_Modifiers

// @f4 0x140e25820
namespace ns_Modifiers_operator_assign {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

extern "C" TargetStruct* Modifiers_operator_assign(TargetStruct* dest, TargetStruct* src)
{
    dest->unk00 = src->unk00;
    dest->unk04 = src->unk04;
    dest->unk08 = src->unk08;

    return dest;
}
}   // namespace ns_Modifiers_operator_assign

// @f4 0x140e25880
namespace ns_Modifiers_GetSum {
// src: reasoned - sums the first three scalar float components in order.
float SumThreeFloatComponents(const float* values)
{
    __m128 sum = _mm_load_ss(values);
    sum = _mm_add_ss(sum, _mm_load_ss(values + 1));
    sum = _mm_add_ss(sum, _mm_load_ss(values + 2));
    return _mm_cvtss_f32(sum);
}
}   // namespace ns_Modifiers_GetSum

// @f4 0x140e258d0
namespace ns_Modifiers_SaveGame {
// addr: 0x140e258d0
// src: public symbol name, PC_PDB_2019 0x140e258d0 Modifiers::SaveGame

class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    template <class T>
    void Put(T aValue, unsigned int auiSize)
    {
        unsigned int uiNewPosition = iBufferPosition + auiSize;
        if (uiNewPosition > iBufferSize)
            BGSSaveGameBuffer_ExpandBuffer(uiNewPosition);
        *reinterpret_cast<T*>(pBuffer + iBufferPosition) = aValue;
        iBufferPosition = uiNewPosition;
    }

    void SaveData(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        switch (auiSize)
        {
        case 1:
            Put(*static_cast<const unsigned char*>(apData), auiSize);
            break;
        case 2:
            Put(*static_cast<const unsigned short*>(apData), auiSize);
            break;
        case 4:
            Put(*static_cast<const unsigned int*>(apData), auiSize);
            break;
        default:
            BGSSaveGameBuffer_SaveVariableSizedValue_part(apData, auiSize, auiType, auiMeta);
            break;
        }
    }

    void SaveData(const float* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta)
    {
        if (auiSize == 4)
            Put(*apData, auiSize);
        else
            BGSSaveGameBuffer_SaveVariableSizedValue_part(apData, auiSize, auiType, auiMeta);
    }

    void BGSSaveGameBuffer_SaveVariableSizedValue_part(const void* apData, unsigned int auiSize, unsigned int auiType, unsigned int auiMeta);   // SaveDataEndian

protected:
    void BGSSaveGameBuffer_ExpandBuffer(unsigned int auiNewSize);   // ExpandBuffer

    char* pBuffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

class Modifiers_140e258d0
{
public:
    void Modifiers_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    float fModifiers[3];
};

// Writes the modifier count followed by each modifier value.
void Modifiers_140e258d0::Modifiers_SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    unsigned int icount = 3;
    apSaveGameBuffer->SaveData(&icount, sizeof(icount), 1, 0);
    for (unsigned int i = 0; i < 3; ++i)
        apSaveGameBuffer->SaveData(&fModifiers[i], sizeof(float), 1, 0);
}
}   // namespace ns_Modifiers_SaveGame

// @f4 0x140e25980
namespace ns_Modifiers_LoadGame {
// A save game being read.  src: PC_PDB_2019 BGSLoadGameBuffer
class BGSLoadGameBuffer {
public:
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiEndianSize);
};

// A save game being read, form by form.  src: PC_PDB_2019 BGSLoadFormBuffer
class BGSLoadFormBuffer : public BGSLoadGameBuffer {
};

// The three actor value modifiers.  src: PC_PDB_2019 Modifiers
class Modifiers {
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    float fModifiers[3];
};

// Reads the saved modifiers; any the save does not hold are cleared.  src: PC_PDB_2019 0x140e25980
void Modifiers::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    uint32_t icount = 0;
    apLoadGameBuffer->LoadDataEndian(&icount, sizeof(icount), sizeof(icount));
    for (uint32_t i = 0; i < 3; ++i) {
        if (i < icount) {
            apLoadGameBuffer->LoadDataEndian(&fModifiers[i], sizeof(fModifiers[i]), sizeof(fModifiers[i]));
        } else {
            fModifiers[i] = 0.0f;
        }
    }
}
}   // namespace ns_Modifiers_LoadGame

// @f4 0x140e25a10
namespace ns_Modifiers_Revert {
struct Self {
    void* f00;
    int f08;
};

// src: reasoned — clears a pointer and an int field
void Modifiers_Revert(Self* self)
{
    self->f00 = 0;
    self->f08 = 0;
}
}   // namespace ns_Modifiers_Revert

// @f4 0x140e25a20
namespace ns_ActorValueStorage_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* array);

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray {
public:
    BSTArray()
    {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&arrayBase);
    }

private:
    Allocator allocator;
    BSTArrayBase arrayBase;
};

class BSReadWriteLock {
public:
    BSReadWriteLock();

private:
    uint32_t writerThread;
    volatile uint32_t lockState;
};

struct Modifiers {
    float permanent;
    float temporary;
    float damage;
};

template <class Value>
struct ActorValueEntry {
    uint32_t formID;
    Value value;
};

class ActorValueStorage {
public:
    ActorValueStorage();

private:
    BSTArray<ActorValueEntry<float> > baseValues;
    BSTArray<ActorValueEntry<Modifiers> > modifiers;
    BSReadWriteLock lock;
};

// src: PC_PDB_2019 0x140e25a20
ActorValueStorage::ActorValueStorage() : lock(BSReadWriteLock()) {}
}   // namespace ns_ActorValueStorage_ctor

// @f4 0x140e25a70
namespace ns_ActorValueStorage_dtor {
extern void ActorValueStorage_ClearData(void);
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);

void ActorValueStorage_dtor(int64_t *argument1)
{
  ActorValueStorage_ClearData();
  if (argument1[3] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 3));
    *(uint32_t *)(argument1 + 5) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 5));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 3));
  if (*argument1 != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    *(uint32_t *)(argument1 + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 2));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_ActorValueStorage_dtor

// @f4 0x140e25af0
namespace ns_ActorValueStorage_IsEmpty {
struct TargetStruct
{
    uint8_t unk00[0x10];
    uint32_t unk10;
    uint8_t unk14[0x14];
    uint32_t unk28;
};

extern "C" bool ActorValueStorage_IsEmpty(TargetStruct* self)
{
    if (self->unk10 == 0)
    {
        if (self->unk28 == 0)
        {
            return true;
        }
    }
    return false;
}
}   // namespace ns_ActorValueStorage_IsEmpty

// @f4 0x140e25b10
namespace ns_ActorValueStorage_GetBaseActorValue {
struct BSReadWriteLock {
    void LockForRead();
    void UnlockRead();
    uint32_t owner;
    volatile long count;
};
struct BSAutoReadLock {
    BSAutoReadLock(BSReadWriteLock& l) : p(&l) { p->LockForRead(); }
    ~BSAutoReadLock() { if (p) p->UnlockRead(); }
    BSReadWriteLock* p;
};
struct AVTuple { uint32_t key; float value; };
struct AVIter { AVTuple* p; AVIter(AVTuple* q) : p(q) {} bool operator!=(const AVIter& o) const { return p != o.p; } AVIter& operator++() { ++p; return *this; } AVTuple& operator*() const { return *p; } };
struct AVArr : BSTArrayHeapAllocator, BSTArrayBase {
    AVIter begin() const { return AVIter(!size ? 0 : (AVTuple*)data); }
    AVIter end() const { return AVIter(!size ? 0 : (AVTuple*)data + size); }
};
struct ModArr : BSTArrayHeapAllocator, BSTArrayBase {};
class ActorValueInfo {
public:
    char pad[0x14];
    uint32_t formID;
    char pad2[0x184 - 0x18];
    float fDefaultValue;
};
class ActorValueStorage {
public:
    AVArr BaseValuesA;
    ModArr ModifiersA;
    mutable BSReadWriteLock AVLock;
    float GetBaseActorValue(const ActorValueInfo& arInfo) const;
};
// src: PC_PDB_2019 0x140e25b10
float ActorValueStorage::GetBaseActorValue(const ActorValueInfo& arInfo) const
{
    BSAutoReadLock lock(AVLock);
    float result = arInfo.fDefaultValue;
    for (auto& t : BaseValuesA) {
        if (t.key == arInfo.formID) { result = t.value; break; }
    }
    return result;
}
}   // namespace ns_ActorValueStorage_GetBaseActorValue

// @f4 0x140e25ba0
namespace ns_ActorValueStorage_GetBaseValueAt {
// addr: 0x140e25ba0
// src: public symbol PC_PDB_2019 0x140e25ba0
// ActorValueStorage::GetBaseValueAt(arInfo, arResult)

class BSReadWriteLock_140e25ba0;

// BSReadWriteLock::LockForRead, UnlockRead
extern void BSReadWriteLock_LockForRead(BSReadWriteLock_140e25ba0* self);
extern void BSReadWriteLock_UnlockRead(BSReadWriteLock_140e25ba0* self);

class BSReadWriteLock_140e25ba0
{
public:
    void LockForRead() { BSReadWriteLock_LockForRead(this); }
    void UnlockRead() { BSReadWriteLock_UnlockRead(this); }
};

struct BSAutoReadLock
{
    BSReadWriteLock_140e25ba0* pLock;
    BSAutoReadLock(BSReadWriteLock_140e25ba0& l) : pLock(&l) { pLock->LockForRead(); }
    ~BSAutoReadLock() { if (pLock) pLock->UnlockRead(); }
};

struct ActorValueInfo
{
    char pad[0x14];
    unsigned int formID;
};

struct BaseValue
{
    unsigned int key;
    float value;
};

struct BaseValueIter
{
    BaseValue* p;

    BaseValueIter() : p(0) {}
    bool operator!=(BaseValueIter o) const { return p != o.p; }
    BaseValueIter& operator++() { ++p; return *this; }
    BaseValue* operator->() const { return p; }
};

struct BaseValueArray
{
    BaseValue* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;

    BaseValueIter begin()
    {
        BaseValueIter r;
        if (size) r.p = data;
        return r;
    }
    BaseValueIter end()
    {
        BaseValueIter r;
        if (size) r.p = data + size;
        return r;
    }
};

struct ActorValueStorage_140e25ba0
{
    BaseValueArray baseValues;
    char pad[0x30 - 0x18];
    BSReadWriteLock_140e25ba0 AVLock;

    bool ActorValueStorage_GetBaseValueAt(const ActorValueInfo& arInfo, float& arResult);
};

bool ActorValueStorage_140e25ba0::ActorValueStorage_GetBaseValueAt(const ActorValueInfo& arInfo, float& arResult)
{
    BSAutoReadLock guard(AVLock);
    bool found = false;
    BaseValueIter it = baseValues.begin();
    BaseValueIter end = baseValues.end();
    for (; it != end; ++it)
    {
        if (it->key == arInfo.formID)
        {
            arResult = it->value;
            found = true;
            break;
        }
    }
    return found;
}
}   // namespace ns_ActorValueStorage_GetBaseValueAt

// @f4 0x140e25ec0
namespace ns_ActorValueStorage_GetModifiers {
struct BSReadWriteLock {
    uint8_t data[8];
};

void BSReadWriteLock_LockForRead(BSReadWriteLock* lock) throw();
void BSReadWriteLock_UnlockRead(BSReadWriteLock* lock) throw();

struct ReadLockGuard {
    BSReadWriteLock* lock;
    ReadLockGuard(BSReadWriteLock* target) : lock(target) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct Modifiers {
    float fModifiers[3];
};

struct ModifierEntry {
    uint32_t avCode;
    Modifiers modifiers;
};

struct ModifierArray {
    ModifierEntry* entries;
    uint32_t capacity;
    uint32_t pad24;
    uint32_t count;
    uint8_t pad2C[4];

    inline ModifierEntry* Begin() const { return !count ? 0 : entries; }
    inline ModifierEntry* End() const { return !count ? 0 : entries + count; }
};

struct ActorValueInfo {
    uint8_t pad00[0x14];
    uint32_t avCode;
};

class ActorValueStorage {
public:
    uint8_t pad00[0x18];
    ModifierArray ModifiersA;
    BSReadWriteLock AVLock;

    Modifiers const* GetModifiers(ActorValueInfo const& arInfo) const;
};

// src: PC_PDB_2019 0x140e25ec0
Modifiers const* ActorValueStorage::GetModifiers(ActorValueInfo const& arInfo) const
{
    ReadLockGuard guard(const_cast<BSReadWriteLock*>(&AVLock));
    ModifierEntry* it = ModifiersA.Begin();
    ModifierEntry* end = ModifiersA.End();
    for (; it != end; ++it) {
        if (it->avCode == arInfo.avCode)
            return &it->modifiers;
    }
    return 0;
}
}   // namespace ns_ActorValueStorage_GetModifiers
