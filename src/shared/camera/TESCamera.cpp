// Functions of shared/camera/TESCamera in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>

// @f4 0x14082e640
namespace ns_TESCamera_ctor {
extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO;
extern float BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y;
extern float BSTPoint3_float_BSTPointDefaultOps_float_ZERO;
extern float BSTPoint3_float_BSTPointDefaultOps_float_ZERO_y;
extern float BSTPoint3_float_BSTPointDefaultOps_float_ZERO_z;

template<class T> struct Field
{
    T value;
    Field() : value(0) {}
    Field(T v) : value(v) {}
};

// src: RTTI
class TESCamera
{
public:
    TESCamera();
    virtual ~TESCamera();

    Field<float> unk08;   // 08
    Field<float> unk0c;   // 0c
    Field<float> unk10;   // 10
    Field<float> unk14;   // 14
    Field<float> unk18;   // 18
    Field<uint32_t> unk1c;   // 1c
    Field<uint64_t> unk20;   // 20
    Field<uint64_t> unk28;   // 28
    Field<uint8_t> unk30;   // 30
};

TESCamera::TESCamera() : unk08(BSTPoint2_float_BSTPointDefaultOps_float_ZERO), unk0c(BSTPoint2_float_BSTPointDefaultOps_float_ZERO_y), unk10(BSTPoint3_float_BSTPointDefaultOps_float_ZERO), unk14(BSTPoint3_float_BSTPointDefaultOps_float_ZERO_y), unk18(BSTPoint3_float_BSTPointDefaultOps_float_ZERO_z), unk1c(0), unk20(0), unk28(0), unk30(1)
{
}
}   // namespace ns_TESCamera_ctor

// @f4 0x14082e6b0
namespace ns_TESCamera_dtor {
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};
class DispatchInterface_42 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};
struct InterlockedWord4At10 {
    uint8_t precedingFields[16];
    volatile long value;
};
class DispatchInterface_2e {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern unsigned char TESCamera_vftable[];

void TESCamera_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(TESCamera_vftable);
    const uint64_t value231 = *reinterpret_cast<const uint64_t*>(arg1 + 0x28);
    if (!(value231 == 0)) {
        const uint32_t atomicValue321 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At10*>(value231)->value));
        if (!(atomicValue321 != 0)) {
            const uint64_t value381 = *reinterpret_cast<const uint64_t*>(value231);
            reinterpret_cast<DispatchInterface_2e*>(value231)->Invoke(1);
        }
    }
    const uint64_t value481 = *reinterpret_cast<const uint64_t*>(arg1 + 0x20);
    if (!(value481 == 0)) {
        const uint32_t atomicValue571 = static_cast<uint32_t>(_InterlockedDecrement(&reinterpret_cast<InterlockedWord4At8*>(value481)->value));
        if (!(atomicValue571 != 0)) {
            const uint64_t value631 = *reinterpret_cast<const uint64_t*>(value481);
            reinterpret_cast<DispatchInterface_42*>(value481)->Invoke();
        }
    }
}
}   // namespace ns_TESCamera_dtor

// @f4 0x14082e780
namespace ns_TESCamera_SetCameraRoot {
struct RefObject
{
    void* vtable;
    long refCount;
    uint32_t unk0c;
    void* unk10;
    void* unk18;
    RefObject* unk20;
};


extern "C" void TESCamera_SetCameraRoot(RefObject* rcx, RefObject* rdx)
{
    RefObject* self = rcx;
    RefObject* other = rdx;

    RefObject* current_ptr = self->unk20;

    if (current_ptr == other)
    {
        return;
    }

    if (other != nullptr)
    {
        _InterlockedIncrement(&other->refCount);
    }

    self->unk20 = other;

    if (current_ptr != nullptr)
    {
        if (_InterlockedDecrement(&current_ptr->refCount) == 0)
        {
            void** vtable_ptr = (void**)current_ptr->vtable;
            void (*destructor)(void*) = (void (*)(void*))vtable_ptr[1];
            destructor(current_ptr);
        }
    }
}
}   // namespace ns_TESCamera_SetCameraRoot

// @f4 0x14082e7c0
namespace ns_TESCamera_GetCameraRoot {
struct RefCounted {
    void* vtable;
    volatile long refCount;
};

extern "C" bool TESCamera_GetCameraRoot(RefCounted* self, RefCounted** out)
{
    RefCounted* old = *out;
    RefCounted* src = *reinterpret_cast<RefCounted**>(reinterpret_cast<uint8_t*>(self) + 0x20);
    if (old != src) {
        if (src != nullptr) {
            _InterlockedIncrement(&src->refCount);
        }
        *out = src;
        if (old != nullptr) {
            if (_InterlockedDecrement(&old->refCount) == 0) {
                void** vt = *reinterpret_cast<void***>(old);
                typedef void (*DtorFn)(RefCounted*);
                reinterpret_cast<DtorFn>(vt[1])(old);
            }
        }
    }
    return *out != nullptr;
}
}   // namespace ns_TESCamera_GetCameraRoot

// @f4 0x14082e810
namespace ns_TESCamera_SetEnabled {
// src: reasoned name. An object with a uint8_t field at +0x30.
struct FieldHolder_u8_30 {
    char unk00[0x30];
    uint8_t field;  // 30
};

// src: reasoned name (one instance of a field setter). Stores the value into the field.
void TESCamera_SetEnabled(FieldHolder_u8_30* holder, uint8_t value)
{
    holder->field = value;
}
}   // namespace ns_TESCamera_SetEnabled

// @f4 0x14082e930
namespace ns_TESCamera_SetState_TESCameraState {
// Switches the camera to a new state: the current state ends, the camera holds the new one, and that one begins.
// Written after the matched Skyrim SE source of the same function (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types; layouts after CommonLibF4 TESCamera.h and BSTSmartPointer.h,
// virtual slots CommonLibF4 does not name are named by their offsets.

// src: CommonLibF4 BSTSmartPointer.h
struct BSIntrusiveRefCounted
{
    uint32_t IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&refCount)); }
    uint32_t DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&refCount)); }

    uint32_t refCount;
};

struct InputEvent;
struct ButtonEvent;
struct CharacterEvent;
struct MouseMoveEvent;
struct CursorMoveEvent;
struct ThumbstickEvent;
struct DeviceConnectEvent;
struct KinectEvent;

// src: CommonLibF4 BSInputEventUser.h (the overloads declared in reverse, as there)
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser();                          // 00
    virtual bool ShouldHandleEvent(const InputEvent*);    // 01
    virtual void HandleEvent(const ButtonEvent*);         // 08
    virtual void HandleEvent(const CharacterEvent*);      // 07
    virtual void HandleEvent(const MouseMoveEvent*);      // 06
    virtual void HandleEvent(const CursorMoveEvent*);     // 05
    virtual void HandleEvent(const ThumbstickEvent*);     // 04
    virtual void HandleEvent(const DeviceConnectEvent*);  // 03
    virtual void HandleEvent(const KinectEvent*);         // 02

    bool inputEventHandlingEnabled;                       // 08
};

// src: RTTI (TESCameraState); bases and slots 09/0A after CommonLibF4 TESCamera.h
class TESCameraState :
    public BSIntrusiveRefCounted,   // 10
    public BSInputEventUser         // 00
{
public:
    virtual ~TESCameraState();   // 00
    virtual void Begin();        // 09
    virtual void End();          // 0A
};

// After CommonLibF4 BSTSmartPointer.h; assigning a new object takes it first and then releases the old one, as
// the game's code does (CommonLibF4's reset releases first).
template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer& operator=(T* ptr)
    {
        T* old = _ptr;
        if (ptr != old) {
            if (ptr) {
                ptr->IncRef();
            }
            _ptr = ptr;
            if (old && old->DecRef() == 0) {
                delete old;
            }
        }
        return *this;
    }

    T* get() const { return _ptr; }

    T* _ptr;
};

// src: RTTI (TESCamera); members after CommonLibF4 TESCamera.h
class TESCamera
{
public:
    void SetCameraState(TESCameraState* state);   // src: F4SE 0.6.23 GameCamera.h

    uint8_t unknown000[0x28];
    BSTSmartPointer<TESCameraState> currentState;   // 28
};

void TESCamera::SetCameraState(TESCameraState* state)
{
    if (currentState.get()) {
        currentState.get()->End();
    }
    currentState = state;
    if (currentState.get()) {
        currentState.get()->Begin();
    }
}
}   // namespace ns_TESCamera_SetState_TESCameraState

// @f4 0x14082ea60
namespace ns_TESCamera_scalar_deleting_dtor {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    Object3* m20; // +0x20
    Object2* m28; // +0x28
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8; // +0x8
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char TESCamera_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* TESCamera_scalar_deleting_dtor(Object* apArg1, int apArg2)
{
    apArg1->m0 = TESCamera_vftable;
    if (apArg1->m28 != 0)
    {
        Object2* value = apArg1->m28;
        long count0 = _InterlockedDecrement((long*)&apArg1->m28->m10);
        if (count0 == 0)
        {
            value->vf0(1);
        }
    }
    if (apArg1->m20 != 0)
    {
        Object3* value3 = apArg1->m20;
        if (_InterlockedDecrement((long*)&apArg1->m20->m8) == 0)
        {
            value3->vf1();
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
}   // namespace ns_TESCamera_scalar_deleting_dtor

// @f4 0x14082eb30
namespace ns_TESCamera_SetState_TESCamera {
extern "C" long _InterlockedIncrement(volatile long*);
extern "C" long _InterlockedDecrement(volatile long*);

// Ref-counted object with attach/detach hooks in its vtable.  src: vtable layout
struct RC {
    virtual void Release(int) = 0;
    virtual void hook01() = 0;
    virtual void hook02() = 0;
    virtual void hook03() = 0;
    virtual void hook04() = 0;
    virtual void hook05() = 0;
    virtual void hook06() = 0;
    virtual void hook07() = 0;
    virtual void hook08() = 0;
    virtual void OnAttach() = 0;
    virtual void OnDetach() = 0;

    void* reserved;
    volatile long refCount;
};

struct Holder {
    void* reserved[5];
    RC* ptr;
};

void TESCamera_SetState_TESCamera(Holder* self, RC** pending) {
    RC* incoming = *pending;
    if (self->ptr) self->ptr->OnDetach();
    if (incoming != self->ptr) {
        RC* old = self->ptr;
        if (incoming) _InterlockedIncrement(&incoming->refCount);
        self->ptr = incoming;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->Release(1);
    }
    if (self->ptr) self->ptr->OnAttach();
}
}   // namespace ns_TESCamera_SetState_TESCamera
