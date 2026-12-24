// Functions of game/ai/camera/PlayerCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>
#include <windows.h>

// @f4 0x14124f010
namespace ns_Find_PlayerCamera_2 {
uint32_t Find_PlayerCamera_2(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_PlayerCamera_2

// @f4 0x14124f070
namespace ns_Find_PlayerCamera_3 {
uint32_t Find_PlayerCamera_3(uint8_t* arr, const uint64_t* key, uint32_t start)
{
    uint32_t size = *reinterpret_cast<uint32_t*>(arr + 112);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = start; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint64_t* buf = (*reinterpret_cast<uint32_t*>(arr) & 0x80000000)
            ? reinterpret_cast<const uint64_t*>(arr + 8)
            : *reinterpret_cast<const uint64_t* const*>(arr + 8);
        if (buf[i] == *key) {
            idx = i;
        }
    }
    return idx;
}
}   // namespace ns_Find_PlayerCamera_3

// @f4 0x14124f0d0
namespace ns_Find_PlayerCamera_4 {
typedef uint64_t _Elem_14124f0d0;
struct _SmallArr_14124f0d0 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_14124f0d0 inlineBuf[1];
        _Elem_14124f0d0* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_14124f0d0* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(_SmallArr_14124f0d0* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_PlayerCamera_4

// @f4 0x14124f130
namespace ns_Find_PlayerCamera_5 {
typedef uint64_t _Elem_14124f130;
struct _SmallArr_14124f130 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_14124f130 inlineBuf[1];
        _Elem_14124f130* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_14124f130* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(_SmallArr_14124f130* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_PlayerCamera_5

// @f4 0x14124f190
namespace ns_Find_PlayerCamera_6 {
typedef uint64_t _Elem_14124f190;
struct _SmallArr_14124f190 {
    uint32_t capFlags;
    uint32_t pad04;
    union {
        _Elem_14124f190 inlineBuf[1];
        _Elem_14124f190* heapPtr;
    };
    uint8_t pad10[0x60];
    uint32_t size;

    int32_t Find(const uint64_t* key) {
        int32_t idx = -1;
        for (uint32_t i = 0; i < size && idx == -1; ++i) {
            _Elem_14124f190* data = (capFlags & 0x80000000) ? inlineBuf : heapPtr;
            if (data[i] == *key) {
                idx = i;
            }
        }
        return idx;
    }
};

// Scans inline-or-heap array storage linearly for *key and returns its index or -1.
// src: reasoned name
int32_t FindKey(_SmallArr_14124f190* arr, const uint64_t* key) {
    return arr->Find(key);
}
}   // namespace ns_Find_PlayerCamera_6

// @f4 0x14124f1f0
namespace ns_BSTArray_ctor_PlayerCamera {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
};

TargetObject* BSTArray_ctor_PlayerCamera(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x70);
    return self;
}
}   // namespace ns_BSTArray_ctor_PlayerCamera

// @f4 0x14124f2b0
namespace ns_BSTSmallArray_ctor_PlayerCamera {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    uint32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint32_t unk_field_8;
};

TargetObject* BSTSmallArray_ctor_PlayerCamera(TargetObject* self) {
    self->unk_field_0 = 0x80000000;
    BSTArrayBase_ctor((uint8_t*)self + 0x70);
    return self;
}
}   // namespace ns_BSTSmallArray_ctor_PlayerCamera

// @f4 0x14124f350
namespace ns_BleedoutCameraState_ctor {
// src: RTTI
class TESCamera;

struct Object
{
    Object(const Object& other)
    {
        _mm_store_ps(rows[0], _mm_load_ps(other.rows[0]));
        _mm_store_ps(rows[1], _mm_load_ps(other.rows[1]));
        _mm_store_ps(rows[2], _mm_load_ps(other.rows[2]));
    }

    __declspec(align(16)) float rows[3][4];
};

extern const Object NiMatrix3_IDENTITY;

struct Object2
{
    Object2() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

    unsigned int soundID;
    bool assumeSuccess;
    unsigned char state;
};

struct Object3
{
    Object3() : object(0) {}

    void* object;
};

// src: PC_PDB_2019 0x141250ab0
class ThirdPersonState
{
public:
    ThirdPersonState(TESCamera& arCamera, unsigned int auiID);  // src: PC_PDB_2019 0x141250ab0
    virtual ~ThirdPersonState();  // src: symbol map 0x14083d3a0

    char unk08[0x130];
};

// src: RTTI
class BleedoutCameraState : public ThirdPersonState
{
public:
    BleedoutCameraState(TESCamera& arCamera, unsigned int auiID);

    Object RotationMtx;
    float fZoom;
    float fPitch;
    float fYaw;
    float fRandHeading;
    Object3 spAnimatedBone;
    Object2 ActiveSound;
    bool bUseCurrentHeading;
};

// src: PC_PDB_2019 0x14124f350
BleedoutCameraState::BleedoutCameraState(TESCamera& arCamera, unsigned int auiID)
    : ThirdPersonState(arCamera, auiID),
      RotationMtx(NiMatrix3_IDENTITY),
      fZoom(200.0f),
      fPitch(0.52359879f),
      fYaw(0.0f),
      bUseCurrentHeading(false)
{
}
}   // namespace ns_BleedoutCameraState_ctor

// @f4 0x14124f450
namespace ns_FreeCameraState_ctor {
struct Object;

struct Object
{
    void* m0; // +0x0
    unsigned char m8; // +0x8
    uint8_t pad9[0x7];
    int m10; // +0x10
    uint8_t pad14[0x4];
    void* m18; // +0x18
    int m20; // +0x20
    uint8_t pad24[0x4];
    float m28; // +0x28
    float m2c; // +0x2c
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    float m3c; // +0x3c
    float m40; // +0x40
    float m44; // +0x44
    float m48; // +0x48
    float m4c; // +0x4c
    float m50; // +0x50
    int m54; // +0x54
};

extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned char FreeCameraState_vftable[];

Object* FreeCameraState_ctor(Object* apArg1, void* apArg2, int apArg3)
{
    apArg1->m10 = 0;
    (&apArg1->m0)[0] = FreeCameraState_vftable;
    apArg1->m8 = 1;
    apArg1->m18 = apArg2;
    apArg1->m20 = apArg3;
    apArg1->m28 = NiPoint3_ZERO_2;
    apArg1->m2c = NiPoint3_ZERO_y;
    apArg1->m30 = NiPoint3_ZERO_z;
    apArg1->m34 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m38 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->m3c = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m40 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->m44 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m48 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    apArg1->m4c = BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
    apArg1->m50 = BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
    (&apArg1->m54)[0] = 0;
    return apArg1;
}
}   // namespace ns_FreeCameraState_ctor

// @f4 0x14124f510
namespace ns_FurnitureCameraState_ctor {
extern uint8_t FurnitureCameraState_vftable[];
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern void ThirdPersonState_ctor(void);

uint64_t * FurnitureCameraState_ctor(uint64_t *argument1)
{
  ThirdPersonState_ctor();
  *argument1 = reinterpret_cast<uint64_t>(FurnitureCameraState_vftable);
  *(uint32_t *)(argument1 + 0x27) = 0;
  *(float *)((int64_t)argument1 + 0x13c) = NiPoint3_ZERO_2;
  *(float *)(argument1 + 0x28) = NiPoint3_ZERO_y;
  *(float *)((int64_t)argument1 + 0x144) = NiPoint3_ZERO_z;
  argument1[0x29] = 0;
  *(uint32_t *)(argument1 + 0x2a) = 0;
  *(uint16_t *)((int64_t)argument1 + 0x154) = 0;
  *(uint8_t *)((int64_t)argument1 + 0x156) = 0;
  return argument1;
}
}   // namespace ns_FurnitureCameraState_ctor

// @f4 0x14124f600
namespace ns_BSTArray_dtor_PlayerCamera {
// src: PC_PDB_2019 0x14124f600
// BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >
// ::~BSTArray() (Game/AI/Camera/PlayerCamera.cpp): releases the camera states, frees the storage and the
// BSTArrayBase part.

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

// src: PC_PDB_2019 (TESCameraState, reduced: intrusive count at +0x10)
class TESCameraState
{
public:
    virtual ~TESCameraState();

    void DecRef()
    {
        if (_InterlockedDecrement(&uiRefCount) == 0)
            delete this;
    }

    char unk08[0x10 - 0x08];
    volatile long uiRefCount;   // 10
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
    template <class T>
    static void Release(T* apObject)
    {
        apObject->DecRef();
    }
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >;
}   // namespace ns_BSTArray_dtor_PlayerCamera

// @f4 0x14124f6f0
namespace ns_BleedoutCameraState_dtor {
uint64_t BSFixedString_dtor(uint64_t);
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_4e {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface_2c {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

extern unsigned char BleedoutCameraState_vftable[];
extern unsigned char ThirdPersonState_vftable[];
extern unsigned char BSInputEventUser_vftable[];

uint64_t BleedoutCameraState_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BleedoutCameraState_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x180);
    if (!(value231 == 0)) {
        const uint32_t atomicValue351 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value231)->value));
        if (!(atomicValue351 != 0)) {
            const uint64_t value411 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface_2c*>(value231)->Invoke();
        }
    }
    const uint64_t value471 = *reinterpret_cast<const uint64_t*>(arg1 + 0xe0);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(ThirdPersonState_vftable);
    if (!(value471 == 0)) {
        const uint32_t atomicValue691 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value471)->value));
        if (!(atomicValue691 != 0)) {
            const uint64_t value751 = *reinterpret_cast<const uint64_t*>(value471);
            reinterpret_cast<DispatchInterface_4e*>(value471)->Invoke();
        }
    }
    BSFixedString_dtor(arg1 + 0xc8);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(BSInputEventUser_vftable);
    return reinterpret_cast<uintptr_t>(BSInputEventUser_vftable);
}
}   // namespace ns_BleedoutCameraState_dtor

// @f4 0x14124f770
namespace ns_PlayerCameraTransitionState_dtor {
extern "C" void* BSInputEventUser_vftable;

struct RefCounted {
    void* vtable;
    uint8_t unk08[8];
    volatile long refCount;
};

struct Cls {
    void* vtable;
    uint8_t unk08[0x30];
    RefCounted* ptr38;
    RefCounted* ptr40;
};

extern "C" void PlayerCameraTransitionState_dtor(Cls* self)
{
    RefCounted* p40 = self->ptr40;
    if (p40 != nullptr) {
        if (_InterlockedDecrement(&p40->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p40);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p40, 1);
        }
    }
    RefCounted* p38 = self->ptr38;
    if (p38 != nullptr) {
        if (_InterlockedDecrement(&p38->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(p38);
            reinterpret_cast<void(__fastcall*)(void*, int)>(vt[0])(p38, 1);
        }
    }
    self->vtable = &BSInputEventUser_vftable;
}
}   // namespace ns_PlayerCameraTransitionState_dtor

// @f4 0x14124f7d0
namespace ns_hkRefPtr_hknpBSWorld_operator_assign_PlayerCamera {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpBSWorld_operator_assign_PlayerCamera(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpBSWorld_operator_assign_PlayerCamera

// @f4 0x14124f860
namespace ns_hkRefPtr_hknpShape_operator_assign_PlayerCamera {
struct SharedObject {
    void (**vtable)(SharedObject*);
    union {
        long bits;
        struct {
            unsigned short count;
            unsigned short owners;
        };
    };
};

void hkRefPtr_hknpShape_operator_assign_hknpShape(SharedObject** slot, SharedObject* object)
{
    if (object && object->owners) {
        long old;
        long updated;
        do {
            old = object->bits;
            updated = (((old + 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&object->bits, updated, old) != old);
    }
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = object;
}
}   // namespace ns_hkRefPtr_hknpShape_operator_assign_PlayerCamera

// @f4 0x14124f990
namespace ns_BSTSmartPointer_scalar_deleting_dtor_PlayerCamera {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTSmartPointer_scalar_deleting_dtor_PlayerCamera(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 16)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_scalar_deleting_dtor_PlayerCamera

// @f4 0x14124fa00
namespace ns_AutoVanityState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void AutoVanityState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* AutoVanityState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    AutoVanityState_dtor(apArg1, apArg2);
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
}   // namespace ns_AutoVanityState_scalar_deleting_dtor

// @f4 0x14124fa60
namespace ns_BleedoutCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BleedoutCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BleedoutCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    BleedoutCameraState_dtor(apArg1, apArg2);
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
}   // namespace ns_BleedoutCameraState_scalar_deleting_dtor

// @f4 0x14124fac0
namespace ns_FirstPersonState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FirstPersonState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FirstPersonState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FirstPersonState_dtor(apArg1, apArg2);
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
}   // namespace ns_FirstPersonState_scalar_deleting_dtor

// @f4 0x14124fb20
namespace ns_FreeCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FreeCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FreeCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FreeCameraState_dtor(apArg1, apArg2);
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
}   // namespace ns_FreeCameraState_scalar_deleting_dtor

// @f4 0x14124fb80
namespace ns_FurnitureCameraState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void FurnitureCameraState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* FurnitureCameraState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    FurnitureCameraState_dtor(apArg1, apArg2);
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
}   // namespace ns_FurnitureCameraState_scalar_deleting_dtor

// @f4 0x14124fbe0
namespace ns_IronSightsState_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void IronSightsState_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* IronSightsState_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    IronSightsState_dtor(apArg1, apArg2);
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
}   // namespace ns_IronSightsState_scalar_deleting_dtor

// @f4 0x14124fc40
namespace ns_PlayerCamera_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void PlayerCamera_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PlayerCamera_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    PlayerCamera_dtor(apArg1, apArg2);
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
}   // namespace ns_PlayerCamera_scalar_deleting_dtor

// @f4 0x14124fca0
namespace ns_PlayerCameraTransitionState_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x30];
    Object3* m38; // +0x38
    Object2* m40; // +0x40
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSInputEventUser_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* PlayerCameraTransitionState_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    if (apArg1->m40 != 0)
    {
        Object2* value = apArg1->m40;
        if (_InterlockedDecrement((long*)&apArg1->m40->m10) == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m38 != 0)
    {
        Object3* value3 = apArg1->m38;
        if (_InterlockedDecrement((long*)&apArg1->m38->m10) == 0)
        {
            value3->vf0(1);
        }
    }
    apArg1->m0 = BSInputEventUser_vftable;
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
}   // namespace ns_PlayerCameraTransitionState_scalar_deleting_dtor

// @f4 0x14124fd50
namespace ns_BSTArray_Add_PlayerCamera {
// The heap block of a small array: up to N bytes are kept inside the object (the top bit of the capacity word says so),
// more go to the heap.  src: RTTI (class key and size from BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<104>>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    union {
        void* heap;
        char inlineData[N];
    } data;
};

// An object with an intrusive reference count at +0x10.
struct RefCountedEntry {
    void* m_unk00;
    void* m_unk08;
    volatile long m_refCount;
};

// A smart pointer to such an object: copying it takes a reference.
struct EntryPointer {
    RefCountedEntry* m_object;

    EntryPointer(const EntryPointer& a_rhs) :
        m_object(a_rhs.m_object)
    {
        if (a_rhs.m_object)
            _InterlockedIncrement(&a_rhs.m_object->m_refCount);
    }
};

// A small array of smart pointers (104 bytes inside the object).
struct EntryPointerSmallArray : BSTSmallArrayHeapAllocator<0x68> {
    BSTArrayBase base;

    uint32_t BSTArray_Add_PlayerCamera(const EntryPointer& a_item);
};

// Appends a copy of a_item; returns its index, or -1 when the array could not grow.
uint32_t EntryPointerSmallArray::BSTArray_Add_PlayerCamera(const EntryPointer& a_item)
{
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(this);
    uint32_t index = base.AddUninitialized(functor, capacity, sizeof(EntryPointer));
    if (index != 0xFFFFFFFF) {
        EntryPointer* items = local ? reinterpret_cast<EntryPointer*>(data.inlineData) : static_cast<EntryPointer*>(data.heap);
        new (&items[index]) EntryPointer(a_item);
    }
    return index;
}
}   // namespace ns_BSTArray_Add_PlayerCamera

// @f4 0x14124fdd0
namespace ns_BSTArray_AddUninitialized_PlayerCamera {
// The block of a BSTSmallArray: a few items inline, the top bit of the capacity says which storage is live.
// src: RTTI (class key and template argument); layout: modding community
template <uint32_t N>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    uint32_t unknown004;
    char storage[N];
};

// src: modding community (BSTSmallArray layout)
class Array : public BSTSmallArrayHeapAllocator<0x68>, public BSTArrayBase {
public:
    uint32_t BSTArray_AddUninitialized_PlayerCamera();
};

// Makes room for one more item; returns its index.
uint32_t Array::BSTArray_AddUninitialized_PlayerCamera()
{
    uint32_t oldCapacity = capacity & 0x7fffffff;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x68> > functor(this);
    return AddUninitialized(functor, oldCapacity, 8);
}
}   // namespace ns_BSTArray_AddUninitialized_PlayerCamera

// @f4 0x14124fe10
namespace ns_BSTArray_Clear_PlayerCamera {
// src: PC_PDB_2019 0x14124fe10
// void BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >
// ::Clear(bool abFreeMemory) (Game/AI/Camera/PlayerCamera.cpp): releases the camera states and, when asked, frees the
// storage.

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    void Clear(bool abFreeMemory)
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            if (abFreeMemory)
                this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (TESCameraState, reduced: intrusive count at +0x10)
class TESCameraState
{
public:
    virtual ~TESCameraState();

    char unk08[0x10 - 0x08];
    volatile long uiRefCount;   // 10
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer<T, RefCountPolicy>)
template <class T, class RefCountPolicy>
class BSTSmartPointer
{
public:
    ~BSTSmartPointer()
    {
        T* object = pObject;
        if (object && _InterlockedDecrement(&object->uiRefCount) == 0)
            delete object;
    }

    T* pObject;
};

template void BSTArray<BSTSmartPointer<TESCameraState, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<104> >::Clear(
    bool abFreeMemory);
}   // namespace ns_BSTArray_Clear_PlayerCamera

// @f4 0x14124fea0
namespace ns_BSTArray_DestructItems_PlayerCamera {
struct RefCounted
{
    virtual void unknown000(int value);
    uint8_t unknown008[8];
    long references;
};

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    RefCounted* elements;
};

void BSTArray_DestructItems_PlayerCamera(ElementArray* object, uint32_t index, uint32_t count)
{
    RefCounted** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (RefCounted**)object->elements;
    RefCounted** current = elements + index;
    if (count != 0)
    {
        uint64_t remaining = count;
        do
        {
            RefCounted* element = *current;
            if (element != NULL && InterlockedDecrement(&element->references) == 0)
                element->unknown000(1);
            ++current;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_PlayerCamera

// @f4 0x14124ff70
namespace ns_BSTArray_MoveItems_PlayerCamera {
// src: REASONED chooses inline or heap data using the storage flag, then moves the requested elements.
void MoveInlineArrayItemsOfSize8(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    void* items = (*reinterpret_cast<const uint32_t*>(array) & 0x80000000u)
        ? array + 8 : *reinterpret_cast<void**>(array + 8);
    reinterpret_cast<BSTArrayBase*>(array + 0x70)->MoveItems(items, dest, source, count, 0x8);
}
}   // namespace ns_BSTArray_MoveItems_PlayerCamera
