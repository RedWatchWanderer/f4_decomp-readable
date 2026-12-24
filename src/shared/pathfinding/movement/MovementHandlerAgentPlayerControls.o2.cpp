// Functions of shared/pathfinding/movement/MovementHandlerAgentPlayerControls in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSSpinLock.h"
#include <stdint.h>

// @f4 0x1402835a0
namespace ns_PlayerControlsMovementData_ctor_void {
extern float NiPoint3_ZERO_2;      // NiPoint3::ZERO.x
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

struct NiPoint3
{
    NiPoint3() throw() : x(NiPoint3_ZERO_2), y(NiPoint3_ZERO_y), z(NiPoint3_ZERO_z) {}
    float x, y, z;
};

struct MovementData
{
    MovementData() throw() : Pad20(0) {}

    NiPoint3 Position;      // 0x00
    float pad0c;
    NiPoint3 Velocity;      // 0x10
    float pad1c;
    int Pad20;              // 0x20
    float pad24[3];
};

struct PlayerControlsMovementData : MovementData
{
    PlayerControlsMovementData() throw();
    NiPoint3 TargetAngle_WS;    // 0x30
    float pad3c;
};

// src: PC_PDB_2019 0x1402835a0
PlayerControlsMovementData::PlayerControlsMovementData() throw()
{
}
}   // namespace ns_PlayerControlsMovementData_ctor_void

// @f4 0x140283630
namespace ns_PlayerControlsMovementData_ctor_PlayerControlsMovementData {
struct Blk40 { __m128 a, b; uint32_t c; uint32_t pad[3]; __m128 d; };
Blk40* CopyVectorBlock(Blk40* dst, const Blk40* src) { _mm_store_ps((float*)&dst->a, _mm_load_ps((const float*)&src->a)); _mm_store_ps((float*)&dst->b, _mm_load_ps((const float*)&src->b)); dst->c = src->c; _mm_store_ps((float*)&dst->d, _mm_load_ps((const float*)&src->d)); return dst; }
}   // namespace ns_PlayerControlsMovementData_ctor_PlayerControlsMovementData

// @f4 0x140283660
namespace ns_PlayerControlsMovementData_operator_assign {
struct PlayerControlsMovementData_operator_assign_Struct {
    __m128 unk00;
    __m128 unk10;
    uint32_t unk20;
    uint8_t unk24[0x0c];
    __m128 unk30;
};

extern "C" PlayerControlsMovementData_operator_assign_Struct* PlayerControlsMovementData_operator_assign(PlayerControlsMovementData_operator_assign_Struct* self, PlayerControlsMovementData_operator_assign_Struct* src) {
    __m128 v0 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk00));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk00), v0);
    __m128 v1 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk10));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk10), v1);
    self->unk20 = src->unk20;
    __m128 v2 = _mm_load_ps(reinterpret_cast<const float*>(&src->unk30));
    _mm_store_ps(reinterpret_cast<float*>(&self->unk30), v2);
    return self;
}
}   // namespace ns_PlayerControlsMovementData_operator_assign

// @f4 0x140283690
namespace ns_PlayerControlsMovementData_Clear {
struct Point3 {
    float x, y, z;
    Point3 &operator=(const Point3 &p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
};
extern const Point3 NiPoint3_ZERO_2;

struct Frame {
    Point3 a;           // 0x00
    float pad0c;
    Point3 b;           // 0x10
    float pad1c;
    uint32_t flags;     // 0x20
    char pad24[0xc];
    Point3 c;           // 0x30
    void PlayerControlsMovementData_Clear();
};

void Frame::PlayerControlsMovementData_Clear() {
    a = NiPoint3_ZERO_2;
    b = NiPoint3_ZERO_2;
    flags = 0;
    c = NiPoint3_ZERO_2;
}
}   // namespace ns_PlayerControlsMovementData_Clear

// @f4 0x140283720
namespace ns_MovementHandlerAgentPlayerControls_ctor {
class __declspec(novtable) MovementAgent {
public:
    virtual void Update() = 0;
private:
    unsigned char state[0x10];
};

class __declspec(novtable) IMovementHandlerAgent {
public:
    virtual void Handle() = 0;
};

class __declspec(novtable) IMovementSetPlayerControls {
public:
    virtual void SetControls() = 0;
};

class __declspec(novtable) IMovementQueryDesiredDeltas {
public:
    virtual void QueryDeltas() = 0;
};

class __declspec(novtable) IMovementTweenerAgent {
public:
    virtual void Tween() = 0;
};

class __declspec(novtable) HandlerBase_MovementHandlerAgent_ctor
    : public MovementAgent, public IMovementHandlerAgent, public IMovementSetPlayerControls,
      public IMovementQueryDesiredDeltas, public IMovementTweenerAgent {
public:
    HandlerBase_MovementHandlerAgent_ctor() throw();
};

struct BSSpinLock_BSReadWriteLock_ctor : BSSpinLock {
    BSSpinLock_BSReadWriteLock_ctor() throw();
};

struct Slots {
    Slots() throw() : slot38(0), slot40(0), slot48(0), slot50(0), slot58(0) {}
    void* slot38;
    void* slot40;
    void* slot48;
    void* slot50;
    void* slot58;
};

extern const float fLockToWalkTimeSC_uValue_str, fLockCooldownFromRunTimeSC_uValue_str;

class MovementHandlerAgentPlayerControls : public HandlerBase_MovementHandlerAgent_ctor { // src: named vtables
public:
    MovementHandlerAgentPlayerControls();
    virtual void Update();
    virtual void Handle();
    virtual void SetControls();
    virtual void QueryDeltas();
    virtual void Tween();

private:
    Slots slots;
    BSSpinLock_BSReadWriteLock_ctor lock;
    void* pointer68;
    uint8_t flag70;
    float scale74;
    float zero78;
    float zero7c;
    float zero80;
    float value84;
    float value88;
    uint16_t word8c;
};

MovementHandlerAgentPlayerControls::MovementHandlerAgentPlayerControls() {
    pointer68 = 0;
    flag70 = 0;
    scale74 = 1.0f;
    zero78 = 0.0f;
    zero7c = 0.0f;
    zero80 = 0.0f;
    value84 = fLockToWalkTimeSC_uValue_str;
    value88 = fLockCooldownFromRunTimeSC_uValue_str;
    word8c = 0;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_ctor

// @f4 0x1402837e0
namespace ns_MovementHandlerAgentPlayerControls_dtor {
uint64_t IPipelineStageInterface_dtor(uint64_t);
uint64_t IMovementQueryDesiredDeltas_dtor(uint64_t);
uint64_t IMovementInterface_dtor(uint64_t);
uint64_t MovementHandlerAgent_dtor(uint64_t);
class DispatchInterface_61 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface_72 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char MovementHandlerAgentPlayerControls_vftable[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_2[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_3[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_4[];
extern unsigned char MovementHandlerAgentPlayerControls_vftable_5[];
extern unsigned char IMovementSetPlayerControls_TypeString[];
extern unsigned char IMovementQueryDesiredDeltas_TypeString[];

uint64_t MovementHandlerAgentPlayerControls_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_2);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_3);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_4);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = reinterpret_cast<uintptr_t>(MovementHandlerAgentPlayerControls_vftable_5);
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    if (value6 == 0) {
        const uint64_t callResult1 = IPipelineStageInterface_dtor(arg1 + 0x30);
        const uint64_t callResult2 = IMovementQueryDesiredDeltas_dtor(arg1 + 0x28);
        const uint64_t callResult3 = IMovementInterface_dtor(arg1 + 0x20);
        return MovementHandlerAgent_dtor(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface_61*>(value6)->Invoke(reinterpret_cast<uintptr_t>(IMovementSetPlayerControls_TypeString));
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface_72*>(value9)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryDesiredDeltas_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    const uint64_t callResult3 = IPipelineStageInterface_dtor(arg1 + 0x30);
    IMovementQueryDesiredDeltas_dtor(arg1 + 0x28);
    IMovementInterface_dtor(arg1 + 0x20);
    return MovementHandlerAgent_dtor(arg1);
}
}   // namespace ns_MovementHandlerAgentPlayerControls_dtor

// @f4 0x1402838a0
namespace ns_MovementHandlerAgentPlayerControls_RegisterWithController {
extern "C" void* IMovementSetPlayerControls_TypeString;
extern "C" void* IMovementQueryDesiredDeltas_TypeString;

struct Vtbl {
    void* unk00;
    void (*func08)(void* self, void* a, void* b);
};

struct Obj {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
    uint8_t unk28[0x30];
    void* unk58;
};

extern "C" void MovementHandlerAgentPlayerControls_RegisterWithController(Obj* self, void* arg)
{
    self->unk58 = arg;
    Vtbl* vtbl = *reinterpret_cast<Vtbl**>(arg);
    vtbl->func08(arg, &IMovementSetPlayerControls_TypeString, self->unk20);
    void* p = self->unk58;
    Vtbl* vtbl2 = *reinterpret_cast<Vtbl**>(p);
    vtbl2->func08(p, &IMovementQueryDesiredDeltas_TypeString, self->unk28);
}
}   // namespace ns_MovementHandlerAgentPlayerControls_RegisterWithController

// @f4 0x1402838f0
namespace ns_MovementHandlerAgentPlayerControls_UnregisterWithController {
extern "C" void* IMovementSetPlayerControls_TypeString;
extern "C" void* IMovementQueryDesiredDeltas_TypeString;

struct MovementHandlerAgentPlayerControls_UnregisterWithController_Obj {
    uint64_t unk00[11];
    void* unk58;
};

extern "C" void MovementHandlerAgentPlayerControls_UnregisterWithController(MovementHandlerAgentPlayerControls_UnregisterWithController_Obj* self)
{
    void* p = self->unk58;
    if (p != nullptr) {
        void** vtable = *reinterpret_cast<void***>(p);
        typedef void (*Fn)(void*, void*);
        reinterpret_cast<Fn>(vtable[4])(p, &IMovementSetPlayerControls_TypeString);
        void* q = self->unk58;
        void** vtable2 = *reinterpret_cast<void***>(q);
        reinterpret_cast<Fn>(vtable2[4])(q, &IMovementQueryDesiredDeltas_TypeString);
        self->unk58 = nullptr;
    }
}
}   // namespace ns_MovementHandlerAgentPlayerControls_UnregisterWithController

// @f4 0x140283940
namespace ns_MovementHandlerAgentPlayerControls_Activate {
extern float fLockToWalkTimeSC_uValue_str;
extern float fLockCooldownFromRunTimeSC_uValue_str;

struct Object
{
    uint8_t unk00[0x10];
    void* handle;
    uint8_t unk18[0x84 - 0x18];
    float field84;
    float field88;
};

bool IMovementState_RequestedMoving(void* handle);

void MovementHandlerAgentPlayerControls_Activate(Object* object)
{
    object->field84 = IMovementState_RequestedMoving(object->handle) ? 0.0f : fLockToWalkTimeSC_uValue_str;
    object->field88 = IMovementState_RequestedMoving(object->handle) ? 0.0f : fLockCooldownFromRunTimeSC_uValue_str;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_Activate

// @f4 0x1402839c0
namespace ns_MovementHandlerAgentPlayerControls_Init {
class BSReadWriteLock
{
public:
    void LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

struct BSAutoWriteLock
{
    explicit BSAutoWriteLock(BSReadWriteLock* lock) throw() : lock(lock) { lock->LockForWrite(); }
    ~BSAutoWriteLock() throw()
    {
        if (lock)
            lock->UnlockWrite();
    }

    BSReadWriteLock* lock;
};

class Stream
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void Read(uint32_t* out);      // 0x20
};

// Value read from the save stream on construction.
struct LoadedValue
{
    explicit LoadedValue(Stream* stream) { stream->Read(&value); }

    uint32_t value;
};

class MovementHandlerAgentPlayerControls
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void Init(Stream* stream);     // 0x38

    void CheckIdleState();

    void SetValue(const LoadedValue& loaded)
    {
        BSAutoWriteLock guard(&lock);
        value = loaded.value;
    }

    char pad08[0x58];
    BSReadWriteLock lock;           // 0x60
    uint32_t value;                 // 0x68
};

void MovementHandlerAgentPlayerControls::Init(Stream* stream)
{
    SetValue(LoadedValue(stream));
    CheckIdleState();
}
}   // namespace ns_MovementHandlerAgentPlayerControls_Init

// @f4 0x140283a20
namespace ns_MovementHandlerAgentPlayerControls_GetAgentType {
extern int S5_MovementHandlerAgentPlayerControls;
extern unsigned char typeString_MovementHandlerAgentPlayerControls[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString();

void* MovementHandlerAgentPlayerControls_GetAgentType()
{
    if ((S5_MovementHandlerAgentPlayerControls & 1) == 0)
    {
        S5_MovementHandlerAgentPlayerControls = S5_MovementHandlerAgentPlayerControls | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentPlayerControls, "Player Controls");
        atexit_atonexit(atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentPlayerControls;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_GetAgentType

// @f4 0x140283a80
namespace ns_MovementHandlerAgentPlayerControls_QClassAgentType {
extern int S5_MovementHandlerAgentPlayerControls;
extern unsigned char typeString_MovementHandlerAgentPlayerControls[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString();

void* MovementHandlerAgentPlayerControls_QClassAgentType()
{
    if ((S5_MovementHandlerAgentPlayerControls & 1) == 0)
    {
        S5_MovementHandlerAgentPlayerControls = S5_MovementHandlerAgentPlayerControls | 1;
        BSFixedString_ctor_char(typeString_MovementHandlerAgentPlayerControls, "Player Controls");
        atexit_atonexit(atexit_MovementHandlerAgentPlayerControls_QClassAgentType_typeString);
    }
    return typeString_MovementHandlerAgentPlayerControls;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_QClassAgentType

// @f4 0x140283ae0
namespace ns_MovementHandlerAgentPlayerControls_GetAgentSaveType {
// MovementHandlerAgentPlayerControls, virtual slot 2 (RTTI): returns a fixed flag byte.
unsigned char MovementHandlerAgentPlayerControls_GetAgentSaveType()
{
    return 0x80;
}
}   // namespace ns_MovementHandlerAgentPlayerControls_GetAgentSaveType

// @f4 0x140283af0
namespace ns_MovementHandlerAgentPlayerControls_QClassAgentSaveType {
// MovementHandlerAgentPlayerControls_QClassAgentSaveType: 3 bytes.
unsigned char MovementHandlerAgentPlayerControls_QClassAgentSaveType() { return 0x80; }
}   // namespace ns_MovementHandlerAgentPlayerControls_QClassAgentSaveType
