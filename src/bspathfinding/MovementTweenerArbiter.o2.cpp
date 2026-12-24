// Functions of bspathfinding/MovementTweenerArbiter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include <type_traits>
#include "NiPoint3.h"

// @f4 0x1424f6470
namespace ns_MovementTweenerArbiter_ctor {
extern char MovementTweenerArbiter_vftable[];
extern char MovementTweenerArbiter_vftable_2[];
extern char MovementTweenerArbiter_vftable_3[];
extern float NiPoint3_ZERO_2;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;

void MovementArbiter_ctor(void*);
void MovementCorrection_ctor_void(void*);
void BSTArrayHeapAllocator_ctor(void*);
void BSTArrayBase_ctor(void*);
void* BSTSingletonImplicit_QInstance_MovementTweenerArbiter();

struct State {
    float a;
    float b;
    float c;
    float d;
    float e;
    float f;
    float g;
    float h;
    float i;
    volatile int j;
};

class MovementTweenerArbiter {
public:
    MovementTweenerArbiter();
};

MovementTweenerArbiter::MovementTweenerArbiter()
{
    MovementArbiter_ctor((void*)this);

    ((void**)this)[0] = (void*)MovementTweenerArbiter_vftable;
    ((void**)this)[3] = (void*)MovementTweenerArbiter_vftable_2;
    void* correction = (uint8_t*)this + 0x50;
    ((void**)this)[4] = (void*)MovementTweenerArbiter_vftable_3;

    State* st = (State*)((uint8_t*)this + 0x28);
    st->a = NiPoint3_ZERO_2;
    st->b = NiPoint3_ZERO_y;
    st->c = NiPoint3_ZERO_z;
    st->d = NiPoint3_ZERO_2;
    st->e = NiPoint3_ZERO_y;
    st->f = NiPoint3_ZERO_z;
    st->g = NiPoint3_ZERO_2;
    st->h = NiPoint3_ZERO_y;
    st->i = NiPoint3_ZERO_z;
    st->j = 0;

    void* agents = (uint8_t*)this + 0xe8;

    MovementCorrection_ctor_void(correction);
    *(unsigned int*)((uint8_t*)this + 0xe0) = 0;
    BSTArrayHeapAllocator_ctor(agents);
    BSTArrayBase_ctor((uint8_t*)agents + 0x10);
    *(void**)((uint8_t*)this + 0x100) = 0;
    *(void**)((uint8_t*)this + 0x108) = BSTSingletonImplicit_QInstance_MovementTweenerArbiter();
}
}   // namespace ns_MovementTweenerArbiter_ctor

// @f4 0x1424f6580
namespace ns_MovementTweenerArbiter_dtor {
typedef void (*Callback2V)(uint64_t, uint64_t);
extern uint8_t IMovementQueryTweener_vftable[];
extern uint8_t IMovementSetTweener_vftable[];
extern uint8_t MovementTweenerArbiter_vftable[];
extern uint8_t MovementTweenerArbiter_vftable_2[];
extern uint8_t MovementTweenerArbiter_vftable_3[];
extern uint8_t IMovementSetTweener_TypeString[];
extern uint8_t IMovementQueryTweener_TypeString[];
extern void BSTArrayBase_dtor(uint64_t);
extern void BSTArrayHeapAllocator_Deallocate(uint64_t);
extern void BSTArrayHeapAllocator_dtor(uint64_t);
extern void IMovementInterface_dtor(uint64_t);
extern void MovementCorrection_dtor(uint64_t);
extern void MovementArbiter_dtor(uint64_t);

void MovementTweenerArbiter_dtor(uint64_t *argument1)
{
  int64_t *value1;

  *argument1 = reinterpret_cast<uint64_t>(MovementTweenerArbiter_vftable);
  argument1[3] = reinterpret_cast<uint64_t>(MovementTweenerArbiter_vftable_2);
  argument1[4] = reinterpret_cast<uint64_t>(MovementTweenerArbiter_vftable_3);
  value1 = (int64_t *)argument1[0x20];
  if (value1 != (int64_t *)0x0) {
    ((Callback2V)(*(uint64_t *)(*value1 + 0x20)))((uint64_t)(value1), (uint64_t)(IMovementSetTweener_TypeString));
    ((Callback2V)(*(uint64_t *)(*(int64_t *)argument1[0x20] + 0x20)))((uint64_t)((int64_t *)argument1[0x20]), (uint64_t)(IMovementQueryTweener_TypeString));
    argument1[0x20] = 0;
  }
  if (argument1[0x1d] != 0) {
    BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1 + 0x1d));
    *(uint32_t *)(argument1 + 0x1f) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(argument1 + 0x1f));
  BSTArrayHeapAllocator_dtor((uint64_t)(argument1 + 0x1d));
  MovementCorrection_dtor((uint64_t)(argument1 + 10));
  argument1[4] = reinterpret_cast<uint64_t>(IMovementQueryTweener_vftable);
  IMovementInterface_dtor((uint64_t)(argument1 + 4));
  argument1[3] = reinterpret_cast<uint64_t>(IMovementSetTweener_vftable);
  IMovementInterface_dtor((uint64_t)(argument1 + 3));
  MovementArbiter_dtor((uint64_t)(argument1));
  return;
}
}   // namespace ns_MovementTweenerArbiter_dtor

// @f4 0x1424f6680
namespace ns_MovementTweenerArbiter_GetPipelineStage {
extern char IMovementTweenerAgent_StageString;

class BGSProcedureRangeExecState
{
public:
    const void* MovementTweenerArbiter_GetPipelineStage() const;
};

const void* BGSProcedureRangeExecState::MovementTweenerArbiter_GetPipelineStage() const
{
    return &IMovementTweenerAgent_StageString;
}
}   // namespace ns_MovementTweenerArbiter_GetPipelineStage

// @f4 0x1424f6690
namespace ns_MovementTweenerArbiter_GetArbiterType {
extern int S4_MovementTweenerArbiter;
extern unsigned char typeString_MovementTweenerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerArbiter_QClassArbiterType_typeString();

void* MovementTweenerArbiter_GetArbiterType()
{
    if ((S4_MovementTweenerArbiter & 1) == 0)
    {
        S4_MovementTweenerArbiter = S4_MovementTweenerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerArbiter, "Tweener Arbiter");
        atexit_atonexit(atexit_MovementTweenerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementTweenerArbiter;
}
}   // namespace ns_MovementTweenerArbiter_GetArbiterType

// @f4 0x1424f66f0
namespace ns_MovementTweenerArbiter_QClassArbiterType {
extern int S4_MovementTweenerArbiter;
extern unsigned char typeString_MovementTweenerArbiter[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_MovementTweenerArbiter_QClassArbiterType_typeString();

void* MovementTweenerArbiter_QClassArbiterType()
{
    if ((S4_MovementTweenerArbiter & 1) == 0)
    {
        S4_MovementTweenerArbiter = S4_MovementTweenerArbiter | 1;
        BSFixedString_ctor_char(typeString_MovementTweenerArbiter, "Tweener Arbiter");
        atexit_atonexit(atexit_MovementTweenerArbiter_QClassArbiterType_typeString);
    }
    return typeString_MovementTweenerArbiter;
}
}   // namespace ns_MovementTweenerArbiter_QClassArbiterType

// @f4 0x1424f6750
namespace ns_MovementTweenerArbiter_GetArbiterSaveType {
// MovementTweenerArbiter virtual slot 3: reports a fixed arbiter kind.
unsigned char MovementTweenerArbiter_GetArbiterSaveType()
{
    return 4;
}
}   // namespace ns_MovementTweenerArbiter_GetArbiterSaveType

// @f4 0x1424f6760
namespace ns_MovementTweenerArbiter_QClassArbiterSaveType {
uint8_t MovementTweenerArbiter_QClassArbiterSaveType()
{
    return 4;
}
}   // namespace ns_MovementTweenerArbiter_QClassArbiterSaveType

// @f4 0x1424f6770
namespace ns_MovementTweenerArbiter_RegisterWithController {
extern "C" void* IMovementSetTweener_TypeString;
extern "C" void* IMovementQueryTweener_TypeString;

struct MovementTweenerArbiter_RegisterWithController_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
};

typedef void (*FUN_VTABLE_FUNC)(void*, void*, void*);

extern "C" void MovementTweenerArbiter_RegisterWithController(MovementTweenerArbiter_RegisterWithController_Struct* self, void* param_rdx)
{
    self->unk100 = (uint64_t)param_rdx;
    void** vtable = *(void***)param_rdx;
    FUN_VTABLE_FUNC func = (FUN_VTABLE_FUNC)vtable[1];
    func(param_rdx, &IMovementSetTweener_TypeString, &self->unk18);
    void* obj = (void*)self->unk100;
    void** vtable2 = *(void***)obj;
    FUN_VTABLE_FUNC func2 = (FUN_VTABLE_FUNC)vtable2[1];
    func2(obj, &IMovementQueryTweener_TypeString, &self->unk20);
}
}   // namespace ns_MovementTweenerArbiter_RegisterWithController

// @f4 0x1424f67c0
namespace ns_MovementTweenerArbiter_UnregisterWithController {
class MovementTweenerArbiter;

extern const void* IMovementSetTweener_TypeString;  // an interface id
extern const void* IMovementQueryTweener_TypeString;  // an interface id

struct Registry {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 12 of MovementTweenerArbiter's vtable); the function's name is not known. Withdraws its two interfaces from the
// registry kept at +0x100 and forgets the registry.
void MovementTweenerArbiter_UnregisterWithController(MovementTweenerArbiter* object)
{
    Registry*& registry = *reinterpret_cast<Registry**>(reinterpret_cast<char*>(object) + 0x100);
    if (registry) {
        registry->Remove(&IMovementSetTweener_TypeString);
        registry->Remove(&IMovementQueryTweener_TypeString);
        registry = 0;
    }
}
}   // namespace ns_MovementTweenerArbiter_UnregisterWithController

// @f4 0x1424f6810
namespace ns_MovementTweenerArbiter_Activate {
class MovementTweenerArbiter;

struct Source {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0xE0.
void MovementTweenerArbiter_Activate(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0xE0) = (*reinterpret_cast<Source**>(bytes + 0x10))->GetValue();
}
}   // namespace ns_MovementTweenerArbiter_Activate

// @f4 0x1424f6840
namespace ns_MovementTweenerArbiter_Init {
extern "C" float NiPoint3_ZERO_2;
extern "C" float NiPoint3_ZERO_y;
extern "C" float NiPoint3_ZERO_z;

struct Cls {
    uint8_t unk00[0x28];
    float f28;
    float f2c;
    float f30;
    float f34;
    float f38;
    float f3c;
};

extern "C" void MovementTweenerArbiter_Init(Cls* self)
{
    self->f28 = NiPoint3_ZERO_2;
    self->f2c = NiPoint3_ZERO_y;
    self->f30 = NiPoint3_ZERO_z;
    self->f34 = NiPoint3_ZERO_2;
    self->f38 = NiPoint3_ZERO_y;
    self->f3c = NiPoint3_ZERO_z;
}
}   // namespace ns_MovementTweenerArbiter_Init

// @f4 0x1424f68a0
namespace ns_MovementTweenerArbiter_UpdateSmallDelta {
class MovementTweenerArbiter;

void MovementTweenerArbiter_Update(MovementTweenerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementTweenerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0xF0 and +0x130) on to MovementTweenerArbiter_Update.
void MovementTweenerArbiter_UpdateSmallDelta(MovementTweenerArbiter* object, char* record)
{
    MovementTweenerArbiter_Update(object, record + 0xF0, record + 0x130);
}
}   // namespace ns_MovementTweenerArbiter_UpdateSmallDelta

// @f4 0x1424f68c0
namespace ns_MovementTweenerArbiter_UpdateLargeDelta {
class MovementTweenerArbiter;

void MovementTweenerArbiter_UpdateLargeDelta(MovementTweenerArbiter*)
{
}
}   // namespace ns_MovementTweenerArbiter_UpdateLargeDelta

// @f4 0x1424f68d0
namespace ns_MovementTweenerArbiter_SetupTweenerForNextAnim {
class MovementTweenerArbiter;

void MovementCorrection_operator_assign(void* member);

// src: RTTI (slot 1 of MovementTweenerArbiter's vtable); the function's name is not known. Calls MovementCorrection_operator_assign on the
// member at +0x38 and answers true.
bool MovementTweenerArbiter_SetupTweenerForNextAnim(MovementTweenerArbiter* object)
{
    MovementCorrection_operator_assign(reinterpret_cast<char*>(object) + 0x38);
    return true;
}
}   // namespace ns_MovementTweenerArbiter_SetupTweenerForNextAnim

// @f4 0x1424f68f0
namespace ns_MovementTweenerArbiter_ClearTweenerData {
struct Object;

struct Object
{
    uint8_t pad0[0x38];
    unsigned char m38; // +0x38
};

void MovementCorrection_ClearCorrection(void*);

void MovementTweenerArbiter_ClearTweenerData(Object* apArg1)
{
    MovementCorrection_ClearCorrection(&apArg1->m38);
}
}   // namespace ns_MovementTweenerArbiter_ClearTweenerData

// @f4 0x1424f6900
namespace ns_MovementTweenerArbiter_InitTweeningCorrection {
// src: reasoned layout from this function: a blackboard value (slot 1 takes the computed data)
class TweenerBlackboardValue {
public:
    virtual void v00();
    virtual void v01(void* data);
};

// src: reasoned layout from this function: the blackboard (slot 3 finds a key's value)
class TweenerBlackboard {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual TweenerBlackboardValue* v03(const void* key);
};

// src: RTTI (MovementTweenerArbiter's base); slot 2 is called at the end; fields from this function
class MovementTweenerArbiterView {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();

    uint8_t unk08[0x30];
    uint8_t unk38[0xb0];              // 38
    TweenerBlackboard* blackboard;    // E8
};

extern bool bUseTweenedAnimationsSC_uValue_str;     // whether the tween data is published
extern uint8_t IMovementSetCorrectionData_TypeString;  // the blackboard key it is published under
bool MovementCorrection_ComputeCorrection(void* tweener, void* agent, void* data);   // computes the tween data

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. When enabled, computes the
// tween data for the owner (the pointer just before this base) and publishes it on the blackboard, then calls slot 2.
void MovementTweenerArbiter_InitTweeningCorrection(MovementTweenerArbiterView* arbiter)
{
    uint8_t data[0x80];
    if (bUseTweenedAnimationsSC_uValue_str) {
        if (MovementCorrection_ComputeCorrection(arbiter->unk38, reinterpret_cast<void**>(arbiter)[-1], data) && arbiter->blackboard) {
            TweenerBlackboardValue* value = arbiter->blackboard->v03(&IMovementSetCorrectionData_TypeString);
            if (value) {
                value->v01(data);
            }
        }
    }
    arbiter->v02();
}
}   // namespace ns_MovementTweenerArbiter_InitTweeningCorrection

// @f4 0x1424f6970
namespace ns_MovementTweenerArbiter_GetTransform {
extern "C" void NiMatrix3_FromEulerAnglesZXY(void* self, float xmm1, float xmm2, float xmm3);

struct Src {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
};

struct Dst {
    uint8_t unk00[0x30];
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" bool MovementTweenerArbiter_GetTransform(Src* src, Dst* dst)
{
    dst->unk30 = src->unk08;
    dst->unk34 = src->unk0c;
    dst->unk38 = src->unk10;
    float f18 = *reinterpret_cast<float*>(&src->unk18);
    float f14 = *reinterpret_cast<float*>(&src->unk14);
    float f1c = *reinterpret_cast<float*>(&src->unk1c);
    NiMatrix3_FromEulerAnglesZXY(dst, f1c, f14, f18);
    dst->unk3c = 0x3F800000;
    return true;
}
}   // namespace ns_MovementTweenerArbiter_GetTransform

// @f4 0x1424f69c0
namespace ns_MovementTweenerArbiter_GetCCTransform {
namespace DirectX { void XMScalarSinCos(float* pSin, float* pCos, float Value); }

extern const __m128 DirectX_g_XMIdentityR2;
extern const __m128 DirectX_g_XMNegateX;

struct NiPoint3Local { float x, y, z; };

struct __declspec(align(16)) NiMatrix3 {
    __m128 row[3];
};

struct NiTransform {
    NiMatrix3 m_Rotate;
    float m_Translate_x, m_Translate_y, m_Translate_z;
    float m_fScale;
};

class MovementTweenerArbiter {
public:
    float posX, posY, posZ;
    float pad2, pad3;
    float heading;
    virtual void Slot0();
    virtual void Slot1();
    virtual bool GetCCTransform(NiTransform& arRetTransform) const;
};

// src: PC_PDB_2019 0x1424f69c0
bool MovementTweenerArbiter::GetCCTransform(NiTransform& arRetTransform) const
{
    arRetTransform.m_Translate_x = posX;
    arRetTransform.m_Translate_y = posY;
    arRetTransform.m_Translate_z = posZ;
    float cosA, sinA;
    DirectX::XMScalarSinCos(&sinA, &cosA, -heading);
    __m128 sc = _mm_unpacklo_ps(_mm_set_ss(cosA), _mm_set_ss(sinA));
    __m128 row1 = _mm_mul_ps(_mm_shuffle_ps(sc, sc, 0xe1), DirectX_g_XMNegateX);
    __m128 row2 = DirectX_g_XMIdentityR2;
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[0], sc);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[1], row1);
    _mm_store_ps((float*)&arRetTransform.m_Rotate.row[2], row2);
    arRetTransform.m_fScale = 1.0f;
    return true;
}
}   // namespace ns_MovementTweenerArbiter_GetCCTransform

// @f4 0x1424f6a50
namespace ns_MovementTweenerArbiter_GetSpeeds {
class MovementTweenerArbiter;

// src: RTTI (slot 3 of MovementTweenerArbiter's vtable); the function's name is not known. Copies the three values at
// +0x20 into the point it is given and the value at +0x2C into *heading; answers true.
bool MovementTweenerArbiter_GetSpeeds(MovementTweenerArbiter* object, uint32_t* point, uint32_t* heading)
{
    const uint32_t* fields = reinterpret_cast<const uint32_t*>(object);
    point[0] = fields[8];
    point[1] = fields[9];
    point[2] = fields[10];
    *heading = fields[11];
    return true;
}
}   // namespace ns_MovementTweenerArbiter_GetSpeeds

// @f4 0x1424f6a70
namespace ns_MovementTweenerArbiter_GetCorrection {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint8_t unk30;
};

void* MovementTweenerArbiter_GetCorrection(UnkObject* self) {
    return &self->unk30;
}
}   // namespace ns_MovementTweenerArbiter_GetCorrection

// @f4 0x1424f6a80
namespace ns_MovementTweenerArbiter_GetTweenerActive {
class MovementTweenerArbiter;

extern const void* IMovementQueryTweenerState_TypeString;  // an interface id

struct Tweener {
    virtual void Unused0();
    virtual bool IsActive();
};

struct Registry {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual Tweener* Find(const void* const* id);
};

// src: RTTI (slot 5 of MovementTweenerArbiter's vtable); the function's name is not known. Answers whether the tweener
// interface IMovementQueryTweenerState_TypeString of the registry at +0xE0 exists and reports itself active.
bool MovementTweenerArbiter_GetTweenerActive(MovementTweenerArbiter* object)
{
    Registry* registry = *reinterpret_cast<Registry**>(reinterpret_cast<char*>(object) + 0xE0);
    if (registry) {
        Tweener* tweener = registry->Find(&IMovementQueryTweenerState_TypeString);
        if (tweener) {
            return tweener->IsActive();
        }
    }
    return false;
}
}   // namespace ns_MovementTweenerArbiter_GetTweenerActive

// @f4 0x1424f6ac0
namespace ns_MovementTweenerArbiter_GetTweenerTimeRemaining {
// Interface id passed to the controller's interface lookup (name unknown).
extern const char IMovementQueryTweenerState_TypeString[];

// src: PC_PDB_2019 (IMovementQueryTweener, reduced)
class IMovementQueryTweener
{
public:
    virtual ~IMovementQueryTweener();
    virtual void Unk_01();
    virtual float GetTweenerTimeRemaining() const = 0;
};

// src: PC_PDB_2019 (IMovementControllerRegisterInterface, reduced; slot 3 looks an interface up by its id)
class IMovementControllerRegisterInterface
{
public:
    virtual ~IMovementControllerRegisterInterface();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void* QueryInterface(const void* apID);
};

// src: PC_PDB_2019 (MovementArbiter, reduced)
class MovementArbiter
{
public:
    virtual ~MovementArbiter();

    char unk08[0x18 - 0x08];
};

// src: PC_PDB_2019 (IMovementSetTweener, reduced)
class IMovementSetTweener
{
public:
    virtual ~IMovementSetTweener();
};

// src: PC_PDB_2019 (MovementCorrection, reduced; field names reasoned from use)
struct MovementCorrection
{
    int iCorrectionCount;           // 00
    char unk04[0x80 - 0x04];
    float fCorrectionTime;          // 80
    char unk84[0x88 - 0x84];
    float fMinimumTime;             // 88
    char unk8c[0x90 - 0x8c];
};

// src: PC_PDB_2019 (MovementTweenerArbiter, reduced)
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener
{
public:
    virtual float GetTweenerTimeRemaining() const;

    char State[0x50 - 0x28];                                    // 28 StateData
    MovementCorrection ErrorCorrection;                         // 50
    unsigned int MyID;                                          // e0
    char pAgentsA[0x100 - 0xe8];                                // e8 BSTArray<IMovementTweenerAgent*>
    IMovementControllerRegisterInterface* pRegisterInterface;   // 100
};

// src: PC_PDB_2019 0x1424f6ac0
float MovementTweenerArbiter::GetTweenerTimeRemaining() const
{
    if (pRegisterInterface)
    {
        IMovementQueryTweener* pTweener = (IMovementQueryTweener*)pRegisterInterface->QueryInterface(IMovementQueryTweenerState_TypeString);
        if (pTweener)
            return pTweener->GetTweenerTimeRemaining();
    }
    if (ErrorCorrection.iCorrectionCount != 0)
    {
        float fResult = ErrorCorrection.fMinimumTime;
        if (ErrorCorrection.fCorrectionTime > fResult)
            fResult = ErrorCorrection.fCorrectionTime;
        return fResult;
    }
    return 0.0f;
}
}   // namespace ns_MovementTweenerArbiter_GetTweenerTimeRemaining

// @f4 0x1424f6b30
namespace ns_MovementTweenerArbiter_AddAgent {
// src: PC_PDB_2019 0x1424f6b30
struct BSTSmartPointerIntrusiveRefCount;

template <class T, class RefCountPolicy>
class BSTSmartPointer {
public:
    operator bool() const { return pPtr != nullptr; }
    T* operator->() const { return pPtr; }

private:
    T* pPtr;
};

struct IMovementTweenerAgent;

// src: RTTI for MovementAgent. The interface lookup uses the arbiter type as its key.
class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual const BSFixedString& GetAgentType() const;
    virtual const BSFixedString& GetAgentSaveType() const;
    virtual IMovementTweenerAgent* GetAgentInterface(const BSFixedString& arbiterType);
};

// src: PC_PDB_2019 0x1424f6b30
class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const BSFixedString& GetArbiterType() const;

private:
    std::aligned_storage<16, 8>::type arbiterData;
};

struct IMovementSetTweener {
    virtual ~IMovementSetTweener();
};

struct IMovementQueryTweener {
    virtual ~IMovementQueryTweener();
};

class MovementCorrection {
    std::aligned_storage<144, 8>::type correctionData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    void PushBack(const T& item)
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX) {
            ::new (static_cast<T*>(this->data) + index) T(item);
        }
    }
};

struct IMovementControllerRegisterInterface;
struct MovementTweenerAgentOutputData;
template <class Agent, class Output> class IMovementAgentDataTracker;

// src: PC_PDB_2019 0x1424f6b30
class MovementTweenerArbiter : public MovementArbiter,
                              public IMovementSetTweener,
                              public IMovementQueryTweener {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

private:
    struct StateData {
        std::aligned_storage<40, 8>::type stateData;
    };

    StateData State;
    MovementCorrection ErrorCorrection;
    unsigned int MyID;
    BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator> pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// src: PC_PDB_2019 0x1424f6b30
bool MovementTweenerArbiter::AddAgent(
    const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool added = false;
    if (aspAgent) {
        IMovementTweenerAgent* tweener = aspAgent->GetAgentInterface(GetArbiterType());
        added = tweener != nullptr;
        if (added) {
            pAgentsA.PushBack(tweener);
        }
    }
    return added;
}
}   // namespace ns_MovementTweenerArbiter_AddAgent

// @f4 0x1424f6bf0
namespace ns_MovementTweenerArbiter_RemoveAgent {
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t GetIndex(const T& aItem) const
    {
        uint32_t uiIndex = 0xFFFFFFFF;
        for (uint32_t i = 0; i < size && uiIndex == 0xFFFFFFFF; ++i)
        {
            if (((T*)data)[i] == aItem)
                uiIndex = i;
        }
        return uiIndex;
    }
    void RemoveFast(uint32_t auiIndex, uint32_t auiCount = 1)
    {
        uint32_t uiMove = size - auiIndex - auiCount < auiCount ? size - auiIndex - auiCount : auiCount;
        MoveItems(data, auiIndex, size - uiMove, uiMove, sizeof(T));
        size -= auiCount;
    }
};

class IMovementTweenerAgent;

class MovementAgent
{
public:
    virtual ~MovementAgent();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void* QInterface(void* apType);   // 18
    uint32_t uiRefCount;
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }
    T* pPtr;
};

class MovementArbiter
{
public:
    virtual ~MovementArbiter();
    virtual void* QInterfaceType();   // 08
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t unk08;
    uint64_t unk10;
};

class MovementTweenerArbiter : public MovementArbiter
{
public:
    virtual bool RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);
    uint64_t pIMovementSetTweener;     // 18
    uint64_t pIMovementQueryTweener;   // 20
    uint64_t State0, State8, State10, State18, State20;   // 28
    uint64_t ErrorCorrection0, ErrorCorrection8, ErrorCorrection10, ErrorCorrection18, ErrorCorrection20, ErrorCorrection28, ErrorCorrection30, ErrorCorrection38, ErrorCorrection40, ErrorCorrection48, ErrorCorrection50, ErrorCorrection58, ErrorCorrection60, ErrorCorrection68, ErrorCorrection70, ErrorCorrection78, ErrorCorrection80, ErrorCorrection88;   // 50
    unsigned int MyID;   // e0
    BSTArray<IMovementTweenerAgent*> pAgentsA;   // e8
};

// src: PC_PDB_2019 0x1424f6bf0
bool MovementTweenerArbiter::RemoveAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    if (aspAgent)
    {
        IMovementTweenerAgent* pAgent = (IMovementTweenerAgent*)aspAgent->QInterface(QInterfaceType());
        bool bResult = pAgent != 0;
        if (bResult)
            pAgentsA.RemoveFast(pAgentsA.GetIndex(pAgent));
        return bResult;
    }
    return false;
}
}   // namespace ns_MovementTweenerArbiter_RemoveAgent

// @f4 0x1424f6cd0
namespace ns_MovementTweenerArbiter_RemoveAllAgents {
class MovementTweenerArbiter;

// src: RTTI (slot 17 of MovementTweenerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0xF8 when the pointer at +0xE8 is set.
void MovementTweenerArbiter_RemoveAllAgents(MovementTweenerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0xE8)) {
        *reinterpret_cast<unsigned int*>(bytes + 0xF8) = 0;
    }
}
}   // namespace ns_MovementTweenerArbiter_RemoveAllAgents

// @f4 0x1424f6cf0
namespace ns_MovementTweenerArbiter_SaveGame {
class Stream
{
public:
    virtual void Unknown00();
    virtual void WriteFloat(float value);   // slot 1
};

void MovementCorrection_Write(void* self, Stream* stream);

class MovementTweenerArbiter
{
public:
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual void Unknown04();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void Unknown07();
    virtual void Unknown08();
    virtual void Unknown09();
    virtual void Unknown10();
    virtual void Unknown11();
    virtual void Unknown12();
    virtual void SaveGame(Stream* stream);   // slot 13

    uint8_t pad08[0x20];
    float v0, v1, v2, v3, v4, v5, v6, v7, v8, v9;
    uint8_t pad50[0x10];
};

void MovementTweenerArbiter::SaveGame(Stream* stream)
{
    MovementCorrection_Write(pad50, stream);
    stream->WriteFloat(v0);
    stream->WriteFloat(v1);
    stream->WriteFloat(v2);
    stream->WriteFloat(v3);
    stream->WriteFloat(v4);
    stream->WriteFloat(v5);
    stream->WriteFloat(v6);
    stream->WriteFloat(v7);
    stream->WriteFloat(v8);
    stream->WriteFloat(v9);
}
}   // namespace ns_MovementTweenerArbiter_SaveGame

// @f4 0x1424f6db0
namespace ns_MovementTweenerArbiter_LoadGame {
// A stream a pathing object is read from.  src: RTTI (BSPathingStreamRead), f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float& arValue);
};

// A reference count kept in the object.  src: PC_PDB_2019 BSIntrusiveRefCounted
class BSIntrusiveRefCounted {
public:
    uint32_t uiRefCount;
};

class IMovementState;

// A part of a movement controller that decides on the movement.  src: PC_PDB_2019 MovementArbiter
class MovementArbiter : public BSIntrusiveRefCounted {
public:
    virtual ~MovementArbiter();
    virtual void LoadGame(BSPathingStreamRead& arStream);

    const IMovementState* pMovementState;
};

// The interface that sets the tweener.  src: RTTI (IMovementSetTweener)
class IMovementSetTweener {
public:
    virtual ~IMovementSetTweener();
};

// The interface that queries the tweener.  src: RTTI (IMovementQueryTweener)
class IMovementQueryTweener {
public:
    virtual ~IMovementQueryTweener();
};

// How each type is read from a pathing stream.  src: f4decomp_symbols.json (BSPathingStream::Trait<float>::Read)
namespace BSPathingStream {
    template <class T>
    struct Trait;

    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue) { return arStream.ReadFloat(arValue); }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };
}

// A correction applied to a movement over time.  src: PC_PDB_2019 MovementCorrection
class MovementCorrection {
public:
    enum CORRECTION_TYPE {
    };

    void Read(BSPathingStreamRead& arStream);

    CORRECTION_TYPE eCorrectionType;
    NiPoint3 Parameters[10];
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

class IMovementTweenerAgent;
class IMovementControllerRegisterInterface;
class MovementTweenerAgentOutputData;

// The data tracker of the tweener agents.  src: PC_PDB_2019 IMovementAgentDataTracker
template <class Agent, class Data>
class IMovementAgentDataTracker;

// A BSTArray<IMovementTweenerAgent*, BSTArrayHeapAllocator>.  src: PC_PDB_2019 BSTArray layout
struct Unknown_AgentArray {
    IMovementTweenerAgent** data;
    uint32_t capacity;
    uint32_t size;
    uint64_t pad10;
};

// The arbiter that blends the movement of the tweener agents.  src: PC_PDB_2019 MovementTweenerArbiter
class MovementTweenerArbiter : public MovementArbiter, public IMovementSetTweener, public IMovementQueryTweener {
public:
    // src: PC_PDB_2019 MovementTweenerArbiter::StateData
    struct StateData {
        NiPoint3 AccumTranslation;
        NiPoint3 AccumRotation;
        NiPoint3 LastFrameSpeedVector;
        float fLastFrameRotationSpeed;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    MovementCorrection ErrorCorrection;
    uint32_t MyID;
    Unknown_AgentArray pAgentsA;
    IMovementControllerRegisterInterface* pRegisterInterface;
    IMovementAgentDataTracker<IMovementTweenerAgent, MovementTweenerAgentOutputData>* pDataTracker;
};

// Reads the error correction and the accumulated movement state.  src: PC_PDB_2019 0x1424f6db0
void MovementTweenerArbiter::LoadGame(BSPathingStreamRead& arStream)
{
    ErrorCorrection.Read(arStream);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumTranslation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.AccumRotation);
    BSPathingStream::Trait<NiPoint3>::Read(arStream, State.LastFrameSpeedVector);
    BSPathingStream::Trait<float>::Read(arStream, State.fLastFrameRotationSpeed);
}
}   // namespace ns_MovementTweenerArbiter_LoadGame
