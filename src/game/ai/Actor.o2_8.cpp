// Functions of game/ai/Actor in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "AIProcess.h"
#include "Actor.h"
#include "hkPlanarPrelude.h"
#include <DirectXMath.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140dc55c0
namespace ns_Actor_CancelTeleportPathFadeOut {
class Actor;

class AIProcess
{
public:
    enum FADE_STATE
    {
        FADE_STATE_NORMAL = 2
    };

    FADE_STATE GetFadeState() const;
    void ForceFadeToNormal(Actor* apActor);

    uint8_t unk000[0xDF];
    uint8_t cProcessLevel;
};

extern bool HasOptionalByteAt10Offset57F(const uint8_t* const* apValue);

class Actor
{
protected:
    void CancelTeleportPathFadeOut();

public:
    int GetProcessLevel() const
    {
        return pCurrentProcess ? pCurrentProcess->cProcessLevel : -1;
    }

    uint64_t unk000[0x60];
    AIProcess* pCurrentProcess;
};

// src: PC_PDB_2019 0x140dc55c0
void Actor::CancelTeleportPathFadeOut()
{
    if (GetProcessLevel() == 0 &&
        pCurrentProcess->GetFadeState() == AIProcess::FADE_STATE_NORMAL &&
        HasOptionalByteAt10Offset57F((const uint8_t* const*)pCurrentProcess))
    {
        pCurrentProcess->ForceFadeToNormal(this);
    }
}
}   // namespace ns_Actor_CancelTeleportPathFadeOut

// @f4 0x140dc5780
namespace ns_Actor_GetPhysicsTransform {
// src: PDB 1.10.155
class NiPoint4
{
public:
    void SetXMVector(DirectX::FXMVECTOR vector) { _mm_store_ps(m_pt, vector); }

    float m_pt[4];
};

// src: PC_PDB_2019 layout and PDB 1.10.155 matrix entries
class NiMatrix3
{
public:
    NiPoint4 m_pEntry[3];
};

// src: PC_PDB_2019 layout and PDB 1.10.155 translation accessors
class NiTransform
{
public:
    __m128 QTranslateScale() const { return _mm_load_ps(&m_Translate.x); }
    void SetTranslateScale(DirectX::FXMVECTOR vector) { _mm_store_ps(&m_Translate.x, vector); }

    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};

// src: PDB 1.10.155 position and transform accessors
class bhkCharacterController
{
public:
    virtual ~bhkCharacterController();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void GetPositionImpl(hkVector4f& arPos, bool abApplyCenterOffset) const;
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void GetTransformImpl(hkTransformf& arTransform) const;
};

bhkCharacterController* AIProcess_GetCharController(AIProcess* process);
float TESObjectREFR_GetScale(const TESObjectREFR* reference);
void TESObjectREFR_GetPhysicsTransform(const TESObjectREFR* reference, NiTransform& arOutTransform);

// src: PC_PDB_2019 g_XMMask3 and PDB 1.10.155 vHk2BSScaleSC
extern const __m128 DirectX_g_XMMask3;
extern __m128 vHk2BSScaleSC_Actor;

// src: PC_PDB_2019 0x140dc5780
void Actor_GetPhysicsTransform(const Actor* actor, NiTransform& arOutTransform)
{
    AIProcess* process = actor->pCurrentProcess;
    bhkCharacterController* controller;
    if (process && (controller = AIProcess_GetCharController(process)))
    {
        hkTransformf hkworldFromModel;
        controller->GetTransformImpl(hkworldFromModel);
        hkVector4f pos;
        controller->GetPositionImpl(pos, true);
        hkworldFromModel.setTranslation(pos);

        using namespace DirectX;
        const hkRotationf& rotation = hkworldFromModel.getRotation();
        // Q14: The first column uses the mask as the first operand.
        arOutTransform.m_Rotate.m_pEntry[0].SetXMVector(_mm_and_ps(DirectX_g_XMMask3, rotation.getColumn<0>().getQuad()));
        arOutTransform.m_Rotate.m_pEntry[1].SetXMVector(XMVectorAndInt(rotation.getColumn<1>().getQuad(), g_XMMask3));
        arOutTransform.m_Rotate.m_pEntry[2].SetXMVector(XMVectorAndInt(rotation.getColumn<2>().getQuad(), g_XMMask3));
        arOutTransform.SetTranslateScale(XMVectorOrInt(
            XMVectorAndInt(arOutTransform.QTranslateScale(), g_XMMaskW),
            XMVectorMultiply(vHk2BSScaleSC_Actor, hkworldFromModel.getTranslation().getQuad())));
        arOutTransform.m_fScale = TESObjectREFR_GetScale(actor);
        return;
    }

    TESObjectREFR_GetPhysicsTransform(actor, arOutTransform);
}
}   // namespace ns_Actor_GetPhysicsTransform

// @f4 0x140dc58c0
namespace ns_lambda_7c3109c8_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_7c3109c8_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_7c3109c8_operator_call

// @f4 0x140dc5930
namespace ns_lambda_0e04ea83_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t lambda_0e04ea83_operator_call(NodeRef* a_this, Node* a_node)
{
    if ((a_node->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[a_node->type][a_this->node->type](a_node, a_this->node) != (bool)(a_node->flags & 1))
    {
        return 1;
    }
    return 0;
}
}   // namespace ns_lambda_0e04ea83_operator_call

// @f4 0x140dc59a0
namespace ns_lambda_20f57132_operator_call {
struct FilterValue
{
    uint16_t id;
    uint8_t type;
    uint8_t flags;
};
struct FilterContext
{
    const FilterValue* value;
};
typedef uint8_t (*FilterPredicate)(const FilterValue* rule, const FilterValue* value);
extern FilterPredicate** CombatMathUtilities_pCheckIntersectionFunctionArray;

uint32_t lambda_20f57132_operator_call(const FilterContext* context, const FilterValue* rule)
{
    if (rule->flags & 0x80)
    {
        const FilterValue* value = context->value;
        uint8_t matches = CombatMathUtilities_pCheckIntersectionFunctionArray[rule->type][value->type](rule, value);
        uint8_t expected = rule->flags & 1;
        if (matches != expected)
            return 0;
    }
    return 1;
}
}   // namespace ns_lambda_20f57132_operator_call

// @f4 0x140dc5a10
namespace ns_lambda_5a7c05b1_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5a7c05b1_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_5a7c05b1_operator_call

// @f4 0x140dc5a40
namespace ns_lambda_41e2e89f_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_41e2e89f_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return 1;
}
}   // namespace ns_lambda_41e2e89f_operator_call

// @f4 0x140dc5a90
namespace ns_lambda_0e9ff3fb_operator_call {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_0e9ff3fb_operator_call: notify the optional object, then report success.
int lambda_0e9ff3fb_operator_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace ns_lambda_0e9ff3fb_operator_call

// @f4 0x140dc5ac0
namespace ns_lambda_0e9ff3fb_helper_func_cdecl {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_0e9ff3fb_helper_func_cdecl(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace ns_lambda_0e9ff3fb_helper_func_cdecl

// @f4 0x140dc5c10
namespace ns_CachedUtils_GetCachedDPS {
// src: PC_PDB_2019 0x140dc5c10 (declaration types; members are read and written at byte offsets)

float Actor_CalculateCachedDPS(uint8_t*);

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float CachedUtils_GetCachedDPS(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x3)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x10);
        } else {
            return Actor_CalculateCachedDPS(a0);
        }
    } else {
        return Actor_CalculateCachedDPS(a0);
    }
}
}   // namespace ns_CachedUtils_GetCachedDPS

// @f4 0x140dc5c50
namespace ns_CachedUtils_GetCachedEyeLevel {
// src: PC_PDB_2019 0x140dc5c50 (declaration types; members are read and written at byte offsets)

float Actor_CalculateCachedEyeLevel(uint8_t*);

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

float CachedUtils_GetCachedEyeLevel(uint8_t* a0)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if (((uint8_t)((uint8_t)(~(uint8_t)(*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) >> (uint8_t)0x9)) & (uint8_t)0x1) == (uint8_t)0x0)) {
            return *(float*)((uint8_t*)(uint8_t*)v0 + 0x14);
        } else {
            return Actor_CalculateCachedEyeLevel(a0);
        }
    } else {
        return Actor_CalculateCachedEyeLevel(a0);
    }
}
}   // namespace ns_CachedUtils_GetCachedEyeLevel

// @f4 0x140dc5c90
namespace ns_CachedUtils_GetCachedOwnerIsNPC {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsNPC();
};

// src: PC_PDB_2019 0x140dc5c90
bool Actor::IsNPC()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(25)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateOwnerIsNPC = 0x8f8 / sizeof(ConditionQuery);
        result = vtable[calculateOwnerIsNPC](this);
    } else {
        result = cache->Value(1);
    }
    return result;
}
}   // namespace ns_CachedUtils_GetCachedOwnerIsNPC

// @f4 0x140dc5cd0
namespace ns_CachedUtils_GetCachedOwnerIsUndead {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class CachedValues
{
public:
    bool Value(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x28) >> bit) & 1) != 0; }
    bool IsDirty(unsigned bit) const { return ((FieldAt<uint32_t>(this, 0x2c) >> bit) & 1) == 0; }
};

class AIProcess
{
public:
    const CachedValues* Cache() const { return FieldAt<CachedValues*>(this, 0x58); }
};

class Actor
{
public:
    bool IsUndead();
};

// src: PC_PDB_2019 0x140dc5cd0
bool Actor::IsUndead()
{
    const AIProcess* process = FieldAt<AIProcess*>(this, 0x300);
    const CachedValues* cache = process ? process->Cache() : 0;
    bool result = false;
    if (!cache || cache->IsDirty(26)) {
        typedef bool (*ConditionQuery)(const Actor*);
        const ConditionQuery* vtable = FieldAt<const ConditionQuery*>(this, 0);
        const unsigned calculateCachedOwnerIsUndead = 0x8f0 / sizeof(ConditionQuery);
        result = vtable[calculateCachedOwnerIsUndead](this);
    } else {
        result = cache->Value(2);
    }
    return result;
}
}   // namespace ns_CachedUtils_GetCachedOwnerIsUndead

// @f4 0x140dc5d10
namespace ns_CachedUtils_SetCachedRadius {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	float f0;
	char pad04[0x28];
	unsigned int u2c;
};

void CachedUtils_SetCachedRadius(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 1;
	v1->f0 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedRadius

// @f4 0x140dc5d40
namespace ns_CachedUtils_SetCachedWidth {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x4];
	float f4;
	char pad08[0x24];
	unsigned int u2c;
};

void CachedUtils_SetCachedWidth(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 2;
	v1->f4 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedWidth

// @f4 0x140dc5d70
namespace ns_CachedUtils_SetCachedLength {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x8];
	float f8;
	char pad0c[0x20];
	unsigned int u2c;
};

void CachedUtils_SetCachedLength(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 4;
	v1->f8 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedLength

// @f4 0x140dc5da0
namespace ns_CachedUtils_SetCachedForwardLength {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0xc];
	float fc;
	char pad10[0x1c];
	unsigned int u2c;
};

void CachedUtils_SetCachedForwardLength(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 0x8000;
	v1->fc = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedForwardLength

// @f4 0x140dc5dd0
namespace ns_CachedUtils_SetCachedEyeLevel {
template <class T> struct NiPointer
{
	operator T*() const { return m_pObject; }
	T* m_pObject;
};

struct Object;
struct Type1_300;
struct Type2_58;

struct Object
{
	char pad00[0x300];
	Type1_300* p300;
};

struct Type1_300
{
	char pad00[0x58];
	NiPointer<Type2_58> p58;
};

struct Type2_58
{
	char pad00[0x14];
	float f14;
	char pad18[0x14];
	unsigned int u2c;
};

void CachedUtils_SetCachedEyeLevel(Object* apThis, float afArg1)
{
	Type1_300* v0 = (Type1_300*)apThis->p300;
	Type2_58* v1 = v0 ? (Type2_58*)v0->p58 : 0;
	if (v1)
	{
	v1->u2c = v1->u2c | 0x200;
	v1->f14 = afArg1;
	}
}
}   // namespace ns_CachedUtils_SetCachedEyeLevel

// @f4 0x140dc5e00
namespace ns_CachedUtils_SetCachedOwnerIsNPC {
struct CachedValues
{
    uint8_t pad0[0x28];
    uint32_t flags1; // +0x28
    uint32_t flags2; // +0x2c
};

struct AIProcess
{
    uint8_t pad0[0x58];
    CachedValues* pCachedValues; // +0x58

    CachedValues* QCachedValues() const; // src: PDB 1.10.155
};

inline CachedValues* AIProcess::QCachedValues() const
{
    return pCachedValues;
}

struct Actor
{
    uint8_t pad0[0x300];
    AIProcess* pCurrentProcess; // +0x300
};

void CachedUtils_SetCachedOwnerIsNPC(const Actor* apThis, bool abVal)
{
    CachedValues* values = apThis->pCurrentProcess ? apThis->pCurrentProcess->QCachedValues() : NULL;
    if (values != 0)
    {
        if (abVal)
        {
            values->flags1 |= 2;
            values->flags2 |= 0x2000000;
        }
        else
        {
            values->flags1 &= 0xfffffffd;
            values->flags2 |= 0x2000000;
        }
    }
}
}   // namespace ns_CachedUtils_SetCachedOwnerIsNPC

// @f4 0x140dc5e40
namespace ns_CachedUtils_SetCachedOwnerIsUndead {
// src: PC_PDB_2019 0x140dc5e40 (declaration types; members are read and written at byte offsets)

struct Acc58_uint64_t {
    uint8_t pad[0x58];
    uint64_t f;
    uint64_t Get() const { return f; }
};

void CachedUtils_SetCachedOwnerIsUndead(uint8_t* a0, uint8_t a1)
{
    uint64_t v0;
        v0 = (*(uint64_t*)(a0 + 0x300) != (uint64_t)0) ? ((const Acc58_uint64_t*)(*(uint64_t*)(a0 + 0x300)))->Get() : (uint64_t)0;
    if ((v0 != (uint64_t)0)) {
        if ((a1 != (uint8_t)0x0)) {
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) | 4);
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) | 0x4000000);
            return;
        } else {
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x28) & 0xfffffffbu);
            *(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) = (*(uint32_t*)((uint8_t*)(uint8_t*)v0 + 0x2c) | 0x4000000);
            return;
        }
    } else {
        return;
    }
}
}   // namespace ns_CachedUtils_SetCachedOwnerIsUndead

// @f4 0x140dc5e80
namespace ns_GetCCWantState {
namespace hknpCharacterState
{
enum hknpCharacterStateType : __int32
{
    HK_CHARACTER_ON_GROUND = 0x0,
    HK_CHARACTER_JUMPING = 0x1,
    HK_CHARACTER_IN_AIR = 0x2,
    HK_CHARACTER_CLIMBING = 0x3,
    HK_CHARACTER_FLYING = 0x4,
    HK_CHARACTER_USER_STATE_0 = 0x5,
    HK_CHARACTER_USER_STATE_1 = 0x6
};
}

struct ActorState
{
    void* pVFTable;              // 0x000
    unsigned int nMoveMode : 14; // 0x008
    unsigned int nFlyState : 3;
};

// src: PDB 1.10.155
struct RACE_DATA
{
    unsigned char pad000[0x1D8];
    unsigned int uiFlags2; // 0x1D8
};

struct TESRace
{
    RACE_DATA Data;
};

// src: PDB 1.10.155
struct Actor
{
    unsigned char pad000[0x128]; // TESObjectREFR, MagicTarget
    ActorState ActorState;       // 0x128
    unsigned char pad138[0x418 - 0x138];
    TESRace* pRace; // 0x418
};

bool ActorState_DoGetMoveModeBits(const ActorState* pState, unsigned short usMoveModeMask);
bool PowerArmor_QActorInPowerArmor(const Actor& arActorC);

namespace
{
// src: PC_PDB_2019 0x140dc5e80
hknpCharacterState::hknpCharacterStateType GetCCWantState(const Actor& arActorC)
{
    const ActorState* pState = &arActorC.ActorState;
    unsigned int uiWantState = 0;

    if (ActorState_DoGetMoveModeBits(pState, 0x400) && !PowerArmor_QActorInPowerArmor(arActorC))
        return hknpCharacterState::HK_CHARACTER_USER_STATE_0;

    TESRace* pRace = arActorC.pRace;
    if (pRace != nullptr && ((unsigned char)(pRace->Data.uiFlags2 >> 2) & 1) != 0)
        return hknpCharacterState::HK_CHARACTER_USER_STATE_1;

    if (pState->nFlyState != 0 && pState->nFlyState != 5)
        uiWantState = hknpCharacterState::HK_CHARACTER_FLYING;

    return static_cast<hknpCharacterState::hknpCharacterStateType>(uiWantState);
}
}
}   // namespace ns_GetCCWantState

// @f4 0x140dc5f30
namespace ns_ActorItemEquipped_QEventSource {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern void BSTArrayBase_ctor(BSTArrayBase* base);
extern "C" int atexit_atonexit(void (*function)());

// BSSpinLock as the event source declares it: both words are shared between threads.  src: modding community
struct EventSourceSpinLock {
    EventSourceSpinLock() : owningThread(0), lockCount(0) {}
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;
};

// BSTArray<BSTEventSink<Event>*>: heap allocator, then the element count.  src: modding community
struct EventSinkArray {
    EventSinkArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// BSTEventSource<Event> (0x58 bytes); one copy of the template per event type.  src: modding community (layout)
class BSTEventSource_140dc5f30 {
public:
    BSTEventSource_140dc5f30() : notifying(false) {}
    EventSourceSpinLock lock;
    EventSinkArray sinks;
    EventSinkArray pendingRegisters;
    EventSinkArray pendingUnregisters;
    bool notifying;
};

extern uint32_t S26_Actor;
extern BSTEventSource_140dc5f30 evtSource_Actor;
void atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource();

// src: reasoned name (function-local static BSTEventSource<Event> singleton: guarded construction, atexit destructor)
BSTEventSource_140dc5f30* GetEventSource()
{
    if (!(S26_Actor & 1)) {
        S26_Actor |= 1;
        evtSource_Actor.BSTEventSource_140dc5f30::BSTEventSource_140dc5f30();
        atexit_atonexit(atexit_ActorItemEquipped_anonymous_namespace_QEventSource_evtSource);
    }
    return &evtSource_Actor;
}
}   // namespace ns_ActorItemEquipped_QEventSource

// @f4 0x140dc5fd0
namespace ns_ActorItemEquipped_NotifyOfEquip {
char* ActorItemEquipped_QEventSource();
void BSTEventSource_ActorItemEquipped_Event_Notify(char*, void*);
extern char* TESObjectREFR_pPlayerRefr;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ActorItemEquipped_NotifyOfEquip(char* arg0, char* arg1)
{
    struct Local20 {
        char* f0;
        char* f8;
    };
    Local20 out1;
    if (arg1 != 0) {
        char* value1 = TESObjectREFR_pPlayerRefr;
        if (arg1 == value1) {
            out1.f0 = arg0;
            out1.f8 = arg1;
            char* result2 = ActorItemEquipped_QEventSource();
            BSTEventSource_ActorItemEquipped_Event_Notify(result2, &out1);
        }
    }
}
}   // namespace ns_ActorItemEquipped_NotifyOfEquip
