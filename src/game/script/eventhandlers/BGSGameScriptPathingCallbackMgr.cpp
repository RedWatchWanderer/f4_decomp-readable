// Functions of game/script/eventhandlers/BGSGameScriptPathingCallbackMgr in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSTEventSink.h"
#include <memory>
#include <new>
#include "MemoryManager.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSFixedString.h"

// @f4 0x14133fc10
namespace ns_GameScript_Internal_LatentPathingCallback_Save {
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_45;

// src: PDB 1.10.155  BSStorage::PrepareStreamBuffer
unsigned int __fastcall BSStorage_PrepareStreamBuffer(void* aStorage, unsigned int aSize);

// src: PDB 1.10.155  BSScript::IVirtualMachine, refCount at 8
struct IVirtualMachine {
    virtual ~IVirtualMachine();
    long refCount;
};

// src: PDB 1.10.155  GameVM singleton instance holder
struct GameVMHolder {
    unsigned char pad[0xb0];
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  BSStorageDefs::StreamBuffer
struct StreamBuffer {
    unsigned __int64 Capacity;
    void* Buffer;
    unsigned __int8* pHead;
};

// src: PDB 1.10.155  BSStorage, stream buffer at 0x10, UseStreamBuffer at 0x18
struct BSStorage {
    virtual ~BSStorage();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual unsigned int Write(unsigned __int64 aSize, const void* aData);
    unsigned int uiRefCount;
    StreamBuffer* pStreamBuffer;
    bool UseStreamBuffer;
};

// src: PDB 1.10.155  GameScript::Internal::LatentPathingCallback
struct LatentPathingCallback {
    unsigned int uiStackID;
    IVirtualMachine* pVM;
};

// src: PDB 1.10.155  GameScript::Internal::LatentPathingCallback::Save
bool __fastcall GameScript_Internal_LatentPathingCallback_Save(LatentPathingCallback* thisptr, BSStorage* arkStorage)
{
    IVirtualMachine* vm = nullptr;
    IVirtualMachine* current = ((GameVMHolder*)BSTSingletonSDMBase_pinstanceS_45)->pVM;
    if (current)
    {
        vm = current;
        _InterlockedIncrement(&current->refCount);
    }

    bool success;
    if (thisptr->pVM != vm)
        goto fail;
    {
        bool useBuffer = arkStorage->UseStreamBuffer;
        unsigned int stackID = thisptr->uiStackID;
        if (useBuffer && arkStorage->pStreamBuffer)
        {
            if (BSStorage_PrepareStreamBuffer(arkStorage, 4) != 0)
                goto fail;
            StreamBuffer* buf = arkStorage->pStreamBuffer;
            success = true;
            *(unsigned int*)buf->pHead = stackID;
            buf->pHead += 4;
        }
        else
        {
            if (arkStorage->Write(4, &stackID) != 0)
                goto fail;
            success = true;
        }
        goto release;
    }
fail:
    success = false;
release:
    if (vm && _InterlockedDecrement(&vm->refCount) == 0)
        delete vm;
    return success;
}
}   // namespace ns_GameScript_Internal_LatentPathingCallback_Save

// @f4 0x14133fcd0
namespace ns_GameScript_Internal_LatentPathingCallback_Load {
// Reference-counted object: polymorphic (vptr at +0x00, deleting destructor in
// slot 0) with an interlocked count at +0x08.
class RefObject
{
public:
    virtual ~RefObject();
    volatile long refCount; // 0x08
};

// Object reached through the global pointer at BSTSingletonSDMBase_pinstanceS_45; only the
// pointer field at +0xB0 is read here.
struct GlobalHolder
{
    void* unk00;  // 0x00
    void* unk08;  // 0x08
    void* unk10;  // 0x10
    void* unk18;  // 0x18
    void* unk20;  // 0x20
    void* unk28;  // 0x28
    void* unk30;  // 0x30
    void* unk38;  // 0x38
    void* unk40;  // 0x40
    void* unk48;  // 0x48
    void* unk50;  // 0x50
    void* unk58;  // 0x58
    void* unk60;  // 0x60
    void* unk68;  // 0x68
    void* unk70;  // 0x70
    void* unk78;  // 0x78
    void* unk80;  // 0x80
    void* unk88;  // 0x88
    void* unk90;  // 0x90
    void* unk98;  // 0x98
    void* unkA0;  // 0xA0
    void* unkA8;  // 0xA8
    RefObject* fieldB0; // 0xB0
};

extern GlobalHolder* BSTSingletonSDMBase_pinstanceS_45;

// Holder: stored int at +0x00, raw counted pointer at +0x08.
struct Holder_14133fcd0
{
    int value;                    // 0x00
    RefObject* ptr;     // 0x08
};

// Interface passed as arg2; only slot 4 (byte offset 0x20) is reached.
struct Interface_14133fcd0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual int v04(int mode, int* out);
};

// Assigns the global's counted object into self, then asks arg2 for a value.
bool GameScript_Internal_LatentPathingCallback_Load(Holder_14133fcd0* self, Interface_14133fcd0* arg2)
{
    RefObject* old = self->ptr;
    RefObject* np = BSTSingletonSDMBase_pinstanceS_45->fieldB0;

    if (np != old)
    {
        if (np != nullptr)
            _InterlockedIncrement(&np->refCount);
        self->ptr = np;
        if (old != nullptr && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }

    int out;
    int r = arg2->v04(4, &out);
    if (r == 0)
        self->value = out;
    return r == 0;
}
}   // namespace ns_GameScript_Internal_LatentPathingCallback_Load

// @f4 0x14133fe10
namespace ns_GameScript_PathingCallbackMgr_dtor {
void BSTEventSource_BSPathEvent_UnregisterSink(char*, char*);
void BSTScatterTableBase_dtor_BGSGameScriptPathingCallbackMgr(char*);
extern char BSTEventSink_BSPathEvent_vftable[];
extern char GameScript_PathingCallbackMgr_vftable[];
extern char* BSTSingletonSDMBase_pinstanceS_285;
extern char* BSTSingletonSDMBase_pinstanceS_316;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_PathingCallbackMgr_dtor(char* arg0)
{
    *reinterpret_cast<char**>(arg0) = GameScript_PathingCallbackMgr_vftable;
    char* value1 = BSTSingletonSDMBase_pinstanceS_285;
    if (value1 != 0) {
        BSTEventSource_BSPathEvent_UnregisterSink((value1 + 0x10), arg0);
    }
    BSTScatterTableBase_dtor_BGSGameScriptPathingCallbackMgr((arg0 + 0x20));
    *reinterpret_cast<char**>(arg0) = BSTEventSink_BSPathEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_316 = 0;
}
}   // namespace ns_GameScript_PathingCallbackMgr_dtor

// @f4 0x141340000
namespace ns_GameScript_PathingCallbackMgr_SaveGame {
// src: PC_PDB_2019 buffer type and reasoned field names.
namespace BSStorageDefs {
enum SeekMode : int;

enum ErrorCode {
    kSuccess = 0,
    kNotEnoughSpace = 1
};

class StreamBuffer {
public:
    uint64_t uiCapacity;
    unsigned char* pBuffer;
    unsigned char* pCurrentPos;

    uint64_t GetFreeSpace() const { return static_cast<uint64_t>(pBuffer - pCurrentPos) + uiCapacity; }
    uint64_t GetUsed() const { return static_cast<uint64_t>(pCurrentPos - pBuffer); }
};
}

// src: PC_PDB_2019 storage base.
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

// src: PC_PDB_2019 storage layout and buffer method names.
class BSStorage : public BSIntrusiveRefCounted {
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(int64_t aOffset, BSStorageDefs::SeekMode aSeekMode) const;
    virtual BSStorageDefs::ErrorCode Read(uint64_t aNumBytes, unsigned char* apBytes) const;
    virtual BSStorageDefs::ErrorCode Write(uint64_t aNumBytes, const unsigned char* apBytes);

    template <class T>
    BSStorageDefs::ErrorCode Write(T aValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBuffer(sizeof(T));
            if (eError == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrentPos) = aValue;
                pBuffer->pCurrentPos += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eError;
    }

protected:
    // Write pending bytes without buffering them again.
    BSStorageDefs::ErrorCode FlushStreamBuffer()
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetUsed() != 0) {
            UseStreamBuffer = false;
            eError = Write(upStreamBuffer->GetUsed(), upStreamBuffer->pBuffer);
            UseStreamBuffer = true;
            upStreamBuffer->pCurrentPos = upStreamBuffer->pBuffer;
        }
        return eError;
    }

    BSStorageDefs::ErrorCode PrepareStreamBuffer(uint64_t auiSize);

public:
    // Q14: Expand buffer preparation for writes of callback keys.
    template <class T>
    __forceinline BSStorageDefs::ErrorCode WriteInPlace(T aValue)
    {
        BSStorageDefs::ErrorCode eError;
        if (UseStreamBuffer && upStreamBuffer) {
            eError = PrepareStreamBufferInPlace(sizeof(T));
            if (eError == BSStorageDefs::kSuccess) {
                BSStorageDefs::StreamBuffer* pBuffer = upStreamBuffer.get();
                *reinterpret_cast<T*>(pBuffer->pCurrentPos) = aValue;
                pBuffer->pCurrentPos += sizeof(T);
            }
        } else {
            eError = Write(sizeof(T), reinterpret_cast<const unsigned char*>(&aValue));
        }
        return eError;
    }

    __forceinline BSStorageDefs::ErrorCode PrepareStreamBufferInPlace(uint64_t auiSize)
    {
        BSStorageDefs::ErrorCode eError = BSStorageDefs::kSuccess;
        if (upStreamBuffer->GetFreeSpace() < auiSize) {
            eError = FlushStreamBuffer();
            if (eError == BSStorageDefs::kSuccess && upStreamBuffer->GetFreeSpace() < auiSize)
                eError = BSStorageDefs::kNotEnoughSpace;
        }
        return eError;
    }

public:
    std::unique_ptr<BSStorageDefs::StreamBuffer> upStreamBuffer;
    bool UseStreamBuffer;
};

// src: Reasoned traversal results for the scatter table.
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

namespace BSScript {
class IVirtualMachine;
}

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer;

template <class T>
struct BSTSmartPointerIntrusiveRefCount;

// src: PC_PDB_2019 virtual machine smart-pointer layout.
template <>
class BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> {
    BSScript::IVirtualMachine* pPtr;
};

// src: PC_PDB_2019 scatter table type names and reasoned member names.
struct BSTScatterTableDefaultKVStorage;

template <class K, class V, class Storage>
struct BSTScatterTableEntry {
    bool IsEmpty() const { return !next; }

    K first;
    V second;
    BSTScatterTableEntry* next;
};

template <class K, class V>
struct BSTDefaultScatterTable;

template <class K, class V, template <class, class> class Table = BSTDefaultScatterTable>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<K, V, BSTScatterTableDefaultKVStorage> Entry;

    uint32_t size() const { return uiSize - uiFree; }

    // src: Reasoned name for occupied slots and the end position.
    static bool IsValidEntry(const Entry* apEntry, const Entry* apLast) { return apEntry >= apLast || !apEntry->IsEmpty(); }

    template <class F>
    __forceinline void ForEach(F& arFunctor) const
    {
        Entry* pEntry;
        Entry* pLast;
        GetBegin(pEntry, pLast);
        const Entry* pEnd = pEntries ? pEntries + uiSize : nullptr;
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (pEntry != pEnd && eResult == BSContainer::kContinue) {
            eResult = arFunctor(pEntry->first, pEntry->second);
            do {
                ++pEntry;
            } while (pEntry < pLast && pEntry->IsEmpty());
        }
    }

private:
    void GetBegin(Entry*& entry, Entry*& limit) const
    {
        entry = nullptr;
        limit = nullptr;
        if (pEntries) {
            entry = pEntries;
            limit = pEntries + uiSize;
            while (!IsValidEntry(entry, limit))
                ++entry;
        }
    }

    uint64_t tableState;
    uint32_t tableFlags;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pSentinel;
    uint64_t allocatorState;
    Entry* pEntries;
};

struct BSPathEvent;

// src: RTTI singleton base and storage policy.
struct BSTSingletonSDMOpStaticBuffer {};

template <class T, class StoragePolicy>
struct BSTSingletonSDM {
    StoragePolicy storagePolicy;
};

namespace GameScript {
namespace Internal {
// src: PC_PDB_2019 0x14133fc10 and the callback layout.
class LatentPathingCallback {
public:
    bool Save(BSStorage& arkStorage) const;

private:
    unsigned int uiStackID;
    BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> spVM;
};
}

// src: PC_PDB_2019 manager layout.
class PathingCallbackMgr
    : public BSTSingletonSDM<PathingCallbackMgr, BSTSingletonSDMOpStaticBuffer>,
      public BSTEventSink<BSPathEvent> {
public:
    bool SaveGame(BSStorage& arkStorage) const;

private:
    mutable BSSpinLock kLatentCallsLock;
    BSTHashMap<unsigned int, Internal::LatentPathingCallback> LatentCalls;
};

static_assert(sizeof(PathingCallbackMgr) == 72, "Pathing callback manager layout");

// src: Reasoned name for the callback serialization visitor.
struct SaveCallFunctor {
    __forceinline BSContainer::ForEachResult operator()(const unsigned int& auiID, const Internal::LatentPathingCallback& arCallback)
    {
        bResult = bResult && rkStorage.WriteInPlace(auiID) == BSStorageDefs::kSuccess && arCallback.Save(rkStorage);
        return bResult ? BSContainer::kContinue : BSContainer::kStop;
    }

    bool bResult;
    BSStorage& rkStorage;
};

// src: PC_PDB_2019 0x141340000
bool PathingCallbackMgr::SaveGame(BSStorage& arkStorage) const
{
    // src: Reasoned name for the lock held during serialization.
    struct SaveLock {
        explicit SaveLock(BSSpinLock& lock) : heldLock(&lock) { lock.Lock(); }

        void Release()
        {
            if (heldLock)
                heldLock->Unlock();
        }

        BSSpinLock* heldLock;
    };
    SaveLock lock(kLatentCallsLock);
    bool bResult = arkStorage.Write(LatentCalls.size()) == BSStorageDefs::kSuccess;
    if (bResult) {
        SaveCallFunctor kFunctor = { true, arkStorage };
        LatentCalls.ForEach(kFunctor);
        bResult = kFunctor.bResult;
    }
    lock.Release();
    return bResult;
}
}
}   // namespace ns_GameScript_PathingCallbackMgr_SaveGame

// @f4 0x141340890
namespace ns_Find_BGSGameScriptPathingCallbackMgr {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BGSGameScriptPathingCallbackMgr(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BGSGameScriptPathingCallbackMgr

// @f4 0x1413408e0
namespace ns_Find_BGSGameScriptPathingCallbackMgr_2 {
struct PointerArray
{
    struct Storage
    {
        void** entries;
        uint32_t capacity;
    } storage;

    uint32_t count;

    int32_t Find_BGSGameScriptPathingCallbackMgr_2(void* const& value) const;
};

int32_t PointerArray::Find_BGSGameScriptPathingCallbackMgr_2(void* const& value) const
{
    int32_t foundIndex = -1;
    uint32_t index = 0;
    if (count)
    {
        size_t byteOffset = 0;
        do
        {
            if (foundIndex != -1)
                break;
            if (*reinterpret_cast<void* const*>(reinterpret_cast<const uint8_t*>(storage.entries) + byteOffset) == value)
                foundIndex = index;
            ++index;
            byteOffset += sizeof(void*);
        } while (index < count);
    }
    return foundIndex;
}
}   // namespace ns_Find_BGSGameScriptPathingCallbackMgr_2

// @f4 0x141340940
namespace ns_BSTScatterTableBase_ForEachImpl_GameScript_SavePathingCallbackFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

namespace GameScript {
namespace Internal {
// The callback of a latent pathing call.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (16 bytes)
struct LatentPathingCallback {
    uint64_t data[2];
};
}
}

// A hash table: ids to pathing callbacks.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class PathingTable {
public:
    struct Entry {
        uint32_t key;
        GameScript::Internal::LatentPathingCallback value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<GameScript::`anonymous_namespace'::SavePathingCallbackFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_GameScript_SavePathingCallbackFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace GameScript {
namespace {
// Saves each pathing callback.  src: modding community (Buffout 4 PDB, name)
struct SavePathingCallbackFunctor {
    // SavePathingCallbackFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult GameScript_SavePathingCallbackFunctor_operator_call(uint32_t& key, GameScript::Internal::LatentPathingCallback& value);

    BSContainer::ForEachResult operator()(uint32_t& key, GameScript::Internal::LatentPathingCallback& value) { return GameScript_SavePathingCallbackFunctor_operator_call(key, value); }
};
}
}

// Calls the functor on each used entry until it says to stop.
template <>
void PathingTable::BSTScatterTableBase_ForEachImpl_GameScript_SavePathingCallbackFunctor<GameScript::SavePathingCallbackFunctor>(GameScript::SavePathingCallbackFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_GameScript_SavePathingCallbackFunctor

// @f4 0x1413409e0
namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptPathingCallbackMgr {
struct RefObject
{
    virtual void Release(int flags) = 0;

    long refCount;
};

struct Node
{
    uint32_t key;
    uint32_t unk04;
    uint32_t value;
    uint32_t unk0c;
    RefObject* object;
    Node* next;
};

struct Table
{
    uint32_t unk00;
    uint32_t bucketMask;
    uint64_t unk08;
    Node* end;
};

struct Output
{
    uint32_t value;
    uint32_t unk04;
    RefObject* object;
};

bool BSTScatterTableKernel_GetAt_BGSGameScriptPathingCallbackMgr(Table* table, Node* buckets, uint32_t hash, const uint32_t* key, Output* output)
{
    Node* found = nullptr;
    if (buckets != nullptr)
    {
        uint64_t index = hash & (table->bucketMask - 1);
        Node* node = &buckets[index];
        if (node != nullptr && node->next != nullptr)
        {
            do
            {
                if (node->key == *key)
                {
                    found = node;
                    break;
                }
                node = node->next;
                if (node == nullptr)
                    break;
            } while (node != table->end);
        }
    }

    bool result = found != nullptr;
    if (result)
    {
        output->value = found->value;
        RefObject* incoming = found->object;
        RefObject* previous = (&output->object)[0];
        if (incoming != previous)
        {
            if (incoming != nullptr)
                _InterlockedIncrement(&incoming->refCount);
            output->object = incoming;
            if (previous != nullptr && _InterlockedDecrement(&previous->refCount) == 0)
                previous->Release(1);
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSGameScriptPathingCallbackMgr

// @f4 0x141340a80
namespace ns_IsInArray_BGSGameScriptPathingCallbackMgr {
// Private type for IsInArray_BGSGameScriptPathingCallbackMgr (shared headers do not define it yet — Q5 debt).
struct PointerArray {
    void** items;              // 0x000
    char pad0008[8];
    unsigned int count;        // 0x010
};

// True when one of the array's entries equals the referenced candidate;
// reports the first index in found.
bool IsInArray_BGSGameScriptPathingCallbackMgr(PointerArray* self, void* const* candidate)
{
    int found = -1;

    for (unsigned int i = 0; i < self->count; ++i) {
        if (found != -1) {
            break;
        }
        if (self->items[i] == *candidate) {
            found = i;
        }
    }

    return found != -1;
}
}   // namespace ns_IsInArray_BGSGameScriptPathingCallbackMgr

// @f4 0x141340ae0
namespace ns_IsInArray_BGSGameScriptPathingCallbackMgr_2 {
struct BSTEventSinkBSPathEvent;  // BSTEventSink<BSPathEvent>

// BSTArray<BSTEventSink<BSPathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSPathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkBSPathEventPtrArray& array, BSTEventSinkBSPathEvent*& key)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < array.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkBSPathEvent**>(array.data)[i] == key) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BGSGameScriptPathingCallbackMgr_2

// @f4 0x141340b40
namespace ns_BSTScatterTableBase_KillTable_void_u_int_GameScript_Internal_LatentPathingCallback_bool {
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class RefTarget
{
public:
	virtual ~RefTarget() throw();
	volatile long refCount;        // 0x08
};

struct Entry
{
	void* key;                     // 0x00
	void* data;                    // 0x08
	RefTarget* value;    // 0x10
	void* next;                    // 0x18: null when the slot is empty
};

struct Table
{
	uint32_t pad00;
	uint32_t capacity;             // 0x04
	uint32_t freeCount;            // 0x08
	uint32_t freeIndex;            // 0x0c
	char pad10[0x10];
	Entry* entries;      // 0x20

	void BSTScatterTableBase_KillTable_void_u_int_GameScript_Internal_LatentPathingCallback_bool(void (*destroyKey)(Entry*, void**), bool freeStorage);
};

void Table::BSTScatterTableBase_KillTable_void_u_int_GameScript_Internal_LatentPathingCallback_bool(void (*destroyKey)(Entry*, void**), bool freeStorage)
{
	Entry* entry = entries;
	if (entry)
	{
		uint32_t n = capacity;
		if (n)
		{
			do
			{
				--n;
				if (entry->next)
				{
					destroyKey(entry, &entry->data);
					RefTarget* v = entry->value;
					entry->next = 0;
					if (v && _InterlockedDecrement(&v->refCount) == 0)
						delete v;
				}
				++entry;
			} while (n);
		}
		if (freeStorage)
		{
			Entry* storage = entries;
			if (MemoryManager_Instance_uiinitFence != 2)
				MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
			((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(storage, false);
			capacity = 0;
			entries = 0;
		}
	}
	else
	{
		capacity = 0;
	}
	freeCount = capacity;
	freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_void_u_int_GameScript_Internal_LatentPathingCallback_bool

// @f4 0x141340c20
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr {
struct RefTarget {
    virtual ~RefTarget() = 0;
    volatile long refCount;
};
struct SmartPtr {
    RefTarget* ptr;
    __forceinline SmartPtr(const SmartPtr& o) {
        ptr = o.ptr;
        if (o.ptr) {
            _InterlockedIncrement(&o.ptr->refCount);
        }
    }
    __forceinline SmartPtr& operator=(const SmartPtr& o) {
        RefTarget* np = o.ptr;
        RefTarget* op = ptr;
        if (np != op) {
            if (np) {
                _InterlockedIncrement(&np->refCount);
            }
            ptr = np;
            if (op) {
                if (_InterlockedDecrement(&op->refCount) == 0) {
                    delete op;
                }
            }
        }
        return *this;
    }
};
struct ScatterVal {
    uint32_t id;
    uint32_t pad04;
    SmartPtr cb;
    __forceinline ScatterVal(const ScatterVal& o) : id(o.id), cb(o.cb) {}
    __forceinline ScatterVal& operator=(const ScatterVal& o) {
        id = o.id;
        cb = o.cb;
        return *this;
    }
};
typedef uint32_t ScatterKey;
struct ScatterEntry {
    ScatterKey key;
    uint32_t pad04;
    ScatterVal val;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterKey k, const ScatterVal& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

extern "C" {
ScatterEntry* __fastcall BSTScatterTableKernel_GetNewEntry_BGSGameScriptPathingCallbackMgr(void* table, ScatterEntry* entries);
void __fastcall BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* outHash, uint32_t key, uint32_t seed);
}

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // src: PC_PDB_2019 0x141340c20
    bool SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, const ScatterKey& key, const ScatterVal& val, void* functor) {
    (void)functor;
    bool inserted = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & hash];
        ScatterKey k = key;
        if (!slot->next) {
            new (slot) ScatterEntry(k, val, sentinel);
            --freeCount;
            inserted = true;
        } else {
            ScatterEntry* cur = slot;
            bool found = false;
            do {
                if (cur->key == k) {
                    cur->val = val;
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                inserted = true;
            } else {
                ScatterEntry* spare = BSTScatterTableKernel_GetNewEntry_BGSGameScriptPathingCallbackMgr(this, entries);
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_u_int_u_int_u_int(&homeHash, slot->key, 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        new (spare) ScatterEntry(key, val, slot->next);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        new (slot) ScatterEntry(key, val, sentinel);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr

// @f4 0x141340e10
namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptPathingCallbackMgr {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_BGSGameScriptPathingCallbackMgr(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr(object);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSGameScriptPathingCallbackMgr

// @f4 0x141341290
namespace ns_GameScript_Internal_LatentPathingCallback_operator_assign {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

struct Obj {
    uint32_t unk00;
    uint32_t pad04;
    RefCounted* ptr;
};

typedef void (*FUN_VTABLE_DTOR)(RefCounted*, int);

extern "C" Obj* GameScript_Internal_LatentPathingCallback_operator_assign(Obj* self, Obj* src)
{
    self->unk00 = src->unk00;
    RefCounted* newPtr = src->ptr;
    RefCounted* oldPtr = self->ptr;
    if (newPtr != oldPtr) {
        if (newPtr != nullptr) {
            _InterlockedIncrement(&newPtr->refCount);
        }
        self->ptr = newPtr;
        if (oldPtr != nullptr) {
            if (_InterlockedDecrement(&oldPtr->refCount) == 0) {
                FUN_VTABLE_DTOR dtor =
                    reinterpret_cast<FUN_VTABLE_DTOR>(oldPtr->vtable[0]);
                dtor(oldPtr, 1);
            }
        }
    }
    return self;
}
}   // namespace ns_GameScript_Internal_LatentPathingCallback_operator_assign

// @f4 0x141341380
namespace ns_GameScript_SavePathingCallbackFunctor_operator_call {
// GameScript::`anonymous namespace'::SavePathingCallbackFunctor::operator()
// src: PC_PDB_2019 0x141341380
namespace BSStorageDefs { enum ErrorCode { kSuccess = 0 }; }

struct StreamBuffer
{
    char pad[0x10];
    char* pCurrent; // +0x10
};

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual void Fn01();
    virtual void Fn02();
    virtual void Fn03();
    virtual void Fn04();
    virtual BSStorageDefs::ErrorCode Write(unsigned __int64 auiNumBytes, const char* apBytes); // slot 5
    template <class T> __forceinline bool Save(T aValue)
    {
        if (bUseStreamBuffer && pStreamBuffer)
        {
            if (PrepareStreamBuffer(sizeof(T)) != BSStorageDefs::kSuccess)
                return false;
            T*& rpCur = (T*&)pStreamBuffer->pCurrent;
            *rpCur++ = aValue;
            return true;
        }
        return Write(sizeof(T), (const char*)&aValue) == BSStorageDefs::kSuccess;
    }
protected:
    BSStorageDefs::ErrorCode PrepareStreamBuffer(unsigned __int64 auiSize);
public:
    volatile long iRefCount;               // +0x08
    StreamBuffer* pStreamBuffer; // +0x10
    bool bUseStreamBuffer;                 // +0x18
};

namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

namespace GameScript { namespace Internal {
class LatentPathingCallback
{
public:
    bool Save(BSStorage& arStorage) const;
    unsigned int uiStackID;
    void* spVM;
};
} }

struct SavePathingCallbackFunctor_141341380
{
    BSContainer::ForEachResult GameScript_SavePathingCallbackFunctor_operator_call(const unsigned int& auiPathingID, GameScript::Internal::LatentPathingCallback& arCallback);
    bool bSuccess;
    BSStorage* pStorage;
};

BSContainer::ForEachResult SavePathingCallbackFunctor_141341380::GameScript_SavePathingCallbackFunctor_operator_call(const unsigned int& auiPathingID, GameScript::Internal::LatentPathingCallback& arCallback)
{
    bSuccess = bSuccess && pStorage->Save(auiPathingID);
    bSuccess = bSuccess && arCallback.Save(*pStorage);
    return bSuccess ? BSContainer::kContinue : BSContainer::kStop;
}
}   // namespace ns_GameScript_SavePathingCallbackFunctor_operator_call

// @f4 0x141341440
namespace ns_BSTEventSink_BSPathEvent_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

struct BSPathEvent;

// src: RTTI (BSTEventSink<BSPathEvent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class BSTEventSink
{
public:
	virtual ~BSTEventSink() {}

	void* BSTEventSink_BSPathEvent_scalar_deleting_dtor(unsigned int flags);
};

template <>
void* BSTEventSink<BSPathEvent>::BSTEventSink_BSPathEvent_scalar_deleting_dtor(unsigned int flags)
{
	this->BSTEventSink::~BSTEventSink();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSTEventSink_BSPathEvent_scalar_deleting_dtor

// @f4 0x141341490
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptPathingCallbackMgr {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
    void* m18; // +0x18
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptPathingCallbackMgr(Object* apArg1, int apArg2)
{
    apArg1->m18 = 0;
    if (apArg1->m10 != 0)
    {
        Object2* value = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m8) == 0)
        {
            value->vf0(1);
        }
    }
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSGameScriptPathingCallbackMgr

// @f4 0x141341510
namespace ns_GameScript_PathingCallbackMgr_scalar_deleting_dtor {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    unsigned char m20; // +0x20
};

struct Object2
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

extern Object2* BSTSingletonSDMBase_pinstanceS_285;
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTEventSink_BSPathEvent_vftable[];
extern unsigned char GameScript_PathingCallbackMgr_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_316;
void* BSTScatterTableBase_dtor_BGSGameScriptPathingCallbackMgr(void*);
void* BSTEventSource_BSPathEvent_UnregisterSink(void*, void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* GameScript_PathingCallbackMgr_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = GameScript_PathingCallbackMgr_vftable;
    if (BSTSingletonSDMBase_pinstanceS_285 != 0)
    {
        BSTEventSource_BSPathEvent_UnregisterSink(&BSTSingletonSDMBase_pinstanceS_285->m10, apArg1);
    }
    BSTScatterTableBase_dtor_BGSGameScriptPathingCallbackMgr(&apArg1->m20);
    apArg1->m0 = BSTEventSink_BSPathEvent_vftable;
    BSTSingletonSDMBase_pinstanceS_316 = 0;
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_GameScript_PathingCallbackMgr_scalar_deleting_dtor

// @f4 0x1413415b0
namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_Add {
struct BSTEventSinkBSPathEvent;  // BSTEventSink<BSPathEvent>

// BSTArray<BSTEventSink<BSPathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSPathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(BSTEventSinkBSPathEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkBSPathEventPtrArray::Add(BSTEventSinkBSPathEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkBSPathEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkBSPathEvent**>(data)[index]) BSTEventSinkBSPathEvent*(item);
    }
    return index;
}
}   // namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_Add

// @f4 0x141341610
namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_AddUninitialized {
struct BSTEventSinkBSPathEvent;  // BSTEventSink<BSPathEvent>

// BSTArray<BSTEventSink<BSPathEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSPathEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTEventSinkBSPathEventPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTEventSinkBSPathEvent*));
}
}   // namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141341650
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptPathingCallbackMgr {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_BGSGameScriptPathingCallbackMgr(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 32;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSGameScriptPathingCallbackMgr

// @f4 0x141341740
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptPathingCallbackMgr {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptPathingCallbackMgr(void*, void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSGameScriptPathingCallbackMgr

// @f4 0x1413417f0
namespace ns_BSTHashMapBase_GetAt_u_int_GameScript_Internal_LatentPathingCallback {
// BSTHashMapBase_GetAt_u_int_GameScript_Internal_LatentPathingCallback: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSGameScriptPathingCallbackMgr(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner
{
	void*           vtbl;   // 00
	Table table;  // 08

	void BSTHashMapBase_GetAt_u_int_GameScript_Internal_LatentPathingCallback(const uint32_t& a_key, void* a_value);
};
void Owner::BSTHashMapBase_GetAt_u_int_GameScript_Internal_LatentPathingCallback(const uint32_t& a_key, void* a_value)
{
	Table* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSGameScriptPathingCallbackMgr(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTHashMapBase_GetAt_u_int_GameScript_Internal_LatentPathingCallback

// @f4 0x1413418a0
namespace ns_BSTScatterTableBase_GetAtImpl_u_int_GameScript_Internal_LatentPathingCallback {
// BSTScatterTableBase_GetAtImpl_u_int_GameScript_Internal_LatentPathingCallback: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_BGSGameScriptPathingCallbackMgr(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_u_int_GameScript_Internal_LatentPathingCallback(const uint32_t& a_key, void* a_value);
};

void Table::BSTScatterTableBase_GetAtImpl_u_int_GameScript_Internal_LatentPathingCallback(const uint32_t& a_key, void* a_value)
{
	Table* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_BGSGameScriptPathingCallbackMgr(t->entries, hash, a_key, a_value);
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_u_int_GameScript_Internal_LatentPathingCallback

// @f4 0x1413418f0
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptPathingCallbackMgr {
struct Entry {
    uint64_t u0, u8, u10;
    Entry* next;
};
struct Table {
    uint32_t u0;
    uint32_t cap;
    uint32_t freeCount;
    uint32_t cursor;
};
Entry* BSTScatterTableKernel_GetNewEntry_BGSGameScriptPathingCallbackMgr(Table* t, Entry* entries) {
    Entry* found = 0;
    if (t->freeCount) {
        uint32_t mask = t->cap - 1;
        do {
            t->cursor = (t->cursor - 1) & mask;
            Entry* e = &entries[t->cursor];
            if (!e->next) {
                found = e;
            }
        } while (!found);
        t->freeCount--;
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSGameScriptPathingCallbackMgr

// @f4 0x141341940
namespace ns_BSTScatterTableKernel_GetOccupied_BGSGameScriptPathingCallbackMgr {
// An entry in the scanned table: four qwords, the last one holding a handle.
// src: reasoned from the 0x20-byte stride and the qword test at offset 0x18.
struct ScanEntry {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t handle;
};

// Returns the first entry in [begin, end) with a nonzero handle, or end.
// src: reasoned from the table walk and the handle-field test.
ScanEntry* FindFirstMarkedEntry(ScanEntry* begin, ScanEntry* end) {
    uint64_t h;
    do {
        if (begin >= end) {
            break;
        }
        h = begin->handle;
        if (h != 0) {
            break;
        }
        ++begin;
    } while (h == 0);
    return begin;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_BGSGameScriptPathingCallbackMgr

// @f4 0x141341960
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptPathingCallbackMgr {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptPathingCallbackMgr(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptPathingCallbackMgr

// @f4 0x141341980
namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptPathingCallbackMgr_2 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
};

extern "C" uint64_t BSTScatterTableKernel_HashToEntry_BGSGameScriptPathingCallbackMgr_2(TargetStruct* self, uint64_t base, uint32_t mask)
{
    uint32_t val = self->unk04;
    val -= 1;
    uint64_t result = static_cast<uint64_t>(val & mask);
    result <<= 5;
    result += base;

    return result;
}
}   // namespace ns_BSTScatterTableKernel_HashToEntry_BGSGameScriptPathingCallbackMgr_2

// @f4 0x1413419a0
namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptPathingCallbackMgr {
// Maps an index onto this ring's live slot range (wrap size stored at +0x04).
unsigned int BSTScatterTableKernel_HashToIndex_BGSGameScriptPathingCallbackMgr(unsigned int* ring, unsigned int index)
{
    return (ring[1] - 1) & index;
}
}   // namespace ns_BSTScatterTableKernel_HashToIndex_BGSGameScriptPathingCallbackMgr

// @f4 0x1413419b0
namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptPathingCallbackMgr {
struct Entry20
{
	void* pA;
	void* pB;
	void* pC;
	void* pD;
};

void BSTScatterTableKernel_InitializeTable_BGSGameScriptPathingCallbackMgr(char* apThis, Entry20* apEntries)
{
	if (!apEntries)
		return;
	for (int i = *reinterpret_cast<int*>(apThis + 4); i; --i, ++apEntries)
		apEntries->pD = 0;
}
}   // namespace ns_BSTScatterTableKernel_InitializeTable_BGSGameScriptPathingCallbackMgr

// @f4 0x1413419d0
namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_MoveItems {
// BSTArray<char*, BSTArrayHeapAllocator>
struct CharPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// Moves count items from srcIndex to destIndex inside the block.
void BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_MoveItems(CharPtrArray* array, uint32_t destIndex, uint32_t srcIndex, uint32_t count)
{
    array->MoveItems(array->data, destIndex, srcIndex, count, sizeof(char*));
}
}   // namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_MoveItems

// @f4 0x141341a00
namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_GameScript_Internal_LatentPathingCallback {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_u_int_GameScript_Internal_LatentPathingCallback()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_u_int_GameScript_Internal_LatentPathingCallback

// @f4 0x141341a10
namespace ns_BSTSingletonSDMBase_QInitialized_BGSGameScriptPathingCallbackMgr {
extern void* BSTSingletonSDMBase_pinstanceS_285;

bool BSTSingletonSDMBase_QInitialized_BGSGameScriptPathingCallbackMgr()
{
    return BSTSingletonSDMBase_pinstanceS_285 != 0;
}
}   // namespace ns_BSTSingletonSDMBase_QInitialized_BGSGameScriptPathingCallbackMgr

// @f4 0x141341a20
namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptPathingCallbackMgr {
extern char BSTSingletonSDMBase_pinstanceS_316;

class BGSProcedureRangeExecState
{
public:
    const void* BSTSingletonSDMBase_QInstancePtr_BGSGameScriptPathingCallbackMgr() const;
};

const void* BGSProcedureRangeExecState::BSTSingletonSDMBase_QInstancePtr_BGSGameScriptPathingCallbackMgr() const
{
    return &BSTSingletonSDMBase_pinstanceS_316;
}
}   // namespace ns_BSTSingletonSDMBase_QInstancePtr_BGSGameScriptPathingCallbackMgr

// @f4 0x141341a30
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptPathingCallbackMgr {
void* BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptPathingCallbackMgr(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSGameScriptPathingCallbackMgr

// @f4 0x141341a40
namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptPathingCallbackMgr {
void* BSTScatterTableEntry_QKey_BGSGameScriptPathingCallbackMgr(void* value)
{
    return value;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSGameScriptPathingCallbackMgr

// @f4 0x141341a50
namespace ns_BSTHashMapBase_QSize_BGSGameScriptPathingCallbackMgr {
struct Obj {
    char m_pad_0x0[0xc];
    int m_a;
    int m_b;
};
int BSTHashMapBase_QSize_BGSGameScriptPathingCallbackMgr(Obj* self) { return self->m_a - self->m_b; }
}   // namespace ns_BSTHashMapBase_QSize_BGSGameScriptPathingCallbackMgr

// @f4 0x141341a60
namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptPathingCallbackMgr {
struct Record
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
};
unsigned int BSTScatterTableBase_QSizeImpl_BGSGameScriptPathingCallbackMgr(const Record* record)
{
    return record->unk04 - record->unk08;
}
}   // namespace ns_BSTScatterTableBase_QSizeImpl_BGSGameScriptPathingCallbackMgr

// @f4 0x141341a70
namespace ns_GameScript_SavePathingCallbackFunctor_QSuccess {
unsigned char GameScript_SavePathingCallbackFunctor_QSuccess(const unsigned char* value)
{
    return *value;
}
}   // namespace ns_GameScript_SavePathingCallbackFunctor_QSuccess

// @f4 0x141341a80
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptPathingCallbackMgr {
extern char BSTScatterTableKernel_deadbeef_291;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptPathingCallbackMgr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptPathingCallbackMgr() const
{
    return &BSTScatterTableKernel_deadbeef_291;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSGameScriptPathingCallbackMgr

// @f4 0x141341a90
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptPathingCallbackMgr {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptPathingCallbackMgr(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSGameScriptPathingCallbackMgr

// @f4 0x141341aa0
namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptPathingCallbackMgr {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_BGSGameScriptPathingCallbackMgr(UnkObject* self) {
    return &self->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSGameScriptPathingCallbackMgr

// @f4 0x141341ab0
namespace ns_BSTEventSource_BSPathEvent_RegisterSink {
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

static inline void LockSpinLock(BSSpinLock& lock, const char* name = nullptr) {
    BSSpinLock_Lock(&lock, name);
}

static inline void UnlockSpinLock(BSSpinLock& lock) {
    lock.Unlock();
}

template <class T>
class BSTArray : public BSTArrayHeapAllocator {
public:
    BSTArrayBase base;

    static const uint32_t kInvalidIndex = 0xFFFFFFFFu;

    T* Data() const {
        return static_cast<T*>(data);
    }

    uint32_t Find(const T& value) const {
        uint32_t found = kInvalidIndex;
        uint32_t count = base.size;
        for (uint32_t i = 0; i < count && found == kInvalidIndex; ++i) {
            if (Data()[i] == value) {
                found = i;
            }
        }
        return found;
    }

    void Push(const T& value) {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t idx = base.AddUninitialized(functor, capacity, sizeof(T));
        if (idx != kInvalidIndex) {
            T* slot = Data() + idx;
            if (slot != nullptr) {
                ::new (slot) T(value);
            }
        }
    }

    void RemoveFast(uint32_t index, uint32_t removeCount = 1) {
        uint32_t count = base.size;
        uint32_t tailCount = count - index - removeCount;
        uint32_t moveCount = (tailCount < removeCount) ? tailCount : removeCount;
        base.MoveItems(data, index, count - moveCount, moveCount, sizeof(T));
        base.size -= removeCount;
    }
};

struct BSTEventSink;

// BSTEventSource<T>  // src: modding community
class BSTEventSource {
public:
    BSSpinLock lock;
    BSTArray<BSTEventSink*> sinks;
    BSTArray<BSTEventSink*> pendingRegisters;
    BSTArray<BSTEventSink*> pendingUnregisters;
    uint8_t notifying;

    // BSTEventSource<T>::RegisterSink instantiation; exact owner unverified
    void RegisterSink(BSTEventSink* sink);
};

void BSTEventSource::RegisterSink(BSTEventSink* sink) {
    if (!sink) {
        return;
    }

    LockSpinLock(lock);

    if (notifying > 0) {
        if (pendingRegisters.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            pendingRegisters.Push(sink);
        }
    } else {
        if (sinks.Find(sink) == BSTArray<BSTEventSink*>::kInvalidIndex) {
            sinks.Push(sink);
        }
    }

    uint32_t unregIdx = pendingUnregisters.Find(sink);
    if (unregIdx != BSTArray<BSTEventSink*>::kInvalidIndex) {
        pendingUnregisters.RemoveFast(unregIdx);
    }

    UnlockSpinLock(lock);
}
}   // namespace ns_BSTEventSource_BSPathEvent_RegisterSink

// @f4 0x141341c60
namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_u_int_u_int_u_int(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr
{
    unsigned int key;
    unsigned int pad04;
    void* value;
    void* value2;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* next;
};

struct Table_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* entries;
};

void BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr_2(Table_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* table, Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* source);

void BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr(Table_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* entries = (Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr_2(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr

// @f4 0x141341d70
namespace ns_BSTHashMapBase_Remove_BGSGameScriptPathingCallbackMgr {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

struct UnkOwner
{
    uint64_t unk00;
    UnkMap map;  // 08
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* a_hash, uint32_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptPathingCallbackMgr(UnkMap* a_map, void* a_entries, uint32_t a_hash, const uint32_t* a_key, bool* a_result);

bool BSTHashMapBase_Remove_BGSGameScriptPathingCallbackMgr(UnkOwner* a_this, const uint32_t* a_key)
{
    UnkMap* map = &a_this->map;
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *a_key, 0);
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptPathingCallbackMgr(map, map->entries, hash, a_key, &result);
}
}   // namespace ns_BSTHashMapBase_Remove_BGSGameScriptPathingCallbackMgr

// @f4 0x141341dc0
namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptPathingCallbackMgr {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptPathingCallbackMgr(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove_BGSGameScriptPathingCallbackMgr(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptPathingCallbackMgr(self, a, b, c, scratch);
}
}   // namespace ns_BSTScatterTableKernel_Remove_BGSGameScriptPathingCallbackMgr

// @f4 0x141341de0
namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_RemoveFast {
void BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_RemoveFast(void* storage, uint32_t first, uint32_t count)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);
    const uint32_t remaining = array->elements.size - first - count;
    const uint32_t moved = remaining < count ? remaining : count;
    array->elements.MoveItems(array->allocator.data, first, array->elements.size - moved,
                              moved, 8);
    array->elements.size -= count;
}
}   // namespace ns_BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_RemoveFast

// @f4 0x141341e40
namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptPathingCallbackMgr {
struct UnkMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* out, uint32_t key, uint32_t seed);
void* BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptPathingCallbackMgr(UnkMap* map, void* entries, uint32_t hash, const uint32_t* key, bool* found);

void* BSTScatterTableBase_RemoveImpl_BGSGameScriptPathingCallbackMgr(UnkMap* map, const uint32_t* key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, *key, 0);
    bool found;
    return BSTScatterTableKernel_ConditionalRemoveAt_BGSGameScriptPathingCallbackMgr(map, map->entries, hash, key, &found);
}
}   // namespace ns_BSTScatterTableBase_RemoveImpl_BGSGameScriptPathingCallbackMgr

// @f4 0x141341ea0
namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr_2 {
struct SetEntry
{
    uint32_t key;
    uint64_t data[2];
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr_2(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr_2

// @f4 0x141342030
namespace ns_BSTScatterTableBase_SetAtImpl_u_int_GameScript_Internal_LatentPathingCallback {
// A hash map whose entry table sits at +0x20.
struct HashMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_u_int_u_int_u_int(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr(HashMap* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr(HashMap* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int_u_int(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_u_int_GameScript_Internal_LatentPathingCallback(HashMap* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_BGSGameScriptPathingCallbackMgr(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_BGSGameScriptPathingCallbackMgr(map);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_u_int_GameScript_Internal_LatentPathingCallback

// @f4 0x141342150
namespace ns_BSTEventSource_BSPathEvent_UnregisterSink {
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// A BSTArray of pointers: heap block, then the count.
struct SinkArray : BSTArrayHeapAllocator, BSTArrayBase
{
    uint32_t Find(void* item) const
    {
        uint32_t index = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && index == 0xFFFFFFFF; ++i)
        {
            if (static_cast<void**>(data)[i] == item)
                index = i;
        }
        return index;
    }

    void RemoveAt(uint32_t index)
    {
        uint32_t after = size - index - 1;
        uint32_t count = after < 1 ? after : 1;
        MoveItems(data, index, size - count, count, sizeof(void*));
        --size;
    }
};

// Event source: lock, the sinks, sinks added and removed while an event is being sent, and the "sending" flag.
struct EventSinkLists
{
    BSSpinLock lock;
    SinkArray sinks;
    SinkArray pendingRegisters;
    SinkArray pendingUnregisters;
    uint8_t notifying;
};

void BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_RemoveFast(SinkArray* list, uint32_t index, uint32_t count);

// Removes a sink (or queues the removal while an event is being sent) and drops it from the pending additions.
void BSTEventSource_BSPathEvent_UnregisterSink(EventSinkLists* source, void* sink)
{
    if (!sink)
        return;
    BSSpinLock_Lock(&source->lock, 0);
    if (source->notifying > 0)
    {
        SinkArray* list = &source->pendingUnregisters;
        if (source->pendingUnregisters.Find(sink) == 0xFFFFFFFF)
        {
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(list);
            uint32_t slotIndex = list->AddUninitialized(functor, list->capacity, sizeof(void*));
            if (slotIndex != 0xFFFFFFFF)
            {
                void** slot = &static_cast<void**>(list->data)[slotIndex];
                if (slot)
                    *slot = sink;
            }
        }
    }
    else
    {
        SinkArray* list = &source->sinks;
        uint32_t found = list->Find(sink);
        if (found != 0xFFFFFFFF)
            BSTArray_BSTEventSink_BSPathEvent_BSTArrayHeapAllocator_RemoveFast(list, found, 1);
    }
    uint32_t index = source->pendingRegisters.Find(sink);
    if (index != 0xFFFFFFFF)
        source->pendingRegisters.RemoveAt(index);
    uint32_t count = source->lock.lockCount;
    if (count - 1 == 0)
    {
        source->lock.owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&source->lock.lockCount, 0, count);
    }
    else
    {
        _InterlockedDecrement((long*)&source->lock.lockCount);
    }
}
}   // namespace ns_BSTEventSource_BSPathEvent_UnregisterSink

// @f4 0x142ad3f30
namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptPathingCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_ctor_char(&sBaseObjectNameC_BGSGameScriptPathingCallbackMgr, "ScriptObject");
    atexit_atonexit(atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142ad3f60
namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr {
extern BSFixedString sEmptyStateNameC_BGSGameScriptPathingCallbackMgr;
extern const char string_2[];  // ""

void BSFixedString_ctor_char(BSFixedString* string, const char* text);
int atexit_atonexit(void (*function)());
void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr();

// Dynamic initializer: sets the global string to the empty string and registers its release at exit.
void init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_ctor_char(&sEmptyStateNameC_BGSGameScriptPathingCallbackMgr, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142ad3f90
namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptPathingCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_ctor_char(&sSelfVarNameC_BGSGameScriptPathingCallbackMgr, "self");
    atexit_atonexit(atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142ad3fc0
namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptPathingCallbackMgr;

void BSFixedString_ctor_char(BSFixedString* string, const char* value);
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr();
int atexit_atonexit(void (*cleanup)());

void init_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_ctor_char(&sStateVarNameC_BGSGameScriptPathingCallbackMgr, "::State");
    atexit_atonexit(atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142ad3ff0
namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr {
extern unsigned char string_2[];
extern unsigned char sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr[];
void BSFixedString_ctor_char(void*, void*);
void atexit_atonexit(void (*)());
void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr();

void init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_ctor_char(sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr, string_2);
    atexit_atonexit(atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_init_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142bf7830
namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_BGSGameScriptPathingCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr.
void atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_dtor(&sBaseObjectNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sBaseObjectNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142bf7840
namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_BGSGameScriptPathingCallbackMgr;

void atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_dtor(&sEmptyStateNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sEmptyStateNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142bf7850
namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr {
class BSFixedString;
extern BSFixedString sSelfVarNameC_BGSGameScriptPathingCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr.
void atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_dtor(&sSelfVarNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sSelfVarNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142bf7860
namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr {
class BSFixedString;
extern BSFixedString sStateVarNameC_BGSGameScriptPathingCallbackMgr;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr.
void atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_dtor(&sStateVarNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sStateVarNameC_BGSGameScriptPathingCallbackMgr

// @f4 0x142bf7870
namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr;

void atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr);
}
}   // namespace ns_atexit_BSScript_Constants_sUngroupedPropertyGroupNameC_BGSGameScriptPathingCallbackMgr
