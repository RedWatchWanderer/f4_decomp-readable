// Functions of Havok/physics/physics/dynamics/world/shapemanager/hknpShapeManager in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <cstdint>
#include <windows.h>
#include <stdint.h>

// @f4 0x141750190
namespace ns_hknpShapeManager_MutableShapeInfo_ctor {
uint64_t * hknpShapeManager_MutableShapeInfo_ctor(uint64_t *argument1,uint64_t argument2)
{
  *(uint32_t *)((int64_t)argument1 + 0x1c) = 0x80000000;
  argument1[2] = 0;
  *(uint32_t *)(argument1 + 3) = 0;
  argument1[1] = 0;
  *(uint8_t *)(argument1 + 4) = 0;
  *argument1 = argument2;
  return argument1;
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_ctor

// @f4 0x1417501c0
namespace ns_hknpShapeManager_MutableShapeInfo_dtor {
struct Owner;

class Allocator {
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* block, uint32_t bytes);
};

extern uint32_t hkContainerHeapAllocator_s_alloc;

struct ValueBufferOwner {
    void* unk00;
    void* unk08;
    void* data;
    uint32_t unk18;
    int32_t count;
};
void hknpShapeManager_MutableShapeInfo_deinit(Owner*);

void hknpShapeManager_MutableShapeInfo_dtor(ValueBufferOwner* buffer)
{
    if (buffer->unk08 != 0)
        hknpShapeManager_MutableShapeInfo_deinit(reinterpret_cast<Owner*>(buffer));

    int32_t count = buffer->count;
    buffer->unk18 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 4;
        Allocator* allocator = reinterpret_cast<Allocator*>(&hkContainerHeapAllocator_s_alloc);
        allocator->unk20(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_dtor

// @f4 0x141750220
namespace ns_hknpShapeManager_MutableShapeInfo_init {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
    uint8_t pad10[0x10];
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual Object3* vf7(Object2*);
};

struct Object3
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hknpShapeManager_MutableShapeInfo_onShapeMutated();
void hknpShapeManager_MutableShapeInfo_onShapeDestroyed();
void hkSignal1_subscribe_hknpShapeManager(Object3*, Object*, void (*)(), const char*);
void hkSignal0_subscribe(void*, Object*, void (*)(), const char*);

void hknpShapeManager_MutableShapeInfo_init(Object* apArg1, Object2* apArg2)
{
    apArg1->m8 = apArg2;
    apArg1->m20 = 0;
    Object3* result = (Object3*)apArg2->vf7(apArg2);
    hkSignal1_subscribe_hknpShapeManager(result, apArg1, hknpShapeManager_MutableShapeInfo_onShapeMutated, "hknpShapeManager");
    hkSignal0_subscribe(&result->m8, apArg1, hknpShapeManager_MutableShapeInfo_onShapeDestroyed, "hknpShapeManager");
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_init

// @f4 0x141750290
namespace ns_hknpShapeManager_MutableShapeInfo_deinit {
struct Owner
{
    uint64_t unk00;
    void* unk08;
};

struct Target
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void* unk38();
};

extern uint8_t hknpShapeManager_MutableShapeInfo_onShapeMutated_address;
extern uint8_t hknpShapeManager_MutableShapeInfo_onShapeDestroyed;

void hkSignal1_unsubscribe_hknpShapeManager(void* target, void* out, void* owner, void* callback);
void hkSignal0_unsubscribe(void* target, void* out, void* owner, void* callback);

void hknpShapeManager_MutableShapeInfo_deinit(Owner* owner)
{
    Target* target = (Target*)owner->unk08;
    void* result = target->unk38();
    uint8_t local[8];
    hkSignal1_unsubscribe_hknpShapeManager(result, local, owner, &hknpShapeManager_MutableShapeInfo_onShapeMutated_address);
    hkSignal0_unsubscribe((uint8_t*)result + 8, local, owner, &hknpShapeManager_MutableShapeInfo_onShapeDestroyed);
    owner->unk08 = 0;
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_deinit

// @f4 0x141750300
namespace ns_hknpShapeManager_MutableShapeInfo_onShapeMutated {
class hknpShapeManager
{
public:
    enum ChangeFlags { SHAPE_CHANGED = 1 };
    struct MutableShapeInfo
    {
        void hknpShapeManager_MutableShapeInfo_onShapeMutated(unsigned char changedFlags);

        hknpShapeManager* m_manager;        // 0x00
        uint64_t unk08, unk10, unk18;
        hkFlags<ChangeFlags, hkUint8> m_changedFlags;       // 0x20
    };

    uint64_t unk00, unk08, unk10, unk18;
    bool m_shapesChanged;                 // 0x20
};

// Subscribed to the change signal of the shape by init: collects the changes and tells the manager.
void hknpShapeManager::MutableShapeInfo::hknpShapeManager_MutableShapeInfo_onShapeMutated(unsigned char changedFlags)
{
    m_changedFlags.orWith(changedFlags);
    m_manager->m_shapesChanged = true;
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_onShapeMutated

// @f4 0x141750320
namespace ns_hknpShapeManager_MutableShapeInfo_onShapeDestroyed {
struct Object;
struct Object2;

struct Object
{
    Object2* m0; // +0x0
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void hknpShapeManager_MutableShapeInfo_deinit(void*);

void* hknpShapeManager_MutableShapeInfo_onShapeDestroyed(Object* apArg1)
{
    hknpShapeManager_MutableShapeInfo_deinit(apArg1);
    void* value = apArg1->m0;
    apArg1->m0->m20 = 1;
    return value;
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_onShapeDestroyed

// @f4 0x141750400
namespace ns_hkSignal1_subscribe_hknpShapeManager {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal1_MemberSlot_vftable_4[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe_hknpShapeManager(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(hkSignal1_MemberSlot_vftable_4);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal1_subscribe_hknpShapeManager

// @f4 0x141750490
namespace ns_hkSignal0_subscribe {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal0_MemberSlot_vftable[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;

class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(unsigned int nbytes);                  // vft slot +0x8
    virtual void blockFree(void* objectMemory, unsigned int nbytes); // vft slot +0x10
};

struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal0_subscribe(void* owner, hkUptr member, hkUptr event)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = member;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = event;
        p->m_vft = reinterpret_cast<void**>(hkSignal0_MemberSlot_vftable);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal0_subscribe

// @f4 0x141750520
namespace ns_hkSignal1_unsubscribe_hknpShapeManager {
class Signal {
};

class Info {
};

struct BoolResult {
    unsigned char value;
};

extern "C" void hkSignal_unsubscribeInternal(Signal* self, Info* object,
                              void* method, BoolResult* out, int flags);

// src: PC_PDB_2019 0x141750520 (hkSignal0::unsubscribe; name template-bound)
Info* hkSignal1_unsubscribe_hknpShapeManager(Signal* self, Info* object,
                              void* method, unsigned __int64 extra)
{
    hkSignal_unsubscribeInternal(self, object, method, (BoolResult*)&extra, 8);
    return object;
}
}   // namespace ns_hkSignal1_unsubscribe_hknpShapeManager

// @f4 0x141750550
namespace ns_hkSignal0_unsubscribe {
class Signal {
};

class Info {
};

struct BoolResult {
    unsigned char value;
};

extern "C" void hkSignal_unsubscribeInternal(Signal* self, Info* object,
                              void* method, BoolResult* out, int flags);

// src: PC_PDB_2019 0x141750550 (hkSignal0::unsubscribe; name template-bound)
Info* hkSignal0_unsubscribe(Signal* self, Info* object,
                              void* method, unsigned __int64 extra)
{
    hkSignal_unsubscribeInternal(self, object, method, (BoolResult*)&extra, 8);
    return object;
}
}   // namespace ns_hkSignal0_unsubscribe

// @f4 0x141750670
namespace ns_hkArray_hknpShapeManager_MutableShapeInfo_hkContainerHeapAllocator_dtor {
// src: PC_PDB_2019 0x140060630 (twin 0x141750670)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_hknpShapeManager_MutableShapeInfo_hkContainerHeapAllocator_dtor

// @f4 0x141750700
namespace ns_hkSignal1_MemberSlot_operator_new_hknpShapeManager {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal1_MemberSlot_operator_new_hknpShapeManager(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_hkSignal1_MemberSlot_operator_new_hknpShapeManager

// @f4 0x141750730
namespace ns_hkSignal0_MemberSlot_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal0_MemberSlot_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x20));
  return;
}
}   // namespace ns_hkSignal0_MemberSlot_operator_new

// @f4 0x141750760
namespace ns_hknpShapeManager_MutableShapeInfo_operator_new {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hknpShapeManager_MutableShapeInfo_operator_new(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
                     ((Callback2V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x28));
  return;
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_operator_new

// @f4 0x141750790
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpShapeManager {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal1_MemberSlot_operator_delete_hknpShapeManager(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpShapeManager

// @f4 0x1417507d0
namespace ns_hkSignal0_MemberSlot_operator_delete {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

void hkSignal0_MemberSlot_operator_delete(int64_t argument1)
{
  int64_t value1;

  if (argument1 != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return;
}
}   // namespace ns_hkSignal0_MemberSlot_operator_delete

// @f4 0x141750810
namespace ns_hknpShapeManager_MutableShapeInfo_operator_delete {
extern int hkMemoryRouter_s_memoryRouter;

struct ThreadData
{
    uint8_t unk00[0x58];
    void* heapAllocator;
};

struct AllocatorVtable
{
    void* unk00;
    void* unk08;
    void (*deallocate)(void* allocator, void* object, uint32_t size);
};

void hknpShapeManager_MutableShapeInfo_operator_delete(void* object)
{
    if (object != 0)
    {
        ThreadData* threadData = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        void* allocator = threadData->heapAllocator;
        ((AllocatorVtable*)*(void**)allocator)->deallocate(allocator, object, 0x28);
    }
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_operator_delete

// @f4 0x141750850
namespace ns_hkSignal1_Slot_operator_delete_hknpShapeManager {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSignal1_Slot_operator_delete_hknpShapeManager(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal1_Slot_operator_delete_hknpShapeManager

// @f4 0x141750890
namespace ns_hkSignal0_Slot_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

template<typename T>
class hkThreadLocalData
{
public:
    T getData() const { return (T)(uintptr_t)TlsGetValue(m_slotID); }
    unsigned long m_slotID;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator() {}
    virtual void* blockAlloc(int numBytes) = 0;
    virtual void blockFree(void* p, int numBytes) = 0;
};

template<typename T> class hkThreadLocalData;
class hkMemoryRouter;
extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;

class hkMemoryRouter
{
public:
    typedef hkMemoryAllocator Allocator;
    static hkMemoryRouter& getInstance() { return *hkMemoryRouter_s_memoryRouter.getData(); }
    Allocator& heap() { return *m_heap; }
protected:
    char m_stack[0x50];
    Allocator* m_temp;
    Allocator* m_heap;
    Allocator* m_debug;
    Allocator* m_solver;
    void* m_userData;
    uint32_t m_refObjLocalStore;
};

void hkSignal0_Slot_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter& router = hkMemoryRouter::getInstance();
        router.heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal0_Slot_operator_delete

// @f4 0x1417508e0
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpShapeManager {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkSlot_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSignal1_MemberSlot_scalar_deleting_dtor_hknpShapeManager(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkSlot_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpShapeManager

// @f4 0x141750920
namespace ns_hkSignal0_MemberSlot_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkSlot_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSignal0_MemberSlot_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkSlot_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x20));
  }
  return argument1;
}
}   // namespace ns_hkSignal0_MemberSlot_scalar_deleting_dtor

// @f4 0x141750960
namespace ns_hknpShapeManager_MutableShapeInfo_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpShapeManager_MutableShapeInfo_dtor(void* p);

struct hkMemoryAllocator {
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};
struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void* hknpShapeManager_MutableShapeInfo_scalar_deleting_dtor(void* p, uint32_t flags) {
    hknpShapeManager_MutableShapeInfo_dtor(p);
    if ((flags & 1) && p) {
        hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
        r->m_heap->blockFree(p, 0x28);
    }
    return p;
}
}   // namespace ns_hknpShapeManager_MutableShapeInfo_scalar_deleting_dtor

// @f4 0x1417509b0
namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpShapeManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal1UnsignedCharSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal1UnsignedCharSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal1_Slot_scalar_deleting_dtor_hknpShapeManager

// @f4 0x1417509f0
namespace ns_hkSignal0_Slot_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hkSlot_vftable[];
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hkSignal0_Slot_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  *argument1 = reinterpret_cast<uint64_t>(hkSlot_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x18));
  }
  return argument1;
}
}   // namespace ns_hkSignal0_Slot_scalar_deleting_dtor

// @f4 0x141750a30
namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_clearAndDeallocate {
// addr: 0x141505ed0
// src: reasoned name

class Allocator {
public:
    virtual void Entry00();
    virtual void Entry08();
    virtual void Entry10();
    virtual void Entry18();
    virtual void Deallocate(void* block, uint32_t bytes);
};

struct ValueBuffer {
    void* data;
    uint32_t unk08;
    int32_t count;
};

void hkArrayBase_hknpShapeManager_MutableShapeInfo_clearAndDeallocate(ValueBuffer* buffer, Allocator* allocator)
{
    int32_t count = buffer->count;
    buffer->unk08 = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 8;
        allocator->Deallocate(buffer->data, bytes);
    }
    buffer->data = 0;
    buffer->count = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_clearAndDeallocate

// @f4 0x141750a90
namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_pushBack {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static void _reserveMore(hkMemoryAllocator& alloc, void* array, int sizeElem);

    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

namespace hknpShapeManager { struct MutableShapeInfo; }

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    // src: PC_PDB_2019 0x141750a90
    void _pushBack(hkMemoryAllocator& alloc, const T& t)
    {
        if (m_size == getCapacity())
        {
            hkArrayUtil::_reserveMore(alloc, this, sizeof(T));
        }
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
        m_size++;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template void hkArrayBase<hknpShapeManager::MutableShapeInfo*>::_pushBack(hkMemoryAllocator& alloc, hknpShapeManager::MutableShapeInfo* const& t);
}   // namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_pushBack

// @f4 0x141750b00
namespace ns_hkSignal1_MemberSlot_call_u_char {
// src: PC_PDB_2019 0x141750b00

namespace hknpShapeManager
{

// One entry of the shape manager's mutable-shape table; only its method pointer type matters here.
class MutableShapeInfo
{
public:
    void Update();
};

}  // namespace hknpShapeManager

// A signal slot that binds an object and one of its methods.
class hkSignal0
{
public:
    template <typename T, typename Method>
    class MemberSlot
    {
    public:
        virtual void call();

        unsigned char m_unk008[0x8];  // 0x08
        T* m_object;                  // 0x10
        Method m_method;              // 0x18
    };
};

template <typename T, typename Method>
void hkSignal0::MemberSlot<T, Method>::call()
{
    (m_object->*m_method)();
}

template class hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,
                                     void (hknpShapeManager::MutableShapeInfo::*)()>;
}   // namespace ns_hkSignal1_MemberSlot_call_u_char

// @f4 0x141750b10
namespace ns_hkSignal0_MemberSlot_call {
namespace hknpShapeManager {

class MutableShapeInfo;

}

namespace hkSignal0 {

template <class Obj, class MemFn>
class MemberSlot {
public:
    virtual void call();
};

}

// src: PC_PDB_2019 0x141750b10
template <class Obj, class MemFn>
void hkSignal0::MemberSlot<Obj, MemFn>::call()
{
    typedef void (*Thunk)(void*);
    char* self = reinterpret_cast<char*>(this);
    void* object = *reinterpret_cast<void**>(self + 0x10);
    Thunk fn = *reinterpret_cast<Thunk*>(self + 0x18);
    return fn(object);
}

template class hkSignal0::MemberSlot<hknpShapeManager::MutableShapeInfo,
                                     void (hknpShapeManager::MutableShapeInfo::*)(void)>;
}   // namespace ns_hkSignal0_MemberSlot_call

// @f4 0x141750b20
namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_clear {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    int m8; // +0x8
};


void hkArrayBase_hknpShapeManager_MutableShapeInfo_clear(Object* apArg1)
{
    apArg1->m8 = 0;
}
}   // namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_clear

// @f4 0x141750b30
namespace ns_hkFlags_hknpShapeSignals_MutationFlagsEnum_unsigned_char_clear {
// src: PC_PDB_2019 0x141750b30  hkFlags<hknpShapeSignals::MutationFlagsEnum,unsigned char>::clear
struct hkFlags
{
    uint8_t flags;            // 0x00
    void clear();
};

void hkFlags::clear()
{
    flags = 0;
}
}   // namespace ns_hkFlags_hknpShapeSignals_MutationFlagsEnum_unsigned_char_clear

// @f4 0x141750b40
namespace ns_hkArray_clearAndDeallocate_hknpShapeManager {
// src: PC_PDB_2019 0x140060630 (twin 0x141750b40)

struct hkMemoryAllocator {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Elem {
    uint64_t f;
};

template <typename T>
struct hkArray {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray<Elem>;
}   // namespace ns_hkArray_clearAndDeallocate_hknpShapeManager

// @f4 0x141750bd0
namespace ns_hkSignal1_MemberSlot_matchMethod_hknpShapeManager {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};


int hkSignal1_MemberSlot_matchMethod_hknpShapeManager(Object* apArg1, Object2* apArg2, int apArg3)
{
    if (apArg3 == 8)
    {
        if (apArg2->m0 == apArg1->m18)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal1_MemberSlot_matchMethod_hknpShapeManager

// @f4 0x141750bf0
namespace ns_hkSignal0_MemberSlot_matchMethod {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    void* m18; // +0x18
};

struct Object2
{
    void* m0; // +0x0
};


int hkSignal0_MemberSlot_matchMethod(Object* apArg1, Object2* apArg2, int apArg3)
{
    if (apArg3 == 8)
    {
        if (apArg2->m0 == apArg1->m18)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal0_MemberSlot_matchMethod

// @f4 0x141750c10
namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_popBack {
// src: PC_PDB_2019 0x141750c10  void hkArrayBase<hknpShapeManager::MutableShapeInfo*>::popBack(int numToRemove)
struct hkArrayBase
{
    void** vtbl;              // 0x00
    int size;                 // 0x08
    void popBack(int numToRemove);
};

void hkArrayBase::popBack(int numToRemove)
{
    size -= numToRemove;
}
}   // namespace ns_hkArrayBase_hknpShapeManager_MutableShapeInfo_popBack

// @f4 0x141750c20
namespace ns_hkArray_pushBack_hknpShapeManager_MutableShapeInfo {
// pushBack: appends an 8-byte element to an array, growing the buffer through the container allocator first
// when it is full. Written after the Havok 2014.1.0 SDK headers (hkArray, hkArrayUtil, hkMemoryAllocator); private
// stand-ins until include/ has them.

// src: Havok 2014.1.0 SDK, Common/Base/Memory/Allocator/hkMemoryAllocator.h
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;   // the allocator of container buffers

inline hkMemoryAllocator& ContainerAllocator()
{
    return hkContainerHeapAllocator_s_alloc;
}

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the plain-data overload)
struct hkArrayUtil
{
    template <class T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
            t[i] = tcopy;
    }
};

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and .inl
template <class T>
class hkArray
{
public:
    enum
    {
        CAPACITY_MASK = 0x3FFFFFFF
    };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void pushBack(const T& t);

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

void hkArrayUtil_reserveMore(hkMemoryAllocator& a, void* array, int sizeElem);   // hkArrayUtil::_reserveMore

template <class T>
void hkArray<T>::pushBack(const T& t)
{
    if (m_size == getCapacity())
        hkArrayUtil_reserveMore(ContainerAllocator(), this, sizeof(T));
    hkArrayUtil::constructWithCopy<T>(m_data + m_size, 1, t);
    m_size++;
}

template void hkArray<uint64_t>::pushBack(const uint64_t& t);
}   // namespace ns_hkArray_pushBack_hknpShapeManager_MutableShapeInfo
