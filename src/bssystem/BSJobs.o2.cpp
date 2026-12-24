// Functions of bssystem/BSJobs in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x141b51170
namespace ns_lambda_037b9db9_ctor {
void BSFixedString_ctor_BSFixedString(void* apThis);

void* lambda_037b9db9_ctor(void* apThis)
{
	BSFixedString_ctor_BSFixedString(apThis);
	return apThis;
}
}   // namespace ns_lambda_037b9db9_ctor

// @f4 0x141b51190
namespace ns_lambda_037b9db9_operator_call {
// src: PC_PDB_2019 0x141b51190
// <lambda_037b9db994ee83a1696f9f648c01023b>::operator()
// Original source file: BSSystem/BSJobs.cpp
//
// Reports whether a job's name differs from the name captured by this
// predicate. A null job compares against the empty string the lambda keeps
// in a lazily constructed function-local static.

class BSFixedString
{
public:
    BSFixedString(char const*) throw();
    ~BSFixedString() throw();

    char const* data;           // +0x00
};

extern "C" {
    extern int BSFixedString_QEmptyString_local_static_guard;               // guard for the function-local static
    extern BSFixedString BSFixedString_QEmptyString_empty;     // BSFixedString empty
    extern char string_2[];            // ""
    void atexit_BSFixedString_QEmptyString_empty();                   // atexit destructor for the static
}

struct Job
{
    char pad[0x60];
    BSFixedString name;         // +0x60
};

struct Lambda_037b9db994ee83a1696f9f648c01023b
{
    BSFixedString name;         // +0x00, captured by value

    int operator()(Job** apJobList);
};

// src: PC_PDB_2019 0x141b51190
int Lambda_037b9db994ee83a1696f9f648c01023b::operator()(Job** apJobList)
{
    Job* p = *apJobList;
    BSFixedString* n;
    if (p)
    {
        n = &p->name;
    }
    else
    {
        int guard = BSFixedString_QEmptyString_local_static_guard;
        if (!(guard & 1))
        {
            BSFixedString_QEmptyString_local_static_guard = guard | 1;
            BSFixedString* e = &BSFixedString_QEmptyString_empty;
            e->BSFixedString::BSFixedString(string_2);
            atexit(atexit_BSFixedString_QEmptyString_empty);
        }
        n = &BSFixedString_QEmptyString_empty;
    }
    return n->data != name.data;
}
}   // namespace ns_lambda_037b9db9_operator_call

// @f4 0x141b51230
namespace ns_BSJobs_JobThread_RunJob {
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern bool bPrioritize;

namespace BSJobs {
struct ThreadJobListState;
class JobListLocal {
public:
    char jobArraysAndName[0x68];
    void *ThreadSignOffEvent;
    __int64 lDoneGuards[4], CurrentJob, lNumThreadsSignedUp, lVersion;
    __int64 *lpWaitForGuard;
    void *pEventFlag;
    unsigned NumSyncs, LastSignalJob, CurrentDoneGuard, UsedThreads, Flags;
    unsigned char OverallPriority;

    bool canRun() const { return lpWaitForGuard ? *lpWaitForGuard <= 0 : true; }

private:
    friend class JobThread;
    int RunJobsInternal(unsigned, ThreadJobListState &, bool);
};
struct ThreadJobListState {
    JobListLocal *pJobList;
    int Version;
    unsigned SignalIndex, LastJobIndex, NextJobIndex;
    bool bSingleThreaded;
    unsigned char Priority;
};
struct SubmitJobDesc {
    JobListLocal *pJobList;
    unsigned JobIndexStart, SignalIndexStart;
    int Version;
};
class JobThread {
    class SubmitRingBuffer {
    public:
        struct Desc : SubmitJobDesc {
            long ToConsume, ToConsumeCommit;
            char cacheLineTail[32];
        };
        Desc BufferA[256];
        volatile unsigned __int64 Cursor;
        char cursorLineTail[56];
        volatile unsigned __int64 Committed;
        void AdvanceCursor();
    };
    char threadState[0x50];
    ThreadJobListState StateA[64];
    unsigned LinkA[64][2];
    void *pSemaphore;
    SubmitRingBuffer *pRingBuffer;
    unsigned __int64 NextRingFetch;
    unsigned NextAvailStateIndex, ActiveStateList, ThreadNum;
    volatile bool bShutDown;
    static const unsigned LinkNull = ~0u;
    unsigned ActivateNextAvail();
public:
    void OnResubmit(const ThreadJobListState &);
private:
    void RunJob();

    bool isActive(const SubmitJobDesc &desc) const {
        unsigned found = LinkNull;
        if (ActiveStateList != LinkNull) {
            unsigned i = ActiveStateList;
            do {
                JobListLocal *list = StateA[i].pJobList;
                if (list == desc.pJobList && static_cast<int>(list->lVersion) == desc.Version)
                    found = i;
                else
                    i = LinkA[i][0];
            } while (found == LinkNull && i != ActiveStateList);
        }
        return found != LinkNull;
    }

    void deactivate(unsigned selected) {
        unsigned next = LinkA[selected][0];
        if (next == selected)
            ActiveStateList = LinkNull;
        else {
            unsigned prev = LinkA[selected][1];
            if (ActiveStateList == selected)
                ActiveStateList = next;
            LinkA[next][1] = prev;
            LinkA[prev][0] = next;
        }
        LinkA[selected][0] = NextAvailStateIndex;
        LinkA[selected][1] = LinkNull;
        NextAvailStateIndex = selected;
    }
};

// src: PC_PDB_2019 0x141b51230
void JobThread::RunJob() {
    NextRingFetch = pRingBuffer->Cursor;
    bool done = false;
    while (!done) {
        done = bShutDown;
        if (done)
            break;
        if (NextAvailStateIndex != LinkNull) {
            SubmitRingBuffer *source = pRingBuffer;
            SubmitRingBuffer::Desc *item = 0;
            source->AdvanceCursor();
            while (NextRingFetch != source->Committed && !item) {
                const unsigned __int64 position = NextRingFetch;
                if (source->BufferA[position & 255].ToConsume > 0)
                    item = &source->BufferA[position & 255];
                else
                    NextRingFetch = position + 1;
            }
            if (item && !isActive(*item) && item->ToConsume > 0 &&
                _InterlockedDecrement(&item->ToConsume) >= 0) {
                int version = item->Version;
                unsigned signal = item->SignalIndexStart, start = item->JobIndexStart;
                ThreadJobListState &work = StateA[ActivateNextAvail()];
                work.pJobList = item->pJobList;
                work.Version = version;
                work.SignalIndex = signal;
                work.NextJobIndex = start;
                work.LastJobIndex = start;
                work.Priority = work.pJobList->OverallPriority;
                SubmitRingBuffer *owner = pRingBuffer;
                _InterlockedDecrement(&item->ToConsumeCommit);
                owner->AdvanceCursor();
            }
        }
        if (ActiveStateList == LinkNull)
            break;
        bool changed;
        do {
            unsigned selected = LinkNull, i = ActiveStateList;
            unsigned char priority = 255;
            changed = false;
            do {
                const ThreadJobListState &slot = StateA[i];
                if (slot.Priority < priority && slot.pJobList->canRun()) {
                    priority = slot.Priority;
                    selected = i;
                }
                i = LinkA[i][0];
            } while (i != ActiveStateList);
            if (selected != LinkNull) {
                bool singleJob = bPrioritize;
                if (!priority)
                    singleJob = false;
                ThreadJobListState &work = StateA[selected];
                int result = work.pJobList->RunJobsInternal(ThreadNum, work, singleJob);
                if (result & 16) {
                    OnResubmit(work);
                    changed = true;
                }
                if (result & 0x26) {
                    JobListLocal *list = work.pJobList;
                    if (list) {
                        if (!(result & 4) && !_InterlockedDecrement64(&list->lNumThreadsSignedUp))
                            SetEvent(list->ThreadSignOffEvent);
                        work.pJobList = 0;
                    }
                    deactivate(selected);
                    changed = true;
                }
            }
            changed &= ActiveStateList != LinkNull;
        } while (changed);
    }
}
} // namespace BSJobs
}   // namespace ns_BSJobs_JobThread_RunJob

// @f4 0x141b51540
namespace ns_lambda_5220284c_operator_call {
namespace BSThread {
    enum StackSize {
        kDefault = 0
    };
}

namespace BSJobs {
    class JobThread {
    public:
        void Start(BSThread::StackSize aeStackSize, int32_t aiPriority, int32_t aiAffinity, uint32_t auiIndex);
    };
}

struct JobThreadConfig {
    BSThread::StackSize eStackSize;
    int32_t iPriority;
    int32_t iAffinity;
};

extern JobThreadConfig BSJobs_DefaultThreadPropertiesA[];

struct JobThreadStartLambda {
    const uint32_t* pConfigCount;
    const JobThreadConfig* const* ppConfigs;

    bool lambda_5220284c_operator_call(BSJobs::JobThread& arThread, uint32_t auiIndex) const;
};

bool JobThreadStartLambda::lambda_5220284c_operator_call(BSJobs::JobThread& arThread, uint32_t auiIndex) const {
    const JobThreadConfig* pConfig = (auiIndex < *pConfigCount) ? &(*ppConfigs)[auiIndex] : &BSJobs_DefaultThreadPropertiesA[auiIndex];
    arThread.Start(pConfig->eStackSize, pConfig->iPriority, pConfig->iAffinity, auiIndex);
    return true;
}
}   // namespace ns_lambda_5220284c_operator_call

// @f4 0x141b515f0
namespace ns_lambda_20c53c2e_operator_call {
void BSJobs_JobListLocal_Wait(void* ptr);

int32_t lambda_20c53c2e_operator_call(void* unused, const void** value)
{
    if (*value != nullptr)
        BSJobs_JobListLocal_Wait(const_cast<void*>(*value));
    return 1;
}
}   // namespace ns_lambda_20c53c2e_operator_call

// @f4 0x141b51620
namespace ns_lambda_20c53c2e_helper_func_cdecl {
void BSJobs_JobListLocal_Wait(void* state);

struct Handle {
    void* state;  // 00
};

// src: reasoned; BSJobs_JobListLocal_Wait on the held state when there is one; returns 1. Name unknown.
int lambda_20c53c2e_helper_func_cdecl(const Handle* handle)
{
    void* state = handle->state;
    if (state) {
        BSJobs_JobListLocal_Wait(state);
    }
    return 1;
}
}   // namespace ns_lambda_20c53c2e_helper_func_cdecl

// @f4 0x141b51660
namespace ns_BSTArray_BSTAtomicValue_unsigned_int_BSTArrayHeapAllocator_Add_int {
// src: reasoned -- the engine array's append: the allocator's capacity is handed to
// BSTArrayBase::AddUninitialized and the new index is left in eax.
class IntArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t BSTArray_BSTAtomicValue_unsigned_int_BSTArrayHeapAllocator_Add_int(int value);
};

uint32_t IntArray::BSTArray_BSTAtomicValue_unsigned_int_BSTArrayHeapAllocator_Add_int(int value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    uint32_t index = AddUninitialized(functor, capacity, sizeof(int));
    if (index != UINT32_MAX) {
        int* slot = static_cast<int*>(data) + index;
        if (slot)
            *slot = value;
    }
    return index;
}
}   // namespace ns_BSTArray_BSTAtomicValue_unsigned_int_BSTArrayHeapAllocator_Add_int

// @f4 0x141b516c0
namespace ns_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_Add_unsigned_int {
struct Object;
struct Elem1_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Elem1_0
{
	unsigned __int64 u0;
};

unsigned int BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_Add_unsigned_int(Object* apThis, unsigned int auiArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 8);
	if ((unsigned int)r0 != 0xffffffff)
	{
	Elem1_0* v1 = (Elem1_0*)&((Elem1_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	if (v1)
	{
	v1->u0 = (unsigned __int64)((unsigned int)auiArg1);
	}
	}
	return r0;
}
}   // namespace ns_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_Add_unsigned_int

// @f4 0x141b51950
namespace ns_BSTArray_CopyTo_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown_Item;

// A BSTArray of pointers on the heap allocator.
class Unknown_Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown_Item* T;

    Unknown_Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown_Iterator<const T>(first);
    }
    Unknown_Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown_Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator(const Unknown_Array* source, Unknown_Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace ns_BSTArray_CopyTo_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator

// @f4 0x141b51ae0
namespace ns_BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_037b9db9 {
// A pooled, shared string; two strings are the same when they share their data.
// src: shared symbol map (class name and constructor), modding community
class BSFixedString {
public:
    BSFixedString(const char* text) throw();

    bool operator==(const BSFixedString& other) const { return data == other.data; }

    void* data;
};

int atexit_atonexit(void (*function)()) throw();
void atexit_BSFixedString_QEmptyString_empty();

// The once-only flag and the storage of the empty string below.  In the game they belong to a function-local
// static; here they are named by address so that they bind to the game's own.
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern BSFixedString BSFixedString_QEmptyString_empty;

// The empty string, built the first time it is asked for and ended at exit by atexit_BSFixedString_QEmptyString_empty.
inline const BSFixedString& EmptyString()
{
    if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
        BSFixedString_QEmptyString_local_static_guard |= 1;
        new (&BSFixedString_QEmptyString_empty) BSFixedString("");
        atexit_atonexit(atexit_BSFixedString_QEmptyString_empty);
    }
    return BSFixedString_QEmptyString_empty;
}

// What an entry is about; its name is at 0x60.
struct NamedThing {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    BSFixedString name;
};

// An entry of the list.
struct Entry {
    const BSFixedString& GetName() const { return thing ? thing->name : EmptyString(); }

    NamedThing* thing;
};

// Stops the walk at the first entry with a given name.
struct NameIsNot {
    uint32_t operator()(Entry* entry) const
    {
        if (entry->GetName() == name) {
            return 0;
        }
        return 1;
    }

    BSFixedString name;
};

// The entries, laid out as the engine's dynamic array.
struct EntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Entry** begin() { return empty() ? 0 : static_cast<Entry**>(data); }
    Entry** end() { return empty() ? 0 : static_cast<Entry**>(data) + size; }

    uint32_t BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_037b9db9(NameIsNot& functor);
};

// Shows the functor every entry until it answers something other than 1 (go on): answers 0 when an entry has the
// name, 1 when none has.
uint32_t EntryArray::BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_037b9db9(NameIsNot& functor)
{
    uint32_t result = 1;
    Entry** entry = begin();
    Entry** last = end();
    for (; entry != last; ++entry) {
        result = functor(*entry);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_037b9db9

// @f4 0x141b51bc0
namespace ns_BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_20c53c2e {
class NestedObject;

extern "C" void BSJobs_JobListLocal_Wait(NestedObject* object);

struct Entry
{
    NestedObject* nested;
};

struct ObjectArray
{
    Entry** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_20c53c2e(ObjectArray* array)
{
    Entry** current = array->count == 0 ? 0 : array->items;
    Entry** end = array->count == 0 ? 0 : array->items + array->count;
    for (; current != end; ++current)
    {
        Entry* entry = *current;
        NestedObject* nested = entry->nested;
        if (nested)
            BSJobs_JobListLocal_Wait(nested);
    }
    return 1;
}
}   // namespace ns_BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_20c53c2e

// @f4 0x141b51c20
namespace ns_BSJobs_JobListLocal_ForEachJobList_lambda_037b9db9 {
extern unsigned char BSJobs_JobListLocal_JobListA[];
void BSFixedString_dtor(void*);
void BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_037b9db9(void*, void*);

void BSJobs_JobListLocal_ForEachJobList_lambda_037b9db9(void* apArg1)
{
    BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ForEach_lambda_037b9db9(BSJobs_JobListLocal_JobListA, apArg1);
    BSFixedString_dtor(apArg1);
}
}   // namespace ns_BSJobs_JobListLocal_ForEachJobList_lambda_037b9db9

// @f4 0x141b51c50
namespace ns_BSJobs_JobListLocal_ForEachJobList_lambda_20c53c2e {
struct Registration {
    void* handler;
};

void BSJobs_JobListLocal_Wait(void* handler);

// A forward iterator over an array of pointers.
template <class T>
class ArrayIterator {
public:
    explicit ArrayIterator(T* position) : position(position) {}
    bool operator!=(const ArrayIterator& other) const { return position != other.position; }
    ArrayIterator& operator++() { ++position; return *this; }
    T& operator*() const { return *position; }

    T* position;
};

// A global list of registrations.
struct RegistrationList {
    Registration** entries;
    uint64_t unk08;
    uint32_t size;

    ArrayIterator<Registration*> begin() { return ArrayIterator<Registration*>(!size ? 0 : entries); }
    ArrayIterator<Registration*> end() { return ArrayIterator<Registration*>(size ? entries + size : 0); }
};

extern RegistrationList BSJobs_JobListLocal_JobListA;

// Notifies every registered handler.
void BSJobs_JobListLocal_ForEachJobList_lambda_20c53c2e() {
    for (ArrayIterator<Registration*> it = BSJobs_JobListLocal_JobListA.begin(), end = BSJobs_JobListLocal_JobListA.end(); it != end; ++it) {
        if ((*it)->handler) {
            BSJobs_JobListLocal_Wait((*it)->handler);
        }
    }
}
}   // namespace ns_BSJobs_JobListLocal_ForEachJobList_lambda_20c53c2e

// @f4 0x141b51cb0
namespace ns_BSJobs_JobThread_ForEachThread_lambda_5220284c {
struct SetupEntry {
    uint32_t a;
    uint32_t b;
    uint32_t c;
};

struct SetupBlock {
    uint32_t* count;
    SetupEntry** items;
};

extern uint32_t BSJobs_JobThread_uiNumJobThreads;
extern unsigned char BSJobs_JobThread_ThreadA[];
extern SetupEntry BSJobs_DefaultThreadPropertiesA[];

void BSJobs_JobThread_Start(void* target, uint32_t a, uint32_t b, uint32_t c, uint32_t index);

void BSJobs_JobThread_ForEachThread_lambda_5220284c(SetupBlock* block)
{
    for (uint32_t i = 0; i < BSJobs_JobThread_uiNumJobThreads; ++i) {
        SetupEntry* entry;
        if (i < *block->count) {
            entry = (*block->items) + i;
        } else {
            entry = BSJobs_DefaultThreadPropertiesA + i;
        }
        BSJobs_JobThread_Start(BSJobs_JobThread_ThreadA + (size_t)i * 0xa78, entry->a, entry->b, entry->c, i);
    }
}
}   // namespace ns_BSJobs_JobThread_ForEachThread_lambda_5220284c

// @f4 0x141b51da0
namespace ns_BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ctor {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ctor(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_ctor

// @f4 0x141b51e00
namespace ns_BSTArray_BSJobs_JobListLocal_JobInstance_BSTArrayHeapAllocator_ctor {
extern void BSTArrayBase_ctor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator*);
extern bool BSTArrayBase_InitialReserve(BSTArrayBase*, BSTArrayBase::IAllocatorFunctor*, uint32_t, uint32_t);

// src: REASONED initializes the array and reserves storage with the allocator identified by RTTI.
uint8_t* InitializeHeapArrayFor18ByteEntries(uint8_t* fields, uint32_t count) {
    BSTArrayHeapAllocator* heap = reinterpret_cast<BSTArrayHeapAllocator*>(fields);
    BSTArrayHeapAllocator_ctor(heap);
    BSTArrayBase* entries = reinterpret_cast<BSTArrayBase*>(fields + 0x10);
    BSTArrayBase_ctor(entries);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> callback(heap);
    BSTArrayBase_InitialReserve(entries, &callback, count, 0x18);
    return fields;
}
}   // namespace ns_BSTArray_BSJobs_JobListLocal_JobInstance_BSTArrayHeapAllocator_ctor

// @f4 0x141b51e60
namespace ns_BSTArray_BSTAtomicValue_unsigned_int_BSTArrayHeapAllocator_ctor {
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArrayBase_InitialReserve(void* self, void* functor, uint32_t count, uint32_t itemSize);
extern "C" void* BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;

struct BSTArray_1400a7ca0 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
    void* allocator;
};

extern "C" BSTArray_1400a7ca0* BSTArray_BSTAtomicValue_unsigned_int_BSTArrayHeapAllocator_ctor(BSTArray_1400a7ca0* self, uint32_t count)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->size);
    struct {
        void* vtable;
        void* allocator;
    } functor;
    functor.vtable = &BSTArrayAllocatorFunctor_BSTArrayHeapAllocator_vftable;
    functor.allocator = self;
    BSTArrayBase_InitialReserve(&self->size, &functor, count, 4);
    return self;
}
}   // namespace ns_BSTArray_BSTAtomicValue_unsigned_int_BSTArrayHeapAllocator_ctor

// @f4 0x141b51ec0
namespace ns_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_ctor_u_int {
// One element of the pointer array: a single word.  src: reasoned name
struct PointerEntry
{
    void* value;
};

// BSTArray<PointerEntry, BSTArrayHeapAllocator>
struct PointerEntryArray : BSTArrayHeapAllocator
{
    BSTArrayBase count;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* count);
bool BSTArrayBase_InitialReserve(BSTArrayBase* count, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// Builds an empty array of pointers with room for capacity elements.
PointerEntryArray* BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_ctor_u_int(PointerEntryArray* array, uint32_t capacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->count);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->count, &reserve, capacity, sizeof(PointerEntry));
    return array;
}
}   // namespace ns_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_ctor_u_int

// @f4 0x141b51f20
namespace ns_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_ctor_void {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_ctor_void(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_BSTAtomicValue_int64_BSTArrayHeapAllocator_ctor_void

// @f4 0x142bfdd80
namespace ns_atexit_BSJobs_JobListLocal_JobListA {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray BSJobs_JobListLocal_JobListA;
void BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_DestructItems(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void atexit_BSJobs_JobListLocal_JobListA()
{
    if (BSJobs_JobListLocal_JobListA.heap.data) {
        BSTArray_BSJobs_JobList_BSTArrayHeapAllocator_DestructItems(&BSJobs_JobListLocal_JobListA, 0, BSJobs_JobListLocal_JobListA.base.size);
        BSJobs_JobListLocal_JobListA.heap.Deallocate();
        BSJobs_JobListLocal_JobListA.base.size = 0;
    }
    BSTArrayBase_dtor(&BSJobs_JobListLocal_JobListA.base);
    BSTArrayHeapAllocator_dtor(&BSJobs_JobListLocal_JobListA.heap);
}
}   // namespace ns_atexit_BSJobs_JobListLocal_JobListA

// @f4 0x142bfdde0
namespace ns_atexit_BSJobs_JobThread_PrimaryNewWorkSema {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* BSJobs_JobThread_PrimaryNewWorkSema;

void atexit_BSJobs_JobThread_PrimaryNewWorkSema()
{
    CloseHandle(BSJobs_JobThread_PrimaryNewWorkSema);
}
}   // namespace ns_atexit_BSJobs_JobThread_PrimaryNewWorkSema

// @f4 0x142bfddf0
namespace ns_atexit_BSJobs_JobThread_PrimaryRingBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSJobs_JobThread_PrimaryRingBuffer()
{
}
}   // namespace ns_atexit_BSJobs_JobThread_PrimaryRingBuffer

// @f4 0x142bfde00
namespace ns_atexit_BSJobs_JobListLocal_RegisterLock {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSJobs_JobListLocal_RegisterLock()
{
}
}   // namespace ns_atexit_BSJobs_JobListLocal_RegisterLock

// @f4 0x142bfde10
namespace ns_atexit_BSJobs_JobThread_SecondaryNewWorkSema {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern void* BSJobs_JobThread_SecondaryNewWorkSema;

void atexit_BSJobs_JobThread_SecondaryNewWorkSema()
{
    CloseHandle(BSJobs_JobThread_SecondaryNewWorkSema);
}
}   // namespace ns_atexit_BSJobs_JobThread_SecondaryNewWorkSema

// @f4 0x142bfde20
namespace ns_atexit_BSJobs_JobThread_SecondaryRingBuffer {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSJobs_JobThread_SecondaryRingBuffer()
{
}
}   // namespace ns_atexit_BSJobs_JobThread_SecondaryRingBuffer

// @f4 0x142bfde30
namespace ns_atexit_BSJobs_JobThread_ThreadA {
struct Element {
    char data[0xa78];
};
extern Element BSJobs_JobThread_ThreadA[32];
void BSThread_dtor(Element* element);  // destroys one element

// Destroys the 32 elements of the global array at 0x145be80d0 at exit, last first.
void atexit_BSJobs_JobThread_ThreadA()
{
    Element* element = BSJobs_JobThread_ThreadA + 32;
    int count = 31;
    do {
        --element;
        BSThread_dtor(element);
    } while (--count >= 0);
}
}   // namespace ns_atexit_BSJobs_JobThread_ThreadA
