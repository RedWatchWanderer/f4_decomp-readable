// Functions of game/savegame/BGSSaveLoadHistory in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <stdarg.h>
#include <stdio.h>
#include <new>
#include <stdint.h>
#include <utility>
#include "MemoryManager.h"
#include "BaseFormComponent.h"
#include "BSFixedString.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "BSSpinLock.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSSaveLoadFile.h"
#include "enums/BSContainer.h"
#include "layout/BSTArray_char.h"
#include "BSTArray.inl"

// @f4 0x140ce9b70  game/savegame/BGSSaveLoadHistory.cpp:20
void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(char*);
void BSTArrayBase_SetAllocSize(char*, void*, uint32_t, uint32_t, uint32_t);
extern char BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern uint8_t bUseSaveGameHistory_uValue_str;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BGSSaveLoadHistory_ctor(char* self)
{
    struct Local30 {
        char* f0;
        char* f8;
    };
    Local30 out1;
    BSTArrayHeapAllocator_ctor();
    BSTArrayBase_ctor((self + 0x10));
    uint8_t value3 = bUseSaveGameHistory_uValue_str;
    if (value3 != 0) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((self + 0x8));
        out1.f0 = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        out1.f8 = self;
        BSTArrayBase_SetAllocSize((self + 0x10), &out1, value4, 0x40, 0x8);
    }
    return self;
}

// @f4 0x140ce9be0  game/savegame/BGSSaveLoadHistory.cpp:26
namespace ns_BGSSaveLoadHistory_dtor {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An array whose elements need their own teardown.
struct BGSSaveLoadHistory : BSTArrayHeapAllocator, BSTArrayBase {
    void ClearArrayOfArrays_char_BSTArrayHeapAllocator(bool freeMemory);
    void BGSSaveLoadHistory_dtor();
};

// Destroys every element, frees the block and tears down both array bases.
void BGSSaveLoadHistory::BGSSaveLoadHistory_dtor()
{
    ClearArrayOfArrays_char_BSTArrayHeapAllocator(true);
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BGSSaveLoadHistory_dtor

// @f4 0x140ce9c30  game/savegame/BGSSaveLoadHistory.cpp:31
void ClearArrayOfArrays_char_BSTArrayHeapAllocator();

void BGSSaveLoadHistory_Clear(void)
{
    ClearArrayOfArrays_char_BSTArrayHeapAllocator();
    return;
}

// @f4 0x140ce9c40  game/savegame/BGSSaveLoadHistory.cpp:38
void BGSSaveLoadHistory_AddNoteVarArgs(void* target, const char* format, va_list args);

// src: reasoned name (the variadic front end of BGSSaveLoadHistory_AddNoteVarArgs: it packs its arguments into a va_list and forwards them).
void BGSSaveLoadHistory_AddNote(void* target, const char* apNote, ...)
{
    va_list args;
    va_start(args, apNote);
    BGSSaveLoadHistory_AddNoteVarArgs(target, apNote, args);
    va_end(args);
}

// @f4 0x140ce9c70  game/savegame/BGSSaveLoadHistory.cpp:49
namespace ns_BGSSaveLoadHistory_AddNoteVarArgs {
// Formats a note and appends a heap copy of it to the save/load history.

// The engine heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// Whether notes are recorded.
extern bool bUseSaveGameHistory_uValue_str;

// src: PC_PDB_2019 (class name)
class BGSSaveLoadHistory {
public:
    void AddNoteVarArgs(const char* format, char* args);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase notes;
};

// src: PC_PDB_2019 0x140ce9c70
void BGSSaveLoadHistory::AddNoteVarArgs(const char* apNote, char* aVarList)
{
    if (!bUseSaveGameHistory_uValue_str) {
        return;
    }
    char ptempString[1024];
    int isize = vsprintf(ptempString, apNote, aVarList);
    if (isize > 0) {
        char* note = static_cast<char*>(MemoryManager::GetSingleton().Allocate(isize + 1, 0, false));
        strcpy_s(note, isize + 1, ptempString);
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
        uint32_t index = notes.AddUninitialized(functor, allocator.capacity, sizeof(char*));
        if (index != 0xFFFFFFFF) {
            new (static_cast<char**>(allocator.data) + index) char*(note);
        }
    }
}
}   // namespace ns_BGSSaveLoadHistory_AddNoteVarArgs

// @f4 0x140ce9e10  game/savegame/BGSSaveLoadHistory.cpp:86
namespace ns_BGSSaveLoadHistory_Load {
class BGSSaveLoadHistory;
class BGSSaveLoadHistory {
public:
    void Load(BGSSaveLoadFile * apFile);
};

extern uint8_t BSTArrayBase_IAllocatorFunctor_vftable;
extern uint8_t BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
uint8_t BGSLoadGameBuffer_ctor(uint8_t *);
void BGSLoadGameBuffer_dtor(uint8_t *);

uint32_t BSTArrayBase_AddUninitialized(uint8_t *, uint8_t *, uint32_t, uint32_t);
bool BSTArrayBase_SetAllocSize(uint8_t *, uint8_t *, uint32_t, uint32_t, uint32_t);

inline uint32_t acc_8_1(uint8_t *r) { return *(uint32_t *)(r + 8); }

// src: PC_PDB_2019 0x140ce9e10
void BGSSaveLoadHistory::Load(BGSSaveLoadFile * apFile)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apFile;
    uint64_t *v1;
    uint32_t addUninitialized;
    char *pstring;
    uint32_t i;
    uint32_t icount;
    struct { uint8_t **f0; uint8_t *f1; } m_s58;
    uint8_t loadBuffer[48];

    BGSLoadGameBuffer_ctor(loadBuffer);
    ((BGSLoadGameBuffer *)(loadBuffer))->Load((BGSSaveLoadFile *)(a1));
    icount = 0;
    ((BGSLoadGameBuffer *)(loadBuffer))->LoadDataEndian((void *)((uint8_t *)(&icount)), 4, 4);
    if (*(int *)(self + 0x10) + icount > *(uint32_t *)(self + 8)) {
        m_s58.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
        m_s58.f1 = self;
        BSTArrayBase_SetAllocSize((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0,*(uint32_t *)(self + 8), *(int *)(self + 0x10) + icount,8);
    }
    for (i = 0; i < icount; i = i + 1) {
        pstring = ((BGSLoadGameBuffer *)(loadBuffer))->LoadStringA((char *)0x0);
        m_s58.f0 = (uint8_t **)(&BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable);
        m_s58.f1 = self;
        addUninitialized = BSTArrayBase_AddUninitialized((uint8_t *)(self + 0x10),(uint8_t *)&m_s58.f0, acc_8_1((uint8_t *)(self)),8);
        m_s58.f0 = (uint8_t **)(&BSTArrayBase_IAllocatorFunctor_vftable);
        if ((addUninitialized != 0xffffffff) && (v1 = (uint64_t *)(*(int64_t *)self + (uint64_t)addUninitialized * 8), v1 != (uint64_t *)0x0)) {
            *v1 = (uint64_t)(pstring);
        }
    }
    BGSLoadGameBuffer_dtor(loadBuffer);
    return;
}
}   // namespace ns_BGSSaveLoadHistory_Load

// @f4 0x140ce9f50  game/savegame/BGSSaveLoadHistory.cpp:107
namespace ns_BGSSaveLoadHistory_Rewind {
// src: PC_PDB_2019 0x140ce9f50 (BGSSaveLoadHistory::Rewind, Game/SaveGame/BGSSaveLoadHistory.cpp)
// Frees the notes from index aiCount on and drops them from the array.

extern char MemoryManager_Instance_cbuffer[];          // the memory manager's storage (cbuffer)
extern unsigned int MemoryManager_Instance_uiinitFence;    // its initialisation fence (uiinitFence)

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *(MemoryManager*)MemoryManager_Instance_cbuffer;
    }

    void Deallocate(void* apMemory, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apFence);
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }

    void RemoveFast(uint32_t index, uint32_t count = 1)
    {
        uint32_t tail = size - index - count;
        uint32_t moveCount = tail < count ? tail : count;
        MoveItems(data, index, size - moveCount, moveCount, sizeof(T));
        size -= count;
    }
};

// src: PC_PDB_2019 (BGSSaveLoadHistory)
class BGSSaveLoadHistory
{
public:
    void Rewind(unsigned int aiCount);

    BSTArray<char*> Notes;   // 00
};

void BGSSaveLoadHistory::Rewind(unsigned int aiCount)
{
    if (aiCount < Notes.size) {
        uint32_t uiSize = Notes.size;
        for (uint32_t i = aiCount; i < uiSize; ++i) {
            char* pNote = Notes[i];
            MemoryManager::GetSingleton().Deallocate(pNote, false);
        }
        Notes.RemoveFast(aiCount, uiSize - aiCount);
    }
}
}   // namespace ns_BGSSaveLoadHistory_Rewind

// @f4 0x140cea030  game/savegame/BGSSaveLoadHistory.cpp:122
namespace ns_BGSSaveLoadHistory_AddHistory {
struct BGSSaveLoadHistory { layout::BSTArray_char Notes; };   // the members used here

void BGSSaveLoadHistory_AddNote(uint64_t, uint64_t);

void BGSSaveLoadHistory_AddHistory(uint64_t self,BGSSaveLoadHistory* apHistory)

{

  int64_t index;

  uint64_t value2;

  if (apHistory->Notes.iSize != 0) {

    value2 = (uint64_t)apHistory->Notes.iSize;

    index = 0;

    do {

      BGSSaveLoadHistory_AddNote((uint64_t)(self),(uint64_t)(*(uint64_t *)(reinterpret_cast<int64_t>(apHistory->Notes.pBuffer) + index)));

      index = index + 8;

      value2 = value2 - 1;

    } while (value2 != 0);

  }

  return;

}
}   // namespace ns_BGSSaveLoadHistory_AddHistory

// @f4 0x140cea0a0  game/savegame/BGSSaveLoadHistory.cpp:133
// The note array: a heap-allocated block plus its element count.
struct NoteArray {
    BSTArrayHeapAllocator allocator;
    uint32_t iSize;
};

// Swap the backing store of two note arrays.  // src: PDB 1.10.155
void BGSSaveLoadHistory_Swap(NoteArray* self, NoteArray* arRhs)
{
    std::swap(arRhs->iSize, self->iSize);
    std::swap(arRhs->allocator.capacity, self->allocator.capacity);
    std::swap(arRhs->allocator.data, self->allocator.data);
}

// @f4 0x140cea0d0  bscore/bstarrayalg.h:162
namespace ns_AllocateSufficient_char_BSTArrayHeapAllocator {
// A BSTArray of pointers: the heap block, its capacity and the element count.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

bool BSTArrayBase_SetAllocSize(uint32_t* count, BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>* allocator,
                  uint32_t capacity, uint32_t requested, uint32_t elementSize);

// Grows the array so that additionalCount more pointers fit, if they do not already.
void AllocateSufficient_char_BSTArrayHeapAllocator(PointerArray* arArray, uint32_t auiNumToAdd)
{
    uint32_t requested = arArray->size + auiNumToAdd;
    if (requested > arArray->capacity)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(arArray);
        BSTArrayBase_SetAllocSize(&arArray->size, &allocator, arArray->capacity, requested, sizeof(void*));
    }
}
}   // namespace ns_AllocateSufficient_char_BSTArrayHeapAllocator

// @f4 0x140cea110  bscore/bstarrayalg.h:148
namespace ns_ClearArrayOfArrays_char_BSTArrayHeapAllocator {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline void ReleaseStorage(void* memory)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, false);
}

struct OwnedBuffer;

struct BSTArray_char_ptr
{
    OwnedBuffer** pBuffer;
    size_t storageCapacity;
    uint32_t iSize;

    OwnedBuffer** Begin() const
    {
        return iSize == 0 ? 0 : pBuffer;
    }

    OwnedBuffer** End() const
    {
        return iSize == 0 ? 0 : pBuffer + iSize;
    }

    void ClearArrayOfArrays_char_BSTArrayHeapAllocator(bool releaseArray);
};

void BSTArrayHeapAllocator_Deallocate(BSTArray_char_ptr* array);

void BSTArray_char_ptr::ClearArrayOfArrays_char_BSTArrayHeapAllocator(bool abFreeMemory)
{
    OwnedBuffer** cursor = Begin();
    OwnedBuffer** end = End();
    for (; cursor != end; ++cursor)
        ReleaseStorage(*cursor);

    if (pBuffer)
    {
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(this);
        iSize = 0;
    }
}
}   // namespace ns_ClearArrayOfArrays_char_BSTArrayHeapAllocator

// @f4 0x140cea200  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_char {
// BSTArray_ForEach_char: gives every item of an array of heap blocks back to the heap (the array itself is left as it is) and
// returns 1. The array uses include/ BSTArray.h (begin and end after CommonLibF4's BSTArray: null for an
// empty array); MemoryManager::Deallocate is bound by name; the owning struct is a private stand-in.

extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

static inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Instance_cbuffer;
}

struct BlockArray
{
    uint32_t BSTArray_ForEach_char();

    bool empty() const { return base.size == 0; }
    void** begin() { return empty() ? 0 : static_cast<void**>(allocator.data); }
    void** end() { return empty() ? 0 : static_cast<void**>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BlockArray::BSTArray_ForEach_char()
{
    for (void* block : *this)
        GetMemoryManager().Deallocate(block, false);
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_char

// @f4 0x140cea290  bscore/BSTArray.inl:43
namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_BGSSaveLoadHistory {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_char_BSTArrayHeapAllocator_ctor_BGSSaveLoadHistory(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_ctor_BGSSaveLoadHistory

// @f4 0x140cea2d0  bscore/BSTArray.inl:155
namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory {
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void CharPtrArray::BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_char_BSTArrayHeapAllocator_dtor_BGSSaveLoadHistory

// @f4 0x140cea360  bscore/bstarrayalg.h:125
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_ArrayDeleteArrayElements_char_operator_call(void* apArg1, void* apThing)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apThing, 0);
    return BSContainer::Continue;
}

// @f4 0x140cea3b0  bscore/BSTArray.inl:584
// Array object: the heap block (data and capacity) followed by the element count.
template unsigned int BSTArray<char*, BSTArrayHeapAllocator>::Add(char* const&);

// @f4 0x140cea410  bscore/BSTArray.inl:731
template unsigned int BSTArray<char*, BSTArrayHeapAllocator>::AddUninitialized();

// @f4 0x140cea450  bscore/BSTArray.inl:1188
template void BSTArray<char*, BSTArrayHeapAllocator>::Clear(bool);

// @f4 0x140cea4c0  bscore/BSTArray.inl:1478
template void BSTArray<char*, BSTArrayHeapAllocator>::MoveItems(unsigned int, unsigned int, unsigned int);

// @f4 0x140cea500  bscore/BSTArray.inl:1146
template void BSTArray<char*, BSTArrayHeapAllocator>::RemoveFast(unsigned int, unsigned int);

// @f4 0x140cea560  bscore/BSTArray.inl:451
template bool BSTArray<char*, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
