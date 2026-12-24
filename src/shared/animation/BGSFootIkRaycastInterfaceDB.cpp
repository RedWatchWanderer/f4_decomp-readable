// Functions of shared/animation/BGSFootIkRaycastInterfaceDB in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include "NiPoint3.h"
#include <string.h>
#include <stdint.h>

// @f4 0x140807640
namespace ns_lambda_3917b636_operator_call_BGSFootIkRaycastInterfaceDB {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_4;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_3917b636_operator_call_BGSFootIkRaycastInterfaceDB(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSDeferredPathHelper(BSTSingletonSDMBase_pinstanceS_4->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_3917b636_operator_call_BGSFootIkRaycastInterfaceDB

// @f4 0x140807690
namespace ns_lambda_4b841932_operator_call_BGSFootIkRaycastInterfaceDB {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_4;

void BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_operator_call_BGSFootIkRaycastInterfaceDB(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_4);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSDeferredPathHelper(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_4b841932_operator_call_BGSFootIkRaycastInterfaceDB

// @f4 0x1408076e0
namespace ns_BGSFootIkRaycastInterfaceDB_ctor {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool a4);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize(void* self, uint32_t count);

extern "C" uint8_t BSIFootIkRaycastInterfaceDB_vftable[];
extern "C" uint8_t BGSFootIkRaycastInterfaceDB_vftable[];
extern "C" void* BSTSingletonSDMBase_pinstanceS_72;
extern "C" uint8_t BSTScatterTableKernel_deadbeef_169[];
extern "C" uint32_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;

struct Cls {
    void* vtable;
    uint8_t unk08[0x14];
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    void* unk28;
    uint8_t unk30[8];
    void* unk38;
    uint8_t unk40[0x10];
    uint8_t unk50[0x10];
};

extern "C" Cls* BGSFootIkRaycastInterfaceDB_ctor(Cls* self)
{
    self->vtable = BSIFootIkRaycastInterfaceDB_vftable;
    void* p = &self->unk08;
    if (p != nullptr) {
        BSTSingletonSDMBase_pinstanceS_72 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_72 = nullptr;
    }
    self->vtable = BGSFootIkRaycastInterfaceDB_vftable;
    uint32_t ebx = 1;
    int ecx = 0x1f;
    do {
        uint32_t eax = static_cast<uint32_t>(ecx);
        --ecx;
        if (eax == 0) {
            break;
        }
        ebx += ebx;
    } while (ebx < 0x32);
    self->unk1c = ebx;
    self->unk20 = ebx;
    self->unk28 = BSTScatterTableKernel_deadbeef_169;
    self->unk24 = ebx;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    uint64_t size = static_cast<uint64_t>(ebx) * 3 * 8;
    void* mem = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
    self->unk38 = mem;
    if (mem != nullptr) {
        uint32_t count = self->unk1c;
        if (count != 0) {
            uint8_t* q = reinterpret_cast<uint8_t*>(mem) + 0x10;
            do {
                *reinterpret_cast<void**>(q) = nullptr;
                q += 0x18;
                --count;
            } while (count != 0);
        }
    }
    BSTArrayHeapAllocator_ctor(&self->unk40);
    BSTArrayBase_ctor(&self->unk50);
    BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize(&self->unk40, 0x32);
    return self;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ctor

// @f4 0x1408077f0
namespace ns_BGSFootIkRaycastInterfaceDB_RegisterFootIKData {
struct RecursiveLock
{
    volatile long owner;
    volatile long depth;

    void Leave() throw()
    {
        const long previous = depth;
        if (previous - 1 == 0)
        {
            owner = 0;
            _mm_mfence();
            _InterlockedCompareExchange(&depth, 0, previous);
        }
        else
        {
            _InterlockedDecrement(&depth);
        }
    }
};

struct RefCounted
{
    virtual ~RefCounted() throw();
    long references;
};

struct ObjectPtr
{
    RefCounted* object;

    ObjectPtr() throw() : object(0) {}

    void Release() throw()
    {
        RefCounted* current = object;
        if (current && _InterlockedDecrement(&current->references) == 0)
        {
            delete current;
        }
    }
};

struct Provider
{
    typedef bool (*GetObject)(Provider*, ObjectPtr&);
    const void* const* operations;


};

struct Request
{
    Provider& GetProvider() throw()
    {
        const size_t providerOffset = 0x48;
        return *reinterpret_cast<Provider*>(reinterpret_cast<char*>(this) + providerOffset);
    }
};

struct TargetList;
struct VisitContext
{
    TargetList* targets;
    Request* request;
};

struct TargetOwner
{
    TargetList* Targets() throw()
    {
        const size_t targetsOffset = 0x10;
        return reinterpret_cast<TargetList*>(reinterpret_cast<char*>(this) + targetsOffset);
    }

    void BGSFootIkRaycastInterfaceDB_RegisterFootIKData(Request* request);
};

extern RecursiveLock CachedCharacterMapLockS_2;
void BSSpinLock_Lock(RecursiveLock* lock, uint32_t spinCount) throw();
void BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3(RefCounted* object, VisitContext* const& context) throw();

void TargetOwner::BGSFootIkRaycastInterfaceDB_RegisterFootIKData(Request* request)
{
    BSSpinLock_Lock(&CachedCharacterMapLockS_2, 0);
    Provider& provider = request->GetProvider();
    const void* const* operations = provider.operations;
    ObjectPtr resolved;
    if (reinterpret_cast<Provider::GetObject>(operations[4])(&provider, resolved))
    {
        RefCounted* object = resolved.object;
        VisitContext context = { Targets(), request };
        VisitContext* visitor = &context;
        BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3(object, visitor);
    }
    resolved.Release();
    CachedCharacterMapLockS_2.Leave();
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_RegisterFootIKData

// @f4 0x1408078c0
namespace ns_BGSFootIkRaycastInterfaceDB_ReleaseFootIKData {
extern BSSpinLock CachedCharacterMapLockS_2;

void BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4(void* arg, void* context);

struct Pair {
    void* first;
    void* second;
};

void BGSFootIkRaycastInterfaceDB_ReleaseFootIKData(uint8_t* target, void** source)
{
    CachedCharacterMapLockS_2.Lock(0);

    if (*source != 0)
    {
        Pair pair;
        pair.first = target + 0x10;
        pair.second = target + 0x40;
        void* context = &pair;
        BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4(*source, &context);
    }

    CachedCharacterMapLockS_2.Unlock();
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ReleaseFootIKData

// @f4 0x140807950
namespace ns_BGSFootIkRaycastInterfaceDB_InitSDM {
extern void* BSTSingletonSDMBase_pinstanceS_72;
extern void* BSTSingletonSDMOpStaticBuffer_cBuffer_24;
extern void* BSIFootIkRaycastInterfaceDB_pInstanceS;

void* BGSFootIkRaycastInterfaceDB_ctor(void* aManager);

void BGSFootIkRaycastInterfaceDB_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_72 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_72 = BGSFootIkRaycastInterfaceDB_ctor(&BSTSingletonSDMOpStaticBuffer_cBuffer_24);
    }
    BSIFootIkRaycastInterfaceDB_pInstanceS = BSTSingletonSDMBase_pinstanceS_72;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_InitSDM

// @f4 0x140807990
namespace ns_BGSFootIkRaycastInterfaceDB_KillSDM {
struct LazyStatic;
struct LazyResult;

// src: reasoned name. Any object with a virtual destructor in vtable slot 0.
struct VirtualDestructible {
    virtual ~VirtualDestructible();
};

extern LazyResult* BSTSingletonSDMBase_pinstanceS_72;  // the cached result
extern void* BSIFootIkRaycastInterfaceDB_pInstanceS;        // a pointer cleared with it

// src: reasoned name (one instance of a lazy-static teardown, the partner of the initializer that fills
// BSTSingletonSDMBase_pinstanceS_72). Clears the companion pointer, then destroys the cached result (without freeing it) and forgets it.
void BGSFootIkRaycastInterfaceDB_KillSDM()
{
    LazyResult* result = BSTSingletonSDMBase_pinstanceS_72;
    BSIFootIkRaycastInterfaceDB_pInstanceS = 0;
    if (result) {
        reinterpret_cast<VirtualDestructible*>(result)->~VirtualDestructible();
        BSTSingletonSDMBase_pinstanceS_72 = 0;
    }
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_KillSDM

// @f4 0x1408079d0
namespace ns_BGSFootIkRaycastInterfaceDB_ExtractFootIKGraphVar {
extern "C" void BSSpinLock_Lock(void* lock, uint32_t flags);
extern "C" void BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB(void* self, void* arg);

extern "C" uint32_t CachedCharacterMapLockS_2;
extern "C" volatile long CachedCharacterMapLockS_uiLockCount;

struct Cls {
    uint8_t unk00[0x10];
    uint8_t unk10[0x30];
    uint8_t unk40[0x08];
};

struct RefCounted {
    uint8_t unk00[8];
    volatile long refCount;
};

struct VtblHolder {
    uint8_t unk00[0x48];
    void* vtbl;
};

extern "C" void BGSFootIkRaycastInterfaceDB_ExtractFootIKGraphVar(Cls* self, VtblHolder* holder)
{
    BSSpinLock_Lock(&CachedCharacterMapLockS_2, 0);

    void* result = nullptr;
    void** vtbl = *reinterpret_cast<void***>(reinterpret_cast<uint8_t*>(holder) + 0x48);
    bool ok = reinterpret_cast<bool(*)(void*, void**)>(vtbl[4])(reinterpret_cast<uint8_t*>(holder) + 0x48, &result);
    if (ok) {
        uint8_t* ctx = reinterpret_cast<uint8_t*>(self) + 0x10;
        void* p1 = ctx;
        void* p2 = reinterpret_cast<uint8_t*>(self) + 0x40;
        void* p3 = holder;
        void* args[3];
        args[0] = p1;
        args[1] = p2;
        args[2] = p3;
        void* arg = args;
        BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB(result, &arg);
    }

    void* rc = result;
    if (rc != nullptr) {
        RefCounted* obj = reinterpret_cast<RefCounted*>(rc);
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            void** v = *reinterpret_cast<void***>(rc);
            reinterpret_cast<void(*)(void*, int)>(v[0])(rc, 1);
        }
    }

    long count = CachedCharacterMapLockS_uiLockCount;
    if (count - 1 == 0) {
        CachedCharacterMapLockS_2 = 0;
        _mm_mfence();
        _InterlockedCompareExchange(&CachedCharacterMapLockS_uiLockCount, 0, count);
    } else {
        _InterlockedDecrement(&CachedCharacterMapLockS_uiLockCount);
    }
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ExtractFootIKGraphVar

// @f4 0x140807ba0
namespace ns_BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults {
struct Entry
{
    uint8_t pad00[0x1d];
    uint8_t skip;       // 0x1d
    uint8_t pad1e;
    uint8_t pending;    // 0x1f
    uint8_t pad20[8];
};

struct Owner
{
    uint8_t pad00[0x40];
    Entry* data;  // 0x40
    uint32_t pad48;
    uint32_t pad4c;
    uint32_t size;          // 0x50

    Entry* begin() { return size == 0 ? 0 : data; }
    Entry* end() { return size == 0 ? 0 : data + size; }
};

void BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults(Owner* self)
{
    Entry* it = self->begin();
    Entry* last = self->end();
    for (; it != last; ++it)
    {
        if (!it->skip)
            it->pending = 0;
    }
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_ResetFootIKCastResults

// @f4 0x140807bf0
namespace ns_BGSFootIkRaycastInterfaceDB_GetCastResults {
// src: PC_PDB_2019 0x140411410
template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t value; // src: reasoned from the handle comparison
};

template <class T, class Handle>
class BSPointerHandle
{
public:
    BSPointerHandle();

    Handle handle; // src: reasoned from the handle comparison
};

class TESObjectREFR
{
public:
    // src: PC_PDB_2019 0x140411410
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> GetHandle();
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

// src: RTTI
class hkbSpatialQueryInterface
{
public:
    virtual ~hkbSpatialQueryInterface();
};

// src: PC_PDB_2019 0x14080a750, 0x14080a780
class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    ObjectRefHandle refr;
    float hitFraction; // src: reasoned from the castRay output parameters
    NiPoint3 hitNormal;
    bool castPending;
    bool graphCastResults;
    bool hasCastResults;
    bool hit;
    uint64_t unknownCastData;
};

static_assert(sizeof(CachedRaycastData) == 40, "Cached raycast entry size");

// src: PC_PDB_2019 0x140809610
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }
};

class hkbCharacter;
struct BSTDefaultScatterTable;

// src: PC_PDB_2019 0x140807bf0
template <class First, class Second>
struct BSTTuple
{
    First first;
    Second second;
};

// src: modding community, scatter table layout
template <class Key, class Value, class ScatterTable>
class BSTHashMap
{
    struct Entry
    {
        BSTTuple<Key, Value> item;
        Entry* next;
    };

    uint64_t unknownTableState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    const Entry* endSentinel;
    uint64_t unknownAllocatorState;
    Entry* entries;
};

// src: RTTI
class BSIFootIkRaycastInterfaceDB
{
public:
    virtual ~BSIFootIkRaycastInterfaceDB();
};

struct BSTSingletonSDMOpStaticBuffer;

// src: PC_PDB_2019 0x140807bf0
template <class T, class BufferPolicy>
struct BSTSingletonSDM
{
    bool initialized; // src: reasoned from singleton state
};

// src: PC_PDB_2019 0x140807bf0
class BGSFootIkRaycastInterfaceDB
    : public BSIFootIkRaycastInterfaceDB,
      public BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer>
{
public:
    bool GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const;

private:
    BSTHashMap<const hkbCharacter*, BSTTuple<ObjectRefHandle, int>, BSTDefaultScatterTable> CharacterCastM;
    BSTArray<CachedRaycastData, BSTArrayHeapAllocator> CachedRaycastA;
};

static_assert(sizeof(BGSFootIkRaycastInterfaceDB) == 88, "Foot IK raycast database size");

// src: PC_PDB_2019 0x140807bf0
bool BGSFootIkRaycastInterfaceDB::GetCastResults(TESObjectREFR& arRefr, bool& arbHit) const
{
    bool found = false;
    for (uint32_t index = 0; index < CachedRaycastA.size && !found; ++index)
    {
        if (!CachedRaycastA[index].graphCastResults)
        {
            const ObjectRefHandle cachedRefr = CachedRaycastA[index].refr;
            if (cachedRefr.handle.value == arRefr.GetHandle().handle.value)
            {
                arbHit = CachedRaycastA[index].hit;
                found = true;
            }
        }
    }
    return found;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_GetCastResults

// @f4 0x140807f00
namespace ns_BGSFootIkRaycastInterfaceDB_GetPhysicsToAnimConversionImpl {
extern float real_3f800000;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSFootIkRaycastInterfaceDB_GetPhysicsToAnimConversionImpl()
{
    return real_3f800000;
}
}   // namespace ns_BGSFootIkRaycastInterfaceDB_GetPhysicsToAnimConversionImpl

// @f4 0x140808250
namespace ns_CachedRaycastData_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);
};

unsigned __int64 CachedRaycastData_castRay(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, void*, unsigned __int64 auiArg5, unsigned __int64 auiArg6)
{
	apThis->V2(auiArg1, auiArg2, auiArg3, auiArg5, auiArg6);
	return auiArg1;
}
}   // namespace ns_CachedRaycastData_castRay_hkVector4f_hkVector4f_u_int_float_hkVector4f

// @f4 0x1408084a0
namespace ns_lambda_206cf857_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_206cf857_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(BSTSingletonSDMBase_pinstanceS->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_206cf857_operator_call

// @f4 0x140808520
namespace ns_lambda_439b5e83_operator_call {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* BSTSingletonSDMBase_pinstanceS_2;  // the host singleton

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_439b5e83_operator_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(BSTSingletonSDMBase_pinstanceS_2->table, entry, key->id);
    }
    return false;
}
}   // namespace ns_lambda_439b5e83_operator_call

// @f4 0x1408085b0
namespace ns_lambda_0f24e8bd_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0f24e8bd_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_0f24e8bd_operator_call

// @f4 0x140808600
namespace ns_lambda_0f24e8bd_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0f24e8bd_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_lambda_0f24e8bd_helper_func_cdecl

// @f4 0x140808680
namespace ns_lambda_0341bdb5_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_0341bdb5_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_0341bdb5_operator_call

// @f4 0x1408086a0
namespace ns_lambda_0341bdb5_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_0341bdb5_helper_func_cdecl(void* const& item)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, item);
    return true;
}
}   // namespace ns_lambda_0341bdb5_helper_func_cdecl

// @f4 0x1408086d0
namespace ns_BSCRC32_CRC_hkbCharacter_hkbCharacter_u_int {
extern "C" {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hkbCharacter_hkbCharacter_u_int: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hkbCharacter_hkbCharacter_u_int(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, seed);
    return hash;
}
}   // namespace ns_BSCRC32_CRC_hkbCharacter_hkbCharacter_u_int

// @f4 0x1408086f0
namespace ns_BSCRC32_CRC_hkbCharacter_hkbCharacter_u_int_BSIntToType_8 {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_hkbCharacter_hkbCharacter_u_int_BSIntToType_8(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&value, *source, scale);
    return value;
}
}   // namespace ns_BSCRC32_CRC_hkbCharacter_hkbCharacter_u_int_BSIntToType_8

// @f4 0x140808710
namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB {
// One slot of the table's entry array; free slots have a null next.
struct Entry {
    const void* key;
    uint32_t valueLow;
    uint32_t valueHigh;
    Entry* next;
};

// The two-word value stored in a slot.
struct Value {
    uint32_t low;
    uint32_t high;
};

// A hash table over an array of entries.
struct Table {
    uint32_t unk00;
    uint32_t slotCount;
    uint32_t count;
    uint32_t unk0c;
    Entry* end;
};

// Removes the entry for the key from the slot array and reports its value.
bool BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB(Table* table, Entry* slots, uint32_t hash, const void** key, Value** value)
{
    bool found = false;
    if (slots)
    {
        uint64_t index = (table->slotCount - 1) & hash;
        Entry* entry = &slots[index];
        if (entry->next)
        {
            const void* wanted = *key;
            Entry* prev = 0;
            do
            {
                if (entry->key == wanted)
                {
                    const Value* stored = (const Value*)&entry->valueLow;
                    Value* target = *value;
                    if (stored != target)
                    {
                        target->low = stored->low;
                        target->high = stored->high;
                    }
                    found = true;
                    Entry* moved = entry->next;
                    if (moved == table->end)
                    {
                        if (prev)
                            prev->next = table->end;
                        entry->next = 0;
                    }
                    else
                    {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(Entry), moved, sizeof(Entry));
                        moved->next = 0;
                    }
                    ++table->count;
                }
                else
                {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!found && entry != table->end);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB

// @f4 0x140808800
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ExtractFootIKGraphVarFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ExtractFootIKGraphVarFunctor_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB

// @f4 0x140808920
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int QueryFootIKGraphVarFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = QueryFootIKGraphVarFunctor_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_2

// @f4 0x140808a40
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int RegisterFootIKDataFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = RegisterFootIKDataFunctor_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_3

// @f4 0x140808b60
namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4 {
// Under memory context 0x73 and the owner's lock: walks the owner's small
// array and hands each element whose object has the wanted exact type to the
// visitor, stopping once the visitor asks to stop.

extern __declspec(thread) uint32_t etMemContextS_2;
extern void* BShkbAnimationGraph_GraphTypeName;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name);
void** BShkbAnimationGraph_GetGraphTypeImpl(void* element);
int ReleaseFootIKDataFunctor_operator_call(void* visitor, void* element);

struct ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4
{
    explicit ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4(uint32_t context) : old(etMemContextS_2) { etMemContextS_2 = context; }
    void Restore() { etMemContextS_2 = old; }
    uint32_t old;
};

struct LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4
{
    explicit LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4(BSSpinLock* l) : lock(l) { BSSpinLock_Lock(lock, 0); }
    void Release()
    {
        if (lock)
        {
            lock->Unlock();
        }
    }
    BSSpinLock* lock;
};

struct Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4
{
    char pad00[0x40];
    uint32_t arrayFlags;   // 40: high bit set = elements stored inline
    void* arrayData;       // 48: inline storage or heap pointer
    uint32_t arraySize;    // 50
    char pad54[0xc8 - 0x54];
    BSSpinLock lock;       // c8
};

void BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4(Owner_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4* owner, void** visitor)
{
    ContextSave_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4 save(0x73);
    LockGuard_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4 guard(&owner->lock);
    int result = 1;
    for (uint32_t i = 0; i < owner->arraySize; ++i)
    {
        if (result != 1)
            break;
        void** data = (owner->arrayFlags & 0x80000000) ? (void**)&owner->arrayData : (void**)owner->arrayData;
        void** slot = &data[i];
        result = 1;
        if (*slot && *BShkbAnimationGraph_GetGraphTypeImpl(*slot) == BShkbAnimationGraph_GraphTypeName)
            result = ReleaseFootIKDataFunctor_operator_call(*visitor, *slot);
    }
    guard.Release();
    save.Restore();
}
}   // namespace ns_BSAnimationGraphManager_ForEachAnimationGraph_BGSFootIkRaycastInterfaceDB_4

// @f4 0x140808c80
namespace ns_BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB {
struct PairValue {
    uint32_t first;
    uint32_t second;
};

struct HashEntry {
    uint64_t key;
    PairValue value;
    HashEntry* next;
};

struct HashTable {
    uint32_t field00;
    uint32_t capacity;
    uint64_t field08;
    HashEntry* sentinel;
};

bool BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, PairValue* out)
{
    HashEntry* base = entries;
    HashEntry* found = 0;
    if (base) {
        HashEntry* e = base + (size_t(hash) & (table->capacity - 1));
        if (e && e->next) {
            uint64_t wanted = *key;
            do {
                if (e->key == wanted) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != table->sentinel);
        }
    }
    bool ok = found != 0;
    if (ok) {
        const PairValue* src = &found->value;
        if (src != out) {
            out->first = src->first;
            out->second = src->second;
        }
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB

// @f4 0x140808d00
namespace ns_BSTScatterTableBase_KillTable_BGSFootIkRaycastInterfaceDB {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_BGSFootIkRaycastInterfaceDB(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BGSFootIkRaycastInterfaceDB

// @f4 0x140808f50
namespace ns_BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB {
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& crc, uint64_t data, uint32_t seed);    // CRC32 of a 64-bit value

inline uint32_t CalculateCRC(uint64_t data)
{
    uint32_t crc;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(crc, data, 0);
    return crc;
}

struct Entry;

// BSTScatterTable keyed by a 64-bit value.
class ScatterTable
{
public:
    void BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB(const uint64_t* key, void* first, void* second);

    bool BSTScatterTableKernel_SetAt_BGSFootIkRaycastInterfaceDB(Entry* entries, uint32_t hash, const uint64_t* key, void* first, void* second);
    void BSTScatterTableBase_Rehash_BGSFootIkRaycastInterfaceDB();       // grows the table

    char pad00[0x20];
    Entry* entries;   // 0x20
};

// Inserts the key, growing the table until the insert succeeds.
void ScatterTable::BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB(const uint64_t* key, void* first, void* second)
{
    uint32_t hash = CalculateCRC(*key);
    while (!BSTScatterTableKernel_SetAt_BGSFootIkRaycastInterfaceDB(entries, hash, key, first, second))
        BSTScatterTableBase_Rehash_BGSFootIkRaycastInterfaceDB();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB

// @f4 0x140808fe0
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ctor

// @f4 0x14080a010
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSFootIkRaycastInterfaceDB {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_BGSFootIkRaycastInterfaceDB(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a060
namespace ns_BGSFootIkRaycastInterfaceDB_scalar_deleting_dtor {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    unsigned char m18; // +0x18
    uint8_t pad19[0x27];
    unsigned char m40; // +0x40
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSIFootIkRaycastInterfaceDB_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_72;
void* BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor(void*, int);
void* BSTScatterTableBase_dtor_BGSFootIkRaycastInterfaceDB(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* BGSFootIkRaycastInterfaceDB_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    BSTArray_CachedRaycastData_BSTArrayHeapAllocator_dtor(&apArg1->m40, apArg2);
    BSTScatterTableBase_dtor_BGSFootIkRaycastInterfaceDB(&apArg1->m18);
    BSTSingletonSDMBase_pinstanceS_72 = 0;
    apArg1->m0 = BSIFootIkRaycastInterfaceDB_vftable;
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
}   // namespace ns_BGSFootIkRaycastInterfaceDB_scalar_deleting_dtor

// @f4 0x14080a0e0
namespace ns_BSIFootIkRaycastInterfaceDB_scalar_deleting_dtor {
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(uint8_t* heap, uint32_t* state);
void MemoryManager_Deallocate(uint8_t* heap, void* block, bool flag);

class BSIFootIkRaycastInterfaceDB {
public:
    virtual ~BSIFootIkRaycastInterfaceDB() {}

    static void operator delete(void* block) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
    }
};

void* BSIFootIkRaycastInterfaceDB_scalar_deleting_dtor(BSIFootIkRaycastInterfaceDB* self, uint8_t flags) {
    self->BSIFootIkRaycastInterfaceDB::~BSIFootIkRaycastInterfaceDB();
    if (flags & 1) {
        BSIFootIkRaycastInterfaceDB::operator delete(self);
    }
    return self;
}
}   // namespace ns_BSIFootIkRaycastInterfaceDB_scalar_deleting_dtor

// @f4 0x14080a130
namespace ns_CachedRaycastData_scalar_deleting_dtor {
extern const void* const hkaRaycastInterface_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI CachedRaycastData; REASONED destroys the object and conditionally releases its storage.
void* DeleteCachedRaycastData(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkaRaycastInterface_vftable;
    if (flags & 1) {
        const uint32_t size = 40;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_CachedRaycastData_scalar_deleting_dtor

// @f4 0x14080a170
namespace ns_hkaRaycastInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkaRaycastInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkaRaycastInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkaRaycastInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkaRaycastInterface_scalar_deleting_dtor

// @f4 0x14080a1b0
namespace ns_hkbSpatialQueryInterface_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkaRaycastInterface_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkbSpatialQueryInterface_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkaRaycastInterface_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(8));
  }
  return argument1;
}
}   // namespace ns_hkbSpatialQueryInterface_scalar_deleting_dtor

// @f4 0x14080a1f0
namespace ns_hknpBSFootIKCollector_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkBaseObject_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBSFootIKCollector_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkBaseObject_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x90));
  }
  return argument1;
}
}   // namespace ns_hknpBSFootIKCollector_scalar_deleting_dtor

// @f4 0x14080a230
namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSFootIkRaycastInterfaceDB {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Allocate(uint64_t, uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void BSTScatterTableHeapAllocator_Allocate_BGSFootIkRaycastInterfaceDB(uint64_t argument1,uint32_t argument2)
{
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Allocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)((uint64_t)argument2 * 0x18), (uint64_t)(0), (uint64_t)(0));
  return;
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a280
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_Clear {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);

void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_Clear(int64_t *argument1,char argument2)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)*argument1;
  if (value1 != (uint64_t *)0x0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        ((Callback2V)(*(uint64_t *)*value1))((uint64_t)(value1), (uint64_t)(0));
        value1 = value1 + 5;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_Clear

// @f4 0x14080a2f0
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ConstructDefaultItems {
extern uint8_t CachedRaycastData_vftable[];
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ConstructDefaultItems(int64_t *argument1,uint64_t argument2,uint32_t argument3)
{
  uint64_t *value1;
  uint64_t value2;

  value1 = (uint64_t *)(*argument1 + (argument2 & 0xffffffff) * 0x28);
  if (argument3 != 0) {
    value2 = (uint64_t)argument3;
    do {
      if (value1 != (uint64_t *)0x0) {
        *value1 = reinterpret_cast<uint64_t>(CachedRaycastData_vftable);
        *(uint32_t *)(value1 + 1) = BSUntypedPointerHandle_21_5_hNull;
        value1[2] = 0;
        *(uint32_t *)(value1 + 3) = 0;
        *(uint32_t *)((int64_t)value1 + 0x1c) = 0x101;
        *(uint8_t *)(value1 + 4) = 0;
      }
      value1 = value1 + 5;
      value2 = value2 - 1;
    } while (value2 != 0);
  }
  return;
}
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_ConstructDefaultItems

// @f4 0x14080a340
namespace ns_BSTScatterTableKernel_ConstructEntry_BGSFootIkRaycastInterfaceDB {
void BSTScatterTableKernel_ConstructEntry_BGSFootIkRaycastInterfaceDB(uint64_t *argument1,uint64_t argument2,uint64_t *argument3,uint32_t *argument4)
{
  if (argument1 != (uint64_t *)0x0) {
    *argument1 = *argument3;
    *(uint32_t *)(argument1 + 1) = *argument4;
    *(uint32_t *)((int64_t)argument1 + 0xc) = argument4[1];
    argument1[2] = argument2;
  }
  return;
}
}   // namespace ns_BSTScatterTableKernel_ConstructEntry_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a360
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_Create {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_24[];
void BGSFootIkRaycastInterfaceDB_ctor(void*);

void BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_Create()
{
    BGSFootIkRaycastInterfaceDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_24);
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_Create

// @f4 0x14080a370
namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSFootIkRaycastInterfaceDB {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSTScatterTableHeapAllocator_Deallocate_BGSFootIkRaycastInterfaceDB(void* apArg1, void* apArg2)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg2, 0);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a3d0
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_DestructItems {
struct Element
{
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
};

struct Owner
{
    Element* elements;
};

void BSTArray_CachedRaycastData_BSTArrayHeapAllocator_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Element* element = &owner->elements[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        element->unk00(0);
        ++element;
    }
}
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_DestructItems

// @f4 0x14080a410
namespace ns_BSTHashMapBase_GetAt_BGSFootIkRaycastInterfaceDB {
struct HashTable;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t& hash, void* key, uint32_t seed);  // CalculateCRC32_64 (src: F4SE 0.6.23 GameUtilities.cpp)
bool BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB(HashTable* table, void* entries, uint32_t hash, void* const& key, void*& value);

struct HashTable
{
    bool Lookup(void* const& key, void*& value)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_u_int_u_int64_u_int(hash, key, 0);
        return BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB(this, entries, hash, key, value);
    }

    uint8_t unknown000[0x20];
    void* entries;
};

struct TableOwner
{
    uint8_t unknown000[0x8];
    HashTable table;
};

// Looks a key up in the owner's table and returns whether it was found.
bool BSTHashMapBase_GetAt_BGSFootIkRaycastInterfaceDB(TableOwner* owner, void* const& key, void*& value)
{
    return owner->table.Lookup(key, value);
}
}   // namespace ns_BSTHashMapBase_GetAt_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a470
namespace ns_BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB_2 {
struct HashNode
{
    void* key;
    uint8_t unknown008[8];
    HashNode* next;
};

struct HashTable
{
    uint8_t unknown000[4];
    uint32_t capacity;
    uint8_t unknown008[8];
    HashNode* sentinel;
};

struct KeyReference
{
    void* pointer;
};

HashNode* BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB_2(HashTable* table, HashNode* buckets, uint32_t hash, KeyReference* key)
{
    HashNode* found = NULL;
    if (buckets != NULL)
    {
        uint32_t bucket = (table->capacity - 1) & hash;
        HashNode* node = &buckets[bucket];
        if (node != NULL && node->next != NULL)
        {
            void* target = key->pointer;
            do
            {
                if (node->key == target)
                {
                    found = node;
                    break;
                }
                node = node->next;
            } while (node != NULL && node != table->sentinel);
        }
    }
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB_2

// @f4 0x14080a4d0
namespace ns_BSTScatterTableBase_GetAtImpl_BGSFootIkRaycastInterfaceDB {
extern void BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_GetAtImpl_BGSFootIkRaycastInterfaceDB(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];

  BSCRC32_GenerateCRC_u_int_u_int64_u_int((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  BSTScatterTableKernel_GetAt_BGSFootIkRaycastInterfaceDB((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(argument3));
  return;
}
}   // namespace ns_BSTScatterTableBase_GetAtImpl_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a540
namespace ns_BSTScatterTableKernel_GetNewEntry_BGSFootIkRaycastInterfaceDB {
// Takes a free entry from a scatter table: walks the free index down through the entry array until it reaches
// an entry with no chain link, and counts it as used. Returns null when no entry is free.

typedef unsigned int uint32_t;

// BSTScatterTable's bookkeeping (field names after CommonLibF4); a private stand-in until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x10];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_BGSFootIkRaycastInterfaceDB(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_BGSFootIkRaycastInterfaceDB(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a5b0
namespace ns_BSTScatterTableDefaultHashPolicy_hkbCharacter_Hash {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_hkbCharacter_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *value, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hkbCharacter_Hash

// @f4 0x14080a620
namespace ns_BSTSingletonSDM_InitSDM_BGSFootIkRaycastInterfaceDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_24[];
extern void* BSTSingletonSDMBase_pinstanceS_72;
void* BGSFootIkRaycastInterfaceDB_ctor(void*);

void BSTSingletonSDM_InitSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_72 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_72 = BGSFootIkRaycastInterfaceDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_24);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a650
namespace ns_BSTSingletonSDMBase_InitSDM_BGSFootIkRaycastInterfaceDB {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_24[];
extern void* BSTSingletonSDMBase_pinstanceS_72;
void* BGSFootIkRaycastInterfaceDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_72 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_72 = BGSFootIkRaycastInterfaceDB_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_24);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a6a0
namespace ns_BSTSingletonSDM_KillSDM_BGSFootIkRaycastInterfaceDB {
struct Object;

struct Object
{
    virtual void vf0(int);
};

extern Object* BSTSingletonSDMBase_pinstanceS_72;

void BSTSingletonSDM_KillSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_72 != 0)
    {
        BSTSingletonSDMBase_pinstanceS_72->vf0(0);
        BSTSingletonSDMBase_pinstanceS_72 = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a6d0
namespace ns_BSTSingletonSDMBase_KillSDM_BGSFootIkRaycastInterfaceDB {
struct Object;

struct Object
{
    virtual void vf0(int);
};

extern Object* BSTSingletonSDMBase_pinstanceS_72;

void BSTSingletonSDMBase_KillSDM_BGSFootIkRaycastInterfaceDB()
{
    if (BSTSingletonSDMBase_pinstanceS_72 != 0)
    {
        BSTSingletonSDMBase_pinstanceS_72->vf0(0);
        BSTSingletonSDMBase_pinstanceS_72 = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a700
namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSFootIkRaycastInterfaceDB {
class hkbCharacter;

struct CharacterMapKernel
{
    static void BSTScatterTableKernel_NoOpFunctor_BGSFootIkRaycastInterfaceDB(const hkbCharacter* const& __formal, const void* __formal2);
};

void CharacterMapKernel::BSTScatterTableKernel_NoOpFunctor_BGSFootIkRaycastInterfaceDB(const hkbCharacter* const&, const void*)
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a710
namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_QBuffer {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_24[];

void* BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_QBuffer()
{
    return BSTSingletonSDMOpStaticBuffer_cBuffer_24;
}
}   // namespace ns_BSTSingletonSDMOpStaticBuffer_BGSFootIkRaycastInterfaceDB_QBuffer

// @f4 0x14080a720
namespace ns_BShkbAnimationGraph_QFootIKEnabled {
struct Object;

struct Object
{
    uint8_t pad0[0x3c9];
    unsigned char m3c9; // +0x3c9
};


int BShkbAnimationGraph_QFootIKEnabled(Object* apArg1)
{
    return apArg1->m3c9;
}
}   // namespace ns_BShkbAnimationGraph_QFootIKEnabled

// @f4 0x14080a730
namespace ns_TESRace_QFootIKUseWorldRaycasts {
struct UnkObject {
    uint8_t unk000[0x1a0];
    uint32_t flags;
};

bool TESRace_QFootIKUseWorldRaycasts(UnkObject* obj)
{
    return (obj->flags >> 17) & 1;
}
}   // namespace ns_TESRace_QFootIKUseWorldRaycasts

// @f4 0x14080a740
namespace ns_CachedRaycastData_QFree {
struct Obj
{
    char pad[29];
    unsigned char f;
};

unsigned char CachedRaycastData_QFree(Obj* p)
{
    return p->f;
}
}   // namespace ns_CachedRaycastData_QFree

// @f4 0x14080a750
namespace ns_CachedRaycastData_QGraphCastResults {
// src: PC_PDB_2019 0x14080a750
class CachedRaycastData {
public:
    bool QGraphCastResults() const;
};

bool CachedRaycastData::QGraphCastResults() const
{
    return *reinterpret_cast<const bool*>(reinterpret_cast<const char*>(this) + 0x1f);
}
}   // namespace ns_CachedRaycastData_QGraphCastResults

// @f4 0x14080a760
namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSFootIkRaycastInterfaceDB {
// src: PC_PDB_2019 0x14080a760  BSTScatterTableEntry::QKey
struct hkbCharacter;

struct BSTScatterTableEntry
{
    virtual const hkbCharacter* const& QKey() const;
};

const hkbCharacter* const& BSTScatterTableEntry::QKey() const
{
    return *(const hkbCharacter* const*)this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QKey_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a770
namespace ns_BSTScatterTableEntry_QKey_BGSFootIkRaycastInterfaceDB {
// src: PC_PDB_2019 0x14080a770  BSTScatterTableEntry::QKey
struct hkbCharacter;

struct BSTScatterTableEntry
{
    virtual hkbCharacter* const& QKey() const;
};

hkbCharacter* const& BSTScatterTableEntry::QKey() const
{
    return *(hkbCharacter* const*)this;
}
}   // namespace ns_BSTScatterTableEntry_QKey_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a780
namespace ns_CachedRaycastData_QRefr {
class TESObjectREFR;
class bhkWorld;

// Handle to an object in the handle table: 21 index bits, 5 age bits.
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    unsigned int iBits;
};

template <class T, class HANDLE>
class BSPointerHandle : public HANDLE
{
};

class hkbSpatialQueryInterface
{
public:
    virtual ~hkbSpatialQueryInterface();
};

class CachedRaycastData : public hkbSpatialQueryInterface
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > QRefr() const;

    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRefr;
    bhkWorld*    pWorld;
    unsigned int uiGroup;
    bool         bUseWorldRaycast;
    bool         bFree;
    bool         bGraphSynced;
    bool         bGraphCastResults;
    bool         bGraphFootIKEnable;
};

// src: PC_PDB_2019 0x14080a780
// Returns the handle of the reference the raycast data belongs to.
BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CachedRaycastData::QRefr() const
{
    return hRefr;
}
}   // namespace ns_CachedRaycastData_QRefr

// @f4 0x14080a790
namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSFootIkRaycastInterfaceDB {
extern unsigned char BSTScatterTableKernel_deadbeef_169[];

void* BSTScatterTableKernel_QTerminatorAddr_BGSFootIkRaycastInterfaceDB()
{
    return BSTScatterTableKernel_deadbeef_169;
}
}   // namespace ns_BSTScatterTableKernel_QTerminatorAddr_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a7a0
namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSFootIkRaycastInterfaceDB {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableDefaultKVStorage_QValue_BGSFootIkRaycastInterfaceDB(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_QValue_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a7b0
namespace ns_BSTScatterTableEntry_QValue_BGSFootIkRaycastInterfaceDB {
// An object whose second word is handed out by address.
struct Object
{
    uint64_t unk00; // 000
    uint64_t unk08; // 008
};

// Returns the address of the object's field at 0x08.
uint64_t* BSTScatterTableEntry_QValue_BGSFootIkRaycastInterfaceDB(Object* object)
{
    return &object->unk08;
}
}   // namespace ns_BSTScatterTableEntry_QValue_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a7c0
namespace ns_BSTScatterTableBase_Rehash_BGSFootIkRaycastInterfaceDB {
// Grows a heap-allocated scatter table to twice its size and moves every used entry into the new block.

// The engine heap.  src: PC_PDB_2019
class MemoryManager {
public:
    // src: PC_PDB_2019 0x1400048a0
    static MemoryManager& Instance();

    // src: PC_PDB_2019 0x141b0efd0
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* manager, uint32_t* state);
};

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& MemoryManager::Instance()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

// src: PC_PDB_2019
namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(uint32_t& crc, uint64_t value, uint32_t seed);
}

// src: PC_PDB_2019
class hkbCharacter;

// src: PC_PDB_2019
class TESObjectREFR;

// src: PC_PDB_2019
template <uint32_t IndexBits, uint32_t AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// src: PC_PDB_2019
template <class T, class Handle>
class BSPointerHandle {
public:
    Handle handle;
};

// src: PC_PDB_2019
template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};
// src: PC_PDB_2019
struct BSTScatterTableDefaultKVStorage {
};

// src: PC_PDB_2019
template <class Key>
struct BSTScatterTableDefaultHashPolicy {
    uint32_t operator()(Key key) const
    {
        uint32_t crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uint64_t>(key), 0);
        return crc;
    }
};

// One slot of a scatter table; `next` is null while the slot is free.  src: PC_PDB_2019
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

// Keeps the entry block on the engine heap.  src: PC_PDB_2019
template <class Entry>
struct BSTScatterTableHeapAllocator {
    Entry* Allocate(uint32_t count)
    {
        return static_cast<Entry*>(MemoryManager::Instance().Allocate(count * sizeof(Entry), 0, false));
    }
    void Deallocate(Entry* block) { MemoryManager::Instance().Deallocate(block, false); }

    uint64_t unk00;
    Entry* entries;
};

// src: PC_PDB_2019
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, uint32_t MinSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
    typedef Allocator AllocatorType;
    enum { MinimumSize = MinSize };
};

// The table bookkeeping and the algorithms on a block of entries.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableKernel {
public:
    typedef typename Traits::EntryType Entry;

    // src: PC_PDB_2019
    bool SetAt(Entry* entries, uint32_t hash, Entry* source);

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    Entry* sentinel;
};

// A scatter table with its entry block.  src: PC_PDB_2019
template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::HashPolicyType HashPolicy;

    typename Traits::AllocatorType allocator;

private:
    // src: PC_PDB_2019
    void Rehash();
};

template <class Traits>
void BSTScatterTableBase<Traits>::Rehash()
{
    uint32_t oldCapacity = this->capacity;
    Entry* oldEntries = allocator.entries;
    uint32_t newCapacity = oldCapacity ? oldCapacity * 2 : Traits::MinimumSize;
    Entry* newEntries = allocator.Allocate(newCapacity);
    this->capacity = newCapacity;
    this->free = newCapacity;
    allocator.entries = newEntries;
    this->lastFree = newCapacity;
    if (newEntries) {
        for (uint32_t i = newCapacity; i; --i) {
            newEntries->next = 0;
            ++newEntries;
        }
    }
    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t count = oldCapacity;
        while (count) {
            --count;
            if (entry->next) {
                this->SetAt(allocator.entries, HashPolicy()(entry->key), entry);
            }
            ++entry;
        }
        allocator.Deallocate(oldEntries);
    }
}

typedef BSTScatterTableEntry<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTScatterTableDefaultKVStorage> TableEntry;
typedef BSTScatterTableTraits<const hkbCharacter*, BSTTuple<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, int>, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<const hkbCharacter*>, BSTScatterTableHeapAllocator<TableEntry>, 8> TableTraits;

// src: PC_PDB_2019 0x14080a7c0
template void BSTScatterTableBase<TableTraits>::Rehash();
}   // namespace ns_BSTScatterTableBase_Rehash_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a8d0
namespace ns_BSTHashMapBase_RemoveAt_BGSFootIkRaycastInterfaceDB {
// addr: 0x14080a8d0
// src: PC_PDB_2019 0x14080a8d0
// src: public symbol name, PC_PDB_2019 0x14080a8d0

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, void* key, uint32_t seed);

struct ScatterTable {
    char unknown000[0x20];
    void* entries;
};

struct ExtractValueFunctor {
    void* value;
};

bool BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB(ScatterTable* table, void* entries, uint32_t hash, void** key, ExtractValueFunctor* functor);

struct HashMap {
    void** vtable;
    ScatterTable table;
};

// Removes the entry for the given key from the map.
void BSTHashMapBase_RemoveAt_BGSFootIkRaycastInterfaceDB(HashMap* map, void** key, void* value)
{
    ScatterTable* table = &map->table;
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, *key, 0);
    ExtractValueFunctor functor;
    functor.value = value;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB(table, table->entries, hash, key, &functor);
}
}   // namespace ns_BSTHashMapBase_RemoveAt_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a930
namespace ns_BSTScatterTableKernel_RemoveAt_BGSFootIkRaycastInterfaceDB {
void BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB(void* object, void* source, void* count, void* context, void*& value);

void BSTScatterTableKernel_RemoveAt_BGSFootIkRaycastInterfaceDB(void* object, void* source, void* count, void* context, void* value)
{
    void* copy = value;
    BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB(object, source, count, context, copy);
}
}   // namespace ns_BSTScatterTableKernel_RemoveAt_BGSFootIkRaycastInterfaceDB

// @f4 0x14080a960
namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSFootIkRaycastInterfaceDB {
extern void BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint64_t, uint64_t, uint64_t);

void BSTScatterTableBase_RemoveAtImpl_BGSFootIkRaycastInterfaceDB(int64_t argument1,uint64_t *argument2,uint64_t argument3)
{
  uint32_t buffer8 [2];
  uint64_t home18;

  BSCRC32_GenerateCRC_u_int_u_int64_u_int((uint64_t)(buffer8), (uint64_t)(*argument2), (uint64_t)(0));
  home18 = argument3;
  BSTScatterTableKernel_ConditionalRemoveAt_BGSFootIkRaycastInterfaceDB((uint64_t)(argument1), (uint64_t)(*(uint64_t *)(argument1 + 0x20)), (uint64_t)(buffer8[0]), (uint64_t)(argument2), (uint64_t)(&home18));
  return;
}
}   // namespace ns_BSTScatterTableBase_RemoveAtImpl_BGSFootIkRaycastInterfaceDB

// @f4 0x14080aa10
namespace ns_BSTScatterTableKernel_SetAt_BGSFootIkRaycastInterfaceDB_2 {
struct ScatterEntry {
    uint64_t key;
    uint8_t val[8];
    ScatterEntry* next;
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BGSFootIkRaycastInterfaceDB(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    bool SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry);
};

// src: PC_PDB_2019 0x14080aa10
bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t hash, ScatterEntry* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BGSFootIkRaycastInterfaceDB(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&existingHash, entry->key, 0);
            ScatterEntry* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry), srcEntry, sizeof(ScatterEntry));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BGSFootIkRaycastInterfaceDB_2

// @f4 0x14080ab60
namespace ns_BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB_2 {
// Inserts a key and its value into a scatter table keyed by 64-bit values, growing the table until the
// insertion succeeds.

typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;

void BSCRC32_GenerateCRC_u_int_u_int64_u_int(uint32_t* hash, uint64_t key, uint32_t seed);  // the engine's hash of a 64-bit key

inline uint32_t HashKey(const uint64_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_u_int_u_int64_u_int(&hash, key, 0);
    return hash;
}

// BSTScatterTable<uint64_t, uint64_t, ...> (src: the symbol map's name of the grow function); a private stand-in
// until include/ has the type.
class ScatterTable
{
public:
    struct Entry
    {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    // Inserts into a table with room; false when it has none. The last argument is a one-byte out flag that
    // this callee leaves unset.
    bool BSTScatterTableKernel_SetAt_BGSFootIkRaycastInterfaceDB(Entry* table, uint32_t hash, const uint64_t& key, const uint64_t& value, bool& flag);
    void BSTScatterTableBase_Rehash_BGSFootIkRaycastInterfaceDB();  // grows the table
    void BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB_2(const uint64_t& key, const uint64_t& value);

    unsigned char unknown000[0x20];
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB_2(const uint64_t& key, const uint64_t& value)
{
    uint32_t hash = HashKey(key);
    bool flag;
    while (!BSTScatterTableKernel_SetAt_BGSFootIkRaycastInterfaceDB(entries, hash, key, value, flag))
        BSTScatterTableBase_Rehash_BGSFootIkRaycastInterfaceDB();
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BGSFootIkRaycastInterfaceDB_2

// @f4 0x14080ac10
namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize {
// src: PC_PDB_2019 0x14080ac10

// The element type of the cached raycast array. This unit only needs its stride (0x28 bytes) and its
// virtual destructor: the array destroys items through the vtable.
class CachedRaycastData
{
public:
    virtual ~CachedRaycastData();

private:
    uint8_t m_body[0x20];
};

// The engine's dynamic array: the heap block of BSTArrayHeapAllocator, the element count of BSTArrayBase.
template <class T, class Allocator>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool SetSize(uint32_t aiNewSize);

private:
    void ConstructDefaultItems(uint32_t aiStart, uint32_t aiCount);
    void DestructItems(uint32_t aiStart, uint32_t aiCount);
};

bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t aiCount, uint32_t aiItemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t aiMinCount, uint32_t aiFrontCount,
                   uint32_t aiShiftCount, uint32_t aiBackCount, uint32_t aiItemSize);

// src: PC_PDB_2019 0x14080ac10
template <class T, class Allocator>
bool BSTArray<T, Allocator>::SetSize(uint32_t aiNewSize)
{
    bool bOK = true;
    if (aiNewSize == 0)
    {
        if (data)
        {
            if (size)
            {
                T* pItem = static_cast<T*>(data);
                size_t uiCount = size;
                do
                {
                    pItem->~T();
                    ++pItem;
                } while (--uiCount);
            }
            size = 0;
        }
    }
    else if (aiNewSize == size)
    {
        bOK = true;
    }
    else
    {
        if (aiNewSize > capacity)
        {
            if (capacity == 0)
                bOK = BSTArrayHeapAllocator_Allocate(this, aiNewSize, sizeof(T));
            else
                bOK = BSTArrayHeapAllocator_Reallocate(this, aiNewSize, size, 0, 0, sizeof(T));
            if (bOK)
                ConstructDefaultItems(size, aiNewSize - size);
        }
        else if (aiNewSize < size)
        {
            DestructItems(aiNewSize, size - aiNewSize);
        }
        else
        {
            ConstructDefaultItems(size, aiNewSize - size);
        }
    }
    if (bOK)
        size = aiNewSize;
    return bOK;
}

template bool BSTArray<CachedRaycastData, BSTArrayHeapAllocator>::SetSize(uint32_t aiNewSize);
}   // namespace ns_BSTArray_CachedRaycastData_BSTArrayHeapAllocator_SetSize

// @f4 0x14080ad50
namespace ns_hknpBSFootIKCollector_addHit {
// src: PC_PDB_2019 0x14080ad50
// Shared/Animation/BGSFootIkRaycastInterfaceDB.cpp: the foot IK ray collector keeps the closest hit, but
// skips bodies flagged 0x10 in the world's body array.

// src: PC_PDB_2019 (hknpBodyId)
struct hknpBodyId
{
    uint32_t m_serialAndIndex;
    uint32_t value() const { return m_serialAndIndex; }
};

// src: Havok (thread safety check of a world, read access bracket)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess() throw();
    void releaseReadAccess() throw();
};

// src: Havok (scoped read access on a thread safety check)
class hknpReadAccessScope
{
public:
    hknpReadAccessScope(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
    ~hknpReadAccessScope() { m_check.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_check;
};

// src: PC_PDB_2019 (hknpBody, reduced)
struct hknpBody
{
    char m_pad[0x40];
    uint32_t m_flags;               // 0x40
    char m_pad2[0x4c];
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpReadAccessScope scope(m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    char m_pad[0x20];
    hkArray<hknpBody> m_bodies;                         // 0x020
    char m_pad2[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690
};

// src: PC_PDB_2019 (bhkWorld, reduced)
class bhkWorld
{
public:
    char m_pad[0x60];
    hknpWorld* m_pWorld;            // 0x60
};

// src: PC_PDB_2019 (hknpCollisionResult::BodyInfo)
struct hknpCollisionResultBodyInfo
{
    hknpBodyId m_bodyId;
    char m_pad[0x14];
};

// src: PC_PDB_2019 (hknpCollisionResult, reduced)
struct hknpCollisionResult
{
    char m_pad[0x28];
    hknpCollisionResultBodyInfo m_queryBodyInfo;    // 0x28
    hknpCollisionResultBodyInfo m_hitBodyInfo;      // 0x40
};

// src: PC_PDB_2019 (hknpClosestHitCollector, reduced)
class hknpClosestHitCollector
{
public:
    virtual ~hknpClosestHitCollector();
    virtual void reset();
    virtual void hasHit();
    virtual void addHit(const hknpCollisionResult& arHit);

    char m_pad[0x88];
};

namespace
{
    // src: PC_PDB_2019 (`anonymous namespace'::hknpBSFootIKCollector)
    class hknpBSFootIKCollector : public hknpClosestHitCollector
    {
    public:
        virtual void addHit(const hknpCollisionResult& arHit);

        bhkWorld* pWorld;           // 0x90
    };

    void hknpBSFootIKCollector::addHit(const hknpCollisionResult& arHit)
    {
        const hknpBody& body = pWorld->m_pWorld->getBody(arHit.m_hitBodyInfo.m_bodyId);
        if ((body.m_flags & 0x10) == 0)
        {
            hknpClosestHitCollector::addHit(arHit);
        }
    }
}
}   // namespace ns_hknpBSFootIKCollector_addHit

// @f4 0x14080ae20
namespace ns_CachedRaycastData_getNearbyRigidBodies {
// Does nothing (an empty override or callback).
void CachedRaycastData_getNearbyRigidBodies()
{
}
}   // namespace ns_CachedRaycastData_getNearbyRigidBodies

// @f4 0x14080ae30
namespace ns_CachedRaycastData_lock {
// Does nothing (an empty override or callback).
void CachedRaycastData_lock()
{
}
}   // namespace ns_CachedRaycastData_lock

// @f4 0x14080ae40
namespace ns_CachedRaycastData_unlock {
// Does nothing (an empty override or callback).
void CachedRaycastData_unlock()
{
}
}   // namespace ns_CachedRaycastData_unlock

// @f4 0x142a6c320
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c350
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSFootIkRaycastInterfaceDB {
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSFootIkRaycastInterfaceDB(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c360
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c370
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2

// @f4 0x142a6c380
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3 {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3

// @f4 0x142a6c390
namespace ns_init_CachedCharacterMapLockS {
extern uint32_t CachedCharacterMapLockS_uiLockCount;

void init_CachedCharacterMapLockS()
{
    CachedCharacterMapLockS_uiLockCount = 0;
}
}   // namespace ns_init_CachedCharacterMapLockS

// @f4 0x142a6c3a0
namespace ns_init_DEG_15_BGSFootIkRaycastInterfaceDB {
extern float DEG_1_BGSFootIkRaycastInterfaceDB;
extern float DEG_15_BGSFootIkRaycastInterfaceDB;

// Derives one global setting from another at startup.
void init_DEG_15_BGSFootIkRaycastInterfaceDB()
{
    DEG_15_BGSFootIkRaycastInterfaceDB = DEG_1_BGSFootIkRaycastInterfaceDB * 15.0f;
}
}   // namespace ns_init_DEG_15_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c3c0
namespace ns_init_DEG_1_BGSFootIkRaycastInterfaceDB {
extern float DEG_TO_RAD_BGSFootIkRaycastInterfaceDB;
extern float DEG_1_BGSFootIkRaycastInterfaceDB;

void init_DEG_1_BGSFootIkRaycastInterfaceDB()
{
    DEG_1_BGSFootIkRaycastInterfaceDB = DEG_TO_RAD_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_DEG_1_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c3e0
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB {
extern unsigned char EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB[];
void SubgraphIdentifier_ctor_u_int64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB()
{
	SubgraphIdentifier_ctor_u_int64(EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c3f0
namespace ns_init_FootIKEnabledNameSC {
struct BSFixedString;
extern BSFixedString FootIKEnabledNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_FootIKEnabledNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "FootIKEnable" string and schedules its release.  src: STRING "FootIKEnable"
int init_FootIKEnabledNameSC()
{
    BSFixedString_ctor_char(&FootIKEnabledNameSC, "FootIKEnable");
    return atexit_atonexit(atexit_FootIKEnabledNameSC);
}
}   // namespace ns_init_FootIKEnabledNameSC

// @f4 0x142a6c420
namespace ns_init_IsSyncedNameSC {
struct BSFixedString;
extern BSFixedString IsSyncedNameSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_IsSyncedNameSC();
int atexit_atonexit(void (*function)());

// Builds the global "bIsSynced" string and schedules its release.  src: STRING "bIsSynced"
int init_IsSyncedNameSC()
{
    BSFixedString_ctor_char(&IsSyncedNameSC, "bIsSynced");
    return atexit_atonexit(atexit_IsSyncedNameSC);
}
}   // namespace ns_init_IsSyncedNameSC

// @f4 0x142a6c450
namespace ns_init_LegCastResultsSC {
struct BSFixedString;
extern BSFixedString LegCastResultsSC;
void BSFixedString_ctor_char(BSFixedString* string, const char* text);
void atexit_LegCastResultsSC();
int atexit_atonexit(void (*function)());

// Builds the global "bLegCastResults" string and schedules its release.  src: STRING "bLegCastResults"
int init_LegCastResultsSC()
{
    BSFixedString_ctor_char(&LegCastResultsSC, "bLegCastResults");
    return atexit_atonexit(atexit_LegCastResultsSC);
}
}   // namespace ns_init_LegCastResultsSC

// @f4 0x142a6c480
namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB {
extern float fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
extern float fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB()
{
    fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB = 1.0f / fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c4a0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB {
extern float DEG_15_BGSFootIkRaycastInterfaceDB;
extern float fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB()
{
    fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB = DEG_15_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c4c0
namespace ns_init_Movement_Constants_fSmallAngleS_BGSFootIkRaycastInterfaceDB {
extern float DEG_1_BGSFootIkRaycastInterfaceDB;
extern float fSmallAngleS_BGSFootIkRaycastInterfaceDB;

void init_Movement_Constants_fSmallAngleS_BGSFootIkRaycastInterfaceDB()
{
    fSmallAngleS_BGSFootIkRaycastInterfaceDB = DEG_1_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c4e0
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB {
extern float DEG_1_BGSFootIkRaycastInterfaceDB;
extern float fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB;

void init_Movement_Constants_fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB()
{
    fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB = DEG_1_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c500
namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB {
extern float fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vBS2HkScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB;
extern float vBS2HkScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB()
{
    vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB = fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
    vBS2HkScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB = fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
    vBS2HkScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB = fBS2HkScaleSC_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BGSFootIkRaycastInterfaceDB

// @f4 0x142a6c530
namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB {
extern float fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
extern float vHk2BSScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB;
extern float vHk2BSScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB()
{
    vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB = fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
    vHk2BSScaleSC_m128_f32_1_BGSFootIkRaycastInterfaceDB = fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
    vHk2BSScaleSC_m128_f32_2_BGSFootIkRaycastInterfaceDB = fHk2BSScaleSC_BGSFootIkRaycastInterfaceDB;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc2790
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// Releases the global table's slots at exit, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB()
{
    int i = 0x1fffff;
    TableSlot* slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc27f0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB

// @f4 0x142bc2800
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_2

// @f4 0x142bc2810
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3 {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSFootIkRaycastInterfaceDB_3

// @f4 0x142bc2820
namespace ns_atexit_FootIKEnabledNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FootIKEnabledNameSC;
void BSFixedString_dtor(void *object);

void atexit_FootIKEnabledNameSC() { BSFixedString_dtor(&FootIKEnabledNameSC); }
}   // namespace ns_atexit_FootIKEnabledNameSC

// @f4 0x142bc2830
namespace ns_atexit_IsSyncedNameSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IsSyncedNameSC;
void BSFixedString_dtor(void *object);

void atexit_IsSyncedNameSC() { BSFixedString_dtor(&IsSyncedNameSC); }
}   // namespace ns_atexit_IsSyncedNameSC

// @f4 0x142bc2840
namespace ns_atexit_LegCastResultsSC {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char LegCastResultsSC;
void BSFixedString_dtor(void *object);

void atexit_LegCastResultsSC() { BSFixedString_dtor(&LegCastResultsSC); }
}   // namespace ns_atexit_LegCastResultsSC
