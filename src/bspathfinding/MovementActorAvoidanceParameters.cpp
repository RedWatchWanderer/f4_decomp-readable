// Functions of bspathfinding/MovementActorAvoidanceParameters in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>

// @f4 0x142562510
namespace ns_MovementActorAvoidanceParameters_ctor {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Sets the first field to 0x80000000, constructs the array at +0x10 and sets the 32-bit value at +0x18 to 12.
char* MovementActorAvoidanceParameters_ctor(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x10);
    *reinterpret_cast<uint32_t*>(object + 0x18) = 0xC;
    return object;
}
}   // namespace ns_MovementActorAvoidanceParameters_ctor

// @f4 0x142562540
namespace ns_MovementActorAvoidanceParameters_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void MovementActorAvoidanceParameters_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::MovementActorAvoidanceParameters_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_MovementActorAvoidanceParameters_dtor

// @f4 0x142562580
namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor_u_int_u_int {
struct ActorPriority
{
    uint32_t uiPriority;
    uint32_t uiSubPriority;

    bool operator>(const ActorPriority& aOther) const
    {
        return uiPriority > aOther.uiPriority ||
               (uiPriority == aOther.uiPriority && uiSubPriority > aOther.uiSubPriority);
    }
};

struct ActorSmallArray
{
    uint32_t uiFlags;
    uint32_t uiReserved04;
    union
    {
        uint32_t* pHeap;
        uint32_t aInline[1];
    };
    uint32_t uiSize;
    uint32_t uiReserved14;

    const uint32_t* GetData() const
    {
        return (uiFlags & 0x80000000u) ? aInline : pHeap;
    }
};

class IMovementAvoidanceManager
{
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void GetActorPriority(uint32_t aiActorID, ActorPriority& arOut) = 0;
    virtual bool CanAvoidActor(uint32_t aiThisActorID, uint32_t aiOtherActorID) = 0;
};

extern IMovementAvoidanceManager* BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;

enum AvoidanceMode
{
    AVOIDANCE_MODE_PRIORITY = 0,
    AVOIDANCE_MODE_NEVER = 1,
    AVOIDANCE_MODE_INCLUDE = 2,
    AVOIDANCE_MODE_EXCLUDE = 3
};

class MovementActorAvoidanceParameters
{
public:
    bool ShouldAvoidActor(unsigned int aiThisActorID, unsigned int aiOtherActorID) const;

    ActorSmallArray Actors;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x142562580
bool MovementActorAvoidanceParameters::ShouldAvoidActor(unsigned int aiThisActorID, unsigned int aiOtherActorID) const
{
    ActorPriority otherPriority;
    ActorPriority thisPriority;
    thisPriority.uiPriority = 0xffffffffu;
    thisPriority.uiSubPriority = 0;
    BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS->GetActorPriority(aiThisActorID, thisPriority);

    otherPriority.uiPriority = 0xffffffffu;
    otherPriority.uiSubPriority = 0;
    BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS->GetActorPriority(aiOtherActorID, otherPriority);

    bool bAvoid = BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS->CanAvoidActor(aiThisActorID, aiOtherActorID);
    if (bAvoid) {
        switch (static_cast<AvoidanceMode>(uiFlags & 3)) {
        case AVOIDANCE_MODE_INCLUDE: {
            uint32_t uiFound = 0xffffffffu;
            for (uint32_t i = 0; i < Actors.uiSize && uiFound == 0xffffffffu; ++i) {
                if (Actors.GetData()[i] == aiOtherActorID)
                    uiFound = i;
            }
            if (uiFound != 0xffffffffu) {
                bAvoid = true;
                break;
            }
        }
        case AVOIDANCE_MODE_PRIORITY:
            bAvoid = (otherPriority > thisPriority);
            break;
        case AVOIDANCE_MODE_NEVER:
            bAvoid = false;
            break;
        case AVOIDANCE_MODE_EXCLUDE: {
            uint32_t uiFound = 0xffffffffu;
            for (uint32_t i = 0; i < Actors.uiSize && uiFound == 0xffffffffu; ++i) {
                if (Actors.GetData()[i] == aiOtherActorID)
                    uiFound = i;
            }
            if (uiFound != 0xffffffffu) {
                bAvoid = false;
                break;
            }
            bAvoid = (otherPriority > thisPriority);
            break;
        }
        }
    }
    return bAvoid;
}
}   // namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor_u_int_u_int

// @f4 0x1425626d0
namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor_MovementActorAvoidanceParameters {
class MovementAvoidancePriority
{
public:
    bool operator>(const MovementAvoidancePriority& arOther) const
    {
        return iPriority > arOther.iPriority || (iPriority == arOther.iPriority && iTieBreaker > arOther.iTieBreaker);
    }

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual void Update();
    virtual void GetNClosestActorsWithinRangeOfPoint();
    virtual void GetAvoidancePriority();
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiActorID, unsigned int aiOtherActorID) const;
};

// BSTSingletonExplicit<IMovementAvoidanceManager>::pInstanceS
extern IMovementAvoidanceManager* BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS;

template <class T, int N>
class BSTSmallArray
{
public:
    __forceinline const T* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? kBuffer.aLocal : kBuffer.pHeap;
    }

    unsigned int GetSize() const { return uiSize; }

    __forceinline unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
        {
            if (QBuffer()[i] == arValue)
                uiIndex = i;
        }
        return uiIndex;
    }

    unsigned int uiAllocSize;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kBuffer;
    unsigned int uiSize;
};

class MovementActorAvoidanceParameters
{
public:
    enum ACTOR_AVOIDANCE_TYPE
    {
        kAvoidByPriority = 0,
        kNeverAvoid = 1,
        kAlwaysAvoidListed = 2,
        kNeverAvoidListed = 3
    };

    ACTOR_AVOIDANCE_TYPE GetActorAvoidanceType() const { return (ACTOR_AVOIDANCE_TYPE)(uiFlags & 3); }

    bool ShouldAvoidActor(unsigned int aiThisActorID, const MovementAvoidancePriority& arThisActorPriority, unsigned int aiOtherActorID, const MovementAvoidancePriority& arOtherActorPriority) const;

    BSTSmallArray<unsigned int, 1> Actors;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1425626d0
bool MovementActorAvoidanceParameters::ShouldAvoidActor(unsigned int aiThisActorID, const MovementAvoidancePriority& arThisActorPriority, unsigned int aiOtherActorID, const MovementAvoidancePriority& arOtherActorPriority) const
{
    bool bShouldAvoid = BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS->CanActorDetectActorForAvoidance(aiThisActorID, aiOtherActorID);
    if (bShouldAvoid)
    {
        switch (GetActorAvoidanceType())
        {
        case kAvoidByPriority:
            bShouldAvoid = arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoid:
            bShouldAvoid = false;
            break;
        case kAlwaysAvoidListed:
            bShouldAvoid = Actors.Find(aiOtherActorID) != (unsigned int)-1 || arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoidListed:
            bShouldAvoid = Actors.Find(aiOtherActorID) == (unsigned int)-1 && arOtherActorPriority > arThisActorPriority;
            break;
        }
    }
    return bShouldAvoid;
}
}   // namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor_MovementActorAvoidanceParameters

// @f4 0x1425627e0
namespace ns_MovementActorAvoidanceParameters_SetActorAvoidanceType {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

extern "C" void MovementActorAvoidanceParameters_SetActorAvoidanceType(void* self, uint32_t mode)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (mode <= 1) {
        uint32_t flags = *reinterpret_cast<uint32_t*>(p);
        void* data;
        if ((flags & 0x80000000U) != 0) {
            data = p + 8;
        } else {
            data = *reinterpret_cast<void**>(p + 8);
        }
        if (data != nullptr) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
            *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
        }
    }
    *reinterpret_cast<uint32_t*>(p + 0x18) &= 0xFFFFFFFCU;
    *reinterpret_cast<uint32_t*>(p + 0x18) |= mode;
}
}   // namespace ns_MovementActorAvoidanceParameters_SetActorAvoidanceType

// @f4 0x142562830
namespace ns_MovementActorAvoidanceParameters_AddActor {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[Size];
    };

    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }

    uint32_t Find(const T& item) {
        uint32_t result = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && result == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == item) {
                result = i;
            }
        }
        return result;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N * sizeof(T)> > functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            new (&(*this)[index]) T(item);
        }
        return index;
    }
};

class MovementActorAvoidanceParameters {
public:
    void AddActor(unsigned int aiActorID);

    BSTSmallArray<unsigned int, 1> actors;
};

// src: PC_PDB_2019 0x142562830
void MovementActorAvoidanceParameters::AddActor(unsigned int aiActorID) {
    if (actors.Find(aiActorID) == 0xFFFFFFFFu) {
        actors.Add(aiActorID);
    }
}
}   // namespace ns_MovementActorAvoidanceParameters_AddActor

// @f4 0x1425628e0
namespace ns_MovementActorAvoidanceParameters_RemoveActor {
struct Uint32Array
{
    uint32_t capacityAndStorage;
    union
    {
        uint32_t inlineEntries[2];
        uint32_t* heapEntries;
    };
    BSTArrayBase base;
};

void BSTArrayBase_MoveItems(BSTArrayBase* array, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

__forceinline uint32_t* Entries(Uint32Array* array)
{
    return array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
}

void MovementActorAvoidanceParameters_RemoveActor(Uint32Array* array, uint32_t value)
{
    uint32_t count = array->base.size;
    uint32_t found = ~0u;
    for (uint32_t index = 0; index < count && found == ~0u; ++index)
    {
        if (Entries(array)[index] == value)
            found = index;
    }

    if (found != ~0u)
    {
        uint32_t moveCount = 1;
        uint32_t tail = array->base.size - found - 1;
        if (tail < moveCount)
            moveCount = tail;
        uint32_t source = array->base.size - moveCount;
        BSTArrayBase_MoveItems(&array->base, Entries(array), found, source, moveCount, sizeof(uint32_t));
        --array->base.size;
    }
}
}   // namespace ns_MovementActorAvoidanceParameters_RemoveActor

// @f4 0x142562980
namespace ns_MovementActorAvoidanceParameters_Write {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

void BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4(Stream* stream, void* object);

// Writes the object's common part with BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4, then its 32-bit value at +0x18 (the stream's fifth virtual function).
void MovementActorAvoidanceParameters_Write(char* object, Stream* stream)
{
    BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4(stream, object);
    stream->Write(*reinterpret_cast<uint32_t*>(object + 0x18));
}
}   // namespace ns_MovementActorAvoidanceParameters_Write

// @f4 0x1425629c0
namespace ns_MovementActorAvoidanceParameters_Read {
struct Stream {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(void* value);
};

void BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(Stream* stream, void* object);

// Writes the object's common part with BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4, then its member at +0x18 (the stream's fifth virtual function).
void MovementActorAvoidanceParameters_Read(char* object, Stream* stream)
{
    BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(stream, object);
    stream->Write(object + 0x18);
}
}   // namespace ns_MovementActorAvoidanceParameters_Read

// @f4 0x142562a00
namespace ns_MovementActorAvoidanceParameters_CopyTo {
extern "C" {
    void BSTArray_CopyTo_BSTArray_u_int_BSTSmallArrayHeapAllocator_4(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

void MovementActorAvoidanceParameters_CopyTo(TargetObject* self, SourceObject* source) {
    BSTArray_CopyTo_BSTArray_u_int_BSTSmallArrayHeapAllocator_4(self);
    uint32_t val = self->unk_field_24;
    source->unk_field_24 = val;
}
}   // namespace ns_MovementActorAvoidanceParameters_CopyTo

// @f4 0x142562be0
namespace ns_Find_MovementActorAvoidanceParameters {
// src: REASONED returns the first index with a matching key, or UINT32_MAX when absent.
uint32_t FindDwordKeyAt0Stride4InlineOrHeapFromIndex(const uint32_t* fields, const uint32_t* key, uint32_t start) {
    uint32_t result = UINT32_MAX;
    for (uint32_t i = start; i < fields[4] && result == UINT32_MAX; ++i) {
        const uint32_t* data = (fields[0] & 0x80000000u) ? reinterpret_cast<const uint32_t*>(fields + 2) : *reinterpret_cast<const uint32_t* const*>(fields + 2);
        if (data[static_cast<size_t>(i) * 1 + 0] == *key) {
            result = i;
        }
    }
    return result;
}
}   // namespace ns_Find_MovementActorAvoidanceParameters

// @f4 0x142562c40
namespace ns_Find_unsigned_int_BSTSmallArrayHeapAllocator_4_unsigned_int {
struct SearchArray
{
    uint32_t flags;
    uint8_t unknown004[0x4];
    union
    {
        uint32_t* heapEntries;
        uint32_t localEntries[2];
    };
    uint32_t count;
};

int Find_unsigned_int_BSTSmallArrayHeapAllocator_4_unsigned_int(SearchArray* object, const uint32_t& target)
{
    uint32_t count = object->count;
    int found = -1;
    for (uint32_t i = 0; i < count && found == -1; ++i)
    {
        uint32_t* entries;
        if (object->flags & 0x80000000u)
            entries = object->localEntries;
        else
            entries = object->heapEntries;
        if (entries[i] == target)
            found = (int)i;
    }
    return found;
}
}   // namespace ns_Find_unsigned_int_BSTSmallArrayHeapAllocator_4_unsigned_int

// @f4 0x142562ca0
namespace ns_BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4 {
struct SmallIdArray
{
    uint32_t capacity;
    uint32_t size;
    union
    {
        uint32_t* heap;
        uint32_t local[1];
    };

    void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetSize(uint32_t count);
};

class LoadStream
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void ReadCount(uint32_t* count);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void ReadValue(uint32_t* value);

    bool BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(SmallIdArray* array);
};

// Reads the element count, resizes the array, then reads each element.
bool LoadStream::BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(SmallIdArray* array)
{
    uint32_t count;
    ReadCount(&count);
    array->BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetSize(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t* items = (array->capacity & 0x80000000) ? array->local : array->heap;
        ReadValue(&items[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4

// @f4 0x142562d20
namespace ns_BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4 {
struct Writer
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20(uint32_t count) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58(uint32_t value) = 0;
};

struct ValueArray
{
    uint32_t flags;
    uint32_t unk04;
    union
    {
        uint32_t* values;
        uint32_t inlineValues[2];
    };
    uint32_t count;
};

bool BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4(Writer* writer, ValueArray* array)
{
    uint32_t count = array->count;
    writer->unk20(count);
    for (uint32_t i = 0; i < count; ++i)
    {
        uint32_t* data = (array->flags & 0x80000000u) ? array->inlineValues : array->values;
        writer->unk58(data[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4

// @f4 0x142562db0
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_ctor

// @f4 0x142562de0
namespace ns_BSTSmallArray_unsigned_int_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_unsigned_int_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_unsigned_int_1_ctor

// @f4 0x142562e10
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_dtor

// @f4 0x142562e50
namespace ns_BSTSmallArray_unsigned_int_1_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_unsigned_int_1_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_unsigned_int_1_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_BSTSmallArray_unsigned_int_1_dtor

// @f4 0x142562ef0
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Add {
// The block of a BSTSmallArray: N bytes stored inline while the top bit of capacity is set.  src: RTTI
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    void* GetData() { return (capacity & 0x80000000) ? static_cast<void*>(local) : heap; }

    uint32_t capacity;  // 00
    uint32_t pad04;
    union {
        void* heap;     // 08
        char local[N];
    };
};

// A BSTSmallArray of 4-byte items.
struct SmallArray {
    BSTSmallArrayHeapAllocator<4> allocator;  // 00
    BSTArrayBase base;                        // 10

    uint32_t BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& item);
};

// BSTSmallArray<T>::push_back: append a copy of `item`; returns its index, or -1 when the array could not grow.
uint32_t SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Add(const uint32_t& item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(&allocator);
    uint32_t index = base.AddUninitialized(functor, allocator.capacity & 0x7fffffff, sizeof(uint32_t));
    if (index != 0xffffffff)
    {
        new (static_cast<uint32_t*>(allocator.GetData()) + index) uint32_t(item);
    }
    return index;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Add

// @f4 0x142562f70
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_AddUninitialized {
extern const void* const BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize4(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {BSTArrayAllocatorFunctor_BSTSmallArrayHeapAllocator_4_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_AddUninitialized

// @f4 0x142562fb0
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Clear {
// BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
};

struct SmallArray {
    void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Clear(bool a_freeMemory);

    SmallArrayAllocator allocator;  // 00
    BSTArrayBase              base;       // 10
};

void SmallArray::BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_Clear

// @f4 0x142563010
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_MoveItems {
extern "C" void BSTArrayBase_MoveItems(BSTArrayBase* self, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

struct Array_1405f4ce0 {
    uint32_t flags;
    uint32_t pad04;
    void* data;
    BSTArrayBase base;
};

extern "C" void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_MoveItems(Array_1405f4ce0* self, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    void* items;
    if ((self->flags & 0x80000000U) != 0) {
        items = &self->data;
    } else {
        items = self->data;
    }
    BSTArrayBase_MoveItems(&self->base, items, destIndex, srcIndex, count, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_MoveItems

// @f4 0x142563060
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_RemoveFast {
// src: REASONED chooses inline or heap data, fills the removed range, and updates the element count.
void EraseInlineRangeByMovingTailOfItemSize4_142563060(uint8_t* fields, uint32_t first, uint32_t count) {
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    uint32_t oldCount = entries->size;
    uint32_t remaining = oldCount - first - count;
    uint32_t moved = remaining < count ? remaining : count;
    uint32_t from = oldCount - moved;
    void* items = (*reinterpret_cast<const uint32_t*>(fields) & 0x80000000u)
        ? fields + 8 : *reinterpret_cast<void**>(fields + 8);
    entries->MoveItems(items, first, from, moved, 0x4);
    entries->size -= count;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_RemoveFast

// @f4 0x1425630c0
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetAllocSize {
// The inline-buffer block of a BSTArray: bit 31 of the first field marks the inline buffer.  src: RTTI (the functor's
// class key)
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacityAndFlag;
    uint32_t unused4;
    union {
        void* heap;
        char local[N];
    };
    uint32_t GetCapacity() const
    {
        return capacityAndFlag & 0x7FFFFFFF;
    }
    void* GetData()
    {
        if (capacityAndFlag & 0x80000000) {
            return local;
        }
        return heap;
    }
};

struct Array_1425630c0 : public BSTSmallArrayHeapAllocator<4>, public BSTArrayBase {
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes an array of 4-byte items with a 4-byte inline buffer to `count` items (BSTArrayBase_SetAllocSize).
void BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetAllocSize(Array_1425630c0* array, uint32_t count)
{
    uint32_t capacity = array->GetCapacity();
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> > functor(array);
    BSTArrayBase_SetAllocSize(array, functor, capacity, count, 4);
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetAllocSize

// @f4 0x142563100
namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetSize {
// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<uint, BSTSmallArrayHeapAllocator<4>>
struct UintArraySmall4 : BSTSmallArrayHeapAllocator<4>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool UintArraySmall4::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 4  /* sizeof(uint) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 4  /* sizeof(uint) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace ns_BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetSize
