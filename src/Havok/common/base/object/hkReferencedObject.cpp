// Functions of Havok/common/base/object/hkReferencedObject in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include <stdint.h>

// @f4 0x1414ba040
namespace ns_hkReferencedObject_removeReferences {
class hkBaseObject {
public:
    virtual ~hkBaseObject();
    virtual void calcContentStatistics(void*, const void*) const;
    virtual const void* getClassType() const;
    virtual void deleteThisReferencedObject() const;
};

class hkReferencedObject : public hkBaseObject {
public:
    mutable union {
        struct {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
        long m_memSizeAndRefCount;
    };

    static void removeReferences(const hkReferencedObject* const* objects, int numObjects, int pointerStriding);
};

// src: PC_PDB_2019 0x1414ba040
void hkReferencedObject::removeReferences(const hkReferencedObject* const* objects, int numObjects, int pointerStriding) {
    const char* cur = reinterpret_cast<const char*>(objects);
    for (int i = 0; i < numObjects; ++i) {
        const hkReferencedObject* obj = *reinterpret_cast<const hkReferencedObject* const*>(cur);
        if (obj->m_memSizeAndFlags != 0) {
            long* refCountPtr = const_cast<long*>(&obj->m_memSizeAndRefCount);
            long oldVal;
            long newVal;
            do {
                oldVal = *refCountPtr;
                newVal = (oldVal & static_cast<long>(0xffff0000u)) | ((oldVal - 1) & 0xffff);
            } while (_InterlockedCompareExchange(refCountPtr, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0) {
                obj->deleteThisReferencedObject();
            }
        }
        cur += pointerStriding;
    }
}
}   // namespace ns_hkReferencedObject_removeReferences

// @f4 0x1414ba0c0
namespace ns_hkReferencedObject_setLockMode {
// The engine-wide settings object for referenced objects (the shared symbols do not name the global
// at 0x145b02a50).
class ReferencedObjectSettings
{
public:
    uint8_t Header[0x10];       // 0x00
    int     LockMode;           // 0x10
};

extern ReferencedObjectSettings* hkSingleton_hkReferencedObjectLock_s_instance;

// Writes the lock mode into the global settings object.
// src: REASONED (the body stores its argument through the global; the pack's PDB name for the
// address is getLockMode, which is a getter, so the placeholder is kept)
void hkReferencedObject_setLockMode(int mode)
{
    hkSingleton_hkReferencedObjectLock_s_instance->LockMode = mode;
}
}   // namespace ns_hkReferencedObject_setLockMode

// @f4 0x1414ba0e0
namespace ns_hkReferencedObject_getLockMode {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    int m10; // +0x10
};

extern Object* hkSingleton_hkReferencedObjectLock_s_instance;

int hkReferencedObject_getLockMode()
{
    return hkSingleton_hkReferencedObjectLock_s_instance->m10;
}
}   // namespace ns_hkReferencedObject_getLockMode

// @f4 0x1414ba100
namespace ns_hkReferencedObject_lockAll {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern uint64_t hkSingleton_hkReferencedObjectLock_s_instance;
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void *);
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkReferencedObject_lockAll(void)
{
  int64_t value1;
  int64_t value2;

  value1 = hkSingleton_hkReferencedObjectLock_s_instance;
  value2 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  if (*(int *)(value2 + 0x78) == 0x23df4554) {
    *(int *)(value1 + 0x14) = *(int *)(value1 + 0x14) + 1;
    return;
  }
  EnterCriticalSection((void *)(value1 + 0x28));
  *(uint32_t *)(value1 + 0x14) = 1;
  *(uint32_t *)(value2 + 0x78) = 0x23df4554;
  return;
}
}   // namespace ns_hkReferencedObject_lockAll

// @f4 0x1414ba160
namespace ns_hkReferencedObject_unlockAll {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern void* hkSingleton_hkReferencedObjectLock_s_instance;

struct LockState
{
    uint8_t unk00[0x14];
    int32_t refCount;
    uint8_t unk18[0x10];
    CRITICAL_SECTION section;
};

struct ThreadState
{
    uint8_t unk00[0x78];
    uint32_t changed;
};

void hkReferencedObject_unlockAll()
{
    uint32_t slot = hkMemoryRouter_s_memoryRouter;
    LockState* state = (LockState*)hkSingleton_hkReferencedObjectLock_s_instance;
    ThreadState* thread = (ThreadState*)TlsGetValue(slot);
    if (--state->refCount > 0)
        return;
    thread->changed = 0;
    LeaveCriticalSection(&state->section);
}
}   // namespace ns_hkReferencedObject_unlockAll

// @f4 0x1414ba1d0
namespace ns_hkReferencedObject_lockInit {
// addr: 0x1414ba1d0
// src: public symbol name, PC_PDB_2019 0x1414ba1d0

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
};

struct hkMemoryRouter {
    char m_pad[0x58];
    hkMemoryAllocator* m_heap;
};

struct hkReferencedObjectLock {
    void* m_vtable;
    void* m_pad;
    unsigned int m_lockMode;
    char m_rest[0x50 - 0x14];
};

extern hkReferencedObjectLock* hkSingleton_hkReferencedObjectLock_s_instance;
extern hkReferencedObjectLock* hkReferencedObjectLock_ctor(void* self);
extern void hkSingleton_hkReferencedObjectLock_replaceInstance(hkReferencedObjectLock* instance);

void hkReferencedObject_lockInit(unsigned int lockMode) {
    hkReferencedObjectLock* lock = hkSingleton_hkReferencedObjectLock_s_instance;
    if (lock == 0) {
        hkMemoryRouter* router = static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* mem = router->m_heap->blockAlloc(sizeof(hkReferencedObjectLock));
        hkReferencedObjectLock* created = mem ? hkReferencedObjectLock_ctor(mem) : 0;
        created->m_lockMode = lockMode;
        hkSingleton_hkReferencedObjectLock_replaceInstance(created);
        return;
    }
    lock->m_lockMode = lockMode;
}
}   // namespace ns_hkReferencedObject_lockInit

// @f4 0x1414ba240
namespace ns_hkReferencedObject_initializeLock {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev
struct hkMemoryRouter;
struct hkMemoryAllocator;

struct hkMemoryRouter
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m_heap; // +0x58
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void* blockAlloc(int);
};


extern int hkMemoryRouter_s_memoryRouter;
extern void* hkSingleton_hkReferencedObjectLock_s_instance;
void* hkReferencedObjectLock_ctor(void*);
extern "C" __declspec(dllimport) hkMemoryRouter* __stdcall TlsGetValue(int);

struct hkReferencedObjectRef
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void removeReferenceOf(void* p)
{
    hkReferencedObjectRef* o = (hkReferencedObjectRef*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

class hkReferencedObject
{
public:
    static void initializeLock();
};

// src: PC_PDB_2019 0x1414ba240
void hkReferencedObject::initializeLock()
{
    hkMemoryRouter* result = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* result2 = result->m_heap->blockAlloc(0x50);
    void* value5;
    if (result2 != 0)
    {
        void* result3 = hkReferencedObjectLock_ctor(result2);
        value5 = result3;
    }
    else
    {
        value5 = 0;
    }
    if (hkSingleton_hkReferencedObjectLock_s_instance != 0)
    {
        removeReferenceOf(hkSingleton_hkReferencedObjectLock_s_instance);
    }
    hkSingleton_hkReferencedObjectLock_s_instance = value5;
}
}   // namespace ns_hkReferencedObject_initializeLock

// @f4 0x1414ba2d0
namespace ns_hkReferencedObject_deinitializeLock {
extern void* hkSingleton_hkReferencedObjectLock_s_instance;

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hkReferencedObject_deinitializeLock()
{
    if (hkSingleton_hkReferencedObjectLock_s_instance != 0)
    {
        HkRemoveReference(hkSingleton_hkReferencedObjectLock_s_instance);
    }
    hkSingleton_hkReferencedObjectLock_s_instance = 0;
}
}   // namespace ns_hkReferencedObject_deinitializeLock

// @f4 0x1414ba330
namespace ns_hkReferencedObject_getClassType {
int hkReferencedObject_getClassType()
{
    return 0;
}
}   // namespace ns_hkReferencedObject_getClassType

// @f4 0x1414ba340
namespace ns_hkReferencedObject_deleteThisReferencedObject {
// Havok base object types. The shared headers do not declare them.
// src: PC_PDB_2019 0x1414ba340

class hkBaseObject
{
public:
    virtual ~hkBaseObject();
};

class hkReferencedObject : public hkBaseObject
{
public:
    virtual ~hkReferencedObject();

protected:
    virtual void deleteThisReferencedObject() const;

public:
    unsigned int m_memSizeAndRefCount; // 0x08
};

void hkReferencedObject::deleteThisReferencedObject() const
{
    if (this)
        delete this;
}
}   // namespace ns_hkReferencedObject_deleteThisReferencedObject

// @f4 0x1414ba360
namespace ns_finishLoadedObjecthkBaseObject {
// Nothing to unload for a base object.
// src: PC_PDB_2019 0x1414ba360
void cleanupLoadedObjecthkBaseObject()
{
}
}   // namespace ns_finishLoadedObjecthkBaseObject

// @f4 0x1414ba370
namespace ns_cleanupLoadedObjecthkBaseObject {
void cleanupLoadedObjecthkBaseObject_hkReferencedObject(void* apObject)
{
}
}   // namespace ns_cleanupLoadedObjecthkBaseObject

// @f4 0x1414ba380
namespace ns_getVtablehkBaseObject {
extern unsigned char hkBaseObject_vftable[];

void* getVtablehkBaseObject()
{
    return hkBaseObject_vftable;
}
}   // namespace ns_getVtablehkBaseObject

// @f4 0x1414ba390
namespace ns_hkAddByteOffsetConst_hkReferencedObject {
// hkAddByteOffsetConst_hkReferencedObject: adds a byte offset to a buffer pointer.
char* hkAddByteOffsetConst_hkReferencedObject(char* a, size_t b) {
    return a + b;
}
}   // namespace ns_hkAddByteOffsetConst_hkReferencedObject

// @f4 0x1414ba3a0
namespace ns_hkSingleton_hkReferencedObjectLock_ctor {
// src: PC_PDB_2019 0x1414ba3a0  hkSingleton<hkReferencedObjectLock>::hkSingleton<hkReferencedObjectLock>()
struct hkSingleton_hkReferencedObjectLock_ctor
{
    hkSingleton_hkReferencedObjectLock_ctor();
};

hkSingleton_hkReferencedObjectLock_ctor::hkSingleton_hkReferencedObjectLock_ctor()
{
}
}   // namespace ns_hkSingleton_hkReferencedObjectLock_ctor

// @f4 0x1414ba3b0
namespace ns_hkBaseObject_ctor_hkFinishLoadedObjectFlag {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern unsigned char hkBaseObject_vftable[];

Object* hkBaseObject_ctor_hkFinishLoadedObjectFlag(Object* apArg1)
{
    apArg1->m0 = hkBaseObject_vftable;
    return apArg1;
}
}   // namespace ns_hkBaseObject_ctor_hkFinishLoadedObjectFlag

// @f4 0x1414ba3c0
namespace ns_hkFinishLoadedObjectFlag_ctor {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkFinishLoadedObjectFlag_ctor(Object* apArg1)
{
    apArg1->m0 = 0;
    return apArg1;
}
}   // namespace ns_hkFinishLoadedObjectFlag_ctor

// @f4 0x1414ba3d0
namespace ns_hkMultiThreadCheck_ctor {
struct Object;

struct Object
{
    unsigned int m0; // +0x0
    uint8_t pad4[0x4];
    unsigned short m8; // +0x8
};


Object* hkMultiThreadCheck_ctor(Object* apArg1)
{
    apArg1->m0 = 0xfffffff1;
    apArg1->m8 = 0x8000;
    return apArg1;
}
}   // namespace ns_hkMultiThreadCheck_ctor

// @f4 0x1414ba3f0
namespace ns_hkReferencedObjectLock_ctor {
struct Object;

struct Object
{
    void* __restrict m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    int m10; // +0x10
    int m14; // +0x14
    unsigned int m18; // +0x18
    uint8_t pad1c[0x4];
    unsigned short m20; // +0x20
    uint8_t pad22[0x6];
    unsigned char m28; // +0x28
};

extern unsigned char hkReferencedObjectLock_vftable[];
void hkCriticalSection_ctor(void*, int);
void hkMultiThreadCheck_enableChecks(void*);

Object* hkReferencedObjectLock_ctor(Object* apArg1)
{
    apArg1->m8 = 0xffff0001;
    (&apArg1->m0)[0] = hkReferencedObjectLock_vftable;
    (&apArg1->m18)[0] = 0xfffffff1;
    (&apArg1->m20)[0] = 0x8000;
    hkCriticalSection_ctor(&apArg1->m28, 0xfa0);
    apArg1->m10 = 1;
    hkMultiThreadCheck_enableChecks(&apArg1->m18);
    (&apArg1->m14)[0] = 0;
    return apArg1;
}
}   // namespace ns_hkReferencedObjectLock_ctor

// @f4 0x1414ba4c0
namespace ns_hkReferencedObjectLock_dtor {
extern uint8_t hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(void *);

void hkReferencedObjectLock_dtor(uint64_t *argument1)
{
  DeleteCriticalSection((void *)(argument1 + 5));
  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  return;
}
}   // namespace ns_hkReferencedObjectLock_dtor

// @f4 0x1414ba4f0
namespace ns_hkReferencedObjectLock_operator_new {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hkReferencedObjectLock_operator_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace ns_hkReferencedObjectLock_operator_new

// @f4 0x1414ba520
namespace ns_hkReferencedObjectLock_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hkReferencedObjectLock_operator_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace ns_hkReferencedObjectLock_operator_delete

// @f4 0x1414ba570
namespace ns_hkReferencedObjectLock_scalar_deleting_dtor {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern char hkBaseObject_vftable;

struct Allocator
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10(void* ptr, uint32_t size);
};

struct TlsData
{
    char pad00[0x58];
    Allocator* allocator;
};

struct Object
{
    void* vtable;
    char pad08[0x2];
    uint16_t size0a;
    char pad0c[0x1c];
    CRITICAL_SECTION cs28;
};

Object* hkReferencedObjectLock_scalar_deleting_dtor(Object* self, int flags)
{
    DeleteCriticalSection(&self->cs28);
    self->vtable = &hkBaseObject_vftable;

    if (flags & 1)
    {
        uint32_t size = 0x50;
        uint16_t stored = self->size0a;
        if (stored != 0xffff)
            size = stored;

        TlsData* tls = (TlsData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        Allocator* allocator = tls->allocator;
        allocator->unk10(self, size);
    }

    return self;
}
}   // namespace ns_hkReferencedObjectLock_scalar_deleting_dtor

// @f4 0x1414ba600
namespace ns_hkReferencedObjectLock_lock {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void* section);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

struct Cls {
    uint8_t unk00[0x14];
    uint32_t lockCount;
    uint8_t unk18[0x10];
    uint8_t criticalSection[0x28];
};

struct TlsBlock {
    uint8_t unk00[0x78];
    uint32_t marker;
};

extern "C" void hkReferencedObjectLock_lock(Cls* self)
{
    TlsBlock* tls = static_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    if (tls->marker == 0x23df4554U) {
        ++self->lockCount;
        return;
    }
    EnterCriticalSection(self->criticalSection);
    self->lockCount = 1;
    tls->marker = 0x23df4554U;
}
}   // namespace ns_hkReferencedObjectLock_lock

// @f4 0x1414ba660
namespace ns_hkSingleton_hkReferencedObjectLock_replaceInstance {
extern "C" void* hkSingleton_hkReferencedObjectLock_s_instance;

struct Cls {
    void* vtable;
    volatile long refCount;
    uint16_t unk0c;
    uint16_t unk0e;
    uint16_t unk10;
};

extern "C" void hkSingleton_hkReferencedObjectLock_replaceInstance(Cls* obj)
{
    Cls* p = static_cast<Cls*>(hkSingleton_hkReferencedObjectLock_s_instance);
    if (p != nullptr && *reinterpret_cast<uint16_t*>(reinterpret_cast<uint8_t*>(p) + 0xa) != 0) {
        long old;
        long val;
        do {
            old = p->refCount;
            val = (old - 1) ^ old;
            val = (val & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&p->refCount, val, old) != old);
        if ((val & 0xFFFF) == 0) {
            void** vt = static_cast<void**>(p->vtable);
            typedef void (*Fn)(Cls*);
            Fn fn = reinterpret_cast<Fn>(vt[3]);
            fn(p);
        }
    }
    hkSingleton_hkReferencedObjectLock_s_instance = obj;
}
}   // namespace ns_hkSingleton_hkReferencedObjectLock_replaceInstance

// @f4 0x1414ba6c0
namespace ns_hkReferencedObjectLock_unlock {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void* section);

extern unsigned long hkMemoryRouter_s_memoryRouter;

// src: reasoned; the per-thread context keeps a lock marker at +0x78
struct ThreadContext {
    char unk00[0x78];
    unsigned int owned;  // 78
};

struct Lock {
    char unk00[0x14];
    int depth;            // 14
    char unk18[0x10];
    char section[0x28];   // 28
};

// src: Windows import (LeaveCriticalSection); drops one level and leaves the section at zero, clearing the thread marker. Name unknown.
void hkReferencedObjectLock_unlock(Lock* lock)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    --lock->depth;
    if (lock->depth <= 0) {
        context->owned = 0;
        LeaveCriticalSection(lock->section);
    }
}
}   // namespace ns_hkReferencedObjectLock_unlock

// @f4 0x142adfc20
namespace ns_init_hkBaseObjectTypeInfo {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void* getVtablehkBaseObject();
void finishLoadedObjecthkBaseObject();
void cleanupLoadedObjecthkBaseObject_hkReferencedObject();

extern const char* hkBaseObjectTypeInfo;
extern const char* hkBaseObjectTypeInfo_m_scopedName;
extern void (*hkBaseObjectTypeInfo_m_finishLoadedObjectFunction)();
extern void (*hkBaseObjectTypeInfo_m_cleanupLoadedObjectFunction)();
extern void* hkBaseObjectTypeInfo_m_vtable;
extern uint64_t hkBaseObjectTypeInfo_m_size;

void init_hkBaseObjectTypeInfo()
{
    void* parent = getVtablehkBaseObject();
    hkBaseObjectTypeInfo_m_size = 0x10;
    hkBaseObjectTypeInfo = "hkBaseObject";
    hkBaseObjectTypeInfo_m_scopedName = "!hkBaseObject";
    hkBaseObjectTypeInfo_m_finishLoadedObjectFunction = finishLoadedObjecthkBaseObject;
    hkBaseObjectTypeInfo_m_cleanupLoadedObjectFunction = cleanupLoadedObjecthkBaseObject_hkReferencedObject;
    hkBaseObjectTypeInfo_m_vtable = parent;
}
}   // namespace ns_init_hkBaseObjectTypeInfo

// @f4 0x142adfc80
namespace ns_init_hkSingletonRegisterhkReferencedObjectLock {
extern unsigned char hkSingletonRegisterhkReferencedObjectLock[];
extern void* hkSingletonRegisterhkReferencedObjectLock_m_next;
extern void* hkSingletonInitList_2;

void* init_hkSingletonRegisterhkReferencedObjectLock()
{
    hkSingletonRegisterhkReferencedObjectLock_m_next = hkSingletonInitList_2;
    hkSingletonInitList_2 = hkSingletonRegisterhkReferencedObjectLock;
    return hkSingletonRegisterhkReferencedObjectLock;
}
}   // namespace ns_init_hkSingletonRegisterhkReferencedObjectLock
