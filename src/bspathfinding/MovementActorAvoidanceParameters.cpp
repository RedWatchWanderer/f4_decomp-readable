// Functions of bspathfinding/MovementActorAvoidanceParameters in the original source (src: PDB 1.10.155).
#define BSINTRUSIVEREFCOUNTEDINC_SPECIAL_MEMBERS
#define BSINTRUSIVEREFCOUNTED_SPECIAL_MEMBERS
#define BSTARRAYCTORS_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAYITERATORS_SPECIAL_MEMBERS
#define BSTARRAYTEMPLATES_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTSMALLARRAY_SPECIAL_MEMBERS
#define BSTSMARTPOINTER_SPECIAL_MEMBERS
#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include <float.h>
#include "types/MovementActorAvoidanceParameters.h"
#include "BSTSmallArrayHeapAllocator.h"
#include "BSTArray.inl"
#include "BSTArrayFind.h"

template <class L, class R> struct ArrayEqualFunctor;

// @f4 0x142562510  bspathfinding/MovementActorAvoidanceParameters.cpp:27
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Sets the first field to 0x80000000, constructs the array at +0x10 and sets the 32-bit value at +0x18 to 12.
MovementActorAvoidanceParameters* MovementActorAvoidanceParameters_ctor(MovementActorAvoidanceParameters* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<char*>(object) + 0x10);
    object->uiFlags = 0xC;
    return object;
}

// @f4 0x142562540  bspathfinding/MovementActorAvoidanceParameters.cpp:34
namespace ns_MovementActorAvoidanceParameters_dtor {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct MovementActorAvoidanceParameters {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void MovementActorAvoidanceParameters_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(MovementActorAvoidanceParameters* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void MovementActorAvoidanceParameters::MovementActorAvoidanceParameters_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace ns_MovementActorAvoidanceParameters_dtor

// @f4 0x142562580  bspathfinding/MovementActorAvoidanceParameters.cpp:41
namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor {
struct MovementAvoidancePriority
{
    uint32_t iPriority;
    uint32_t iTieBreaker;

    bool operator>(const MovementAvoidancePriority& aOther) const
    {
        return iPriority > aOther.iPriority ||
               (iPriority == aOther.iPriority && iTieBreaker > aOther.iTieBreaker);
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
    virtual void GetNClosestActorsWithinRangeOfPoint() = 0;
    virtual void VFunc10() = 0;
    virtual void GetActorPriority(uint32_t aiActorID, MovementAvoidancePriority& arOut) = 0;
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
    MovementAvoidancePriority otherPriority;
    MovementAvoidancePriority thisPriority;
    thisPriority.iPriority = 0xffffffffu;
    thisPriority.iTieBreaker = 0;
    BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS->GetActorPriority(aiThisActorID, thisPriority);

    otherPriority.iPriority = 0xffffffffu;
    otherPriority.iTieBreaker = 0;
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
}   // namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor

// @f4 0x1425626d0  bspathfinding/MovementActorAvoidanceParameters.cpp:58
namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor_MovementAvoidancePriority {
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

    unsigned int GetSize() const { return iSize; }

    __forceinline unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < iSize && uiIndex == (unsigned int)-1; ++i)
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
    unsigned int iSize;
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
    bool bret = BSTSingletonExplicit_IMovementAvoidanceManager_QinstancePtr_pInstanceS->CanActorDetectActorForAvoidance(aiThisActorID, aiOtherActorID);
    if (bret)
    {
        switch (GetActorAvoidanceType())
        {
        case kAvoidByPriority:
            bret = arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoid:
            bret = false;
            break;
        case kAlwaysAvoidListed:
            bret = Actors.Find(aiOtherActorID) != (unsigned int)-1 || arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoidListed:
            bret = Actors.Find(aiOtherActorID) == (unsigned int)-1 && arOtherActorPriority > arThisActorPriority;
            break;
        }
    }
    return bret;
}
}   // namespace ns_MovementActorAvoidanceParameters_ShouldAvoidActor_MovementAvoidancePriority

// @f4 0x1425627e0  bspathfinding/MovementActorAvoidanceParameters.cpp:91
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

extern "C" void MovementActorAvoidanceParameters_SetActorAvoidanceType(void* self, uint32_t aeType)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (aeType <= 1) {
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
    *reinterpret_cast<uint32_t*>(p + 0x18) |= aeType;
}

// @f4 0x142562830  bspathfinding/MovementActorAvoidanceParameters.cpp:109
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

    BSTSmallArray<unsigned int, 1> Actors;
};

// src: PC_PDB_2019 0x142562830
void MovementActorAvoidanceParameters::AddActor(unsigned int aiActorID) {
    if (Actors.Find(aiActorID) == 0xFFFFFFFFu) {
        Actors.Add(aiActorID);
    }
}
}   // namespace ns_MovementActorAvoidanceParameters_AddActor

// @f4 0x1425628e0  bspathfinding/MovementActorAvoidanceParameters.cpp:120
namespace ns_MovementActorAvoidanceParameters_RemoveActor {
struct MovementActorAvoidanceParameters
{
    uint32_t capacityAndStorage;
    union
    {
        uint32_t inlineEntries[2];
        uint32_t* Actors_ExtendedBuffer_Core_Buffer;
    };
    BSTArrayBase base;
    void RemoveActor(uint32_t value);
};

void BSTArrayBase_MoveItems(BSTArrayBase* array, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

__forceinline uint32_t* Entries(MovementActorAvoidanceParameters* array)
{
    return array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->Actors_ExtendedBuffer_Core_Buffer;
}

void MovementActorAvoidanceParameters::RemoveActor(uint32_t aiActorID)
{
    uint32_t count = base.size;
    uint32_t found = ~0u;
    for (uint32_t index = 0; index < count && found == ~0u; ++index)
    {
        if (Entries(this)[index] == aiActorID)
            found = index;
    }

    if (found != ~0u)
    {
        uint32_t moveCount = 1;
        uint32_t tail = base.size - found - 1;
        if (tail < moveCount)
            moveCount = tail;
        uint32_t source = base.size - moveCount;
        BSTArrayBase_MoveItems(&base, Entries(this), found, source, moveCount, sizeof(uint32_t));
        --base.size;
    }
}
}   // namespace ns_MovementActorAvoidanceParameters_RemoveActor

// @f4 0x142562980  bspathfinding/MovementActorAvoidanceParameters.cpp:132
namespace ns_MovementActorAvoidanceParameters_Write {
struct BSPathingStreamWrite {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool DoWrite(uint32_t value);
};

void BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4(BSPathingStreamWrite* stream, void* object);

// Writes the object's common part with BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4, then its 32-bit value at +0x18 (the stream's fifth virtual function).
void MovementActorAvoidanceParameters_Write(MovementActorAvoidanceParameters* object, BSPathingStreamWrite& arStream)
{
    BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4(&arStream, object);
    arStream.DoWrite(object->uiFlags);
}
}   // namespace ns_MovementActorAvoidanceParameters_Write

// @f4 0x1425629c0  bspathfinding/MovementActorAvoidanceParameters.cpp:141
namespace ns_MovementActorAvoidanceParameters_Read {
struct BSPathingStreamRead {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual bool DoRead(void* value);
};

void BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(BSPathingStreamRead* stream, void* object);

// Reads the object's common part with BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4, then its member at +0x18 (the stream's fifth virtual function).
void MovementActorAvoidanceParameters_Read(char* object, BSPathingStreamRead& arStream)
{
    BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(&arStream, object);
    arStream.DoRead(object + 0x18);
}
}   // namespace ns_MovementActorAvoidanceParameters_Read

// @f4 0x142562a00  bspathfinding/MovementActorAvoidanceParameters.cpp:149
extern "C" {
    void BSTArray_CopyTo_uint_4(void* self);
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

void MovementActorAvoidanceParameters_CopyTo(TargetObject* self, SourceObject* arOther) {
    BSTArray_CopyTo_uint_4(self);
    uint32_t val = self->unk_field_24;
    arOther->unk_field_24 = val;
}

// @f4 0x142562be0  bscore/bstarrayalg.h:197
template unsigned int Find<unsigned int, ArrayEqualFunctor<unsigned int, unsigned int>, BSTSmallArrayHeapAllocator<4>, unsigned int>(const BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>&, const unsigned int&, unsigned int, const ArrayEqualFunctor<unsigned int, unsigned int>&);

// @f4 0x142562c40  bscore/bstarrayalg.h:220
template unsigned int Find<unsigned int, BSTSmallArrayHeapAllocator<4>, unsigned int>(const BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>&, const unsigned int&);

// @f4 0x142562ca0  bspathfinding/bspathingstream.h:152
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

class BSPathingStreamRead
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void DoRead(uint32_t* count);
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void DoReadNumericID(uint32_t* value);

    bool BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(SmallIdArray* array);
};

// Reads the element count, resizes the array, then reads each element.
bool BSPathingStreamRead::BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4(SmallIdArray* arRetArray)
{
    uint32_t isize;
    DoRead(&isize);
    arRetArray->BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4_SetSize(isize);
    for (uint32_t i = 0; i < isize; ++i)
    {
        uint32_t* items = (arRetArray->capacity & 0x80000000) ? arRetArray->local : arRetArray->heap;
        DoReadNumericID(&items[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStreamRead_ReadNumericIDArray_BSTSmallArrayHeapAllocator_4

// @f4 0x142562d20  bspathfinding/bspathingstream.h:236
namespace ns_BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4 {
struct BSPathingStreamWrite
{
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual bool DoWrite(uint32_t count) = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void DoWriteNumericID(uint32_t value) = 0;
};

struct BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4
{
    uint32_t flags;
    uint32_t unk04;
    union
    {
        uint32_t* values;
        uint32_t inlineValues[2];
    };
    uint32_t iSize;
};

bool BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4(BSPathingStreamWrite* writer, BSTArray_unsigned_int_BSTSmallArrayHeapAllocator_4* arArray)
{
    uint32_t isize = arArray->iSize;
    writer->DoWrite(isize);
    for (uint32_t i = 0; i < isize; ++i)
    {
        uint32_t* data = (arArray->flags & 0x80000000u) ? arArray->inlineValues : arArray->values;
        writer->DoWriteNumericID(data[i]);
    }
    return true;
}
}   // namespace ns_BSPathingStreamWrite_WriteNumericIDArray_BSTSmallArrayHeapAllocator_4

// @f4 0x142562db0  bscore/BSTArray.inl:43
void BSTArrayBase_ctor(void*);
template BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::BSTArray();

// @f4 0x142562de0  bscore/BSTSmallArray.inl:129
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_unsigned_int_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}

// @f4 0x142562e10  bscore/BSTArray.inl:155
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

// @f4 0x142562ef0  bscore/BSTArray.inl:584
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::Add(const unsigned int&);

// @f4 0x142562f70  bscore/BSTArray.inl:731
template unsigned int BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::AddUninitialized();

// @f4 0x142562fb0  bscore/BSTArray.inl:1188
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::Clear(bool);

// @f4 0x142563010  bscore/BSTArray.inl:1478
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x142563060  bscore/BSTArray.inl:1146
template void BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::RemoveFast(unsigned int, unsigned int);

// @f4 0x1425630c0  bscore/BSTArray.inl:451
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::SetAllocSize(unsigned int);

// @f4 0x142563100  bscore/BSTArray.inl:380
template bool BSTArray<unsigned int, BSTSmallArrayHeapAllocator<4>>::SetSize(unsigned int);
