// Functions of game/ai/combat/CombatBehaviorUseCover in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <cstdint>
#include <stdint.h>

// @f4 0x1411d50b0
namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorUseCover {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());
void atexit_BSTSingletonImplicit_instance_CombatBehaviorUseCover();

// BSTArray<T> with the heap allocator.  src: shared header layout
struct SingletonArray {
    SingletonArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// one-time initialization state: 0 = not started, 1 = in progress, 2 = done; shared between threads.  src: reasoned
extern volatile long BSTSingletonImplicit_initBarrier_41;
extern uint32_t BSTSingletonImplicit_local_static_guard_47;
extern SingletonArray BSTSingletonImplicit_instance_41;

// src: reasoned name (thread-safe accessor of a function-static BSTArray singleton)
SingletonArray* GetSingletonArray()
{
    long state = BSTSingletonImplicit_initBarrier_41;
    if (state != 2) {
        state = _InterlockedCompareExchange(&BSTSingletonImplicit_initBarrier_41, 1, 0);
        if (state == 1) {
            uint32_t spins = 0;
            do {
                Sleep(spins < 10000 ? (++spins, 0) : 1);
                state = BSTSingletonImplicit_initBarrier_41;
            } while (state == 1);
        }
    }
    if (!(BSTSingletonImplicit_local_static_guard_47 & 1)) {
        BSTSingletonImplicit_local_static_guard_47 |= 1;
        BSTSingletonImplicit_instance_41.SingletonArray::SingletonArray();
        atexit_atonexit(atexit_BSTSingletonImplicit_instance_CombatBehaviorUseCover);
    }
    if (state == 0) {
        _mm_mfence();
        BSTSingletonImplicit_initBarrier_41 = 2;
    }
    return &BSTSingletonImplicit_instance_41;
}
}   // namespace ns_BSTSingletonImplicit_QInstance_CombatBehaviorUseCover

// @f4 0x1411d5210
namespace ns_CombatPathRequest_Queue_CombatBehaviorUseCover {
struct RefTarget;
struct Holder {
    RefTarget* target;
};

extern "C" void* BSTSingletonSDMBase_pinstanceS_112;
extern "C" bool CombatPathManager_QueuePath(void* a1, void* a2, RefTarget** a3);
extern "C" long _InterlockedIncrement(volatile long* addend);
extern "C" long _InterlockedDecrement(volatile long* addend);

struct RefTarget {
    volatile long refCount;   // +8 (vtable pointer is implicit at +0)
    virtual void Release(int destroy) = 0;
};

struct RefPtr {
    RefTarget* ptr;
    RefPtr(RefTarget* p);
    ~RefPtr();
};

inline RefPtr::RefPtr(RefTarget* p) : ptr(p)
{
    if (ptr)
        _InterlockedIncrement(&ptr->refCount);
}

inline RefPtr::~RefPtr()
{
    RefTarget* p = ptr;
    if (p) {
        if (_InterlockedDecrement(&p->refCount) == 0)
            p->Release(1);
    }
}

bool CombatPathRequest_Queue_CombatBehaviorUseCover(Holder* self, void* arg2)
{
    RefPtr tmp(self->target);
    bool result = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, arg2, &tmp.ptr);
    return result;
}
}   // namespace ns_CombatPathRequest_Queue_CombatBehaviorUseCover

// @f4 0x1411d5260
namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorUseCover(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 208);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover

// @f4 0x1411d52c0
namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover_2 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorUseCover_2(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 152);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover_2

// @f4 0x1411d5320
namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover_3 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorUseCover_3(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 120);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover_3

// @f4 0x1411d5380
namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover_4 {
extern "C" {
uint8_t CombatPathManager_QueuePath(void* mgr, void* self, void** out);
extern void* BSTSingletonSDMBase_pinstanceS_112;
}

uint8_t CombatPathT_QueueRequest_CombatBehaviorUseCover_4(uint8_t* self)
{
    void* p = *reinterpret_cast<void**>(self + 64);
    if (p) {
        _InterlockedIncrement(static_cast<long*>(p) + 2);
    }
    uint8_t res = CombatPathManager_QueuePath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
    void* q = p;
    if (q && _InterlockedDecrement(static_cast<long*>(q) + 2) == 0) {
        typedef void (*Dtor)(void*, uint32_t);
        (*reinterpret_cast<Dtor**>(q))[0](q, 1);
    }
    return res;
}
}   // namespace ns_CombatPathT_QueueRequest_CombatBehaviorUseCover_4

// @f4 0x1411d5420
namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_SaveGame {
extern "C" void RandomChanceChildSelector_SaveGame(void* self);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct Buf {
    uint8_t unk00[8];
    uint8_t* data;
    uint32_t capacity;
    uint32_t unk14;
};

extern "C" void CombatBehaviorFallbackSelector_RandomChanceChildSelector_SaveGame(Cls* self, Buf* buf)
{
    RandomChanceChildSelector_SaveGame(&self->unk04);
    uint32_t value = self->unk08;
    uint32_t newCount = buf->unk14 + 4;
    if (newCount > buf->capacity) {
        BGSSaveGameBuffer_ExpandBuffer(buf, newCount);
    }
    uint32_t pos = buf->unk14;
    uint8_t* data = buf->data;
    *reinterpret_cast<uint32_t*>(data + pos) = value;
    buf->unk14 = newCount;
}
}   // namespace ns_CombatBehaviorFallbackSelector_RandomChanceChildSelector_SaveGame

// @f4 0x1411d5480
namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_SaveGame {
// Table that holds a base pointer and a 32-bit element index at 0x120.
struct LookupSource
{
    void* unk000;   // 0x000
    void* unk008;   // 0x008
    void* unk010;   // 0x010
    void* unk018;   // 0x018
    void* unk020;   // 0x020
    void* unk028;   // 0x028
    void* unk030;   // 0x030
    void* unk038;   // 0x038
    void* unk040;   // 0x040
    void* unk048;   // 0x048
    void* unk050;   // 0x050
    void* unk058;   // 0x058
    void* unk060;   // 0x060
    void* unk068;   // 0x068
    void* unk070;   // 0x070
    void* unk078;   // 0x078
    void* unk080;   // 0x080
    void* unk088;   // 0x088
    void* unk090;   // 0x090
    void* unk098;   // 0x098
    void* unk0a0;   // 0x0a0
    void* unk0a8;   // 0x0a8
    void* unk0b0;   // 0x0b0
    void* unk0b8;   // 0x0b8
    void* unk0c0;   // 0x0c0
    void* unk0c8;   // 0x0c8
    void* unk0d0;   // 0x0d0
    void* unk0d8;   // 0x0d8
    void* unk0e0;   // 0x0e0
    void* unk0e8;   // 0x0e8
    void* unk0f0;   // 0x0f0
    void* unk0f8;   // 0x0f8
    void* unk100;   // 0x100
    void* unk108;   // 0x108
    void* unk110;   // 0x110
    void* unk118;   // 0x118
    uint32_t unk120;   // 0x120
};

// Consumes one element of the table together with the caller's argument.
void CombatBehaviorContextCover_SaveGame(void* element, void* arg);

// Resolves the source's element and forwards it.
void CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_SaveGame(void* unused, LookupSource* source, void* arg)
{
    CombatBehaviorContextCover_SaveGame(static_cast<char*>(source->unk000) + source->unk120, arg);
}
}   // namespace ns_CombatBehaviorTreeCreateContextNode_CombatBehaviorContextCover_SaveGame

// @f4 0x1411d54a0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover

// @f4 0x1411d54b0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_2 {
extern "C" void RandomChanceChildSelector_SaveGame(void* self, void* src);
extern "C" void BGSSaveGameBuffer_ExpandBuffer(void* self, uint32_t count);

struct Cls {
    uint8_t unk00[0x08];
    void* data;
    uint32_t unk10;
    uint32_t size;
};

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_2(void* self, Cls* src, Cls* dst)
{
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(src) + 0x120);
    uint8_t* base = static_cast<uint8_t*>(*reinterpret_cast<void**>(src)) + offset;
    RandomChanceChildSelector_SaveGame(base + 4, dst);
    uint32_t value = *reinterpret_cast<uint32_t*>(base + 8);
    uint32_t newSize = dst->size + 4;
    if (newSize > dst->unk10) {
        BGSSaveGameBuffer_ExpandBuffer(dst, newSize);
    }
    uint32_t pos = dst->size;
    *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(dst->data) + pos) = value;
    dst->size = newSize;
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_2

// @f4 0x1411d5510
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_SaveGame {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_SaveGame(void* self, void* arg2, void* arg3)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg2)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;
    AITimer_SaveGame(obj + 4, arg3);
    AITimer_SaveGame(obj + 0xC, arg3);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorAttackFromCover_SaveGame

// @f4 0x1411d5560
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_3 {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_3(void* self, void* arg2, void* arg3)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(arg2)));
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;
    AITimer_SaveGame(obj + 4, arg3);
    AITimer_SaveGame(obj + 0xC, arg3);
    void* value = *reinterpret_cast<void**>(obj + 0x18);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, value);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_3

// @f4 0x1411d55b0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_4 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void AITimer_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_4(Context* context, Blob* blob, Arg* arg)
{
    AITimer_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_4

// @f4 0x1411d55d0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_5 {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorChangeCoverPosition_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_5(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorChangeCoverPosition_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_5

// @f4 0x1411d55f0
namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_6 {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_6()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_SaveGame_CombatBehaviorUseCover_6

// @f4 0x1411d5600
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverAdvance_SaveGame

// @f4 0x1411d5620
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverFlank_SaveGame

// @f4 0x1411d5640
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_SaveGame {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCoverPairedRush {
public:
    CombatObject* combatObject00;
    AITimer aiTimer08;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverPairedRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverPairedRush>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorCoverPairedRush* object = thread->GetObject<CombatBehaviorCoverPairedRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject00);
    object->aiTimer08.AITimer_SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverPairedRush_SaveGame

// @f4 0x1411d5680
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_SaveGame {
// src: RTTI (class key)
class BGSSaveGameBuffer {
};

// A save buffer for one form.  src: RTTI
class BGSSaveFormBuffer : public BGSSaveGameBuffer {
};

// src: RTTI (class key)
class BGSLoadGameBuffer;

// class key unknown (no RTTI)
class AITimer {
public:
    // AITimer::SaveGame  // src: modding community (Buffout 4 PDB)
    void AITimer_SaveGame(BGSSaveGameBuffer* buffer);

    uint8_t data[0x8];  // src: reasoned (the gap to the next field)
};

// src: RTTI (class key)
class CombatObject;
// class key unknown (no RTTI)
class CombatObjectSaveLoadManager;
// class key unknown (no RTTI)
class CombatObjectSharedSaveLoadManager;
// src: RTTI (class key)
class CombatSharedObject;

// Saves and loads combat objects by id.  src: modding community (Buffout 4 PDB)
template <class Object, class Manager, class SaveBuffer, class LoadBuffer>
class CombatObjectT;

template <>
class CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatObject,CombatObjectSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(BGSSaveGameBuffer* buffer, CombatObject* object);
};

template <>
class CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer> {
public:
    // CombatObjectT<CombatSharedObject,CombatObjectSharedSaveLoadManager,BGSSaveGameBuffer,BGSLoadGameBuffer>::Save  // src: modding community (Buffout 4 PDB)
    static void Save(BGSSaveGameBuffer* buffer, CombatSharedObject* object);
};

// A combat behavior's working memory: a byte stack of per-node data.  src: modding community (Buffout 4 PDB)
class CombatBehaviorStack {
public:
    uint8_t* buffer;
    uint32_t capacity;
    uint32_t size;
};

// One running behavior tree.  src: RTTI
class CombatBehaviorThread {
public:
    CombatBehaviorStack stack;
    uint8_t pad010[0x110];
    // Stack offset of the current node's object.  src: reasoned
    uint32_t objectOffset;

    template <class T>
    T* GetObject() { return reinterpret_cast<T*>(stack.buffer + objectOffset); }
};

// class key unknown (no RTTI)
class CombatBehaviorCoverRush {
public:
    CombatObject* combatObject00;
    CombatSharedObject* combatSharedObject08;
    AITimer aiTimer10;
};

// The part of a behavior tree node that knows T.  src: RTTI
template <class T>
class CombatBehaviorTreeNodeObjectBase {
public:
    void SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer);
};

// Saves the current CombatBehaviorCoverRush's state.  src: modding community (Buffout 4 PDB)
template <>
void CombatBehaviorTreeNodeObjectBase<CombatBehaviorCoverRush>::SaveGame(CombatBehaviorThread* thread, BGSSaveFormBuffer* buffer)
{
    CombatBehaviorCoverRush* object = thread->GetObject<CombatBehaviorCoverRush>();
    CombatObjectT<CombatObject, CombatObjectSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(buffer, object->combatObject00);
    CombatObjectT<CombatSharedObject, CombatObjectSharedSaveLoadManager, BGSSaveGameBuffer, BGSLoadGameBuffer>::Save(buffer, object->combatSharedObject08);
    object->aiTimer10.AITimer_SaveGame(buffer);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorCoverRush_SaveGame

// @f4 0x1411d56d0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorFindCover_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorFindCover_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorFindCover_SaveGame

// @f4 0x1411d56f0
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_SaveGame {
// Does nothing (an empty override or callback).
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_SaveGame()
{
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorIgnoreFailure_SaveGame

// @f4 0x1411d5700
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_SaveGame {
struct Context;
struct Arg;

// A block with a base pointer and a stored offset at +0x120.  src: reasoned name
struct Blob {
    char* base;
    char unknown008[0x118];
    uint32_t offset;
};

void CombatBehaviorSequence_SaveGame(char* data, Arg* arg);

// Passes the data at the blob's stored offset on.
void CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_SaveGame(Context* context, Blob* blob, Arg* arg)
{
    CombatBehaviorSequence_SaveGame(blob->base + blob->offset, arg);
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorLoop_SaveGame

// @f4 0x1411d5720
namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_SaveGame {
extern "C" void AITimer_SaveGame(void* self, void* arg);
extern "C" void CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(void* self, void* arg);

extern "C" void CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_SaveGame(void* self, void* arg2, void* arg3)
{
    uint8_t* base = *reinterpret_cast<uint8_t**>(arg2);
    uint32_t offset = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(arg2) + 0x120);
    uint8_t* obj = base + offset;

    AITimer_SaveGame(obj + 0x18, arg3);
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, *reinterpret_cast<void**>(obj + 0x10));
    CombatObjectT_Save_BGSSaveGameBuffer_CombatObject(arg3, *reinterpret_cast<void**>(obj + 0x8));
}
}   // namespace ns_CombatBehaviorTreeNodeObjectBase_CombatBehaviorWaitBehindCover_SaveGame

// @f4 0x1411d5770
namespace ns_CombatPathRequest_SaveGame_CombatBehaviorUseCover {
struct RefCounted {
    virtual void* DeleteThis(uint32_t flags);
    long refCount;
};

struct Handler;

struct HandlerVtable {
    void* slots[12];
    void (*invoke)(Handler* handler, RefCounted** reference);
};

struct Handler {
    const HandlerVtable* vtable;
    uint8_t pad[8];
};

struct Holder {
    RefCounted* reference;
};

void PathingStreamSaveGame_ctor(Handler* handler);
void PathingStreamSaveGame_dtor(Handler* handler);

// Builds a handler and invokes it with a counted reference to the holder's object.
void CombatPathRequest_SaveGame_CombatBehaviorUseCover(Holder* holder)
{
    Handler handler;
    PathingStreamSaveGame_ctor(&handler);
    RefCounted* reference = holder->reference;
    if (reference)
        _InterlockedIncrement(&reference->refCount);
    handler.vtable->invoke(&handler, &reference);
    RefCounted* object = reference;
    if (object) {
        if (_InterlockedDecrement(&object->refCount) == 0)
            object->DeleteThis(1);
    }
    PathingStreamSaveGame_dtor(&handler);
}
}   // namespace ns_CombatPathRequest_SaveGame_CombatBehaviorUseCover

// @f4 0x1411d5890
namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover {
extern "C" {
void CombatSharedPathT_CombatCoveredPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorUseCover(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatCoveredPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(self + 208, arg);
    if (*reinterpret_cast<uint32_t*>(self + 184) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover

// @f4 0x1411d5960
namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover_2 {
extern "C" {
void CombatSharedPathT_CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorUseCover_2(uint8_t* self, void* arg)
{
    CombatSharedPathT_CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(self + 152, arg);
    if (*reinterpret_cast<uint32_t*>(self + 128) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover_2

// @f4 0x1411d5a30
namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover_3 {
// The covered combat path's save step: writes the path's own data, then the
// destination block, and for pathing format 8 also hands the pathing object
// that belongs to this path to a save-game stream wrapper.
// src: RTTI (?$CombatPathT@VCombatCoveredPath@@V?$CombatPathRequestGeneric@VCombatPathingGoalPolicyFindFlankCover@@VCombatPathingSearchPolicyStandard@@@@VCombatPathDestinationNone@@,
// virtual function slot 3; slot 4 is the matching load).

class BSPathingStreamWrite;

// The destination block at +0x78 of the path.
// src: RTTI (the class's third template argument, CombatPathDestinationNone)
struct CombatPathDestination {
    void* target;       // +0x00 ref-counted target the destination save hands to the stream
    void* unk08;        // +0x08
    uint64_t unk10;     // +0x10
    float unk18;        // +0x18 written to the stream directly
    uint64_t unk20;     // +0x20 sub-object with its own save
};

// A stream writer that also remembers the write stream it serialises into.
// src: RTTI (??_7PathingStreamSaveGame@@6B@ over ??_7BSPathingStreamWrite@@6B@)
struct PathingStreamSaveGame {
    void** vtable;      // +0x00 ??_7PathingStreamSaveGame@@6B@
    void* stream;       // +0x08 the BSPathingStreamWrite it was made from
};

// A ref-counted pathing object held by the pathing manager.
// src: reasoned (the object the manager keeps per combat path)
struct PathingObject {
    long refCount;      // +0x00

    void Release();
};

void BSPathingSolution_dtor(PathingObject* object);
void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
void MemoryManager_Deallocate(void* manager, void* object, bool aligned);

extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

// Drops one reference and frees the object with the heap guard once the count
// reaches zero.  src: reasoned (the release the neighbouring pathing code performs)
inline void PathingObject::Release()
{
    if (_InterlockedDecrement(&refCount) == 0) {
        BSPathingSolution_dtor(this);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
    }
}

// The covered combat path.  src: RTTI (??_7?$CombatPathT@VCombatCoveredPath@@...@@6B@)
class CombatPathT {
public:
    void Save(BSPathingStreamWrite* stream);

private:
    void* vtable;                       // +0x00
    uint64_t unk08;                     // +0x08
    uint32_t unk10;                     // +0x10
    uint32_t unk14;                     // +0x14
    uint32_t unk18;                     // +0x18
    uint32_t unk1C;                     // +0x1C
    void* unk20;                        // +0x20
    uint64_t unk28;                     // +0x28
    void* unk30;                        // +0x30
    uint64_t unk38;                     // +0x38
    uint32_t mode;                      // +0x40 the path state; 8 asks for the pathing object
    uint32_t unk44;                     // +0x44
    void* unk48;                        // +0x48
    void* unk50;                        // +0x50
    void* unk58;                        // +0x58
    void* unk60;                        // +0x60
    void* unk68;                        // +0x68
    uint64_t unk70;                     // +0x70
    CombatPathDestination destination;  // +0x78
};

void CombatCoveredPath_SaveGame(CombatPathT* path, BSPathingStreamWrite* stream);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(CombatPathDestination* destination, BSPathingStreamWrite* stream);
void PathingStreamSaveGame_ctor(PathingStreamSaveGame* saveGame, BSPathingStreamWrite* stream);
void PathingStreamSaveGame_dtor(PathingStreamSaveGame* saveGame);
bool CombatPathManager_GetPath_CombatPath(void* manager, CombatPathT* path, PathingObject** object);

// The pathing manager.
extern void* BSTSingletonSDMBase_pinstanceS_112;

typedef void (*PathingSaveGameWrite)(PathingStreamSaveGame* saveGame, PathingObject** object);

void CombatPathT::Save(BSPathingStreamWrite* stream)
{
    CombatCoveredPath_SaveGame(this, stream);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(&this->destination, stream);

    if (this->mode != 8)
        return;

    PathingStreamSaveGame saveGame;
    PathingStreamSaveGame_ctor(&saveGame, stream);

    PathingObject* object = 0;
    CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, this, &object);
    // Slot 13 (+0x68) of the save-game stream hands the pathing object to the stream.
    ((PathingSaveGameWrite)saveGame.vtable[13])(&saveGame, &object);

    if (object)
        object->Release();

    PathingStreamSaveGame_dtor(&saveGame);
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover_3

// @f4 0x1411d5b00
namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover_4 {
extern "C" {
void CombatPath_SaveGame(void* p, void* arg);
void CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(void* p, void* arg);
void PathingStreamSaveGame_ctor(void* tmp, void* arg);
void CombatPathManager_GetPath_CombatPath(void* mgr, void* self, void** out);
void BSPathingSolution_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
void PathingStreamSaveGame_dtor(void* tmp);
extern void* BSTSingletonSDMBase_pinstanceS_112;
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void CombatPathT_SaveGame_CombatBehaviorUseCover_3(uint8_t* self, void* arg)
{
    CombatPath_SaveGame(self, arg);
    CombatPathRequestGeneric_SaveGame_CombatBehaviorUseCover(self + 64, arg);
    if (*reinterpret_cast<uint32_t*>(self + 20) == 8) {
        typedef void (*VFn)(void*, void**);
        VFn* tmp[2];
        PathingStreamSaveGame_ctor(tmp, arg);
        void* p = nullptr;
        CombatPathManager_GetPath_CombatPath(BSTSingletonSDMBase_pinstanceS_112, self, &p);
        tmp[0][0x68 / 8](tmp, &p);
        long* q = static_cast<long*>(p);
        if (q && _InterlockedDecrement(q) == 0) {
            BSPathingSolution_dtor(q);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, q, 0);
        }
        PathingStreamSaveGame_dtor(tmp);
    }
}
}   // namespace ns_CombatPathT_SaveGame_CombatBehaviorUseCover_4

// @f4 0x1411d5bd0
namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorUseCover {
// src: PDB 1.10.155

class BGSSaveGameBuffer;
extern "C" void BGSSaveGameBuffer_ExpandBuffer(BGSSaveGameBuffer* buf, uint32_t req);
extern "C" void CombatPathingRequest_SaveGame(const void* self, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingGoalPolicyFindCover_SaveGame(const void* goal, BGSSaveGameBuffer* buf);
extern "C" void CombatPathingSearchPolicyStandard_SaveGame(const void* search, BGSSaveGameBuffer* buf);

class BGSSaveGameBuffer {
public:
    uint8_t unk00[0x08];
    uint8_t* data;
    uint32_t capacity;
    uint32_t pos;
    __forceinline void WriteFloat(float v) {
        uint32_t nextPos = pos + sizeof(float);
        if (nextPos > capacity) {
            BGSSaveGameBuffer_ExpandBuffer(this, nextPos);
        }
        *reinterpret_cast<float*>(data + pos) = v;
        pos = nextPos;
    }
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t base[0x10];
    float dist;
    uint32_t unk14;
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingGoalPolicyFindCover_SaveGame(base, buf);
        buf->WriteFloat(dist);
    }
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t base[0x18];
    __forceinline void SaveGame(BGSSaveGameBuffer* buf) const {
        CombatPathingSearchPolicyStandard_SaveGame(base, buf);
    }
};

template <class GoalT, class SearchT>
class CombatPathingRequestGeneric {
public:
    uint8_t unk00[0x160];
    GoalT goalPolicy;
    SearchT searchPolicy;

    virtual void SaveGame_1411d5bd0(BGSSaveGameBuffer* buf) const;
};

template <>
void CombatPathingRequestGeneric<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyStandard>::SaveGame_1411d5bd0(BGSSaveGameBuffer* buf) const {
    CombatPathingRequest_SaveGame(this, buf);
    goalPolicy.SaveGame(buf);
    searchPolicy.SaveGame(buf);
}
}   // namespace ns_CombatPathingRequestGeneric_SaveGame_CombatBehaviorUseCover

// @f4 0x1411d5c50
namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorUseCover {
struct Stream {
    uint8_t field_00[0x14];
    uint32_t position;
};

struct Entry;

struct EntryVtable {
    void* slots_00[6];
    void (*write)(Entry* entry, Stream* stream, uintptr_t base);
};

struct Entry {
    EntryVtable* vtable;
    uint8_t field_08[8];
    uint32_t offset;
};

struct EntryList {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Entry** begin() { return static_cast<Entry**>(allocator.data); }
};

struct Owner;

EntryList* BSTSingletonImplicit_QInstance_CombatBehaviorUseCover(Owner* owner);
void* BSFixedString_QString(void* object);
void BGSSaveGameBuffer_SaveString(Stream* stream, void* value, int flag);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(Stream* stream);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int(Stream* stream, uint32_t count);
void BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(Stream* stream, uint32_t size, uint32_t mark);

// Writes every entry of the owner's list to a stream, bracketed by its element count.
void CombatStaticBlackboard_SaveGame_CombatBehaviorUseCover(Owner* owner, Stream* stream)
{
    EntryList* list = BSTSingletonImplicit_QInstance_CombatBehaviorUseCover(owner);
    BGSSaveGameBuffer_SaveVariableSizedValue_u_int(stream, list->base.size);
    for (uint32_t index = 0; index < list->base.size; ++index) {
        Entry* entry = list->begin()[index];
        BGSSaveGameBuffer_SaveString(stream, BSFixedString_QString(&entry->field_08), 0);
        uint32_t mark = BGSSaveGameBuffer_StartVariableSizedValue(stream);
        uint32_t start = stream->position;
        entry->vtable->write(entry, stream, entry->offset + reinterpret_cast<uintptr_t>(owner));
        BGSSaveGameBuffer_SaveVariableSizedValue_u_int_u_int(stream, stream->position - start, mark);
    }
}
}   // namespace ns_CombatStaticBlackboard_SaveGame_CombatBehaviorUseCover

// @f4 0x1411d5d10
namespace ns_CombatChangePositionPathController_SaveGame {
uint64_t CombatPathController_SaveGame();
uint64_t BGSSaveGameBuffer_ExpandBuffer(uint64_t, uint32_t);

uint64_t CombatChangePositionPathController_SaveGame(uint64_t arg1, uint64_t arg2)
{
    CombatPathController_SaveGame();
    const uint32_t value261 = *reinterpret_cast<const uint32_t*>(arg1 + 0x18);
    const uint32_t value291 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint32_t value351 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if (!((value291 + 4) <= value351)) {
        BGSSaveGameBuffer_ExpandBuffer(arg2, (value291 + 4));
    }
    const uint32_t value501 = *reinterpret_cast<const uint32_t*>(arg2 + 0x14);
    const uint64_t value531 = *reinterpret_cast<const uint64_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>(static_cast<uint64_t>(value501) + value531) = value261;
    *reinterpret_cast<uint32_t*>(arg2 + 0x14) = (value291 + 4);
    return value531;
}
}   // namespace ns_CombatChangePositionPathController_SaveGame

// @f4 0x1411d5d60
namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorUseCover {
extern uint8_t CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType;

class NiPoint3 {
public:
    float x;
    float y;
    float z;

    NiPoint3() {}
    NiPoint3& operator=(const NiPoint3& r)
    {
        x = r.x;
        y = r.y;
        z = r.z;
        return *this;
    }
};

class CombatCoverSearch {
public:
    uint8_t unk00[0x148];
    int32_t eState;        // +0x148
    NiPoint3 GoalLocation; // +0x14c

    void StartedSearch();
    void FinishedSearch();
};

struct BSFastNavmeshTriHandle {
    void* pNavmesh;
    uint16_t usTriangle;
    bool operator==(const BSFastNavmeshTriHandle& rhs) const {
        return pNavmesh == rhs.pNavmesh && usTriangle == rhs.usTriangle;
    }
};
struct BSFastNavmeshTriLocation {
    void* pNavmesh;        // +0x00
    uint16_t usTriangle;   // +0x08
    uint16_t unk0a;
    uint32_t unk0c;
    BSFastNavmeshTriHandle GetHandle() const {
        BSFastNavmeshTriHandle h;
        h.pNavmesh = pNavmesh;
        h.usTriangle = usTriangle;
        return h;
    }
    NiPoint3 Location;     // +0x10
    uint32_t unk1c;
};

struct BSFastNavmeshEdgeHandle {
    uint64_t unk00;
};

class CombatNavmeshSearchNode : public BSFastNavmeshTriLocation {
public:
    float fDistance;       // +0x20
    uint16_t usUserData;   // +0x24
    uint8_t ucGoalIndex;   // +0x26
    int8_t Flags;          // +0x27
};

template <class Node, class Edge>
class AStarNode {
public:
    uint8_t unk00[8];
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& item);
    T& operator[](uint32_t i) { return static_cast<T*>(data)[i]; }
    const T& operator[](uint32_t i) const { return static_cast<const T*>(data)[i]; }
    T& Back() { return static_cast<T*>(data)[size - 1]; }
    const T& Back() const { return static_cast<const T*>(data)[size - 1]; }
    void Clear()
    {
        if (data) {
            size = 0;
        }
    }
};

struct ShapeBase {
    uint16_t unk00;
    uint8_t unk02;
    uint8_t unk03;
    __forceinline ShapeBase() : unk00(0), unk02(CombatMathUtilities_ShapeT_CombatMathUtilities_Sphere_uiShapeType), unk03(0) {}
};
struct SphereQuery : public ShapeBase {
    NiPoint3 center;
    float radius;
    __forceinline SphereQuery(const NiPoint3& c, float r) : center(c), radius(r) {}
};

struct SphereLambda {
    const SphereQuery* pSphere;
};

extern int32_t BSTArray_ForEach_lambda_0d7a2012(const void* shapes, const SphereLambda& functor);

class CombatPathingSearchArea {
public:
    uint8_t unk00[0x10];
    uint8_t Shapes[0x150]; // +0x10

    __forceinline bool ContainsSphere(const NiPoint3& center, float radius) const
    {
        SphereQuery q(center, radius);
        SphereLambda fn;
        fn.pSphere = &q;
        return BSTArray_ForEach_lambda_0d7a2012(Shapes, fn) == 1;
    }
};

class CombatNavmeshSearch;

class CombatPathingRequest {
public:
    virtual ~CombatPathingRequest();           // +0x00
    virtual void vfn08();                      // +0x08
    virtual void vfn10();                      // +0x10
    virtual void vfn18();                      // +0x18
    virtual void vfn20();                      // +0x20
    virtual void vfn28();                      // +0x28
    virtual void vfn30();                      // +0x30
    virtual void vfn38();                      // +0x38
    virtual void vfn40();                      // +0x40
    virtual bool CheckSearchStarted(CombatNavmeshSearch* search);   // +0x48
    virtual bool CheckSearchCompleted(CombatNavmeshSearch* search); // +0x50

    uint8_t unk08[0xb2];
    uint8_t ucSearchFlags;                      // +0xba
    uint8_t unkbb[5];
    float fActorRadius;                         // +0xc0
    uint8_t unkc4[0x94];
    CombatPathingSearchArea* spSearchArea;      // +0x158

    bool CheckLocationBlocked(const NiPoint3& loc, float radius) const;
    __forceinline bool CheckSearchArea(const NiPoint3& loc) const
    {
        if (spSearchArea) {
            SphereQuery q(loc, fActorRadius);
            SphereLambda fn;
            fn.pSphere = &q;
            if (BSTArray_ForEach_lambda_0d7a2012(spSearchArea->Shapes, fn) != 1) {
                return false;
            }
        }
        return true;
    }
};

class CombatPathBuilder {
public:
    virtual ~CombatPathBuilder();
    virtual void vfn08();
    virtual void vfn10();
    virtual float GetActorRadius();             // +0x18
};

template <class Node, class Edge, uint32_t MaxConnected>
class AStarSearch {
public:
    virtual ~AStarSearch();

    uint8_t unk08[0x110];
    AStarNode<Node, Edge>* pLastSearchedNode;   // +0x118
    uint8_t unk120[0x48];

    template <class Allocator>
    bool Search(BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray, bool flag);

    template <class Allocator>
    void GetPathToNode(const AStarNode<Node, Edge>* node, BSTArray<Node, Allocator>& nodeArray, BSTArray<Edge, Allocator>& linkArray);

    __forceinline bool IsSearching() const { return pLastSearchedNode != 0; }
};

class CombatNavmeshSearch : public AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3> {
public:
    enum STATE {
        STATE_SEARCHING = 0,
        STATE_SUCCESS = 1,
        STATE_FAILED = 2,
    };

    CombatPathBuilder* pBuilder;                                         // +0x168
    CombatPathingRequest* spRequest;                                     // +0x170
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> NodeArray;  // +0x178
    BSTArray<BSFastNavmeshEdgeHandle, BSTArrayHeapAllocator> LinkArray;  // +0x190
    BSTArray<CombatNavmeshSearchNode, BSTArrayHeapAllocator> WaypointArray; // +0x1a8
    const AStarNode<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle>* pAlternateGoalNode; // +0x1c0
    STATE eState;                                                        // +0x1c8
    uint32_t unk1cc;

    virtual STATE Search() = 0;

protected:
    void SetupSearch();
};

class CombatPathingGoalPolicyFindFlankCover {
public:
    uint8_t unk00[8];
    CombatCoverSearch* pCoverSearch;
};

class CombatPathingSearchPolicyStandard {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCovered {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyCharge {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyDistract {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyFlank {
public:
    uint8_t unk00[0x20];
};

class CombatPathingSearchPolicyWithdraw {
public:
    uint8_t unk00[0x20];
};

template <class BasePolicy>
class CombatPathingSearchPolicyTunnel {
public:
    uint8_t unk00[0x20];
};

template <class GoalPolicy, class SearchPolicy>
class CombatNavmeshSearchT : public CombatNavmeshSearch, public GoalPolicy, public SearchPolicy {
public:
    virtual STATE Search();
};

// src: PC_PDB_2019 0x1411d5d60
template <>
CombatNavmeshSearch::STATE
CombatNavmeshSearchT<CombatPathingGoalPolicyFindFlankCover, CombatPathingSearchPolicyTunnel<CombatPathingSearchPolicyStandard> >::Search()
{
    if (eState != STATE_FAILED) {
        STATE state = STATE_FAILED;
        SetupSearch();
        bool bStarted = IsSearching();
        if (!bStarted) {
            bStarted = spRequest->CheckSearchStarted(this);
            if (bStarted) {
                this->pCoverSearch->StartedSearch();
            }
        }
        if (bStarted) {
            if (AStarSearch<CombatNavmeshSearchNode, BSFastNavmeshEdgeHandle, 3>::Search(
                    NodeArray, LinkArray, (spRequest->ucSearchFlags & 1) != 0)) {
                state = STATE_SUCCESS;
            } else {
                state = (pLastSearchedNode == 0) ? STATE_FAILED : STATE_SEARCHING;
                if (state == STATE_FAILED && pAlternateGoalNode) {
                    GetPathToNode(pAlternateGoalNode, NodeArray, LinkArray);
                    state = STATE_SUCCESS;
                }
            }
            if (state == STATE_SUCCESS && NodeArray.size != 0) {
                uint32_t nodeCount = NodeArray.size;
                if (nodeCount == 2) {
                    if (NodeArray[0].GetHandle() == NodeArray.Back().GetHandle()) {
                        LinkArray.Clear();
                    }
                }
                NiPoint3 goalLocation = this->pCoverSearch->GoalLocation;
                if (this->pCoverSearch->eState == 0x15) {
                    if (NodeArray.size == 1) {
                        NodeArray.Add(NodeArray[0]);
                    }
                    CombatPathingRequest* req = spRequest;
                    float radius = pBuilder->GetActorRadius();
                    if (req->CheckSearchArea(goalLocation) &&
                        !req->CheckLocationBlocked(goalLocation, radius)) {
                        NodeArray[NodeArray.size - 1].Location = goalLocation;
                    } else {
                        state = STATE_FAILED;
                    }
                }
            }
        }
        eState = state;
    }

    if (eState != STATE_SEARCHING) {
        if (!spRequest->CheckSearchCompleted(this)) {
            eState = STATE_FAILED;
        }
        this->pCoverSearch->FinishedSearch();
    }
    return eState;
}
}   // namespace ns_CombatNavmeshSearchT_Search_CombatBehaviorUseCover
