// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include <Windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x141d7a050
namespace ns_bhkWorld_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkWorld_dtor(void*, int);

void* bhkWorld_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkWorld_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkWorld_scalar_deleting_dtor

// @f4 0x141d7a0b0
namespace ns_hclBSWorld_scalar_deleting_dtor {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBSWorld_scalar_deleting_dtor

// @f4 0x141d7a110
namespace ns_hknpBSShapeCodec_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141d7a110
// hknpBSShapeCodec is the shape tag codec the Havok world installs: a reference counted
// hknpShapeTagCodec that is also a static singleton. Its deleting destructor releases the
// singleton and, when the delete flag is set, returns the storage to Havok's thread-local
// memory router, using the allocation size recorded in the object header (0xFFFF means the
// object was allocated as a plain block of its own size).

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern void* BSTSingletonSDMBase_pinstanceS_352;          // hknpBSShapeCodec* pinstanceS
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int numBytes);                 // +0x08
    virtual void blockFree(void* memory, unsigned int numBytes);      // +0x10
};

struct hkMemoryRouter
{
    static hkMemoryRouter& getInstance()
    {
        return *static_cast<hkMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    }

    hkMemoryAllocator& heap() { return *m_heap; }

    char m_stack[0x58];
    hkMemoryAllocator* m_heap;   // +0x58
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() { }
};

class hknpShapeTagCodec : public hkBaseObject
{
public:
    virtual ~hknpShapeTagCodec() { }

    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a
    unsigned int m_unk0c;         // +0x0c
    unsigned char m_type;         // +0x10
};

template <class T>
class BSTSingletonSDM
{
};

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec>
{
public:
    virtual ~hknpBSShapeCodec()
    {
        BSTSingletonSDMBase_pinstanceS_352 = 0;
    }

    unsigned int m_unk18;   // +0x18, the class occupies 0x20 bytes

    static void operator delete(void* p, unsigned __int64 nbytes)
    {
        unsigned int numBytes = (unsigned int)nbytes;
        unsigned short recorded = ((hknpBSShapeCodec*)p)->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
    }
};

// The codec's storage; destroying it releases the singleton.
hknpBSShapeCodec g_shapeCodec;
}   // namespace ns_hknpBSShapeCodec_scalar_deleting_dtor

// @f4 0x141d7a180
namespace ns_hknpBSWorld_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[2];
    unsigned short ma; // +0xa
    uint8_t padc[0x6dc];
    unsigned char m6e8; // +0x6e8
    uint8_t pad6e9[0x2f];
    void* m718; // +0x718
    int m720; // +0x720
    int m724; // +0x724
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf1() throw();
    virtual void vf0();
    virtual void* vf2(void*, int);
};

extern int32_t hkMemoryRouter_s_memoryRouter;
extern unsigned char hknpBSWorld_vftable[];
extern bool hkContainerHeapAllocator_s_alloc[];
void* BSTScatterTableBase_dtor_LoadedAreaBound(void*);
void* hknpWorld_dtor(void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpBSWorld_scalar_deleting_dtor(Object* apArg1, unsigned int apArg2)
{
    apArg1->m0 = hknpBSWorld_vftable;
    if (0 == ((&apArg1->m720)[0] & 0x80000000))
    {
        auto t1 = (Object2*)hkContainerHeapAllocator_s_alloc;
        auto t2 = apArg1->m718;
        (t1)->vf2(t2, apArg1->m724 * 8 + 8);
    }
    BSTScatterTableBase_dtor_LoadedAreaBound(&apArg1->m6e8);
    hknpWorld_dtor(apArg1);
    int value7 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x730;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* __restrict result4 = (Object3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->vf2(apArg1, value4);
        value7 = value4;
    }
    return apArg1;
}
}   // namespace ns_hknpBSWorld_scalar_deleting_dtor

// @f4 0x141d7a230
namespace ns_hknpBackfaceCollisionModifier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpModifier_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_67;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBackfaceCollisionModifier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  BSTSingletonSDMBase_pinstanceS_67 = 0;
  *argument1 = reinterpret_cast<uint64_t>(hknpModifier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpBackfaceCollisionModifier_scalar_deleting_dtor

// @f4 0x141d7a280
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& keyword)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(keyword);
    return index;
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Add

// @f4 0x141d7a360
namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyMassCommand {
extern "C" void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

struct Cls {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" void BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyMassCommand(Cls* self, const __m128* item)
{
    struct {
        void* vtable;
        Cls* allocator;
    } functor;
    functor.vtable = &BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    functor.allocator = self;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), self->capacity, 0x20);
    __m128* dest = reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 5));
    if (dest != nullptr) {
        __m128 a = item[0];
        dest[0] = a;
        __m128 b = item[1];
        dest[1] = b;
    }
}
}   // namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyMassCommand

// @f4 0x141d7a3c0
namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand {
class hknpBSWorld;

struct __declspec(align(16)) hknpSetBodyPositionCommand {
    uint32_t m0;
    uint32_t m1;
    uint32_t m2;
    uint32_t m3;
    __m128 m4;
};

namespace DeferredPhysicsWorld {
template <class T>
struct Command {
    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};
}

template <int N>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};

typedef DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> Cmd;
typedef BSTAlignedHeapArrayAllocator<16>::Allocator Alloc;
typedef BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor Functor;

// BSTArray layout: the allocator is the primary base at offset 0; BSTArrayBase is the
// secondary base at offset 16 (the vptr and data pointer occupy the first 16 bytes).
struct MyArray : Alloc, BSTArrayBase {
    uint32_t Add(Cmd&& amValue);
};

// src: PC_PDB_2019 0x141d7a3c0
uint32_t MyArray::Add(Cmd&& amValue)
{
    Functor functor(static_cast<Alloc*>(this));
    uint32_t index = this->BSTArrayBase::AddUninitialized(functor, capacity, sizeof(Cmd));
    Cmd* item = (Cmd*)data + index;
    if (item) {
        memcpy(&item->NPCommand.m0, &amValue.NPCommand.m0, 16);
        item->NPCommand.m4 = amValue.NPCommand.m4;
        item->pPhysicsWorld = amValue.pPhysicsWorld;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand

// @f4 0x141d7a440
namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand {
class hkCommand {
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    hkEnum<enum PrimaryType,unsigned char> m_primaryType;
    unsigned short m_secondaryType;
};
struct hknpBodyId { unsigned int m_serialAndIndex; };
class hknpApiCommand : public hkCommand { public: hknpBodyId m_bodyId; };


namespace hknpActivationBehavior { enum Enum { ACTIVATE=0 }; }
struct hknpSetBodyTransformCommand : hknpApiCommand {
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};
class hknpBSWorld;
class DeferredPhysicsWorld { public: template<class T> struct Command { T NPCommand; hknpBSWorld* pPhysicsWorld; }; };
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        AllocatorFunctor(Allocator* value):allocator(value){}
        bool Allocate(unsigned int count,unsigned int itemSize);
        bool Reallocate(unsigned int minCount,unsigned int frontCount,unsigned int shiftCount,unsigned int backCount,unsigned int itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};
template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
public: void* data; unsigned int capacity;
};
template<class T,class Allocator> class BSTArray : public Allocator, public BSTArrayBase { public: unsigned int Add(T&& amValue); };
// src: PC_PDB_2019 0x141d7a440
template<> unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&& amValue) {
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
    const unsigned int index=AddUninitialized(allocator,capacity,sizeof(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>));
    new (static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>*>(data)+index)
        DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>(static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&&>(amValue));
    return index;
}


}   // namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand

// @f4 0x141d7a4e0
namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* data;             // 0x00
        uint32_t capacity;      // 0x08
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};

struct hkVector4f
{
    hkVector4f() {}
    hkVector4f(const hkVector4f& v) { m_quad = v.m_quad; }
    void operator=(const hkVector4f& v) { m_quad = v.m_quad; }
    __m128 m_quad;
};

class hknpBSWorld;

struct hknpSetBodyVelocityCommand
{
    hknpSetBodyVelocityCommand(const hknpSetBodyVelocityCommand& o) throw()
        : m_a(o.m_a), m_b(o.m_b), m_c(o.m_c), m_linearVelocity(o.m_linearVelocity), m_angularVelocity(o.m_angularVelocity) {}
    uint32_t m_a;                   // 0x00
    uint32_t m_b;                   // 0x04
    uint32_t m_c;                   // 0x08
    hkVector4f m_linearVelocity;    // 0x10
    hkVector4f m_angularVelocity;   // 0x20
};

namespace DeferredPhysicsWorld
{
    template <class T>
    struct Command
    {
        Command(const Command& o) throw() : NPCommand(o.NPCommand), pPhysicsWorld(o.pPhysicsWorld) {}
        T NPCommand;                // 0x00
        hknpBSWorld* pPhysicsWorld; // 0x30
    };
}

template <class T, class A>
class BSTArray : public A
{
public:
    uint32_t Add(T&& amValue);
    BSTArrayBase base;      // 0x10
};

// src: PC_PDB_2019 0x141d7a4e0
template <class T, class A>
uint32_t BSTArray<T, A>::Add(T&& amValue)
{
    typename BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    T* p = &static_cast<T*>(this->data)[index];
    new (p) T(amValue);
    return index;
}

template class BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>;
}   // namespace ns_BSTArray_Add_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand

// @f4 0x141d7a570
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add(void* item) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = item;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add

// @f4 0x141d7a650
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_AddUninitialized {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkIWorldStepListenerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkIWorldStepListener*));
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141d7a690
namespace ns_BSTArray_AddUninitialized_bhkWorld {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkWorld

// @f4 0x141d7a6d0
namespace ns_BSTArray_AddUninitialized_bhkWorld_2 {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize20(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x20);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkWorld_2

// @f4 0x141d7a710
namespace ns_BSTArray_AddUninitialized_bhkWorld_3 {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkWorld_3

// @f4 0x141d7a750
namespace ns_BSTArray_AddUninitialized_bhkWorld_4 {
// Heap block of a BSTArray aligned to N bytes.  src: RTTI
template <uint32_t N>
class BSTAlignedHeapArrayAllocator
{
public:
	struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor  // src: RTTI
	{
		AllocatorFunctor(BSTAlignedHeapArrayAllocator* a_allocator) : allocator(a_allocator) {}
		bool Allocate(uint32_t count, uint32_t itemSize);
		bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
		void Deallocate();

		BSTAlignedHeapArrayAllocator* allocator;
	};

	void*    data;      // 00
	uint32_t capacity;  // 08
};

// src: reasoned - BSTArray of 0x60-byte elements (16-byte aligned heap): append one uninitialized element.
struct AlignedElementArray
{
	uint32_t BSTArray_AddUninitialized_bhkWorld();

	BSTAlignedHeapArrayAllocator<16> allocator;  // 00
	BSTArrayBase                     base;       // 10
};

uint32_t AlignedElementArray::BSTArray_AddUninitialized_bhkWorld()
{
	uint32_t capacity = allocator.capacity;
	BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
	return base.AddUninitialized(functor, capacity, 0x60);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkWorld_4

// @f4 0x141d7a790
namespace ns_BSTArray_AddUninitialized_bhkWorld_5 {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace ns_BSTArray_AddUninitialized_bhkWorld_5

// @f4 0x141d7a810
namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkWorld {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_bhkWorld(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Allocate_bhkWorld

// @f4 0x141d7a970
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_Clear {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharProxyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_Clear

// @f4 0x141d7a9a0
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Clear {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharRigidBodyControllerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Clear

// @f4 0x141d7a9d0
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Clear {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkIWorldStepListenerPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Clear

// @f4 0x141d7aa00
namespace ns_BSTArray_Clear_bhkWorld {
typedef uint64_t code_t(...);


void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);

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

void BSTArray_Clear_bhkWorld(int64_t *a1,char a2)
{

  int64_t *pl2;
  int64_t *pl3;
  uint64_t u4;

  if (*a1 != 0) {
    if (*(uint32_t *)(a1 + 2) != 0) {
      pl3 = (int64_t *)(*a1 + 0x20);
      u4 = (uint64_t)*(uint32_t *)(a1 + 2);
      do {
        pl2 = (int64_t *)*pl3;
        if ((pl2 != (int64_t *)0x0)) {
          HkRemoveReference((void *)pl2);
        }
        *pl3 = 0;
        pl3 = pl3 + 8;
        u4 = u4 - 1;
      } while (u4 != 0);
    }
    if (a2 != '\0') {
      BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(a1));
    }
    *(uint32_t *)(a1 + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_bhkWorld

// @f4 0x141d7aab0
namespace ns_BSTArray_Clear_bhkWorld_2 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_2(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_2

// @f4 0x141d7aae0
namespace ns_BSTArray_Clear_bhkWorld_3 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_3(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_3

// @f4 0x141d7ab10
namespace ns_BSTArray_Clear_bhkWorld_4 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_4(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_4

// @f4 0x141d7ab40
namespace ns_BSTArray_Clear_bhkWorld_5 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_5(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_5

// @f4 0x141d7ab70
namespace ns_BSTArray_Clear_bhkWorld_6 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_6(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_6

// @f4 0x141d7aba0
namespace ns_BSTArray_Clear_bhkWorld_7 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_7(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_7

// @f4 0x141d7abd0
namespace ns_BSTArray_Clear_bhkWorld_8 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void* vf4(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* BSTAlignedHeapArrayAllocatorBase_Deallocate(Object*);

void BSTArray_Clear_bhkWorld_8(Object* apArg1, unsigned char apArg2)
{
    Object3* value9 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m14;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                int value5 = ((Object3*)((uint8_t*)cur - 0xc))->mc;
                ((Object3*)((uint8_t*)cur - 0xc))->m8 = 0;
                if (value5 >= 0)
                {
                    ((Object4*)hkContainerHeapAllocator_s_alloc)->vf4(((Object3*)((uint8_t*)cur - 0xc))->m0, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
                }
                ((Object3*)((uint8_t*)cur - 0xc))->m0 = 0;
                ((Object3*)((uint8_t*)cur - 0xc))->mc = 0x80000000;
                cur = (Object3*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (apArg2 != 0)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value9 = value7;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_8

// @f4 0x141d7ac80
namespace ns_BSTArray_Clear_bhkWorld_9 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_9(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_9

// @f4 0x141d7acb0
namespace ns_BSTArray_Clear_bhkWorld_10 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_10(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_10

// @f4 0x141d7ace0
namespace ns_BSTArray_Clear_bhkWorld_11 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_11(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_11

// @f4 0x141d7ad10
namespace ns_BSTArray_Clear_bhkWorld_12 {
extern "C" void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_bhkWorld_12(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_12

// @f4 0x141d7ad80
namespace ns_BSTArray_Clear_bhkWorld_13 {
extern "C" void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_bhkWorld_13(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_13

// @f4 0x141d7adf0
namespace ns_BSTArray_Clear_bhkWorld_14 {
// DeferredPhysicsWorld::ThreadLocalCommands (168 bytes)
struct DeferredPhysicsWorld_ThreadLocalCommands {
    // DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands  // src: modding community (Buffout 4 PDB)
    void DeferredPhysicsWorld_ThreadLocalCommands_dtor();

    uint8_t bytes[168];
};

// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>
struct DeferredPhysicsWorld_ThreadLocalCommandsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void DeferredPhysicsWorld_ThreadLocalCommandsArray::Clear(bool freeMemory)
{
    if (data) {
        DeferredPhysicsWorld_ThreadLocalCommands* items = static_cast<DeferredPhysicsWorld_ThreadLocalCommands*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].DeferredPhysicsWorld_ThreadLocalCommands_dtor();
        }
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_14

// @f4 0x141d7ae60
namespace ns_BSTArray_Clear_bhkWorld_15 {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkWorld_14(void* array, bool releaseStorage) {
    if (*static_cast<void**>(array)) {
        if (releaseStorage) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_15

// @f4 0x141d7ae90
namespace ns_BSTArray_Clear_bhkWorld_16 {
struct Entry;

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;

    void BSTArray_Clear_bhkWorld_15(bool releaseStorage);
};

void BSTArray_DestructItems_bhkWorld_5(EntryArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(Entry** entries);

void EntryArray::BSTArray_Clear_bhkWorld_15(bool releaseStorage)
{
    if (entries)
    {
        BSTArray_DestructItems_bhkWorld_5(this, 0, size);
        if (releaseStorage)
            BSTArrayHeapAllocator_Deallocate(&entries);
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_16

// @f4 0x141d7aed0
namespace ns_BSTArray_Clear_bhkWorld_17 {
// An object whose low 16 bits at +08 hold the reference count.
class RefCountedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_bhkWorld_16(RefCountedArray* array, bool freeMemory)
{
    RefCountedObject** item = static_cast<RefCountedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            RefCountedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (freeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkWorld_17

// @f4 0x141d7afa0
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Bucket {
    uint32_t count;        // 00
    uint32_t entries[31];  // 04
};

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear();

    uint64_t       table[0x1000];  // 0
    Bucket buckets[4];    // 8000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear

// @f4 0x141d7aff0
namespace ns_BSTArray_ConstructDefaultItems_bhkWorld {
extern char BSTScatterTableKernel_deadbeef_374[];
void BSTAlignedHeapArrayAllocatorBase_ctor(void* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

struct SubArrayAllocator
{
    void* data;
    uint32_t capacity;
};

struct SubArray
{
    SubArray()
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    SubArrayAllocator allocator;
    BSTArrayBase base;
};

struct Entry
{
    Entry() : count(0), flags(0), reserved(0), owner(BSTScatterTableKernel_deadbeef_374), extra(0) {}
    SubArray array0;
    SubArray array1;
    SubArray array2;
    SubArray array3;
    SubArray array4;
    char pad78[0xc];
    uint32_t count;
    uint32_t flags;
    uint32_t reserved;
    void* owner;
    char pad98[8];
    void* extra;
};

struct EntryArray
{
    Entry* data;
};

// Constructs count entries in place, starting at index.
void BSTArray_ConstructDefaultItems_bhkWorld(EntryArray* array, uint32_t index, uint32_t count)
{
    Entry* entry = &array->data[index];
    for (uint32_t i = 0; i < count; ++i) {
        new (entry) Entry;
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkWorld
