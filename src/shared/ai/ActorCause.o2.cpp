// Functions of shared/ai/ActorCause in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <windows.h>
#include "NiPoint3.h"

// @f4 0x140699820
namespace ns_lambda_3917b636_operator_call_ActorCause {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_4;
void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_operator_call_ActorCause(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(&BSTSingletonSDMBase_pinstanceS_4->field_0200, *value, *key);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_ActorCause

// @f4 0x140699870
namespace ns_lambda_4b841932_operator_call_ActorCause {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(DispatchSink* sink, Record* record);

bool lambda_4b841932_operator_call_ActorCause(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_4;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_ActorCause

// @f4 0x1406998c0
namespace ns_ActorCause_ctor_void {
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern uint32_t iActorCauseIDCounter_2;
extern uint32_t kCauseLock_2;
extern uint32_t kCauseList_iAllocSize;
extern BSTArrayHeapAllocator kCauseList_2;
extern BSTArrayBase kCauseList_iSize;

struct Effect
{
    uint32_t unk00;
    float x;
    float y;
    float z;
    uint32_t index;
    uint32_t unk14;
};

Effect* ActorCause_ctor_void(Effect* effect)
{
    effect->unk00 = 0;
    effect->x = NiPoint3_ZERO_2;
    effect->y = NiPoint3_ZERO_y;
    (&effect->z)[0] = NiPoint3_ZERO_z;
    effect->unk14 = 0;

    uint32_t spinCount = 0;
    while (_InterlockedCompareExchange((long*)&kCauseLock_2, 1, 0) != 0) {
        if (spinCount < 10000) {
            ++spinCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    effect->index = iActorCauseIDCounter_2++;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&kCauseList_2);
    uint32_t slotIndex = kCauseList_iSize.AddUninitialized(functor, kCauseList_iAllocSize, 8);
    if (slotIndex != (uint32_t)-1) {
        Effect** elements = (Effect**)kCauseList_2.data;
        Effect** slot = &elements[slotIndex];
        if (slot != 0) {
            *slot = effect;
        }
    }
    _mm_mfence();
    _InterlockedExchange((long*)&kCauseLock_2, 0);
    return effect;
}
}   // namespace ns_ActorCause_ctor_void

// @f4 0x1406999d0
namespace ns_ActorCause_dtor {
struct TrackedProcedure
{
    void* dispatch;
    void* registration;
    int32_t registrationIndex;
};

struct ProcedureSettings
{
    uint8_t settingsHeader[0x360];
    uint32_t flags;

    bool ExcludeUnregistered() const
    {
        return (flags >> 1) & 1;
    }
};

extern ProcedureSettings* pSaveLoadGame_2;
extern volatile long kCauseLock_2;
extern TrackedProcedure** kCauseList_2;
extern uint32_t kCauseList_iSize;

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
void BSTArrayBase_MoveItems(uint32_t* count, void* entries, uint32_t destination,
                   uint32_t source, uint32_t moveCount, uint32_t elementSize);

void ActorCause_dtor(TrackedProcedure* procedure)
{
    if (pSaveLoadGame_2->ExcludeUnregistered() && procedure->registrationIndex == -1)
        return;

    uint32_t retries = 0;
    while (_InterlockedCompareExchange(&kCauseLock_2, 1, 0))
    {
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
    _mm_mfence();

    uint32_t found = uint32_t(-1);
    const uint32_t count = kCauseList_iSize;
    uint32_t index = 0;
    if (count)
    {
        TrackedProcedure** entries = kCauseList_2;
        TrackedProcedure** cursor = entries;
        do
        {
            if (found != uint32_t(-1))
                break;
            if (*cursor == procedure)
                found = index;
            ++cursor;
            ++index;
        } while (index < count);

        if (found != uint32_t(-1))
        {
            const uint32_t available = count - found - 1;
            const uint32_t moveCount = available < 1 ? available : 1;
            BSTArrayBase_MoveItems(&kCauseList_iSize, entries, found, count - moveCount,
                          moveCount, sizeof(*entries));
            --kCauseList_iSize;
        }
    }

    _mm_mfence();
    _InterlockedExchange(&kCauseLock_2, 0);
}
}   // namespace ns_ActorCause_dtor

// @f4 0x140699ae0
namespace ns_ActorCause_ctor_Actor {
union Bits {
    uint32_t integer;
    float number;
};

struct Result {
    uint32_t state;
    Bits first;
    Bits second;
    Bits third;
    uint32_t token;
    uint32_t count;
};

struct Source {
    uint8_t unk00[0xd0];
    uint32_t first;
    uint32_t second;
    uint32_t third;
};

extern uint32_t kCauseLock_2;
extern BSTArrayHeapAllocator kCauseList_2;
extern uint32_t kCauseList_iAllocSize;
extern BSTArrayBase kCauseList_iSize;
extern uint32_t iActorCauseIDCounter_2;
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

uint32_t* Actor_GetActorHandle(Source* source, uint32_t* out);

Result* ActorCause_ctor_Actor(Result* output, Source* source)
{
    uint32_t zero = 0;
    output->state = zero;
    uint32_t scratch;

    if (source != 0) {
        output->first.integer = source->first;
        output->second.integer = source->second;
        output->third.integer = source->third;
        output->state = *Actor_GetActorHandle(source, &scratch);
    } else {
        output->first.number = NiPoint3_ZERO_2;
        output->second.number = NiPoint3_ZERO_y;
        output->third.number = NiPoint3_ZERO_z;
        output->state = BSUntypedPointerHandle_21_5_hNull;
    }

    output->count = zero;

    uint32_t spins = zero;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&kCauseLock_2), 1, 0) != 0) {
        if (spins < 10000) {
            ++spins;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();

    uint32_t token = iActorCauseIDCounter_2;
    output->token = token;
    uint32_t capacity = kCauseList_iAllocSize;
    ++iActorCauseIDCounter_2;

    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&kCauseList_2);
    uint32_t index = kCauseList_iSize.AddUninitialized(functor, capacity, 8);

    if (index != 0xFFFFFFFF) {
        void** items = static_cast<void**>(kCauseList_2.data);
        void** slot = &items[index];
        if (slot != 0)
            *slot = output;
    }

    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long*>(&kCauseLock_2), zero);
    return output;
}
}   // namespace ns_ActorCause_ctor_Actor

// @f4 0x140699c30
namespace ns_ActorCause_IsValid {
class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
protected:
    volatile uint32_t refCount;
};

class BSHandleRefObject : public NiRefObject
{
public:
    uint32_t HandleIndex() const { return refCount >> 11; }
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value;
    uint32_t Index() const { return value & ((1u << IndexBits) - 1); }
    bool SameAge(const BSUntypedPointerHandle& other) const
    {
        return ((value ^ other.value) & (((1u << AgeBits) - 1) << IndexBits)) == 0;
    }
};

typedef BSUntypedPointerHandle<21, 5> UntypedHandle;

class Actor;
template <class T, class Handle> class BSPointerHandle : public Handle {};

struct HandleEntry
{
    enum { kInUse = 1u << 26 };
    UntypedHandle handle;
    BSHandleRefObject* object;
};

extern "C" HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface
{
public:
    static bool IsValid(const BSPointerHandle<T, UntypedHandle>& handle)
    {
        bool valid = false;
        const uint32_t index = handle.Index();
        const HandleEntry& entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if ((entry.handle.value & HandleEntry::kInUse) && entry.handle.SameAge(handle))
            valid = entry.object->HandleIndex() == index;
        return valid;
    }
};

class ActorCause
{
public:
    bool IsValid();
private:
    BSPointerHandle<Actor, UntypedHandle> actorHandle;
};

// src: PC_PDB_2019 0x140699c30
bool ActorCause::IsValid()
{
    return BSPointerHandleManagerInterface<Actor, HandleManager>::IsValid(actorHandle);
}
}   // namespace ns_ActorCause_IsValid

// @f4 0x140699c80
namespace ns_ActorCause_Invalidate {
struct Object;

struct Object
{
	unsigned int u0;
	float f4;
	float f8;
	float fc;
};

extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void ActorCause_Invalidate(Object* apThis)
{
	unsigned int v0 = BSUntypedPointerHandle_21_5_hNull;
	apThis->u0 = v0;
	apThis->f4 = NiPoint3_ZERO_2;
	apThis->f8 = NiPoint3_ZERO_y;
	float v1 = NiPoint3_ZERO_z;
	apThis->fc = v1;
}
}   // namespace ns_ActorCause_Invalidate

// @f4 0x140699cc0
namespace ns_ActorCause_DecRefCount {
extern "C" void ActorCause_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct Cls {
    uint8_t unk00[0x14];
    volatile long refCount;
};

extern "C" void ActorCause_DecRefCount(Cls* self)
{
    if (_InterlockedDecrement(&self->refCount) == 0 && self != nullptr) {
        ActorCause_dtor(self);
        if (MemoryManager_Instance_uiinitFence != 2U) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
}
}   // namespace ns_ActorCause_DecRefCount

// @f4 0x140699e20
namespace ns_ActorCause_ClearActor {
// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, 4 bytes: 21 index bits, 5 age bits)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() {}

    uint32_t iBits;
};

// src: PC_PDB_2019
template <class T, class Handle>
class BSPointerHandle : public Handle {
};

class Actor;
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

// src: PC_PDB_2019 (only the member this function calls)
class Actor {
public:
    ActorHandle GetActorHandle();
};

// The object a handle entry points to; the upper bits of its reference count hold its handle index.
// Field name is a guess (BSHandleRefObject).
struct HandleRefObject {
    void* vtable;
    uint32_t uiRefCount;
};

// One slot of the handle manager's table (bit 26 = in use, bits 21-25 = age). Field names are guesses.
struct HandleEntry {
    uint32_t uiBits;
    HandleRefObject* pObject;
};

// src: PC_PDB_2019 (class ActorCause, 24 bytes)
class ActorCause {
public:
    static void ClearActor(Actor* apActor);

    ActorHandle hActor;
    NiPoint3 kOrigin;
    int iActorCauseID;
    int iRefCount;
};

// src: PC_PDB_2019 (BSTArrayIterator<T>, the array's iterator, returned by value)
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    bool operator!=(const BSTArrayIterator& aRhs) const { return pEntry != aRhs.pEntry; }
    BSTArrayIterator& operator=(const BSTArrayIterator& aRhs) { if (this != &aRhs) pEntry = aRhs.pEntry; return *this; }
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }

    T* pEntry;
};

// The engine's array template (only what this function uses).
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // Guess (not the original form, see the give-up note): begin() written so the iterator stays in memory.
    BSTArrayIterator<T> begin() { BSTArrayIterator<T> kIter(0); kIter = BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data)); return kIter; }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(data) + size); }
};

// src: PC_PDB_2019 (BSNonReentrantSpinLock, 4 bytes)
struct BSNonReentrantSpinLock {
    void Lock() {
        uint32_t uiSpins = 0;
        while (_InterlockedCompareExchange(&lLock, 1, 0) != 0) {
            if (uiSpins < 10000) {
                ++uiSpins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }
    void Unlock() {
        _mm_mfence();
        _InterlockedExchange(&lLock, 0);
    }

    volatile long lLock;
};

extern BSNonReentrantSpinLock kCauseLock_2;   // ActorCause kCauseLock
extern BSTArray<ActorCause*, BSTArrayHeapAllocator> kCauseList_2;     // ActorCause kCauseList
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];            // handle manager entries
extern ActorHandle BSUntypedPointerHandle_21_5_hNull;              // the invalid handle
extern NiPoint3 NiPoint3_ZERO_2;                 // NiPoint3 zero

// The handle manager's inline check that a handle still names a live object (name is a guess; the bool it
// returns shows as sete/test in the target).
static inline bool IsHandleValid(const ActorHandle& ahHandle)
{
    const uint32_t uiIndex = ahHandle.iBits & 0x1fffff;
    const HandleEntry& kEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
    if ((kEntry.uiBits & (1 << 26)) == 0 || ((ahHandle.iBits ^ kEntry.uiBits) & 0x3e00000) != 0)
        return false;
    return (kEntry.pObject->uiRefCount >> 11) == uiIndex;
}

// src: PC_PDB_2019 0x140699e20
void ActorCause::ClearActor(Actor* apActor)
{
    ActorHandle ahActor = apActor->GetActorHandle();
    kCauseLock_2.Lock();
    for (ActorCause* pCause : kCauseList_2) {
        if (IsHandleValid(pCause->hActor) && pCause->hActor.iBits == ahActor.iBits) {
            pCause->hActor = BSUntypedPointerHandle_21_5_hNull;
            pCause->kOrigin.x = NiPoint3_ZERO_2.x;
            pCause->kOrigin.y = NiPoint3_ZERO_2.y;
            pCause->kOrigin.z = NiPoint3_ZERO_2.z;
        }
    }
    kCauseLock_2.Unlock();
}
}   // namespace ns_ActorCause_ClearActor

// @f4 0x140699f60
namespace ns_ActorCause_SaveGame {
// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    Handle m_handle;
};

// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();

    uint8_t pad08[0x20 - 0x08];
};

// src: PC_PDB_2019 (BSHandleRefObject; vtable slots from the code)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    // src: reasoned name (drops one reference; the low 10 bits count them)
    void DecRefHandle()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
            DeleteThis();
    }

    long m_uiRefCount;              // 08
};

// src: PC_PDB_2019
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: PC_PDB_2019
class Actor : public TESObjectREFR
{
};

class HandleManager;

// src: PC_PDB_2019 (NiPointer<T>; released explicitly here)
template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

// src: symbol map (BSPointerHandleManagerInterface<T, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPointer);
};

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

// src: reasoned name (a looked-up pointer that holds one handle reference)
template <class T>
struct HandlePointer
{
    T* m_pointer;
};

// src: reasoned name (resolves a handle to a counted pointer)
template <class T>
inline HandlePointer<T> LookupHandle(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > handle = arHandle;
    NiPointer<T> sppointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(handle, sppointer);
    HandlePointer<T> result;
    result.m_pointer = sppointer.m_pObject;
    return result;
}

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class NiPoint3
{
public:
    NiPoint3(const NiPoint3& arPoint) : x(arPoint.x), y(arPoint.y), z(arPoint.z) {}
    NiPoint3& operator=(const NiPoint3& arPoint) { x = arPoint.x; y = arPoint.y; z = arPoint.z; return *this; }

    float x, y, z;
};

// src: PC_PDB_2019
class ActorCause
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    ActorHandle hActor;         // 00
    NiPoint3 kOrigin;           // 04
    int32_t iActorCauseID;      // 10
    int32_t iRefCount;          // 14
};

// src: PC_PDB_2019 0x140699f60
void ActorCause::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(kOrigin);
    apSaveGameBuffer->Write(iActorCauseID);
    HandlePointer<Actor> spactor = LookupHandle(hActor);
    apSaveGameBuffer->SaveFormID(spactor.m_pointer, 0);
    if (spactor.m_pointer)
        spactor.m_pointer->DecRefHandle();
}
}   // namespace ns_ActorCause_SaveGame
