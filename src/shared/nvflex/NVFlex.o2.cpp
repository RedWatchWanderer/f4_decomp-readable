// Functions of shared/nvflex/NVFlex in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <windows.h>
#include <stdint.h>
#include <intrin.h>
#include <atomic>

// @f4 0x1402695a0
namespace ns_lambda_e900c8bb_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_e900c8bb_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation_2(static_cast<char*>(BSTSingletonSDMBase_pinstanceS) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_e900c8bb_operator_call

// @f4 0x140269620
namespace ns_lambda_987ced20_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;

void BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_987ced20_operator_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_BGSAIWorldLocation(static_cast<char*>(BSTSingletonSDMBase_pinstanceS_2) + 0x200, item, key);
    }
    return false;
}
}   // namespace ns_lambda_987ced20_operator_call

// @f4 0x1402696b0
namespace ns_lambda_f8156feb_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f8156feb_operator_call(void* context, ManagedObject* const& object)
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
}   // namespace ns_lambda_f8156feb_operator_call

// @f4 0x140269700
namespace ns_lambda_f8156feb_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS;

void BSResource_EntryDBBase_ForceLoadEntry_BGSAIWorldLocation(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f8156feb_helper_func_cdecl(ManagedObject* const& object)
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
}   // namespace ns_lambda_f8156feb_helper_func_cdecl

// @f4 0x140269780
namespace ns_lambda_e9da738e_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool lambda_e9da738e_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, entry);
    return true;
}
}   // namespace ns_lambda_e9da738e_operator_call

// @f4 0x1402697a0
namespace ns_lambda_e9da738e_helper_func_cdecl {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_2;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool lambda_e9da738e_helper_func_cdecl(void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_2, handle);
    return true;
}
}   // namespace ns_lambda_e9da738e_helper_func_cdecl

// @f4 0x140269810
namespace ns_BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnCreatureEvent {
// src: PC_PDB_2019 0x140269810
// BSTArray<NVFlex::SpawnCreatureEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnCreatureEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESObjectCELL;

namespace NVFlex {
struct SpawnCreatureEvent {
    TESObjectCELL* cell;
    const char* creatureName;
    NiPoint3 origin;
    NiPoint3 velocity;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnCreatureEvent&>(unsigned int, unsigned int, const NVFlex::SpawnCreatureEvent&);
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnCreatureEvent

// @f4 0x1402699c0
namespace ns_BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnDebrisEvent {
class BSFixedString;
extern void BSFixedString_ctor_BSFixedString(BSFixedString*, const BSFixedString&) throw();
class BSFixedString {
public:
    BSFixedString(const BSFixedString& other) { BSFixedString_ctor_BSFixedString(this, other); }
private:
    const char* data;
};

struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& other) : x(other.x), y(other.y), z(other.z) {}
};

namespace NVFlex {
struct SpawnDebrisEvent {
    void* field00;
    unsigned field08;
    unsigned field0C;
    void* field10;
    BSFixedString name;
    void* field20;
    NiPoint3 point;
    float field34, field38, field3C;
};
}

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x1402699c0
void BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnDebrisEvent&>(
    unsigned aiStartIndex, unsigned aiCount, const NVFlex::SpawnDebrisEvent& aP0)
{
    NVFlex::SpawnDebrisEvent* next = static_cast<NVFlex::SpawnDebrisEvent*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next)
        new (next) NVFlex::SpawnDebrisEvent(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnDebrisEvent

// @f4 0x140269a70
namespace ns_BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnExplosionEvent {
// src: PC_PDB_2019 0x140269a70
// BSTArray<NVFlex::SpawnExplosionEvent,BSTArrayHeapAllocator>::ConstructItems<NVFlex::SpawnExplosionEvent const&>
// (Shared/NVFlex/NVFlex.cpp)

struct NiPoint3 {
    float x, y, z;
    NiPoint3() {}
    NiPoint3(const NiPoint3& o) : x(o.x), y(o.y), z(o.z) {}
};

class TESObjectCELL;

namespace NVFlex {
struct SpawnExplosionEvent {
    TESObjectCELL* cell;
    const char* weapName;
    NiPoint3 position;
    float radius;
    float strength;
    float bias;
    float lifetime;
};
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
private:
    template <class A0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0);
};

template <class T, class Allocator>
template <class A0>
void BSTArray<T, Allocator>::ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, A0 aP0)
{
    T* p = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i) {
        ::new (p) T(aP0);
        ++p;
    }
}

template void BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>::ConstructItems<const NVFlex::SpawnExplosionEvent&>(unsigned int, unsigned int, const NVFlex::SpawnExplosionEvent&);
}   // namespace ns_BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnExplosionEvent

// @f4 0x140269c50
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_ctor

// @f4 0x140269c70
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140269c90
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140269cb0
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_ctor

// @f4 0x140269d60
namespace ns_BSSemaphore_ctor_void {
struct Semaphore
{
    HANDLE handle;
};

Semaphore* BSSemaphore_ctor_void(Semaphore* semaphore)
{
    semaphore->handle = CreateSemaphoreA(nullptr, 0, 1, nullptr);
    return semaphore;
}
}   // namespace ns_BSSemaphore_ctor_void

// @f4 0x140269d90
namespace ns_BSSemaphoreBase_ctor {
// A counting semaphore.
struct Semaphore {
    HANDLE handle;
};

// Creates the semaphore with the given initial and maximum count.
Semaphore* BSSemaphoreBase_ctor(Semaphore* semaphore, LONG initialCount, LONG maximumCount) {
    semaphore->handle = CreateSemaphoreA(0, initialCount, maximumCount, 0);
    return semaphore;
}
}   // namespace ns_BSSemaphoreBase_ctor

// @f4 0x140269db0
namespace ns_NVFlex_FlexThread_ctor {
// The engine's thread base.  src: PC_PDB_2019
class BSThread
{
public:
    BSThread();
    virtual void Unknown00();
    char pad008[0x48];
};

namespace NVFlex
{
// The semaphore.  src: PC_PDB_2019
class BSSemaphore
{
public:
    BSSemaphore(long initialCount, long maxCount)
        : m_handle(CreateSemaphoreA(NULL, initialCount, maxCount, NULL)) {}
    void* m_handle;
};

class FlexThread : public BSThread
{
public:
    FlexThread();
    virtual void Unknown01();

    bool exit;          // 0x50
    bool workBegun;     // 0x51
    char pad052[6];
    BSSemaphore workReady;     // 0x58
    BSSemaphore workFinished;  // 0x60
};
}


NVFlex::FlexThread::FlexThread() : workReady(0, 1), workFinished(0, 1)
{
    exit = false;
    workBegun = false;
}
}   // namespace ns_NVFlex_FlexThread_ctor

// @f4 0x140269e60
namespace ns_NVFlex_SpawnDebrisEvent_ctor_NVFlex_SpawnDebrisEvent {
uint64_t BSFixedString_ctor_BSFixedString(uint64_t, uint64_t);

uint64_t NVFlex_SpawnDebrisEvent_ctor_NVFlex_SpawnDebrisEvent(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(arg1) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg2 + 0x8);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0x10) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>((arg1 + 0x18) - 0xc) = value5;
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>((arg2 + 0x18) - 0x8);
    *reinterpret_cast<uint64_t*>((arg1 + 0x18) - 0x8) = value7;
    BSFixedString_ctor_BSFixedString((arg1 + 0x18), (arg2 + 0x18));
    const uint64_t value10 = *reinterpret_cast<const uint64_t*>(arg2 + 0x20);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arg2 + 0x28);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arg2 + 0x2c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x2c) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arg2 + 0x30);
    *reinterpret_cast<uint32_t*>(arg1 + 0x30) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arg2 + 0x34);
    *reinterpret_cast<uint32_t*>(arg1 + 0x34) = value18;
    const uint32_t value20 = *reinterpret_cast<const uint32_t*>(arg2 + 0x38);
    *reinterpret_cast<uint32_t*>(arg1 + 0x38) = value20;
    const uint32_t value22 = *reinterpret_cast<const uint32_t*>(arg2 + 0x3c);
    *reinterpret_cast<uint32_t*>(arg1 + 0x3c) = value22;
    return arg1;
}
}   // namespace ns_NVFlex_SpawnDebrisEvent_ctor_NVFlex_SpawnDebrisEvent

// @f4 0x140269ee0
namespace ns_NVFlex_SpawnDebrisEvent_ctor_void {
extern "C" {
void BSFixedString_ctor_void(void* obj);
}

// NVFlex_SpawnDebrisEvent_ctor_void: initialize the embedded object and return this.
void* NVFlex_SpawnDebrisEvent_ctor_void(void* self)
{
    BSFixedString_ctor_void((char*)self + 0x18);
    return self;
}
}   // namespace ns_NVFlex_SpawnDebrisEvent_ctor_void

// @f4 0x140269f50
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor {
struct NVFlex_Simulation;  // NVFlex::Simulation
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SimulationPtrArray::BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_dtor

// @f4 0x140269f90
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnCreatureEventArray::BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_dtor

// @f4 0x140269fd0
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_dtor {
// The engine's pooled string handle.  src: PC_PDB_2019 (class name)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

class NVFlex
{
public:
    // An element of the array; its fields are not identified yet.
    struct SpawnDebrisEvent
    {
        uint64_t unk00;
        uint64_t unk08;
        uint64_t unk10;
        BSFixedString unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint64_t unk38;
    };
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// The engine's dynamic array: the allocator's block followed by the element count.  src: PC_PDB_2019 (class name)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray();

    void Clear(bool freeMemory)
    {
        T* items = static_cast<T*>(this->data);
        if (items) {
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~T();
            }
            if (freeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }
};

// Destroys every element, frees the block, and destroys the bases.
// src: PC_PDB_2019 0x140269fd0
template <class T, class Allocator>
BSTArray<T, Allocator>::~BSTArray()
{
    Clear(true);
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}

template BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>::~BSTArray();
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14026a040
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void NVFlex_SpawnExplosionEventArray::BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_dtor

// @f4 0x14026a100
namespace ns_BSSemaphore_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int BSSemaphore_dtor(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace ns_BSSemaphore_dtor

// @f4 0x14026a110
namespace ns_BSSemaphoreBase_dtor {
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* apHandle);

int BSSemaphoreBase_dtor(void** apThis)
{
	return CloseHandle(*apThis);
}
}   // namespace ns_BSSemaphoreBase_dtor

// @f4 0x14026a120
namespace ns_NVFlex_FlexThread_dtor {
uint64_t BSThread_dtor(uint64_t);

uint64_t NVFlex_FlexThread_dtor(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value1)));
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    static_cast<uint32_t>(CloseHandle(reinterpret_cast<void*>(value3)));
    return BSThread_dtor(arg1);
}
}   // namespace ns_NVFlex_FlexThread_dtor

// @f4 0x14026a160
namespace ns_NiPointer_NVFlex_DebrisInstanceManager_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_NVFlex_DebrisInstanceManager_operator_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_NVFlex_DebrisInstanceManager_operator_assign

// @f4 0x14026a2b0
namespace ns_NVFlex_FlexThread_scalar_deleting_dtor {
struct Object;

struct Object
{
    uint8_t pad0[0x58];
    void* m58; // +0x58
    void* m60; // +0x60
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSThread_dtor(void*);

void* NVFlex_FlexThread_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    CloseHandle(apArg1->m60);
    CloseHandle(apArg1->m58);
    BSThread_dtor(apArg1);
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
}   // namespace ns_NVFlex_FlexThread_scalar_deleting_dtor

// @f4 0x14026a320
namespace ns_NVFlex_Simulation_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void NVFlex_Simulation_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* NVFlex_Simulation_scalar_deleting_dtor(void* object, uint32_t flags)
{
    NVFlex_Simulation_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_NVFlex_Simulation_scalar_deleting_dtor

// @f4 0x14026a380
namespace ns_NVFlex_SpawnDebrisEvent_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedString_dtor(void*);

void* NVFlex_SpawnDebrisEvent_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BSFixedString_dtor((char*)apArg1 + 0x18);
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
}   // namespace ns_NVFlex_SpawnDebrisEvent_scalar_deleting_dtor

// @f4 0x14026a3e0
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Add

// @f4 0x14026a4e0
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Add {
uint64_t BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnDebrisEvent(uint64_t, uint32_t, uint32_t, uint64_t);

uint32_t BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Add(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value281 = *reinterpret_cast<const uint32_t*>(arg1 + 0x8);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocatorFunctor1(reinterpret_cast<BSTArrayHeapAllocator*>(arg1));
    const uint32_t callResult571 = reinterpret_cast<BSTArrayBase*>((arg1 + 16))->AddUninitialized(allocatorFunctor1, static_cast<uint32_t>(value281), static_cast<uint32_t>(0x40));
    if (!(callResult571 == 0xffffffffu)) {
        BSTArray_ConstructItems_u_int_u_int_NVFlex_SpawnDebrisEvent(arg1, callResult571, 1, arg2);
    }
    return callResult571;
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Add

// @f4 0x14026a550
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Add {
// One element of the array: two pointers followed by seven words.
// src: reasoned name
struct Item
{
    void* p0;        // 0x00
    void* p8;        // 0x08
    uint32_t d10;    // 0x10
    uint32_t d14;    // 0x14
    uint32_t d18;    // 0x18
    uint32_t d1c;    // 0x1c
    uint32_t d20;    // 0x20
    uint32_t d24;    // 0x24
    uint32_t d28;    // 0x28
};

// The array: the heap allocator followed by the shared base with its size.
// src: reasoned name
struct ItemArray
{
    BSTArrayHeapAllocator allocator;  // 0x00
    BSTArrayBase base;                // 0x10
};

// Appends a copy of the item and returns its index, or -1 when the array could
// not grow.  src: reasoned name
uint32_t BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Add(ItemArray* self, const Item* item)
{
    uint32_t capacity = self->allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&self->allocator);
    uint32_t index = self->base.AddUninitialized(functor, capacity, sizeof(Item));
    if (index != 0xffffffff) {
        Item* dst = (Item*)self->allocator.data + index;
        if (dst != 0) {
            dst->p0 = item->p0;
            dst->p8 = item->p8;
            dst->d10 = item->d10;
            dst->d14 = item->d14;
            dst->d18 = item->d18;
            dst->d1c = item->d1c;
            dst->d20 = item->d20;
            dst->d24 = item->d24;
            dst->d28 = item->d28;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Add

// @f4 0x14026a5f0
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SimulationPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(NVFlex_Simulation*));
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14026a630
namespace ns_BSTArray_AddUninitialized_NVFlex {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnCreatureEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 40  /* sizeof(NVFlex::SpawnCreatureEvent) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NVFlex

// @f4 0x14026a670
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_AddUninitialized {
struct NVFlex_SpawnDebrisEvent;  // NVFlex::SpawnDebrisEvent

// BSTArray<NVFlex::SpawnDebrisEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnDebrisEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnDebrisEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 64  /* sizeof(NVFlex::SpawnDebrisEvent) */);
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x14026a6b0
namespace ns_BSTArray_AddUninitialized_NVFlex_2 {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NVFlex_SpawnExplosionEventArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 48  /* sizeof(NVFlex::SpawnExplosionEvent) */);
}
}   // namespace ns_BSTArray_AddUninitialized_NVFlex_2

// @f4 0x14026a6f0
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Clear {
struct NVFlex_Simulation;  // NVFlex::Simulation

// BSTArray<NVFlex::Simulation*, BSTArrayHeapAllocator>
struct NVFlex_SimulationPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SimulationPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_Clear

// @f4 0x14026a720
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_Clear {
struct NVFlex_SpawnCreatureEvent;  // NVFlex::SpawnCreatureEvent

// BSTArray<NVFlex::SpawnCreatureEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnCreatureEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnCreatureEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14026a750
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Clear {
extern "C" void BSFixedString_dtor(void* member);

struct _14026a750_Elem {
    uint8_t pad00[0x18];
    uint8_t member[0x28];
    ~_14026a750_Elem() { BSFixedString_dtor(member); }
};

struct _ElementArray_14026a750 : BSTArrayHeapAllocator, BSTArrayBase {
    static __forceinline void DestroyItems(_14026a750_Elem* p, uint32_t count) {
        for (size_t i = count; i > 0; --i) {
            p->~_14026a750_Elem();
            ++p;
        }
    }

    void ClearElements(bool dealloc);
};

// Destroys all array elements via BSFixedString_dtor and optionally frees the buffer.
// src: reasoned name
void _ElementArray_14026a750::ClearElements(bool dealloc) {
    if (data) {
        if (size) {
            DestroyItems((_14026a750_Elem*)data, size);
        }
        if (dealloc) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14026a7c0
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Clear {
struct NVFlex_SpawnExplosionEvent;  // NVFlex::SpawnExplosionEvent

// BSTArray<NVFlex::SpawnExplosionEvent, BSTArrayHeapAllocator>
struct NVFlex_SpawnExplosionEventArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void NVFlex_SpawnExplosionEventArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_Clear

// @f4 0x14026a7f0
namespace ns_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create {
struct Object {
    virtual void unk00();
    virtual void unk08();

    uint32_t refCount;
};

void MemoryManager_UpdateInitState(void* lock, int* state);
void* MemoryManager_Allocate(void* lock, uint32_t size, uint32_t flags, uint32_t extra);
Object* NVFlex_DebrisInstanceManager_ctor(void* memory);

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
extern Object* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

Object* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create()
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x50, 0, 0);
    Object* created = memory ? NVFlex_DebrisInstanceManager_ctor(memory) : 0;

    Object* previous = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if (previous != created)
    {
        if (created)
            _InterlockedIncrement(reinterpret_cast<long*>(&created->refCount));
        NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance = created;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0)
            previous->unk08();
    }

    return NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
}
}   // namespace ns_NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create

// @f4 0x14026a8b0
namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_Simulation_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a8c0
namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_SpawnCreatureEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a8d0
namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_DestructItems {
class BSFixedString
{
public:
    void* data;  // 0x00

    __declspec(nothrow) ~BSFixedString();
};

struct Self
{
    char* m_p0;  // 0x00
};

struct Elem
{
    char m_a[0x18];       // 0x00
    BSFixedString m_str;  // 0x18
    char m_b[0x20];       // 0x20
};

void BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_DestructItems(Self* self, unsigned int index, unsigned int count)
{
    Elem* e = (Elem*)self->m_p0 + index;
    for (unsigned int i = 0; i < count; ++i)
    {
        e->m_str.~BSFixedString();
        ++e;
    }
}
}   // namespace ns_BSTArray_NVFlex_SpawnDebrisEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a910
namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems {
// Does nothing (an empty override or callback).
void BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems()
{
}
}   // namespace ns_BSTArray_NVFlex_SpawnExplosionEvent_BSTArrayHeapAllocator_DestructItems

// @f4 0x14026a920
namespace ns_BGSExplosion_GetForce {
struct Obj {
    char m_pad_0x0[0x11c];
    float m_value;
};

float BGSExplosion_GetForce(Obj* self) { return self->m_value; }
}   // namespace ns_BGSExplosion_GetForce

// @f4 0x14026a930
namespace ns_BGSProjectile_GetSpeed {
struct Obj {
    char m_pad_0x0[0xc8];
    float m_value;
};

float BGSProjectile_GetSpeed(Obj* self) { return self->m_value; }
}   // namespace ns_BGSProjectile_GetSpeed

// @f4 0x14026a940
namespace ns_BSTSingletonSDM_InitSDM_NVFlex {
extern void* BSTSingletonSDMBase_pinstanceS_56;
void* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();

void BSTSingletonSDM_InitSDM_NVFlex()
{
    if (BSTSingletonSDMBase_pinstanceS_56 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_56 = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_NVFlex

// @f4 0x14026a960
namespace ns_BSTSingletonSDMBase_InitSDM_NVFlex {
extern void* BSTSingletonSDMBase_pinstanceS_56;
void* NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();

void BSTSingletonSDMBase_InitSDM_NVFlex()
{
    if (BSTSingletonSDMBase_pinstanceS_56 == 0)
    {
        BSTSingletonSDMBase_pinstanceS_56 = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_Create();
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_NVFlex

// @f4 0x14026a980
namespace ns_BSTSingletonSDM_KillSDM_NVFlex {
namespace NVFlex {
class DebrisInstanceManager;
template <class T>
struct SingletonSDMOpShared;
}

// Reference counted object held by the debris instance manager: its second
// vtable slot releases the object once the count reaches zero.
// src: PDB 1.10.155
class NVFlex::DebrisInstanceManager
{
public:
    virtual void Unused();     // vtable slot 0
    virtual void DeleteThis(); // vtable slot 1 // src: PDB 1.10.155
    long m_uiRefCount;         // src: PDB 1.10.155
};

template <class T, class Op>
struct BSTSDMTraits;

// Holds the instance pointer of a singleton. // src: PDB 1.10.155
template <class Traits>
struct BSTSingletonSDMBase
{
    static void* pinstanceS; // src: PDB 1.10.155
};

// src: PDB 1.10.155
template <class T, class Op>
struct BSTSingletonSDM : BSTSingletonSDMBase<BSTSDMTraits<T, Op> >
{
    static void KillSDM(); // src: PDB 1.10.155
};

// Instance pointer of the singleton. // src: PDB 1.10.155
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_56;

// Shared object pointer of the singleton op. // src: PDB 1.10.155
extern unsigned __int64 NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

// Clears the instance pointer and releases the object the singleton shares
// with it.
template <class T, class Op>
void BSTSingletonSDM<T, Op>::KillSDM()
{
    unsigned __int64 instance = BSTSingletonSDMBase_pinstanceS_56;

    if (!instance)
        return;

    T* object = (T*)NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if ((unsigned __int64)object == instance && object)
    {
        NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance = 0;
        if (_InterlockedDecrement(&object->m_uiRefCount) == 0)
            object->DeleteThis();
    }
    BSTSingletonSDMBase_pinstanceS_56 = 0;
}

template void BSTSingletonSDM<NVFlex::DebrisInstanceManager,
                              NVFlex::SingletonSDMOpShared<NVFlex::DebrisInstanceManager> >::KillSDM();
}   // namespace ns_BSTSingletonSDM_KillSDM_NVFlex

// @f4 0x14026a9d0
namespace ns_BSTSingletonSDMBase_KillSDM_NVFlex {
class DispatchInterface_35 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern uint64_t BSTSingletonSDMBase_pinstanceS_56;
extern uint64_t NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;

void BSTSingletonSDMBase_KillSDM_NVFlex()
{
    const uint64_t value1 = BSTSingletonSDMBase_pinstanceS_56;
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance;
    if (value2 != value1) {
        BSTSingletonSDMBase_pinstanceS_56 = 0;
        return;
    }
    if (value2 == 0) {
        BSTSingletonSDMBase_pinstanceS_56 = 0;
        return;
    }
    NVFlex_SingletonSDMOpShared_NVFlex_DebrisInstanceManager_s_instance = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        BSTSingletonSDMBase_pinstanceS_56 = 0;
        return;
    }
    reinterpret_cast<DispatchInterface_35*>(value2)->Invoke();
    BSTSingletonSDMBase_pinstanceS_56 = 0;
    return;
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_NVFlex

// @f4 0x14026aa80
namespace ns_NVFlex_FlexThread_ThreadProc {
typedef void* HANDLE;
typedef unsigned long DWORD;

struct CRITICAL_SECTION;
extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE event, DWORD milliseconds);
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* lock);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(HANDLE semaphore, long count, long* previousCount);

struct FlexContext;
struct FlexSolver;

extern "C" void flexAcquireContext(FlexContext* context);

struct SolverArray {
    FlexSolver** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;

    FlexSolver** Begin() const {
        return count ? entries : 0;
    }

    FlexSolver** End() const {
        FlexSolver** end = 0;
        if (count)
            end = entries + count;
        return end;
    }
};

extern SolverArray NVFlex_sims;
extern CRITICAL_SECTION NVFlex_critSec;
extern float NVFlex_frameDt;
extern bool NVFlex_smoothReset;
extern void NVFlex_Simulation_step(FlexSolver* solver, float timeStep, bool synchronize);

struct FlexWorker {
    uint8_t workerState[0x50];
    bool stopRequested;
    HANDLE workAvailable;
    HANDLE workFinished;

    DWORD NVFlex_FlexThread_ThreadProc();
};

DWORD FlexWorker::NVFlex_FlexThread_ThreadProc() {
    flexAcquireContext(reinterpret_cast<FlexContext*>(this));
    if (!stopRequested) {
    do {
        WaitForSingleObject(workAvailable, DWORD(-1));
        if (stopRequested)
            break;

        EnterCriticalSection(&NVFlex_critSec);
        FlexSolver** entries = NVFlex_sims.entries;
        const uint32_t count = NVFlex_sims.count;
        FlexSolver** end = 0;
        FlexSolver** current = count == 0 ? end : entries;
        if (count)
            end = entries + count;
        for (; current != end; ++current)
            NVFlex_Simulation_step(*current, NVFlex_frameDt, NVFlex_smoothReset);

        ReleaseSemaphore(workFinished, 1, 0);
        LeaveCriticalSection(&NVFlex_critSec);
    } while (!stopRequested);
    }
    return 0;
}
}   // namespace ns_NVFlex_FlexThread_ThreadProc
