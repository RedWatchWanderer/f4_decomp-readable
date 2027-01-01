#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "stddef.h"
#include "BSFixedString.h"
#include "shared/HandleManager.h"
#include "hkbContext.h"

class TESObjectREFR;
class Actor;
class NiAVObject;

class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float ax, float ay, float az) : x(ax), y(ay), z(az) {}
    NiPoint3 operator*(float scalar) const { return NiPoint3(x * scalar, scalar * y, scalar * z); }

    float x;
    float y;
    float z;
};

struct NiPoint3A
{
    float x;
    float y;
    float z;
    float w;
};

class NiTransform
{
public:
    float m_Rotate[3][4];
    NiPoint3 m_Translate;
    float m_fScale;
};

// Reference count block embedded in every reference; the low ten bits count.
struct BSHandleRefObject
{
    void** vtable;
    int m_uiRefCount;

    void DecRef()
    {
        uint32_t newRefCount = _InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount));
        if ((newRefCount & 0x3ff) == 0)
            reinterpret_cast<void (*)(BSHandleRefObject*)>(vtable[1])(this);
    }
};

template <int Bits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned int handle;
};

template <class T>
class NiPointer
{
public:
    NiPointer() : m_pObject(0) {}

    T* m_pObject;
};

template <class T, class Handle>
class BSPointerHandle : public Handle
{
public:
    NiPointer<T> get() const;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& handle, NiPointer<T>& smartPointer);
};

// Resolves the handle to a counted pointer; null when the reference is gone.
template <class T, class Handle>
inline NiPointer<T> BSPointerHandle<T, Handle>::get() const
{
    NiPointer<T> smartPointer;
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(*this, smartPointer);
    return smartPointer;
}

class ExtraDataList
{
public:
    void GetDirectAtTarget(ObjectRefHandle& target) const;
};

struct ActorMovementData
{
    ActorMovementData();

    char unk00[0x18];
    float HandlerData_RotationSpeed_z;
    char unk1C[0x2c];
};

class AIProcess
{
public:
    ObjectRefHandle GetCurrentHeadTrackTarget() const;
    bool GetMovementOutputData(ActorMovementData& data) const;
};

class TESObjectREFR
{
public:
    void** vtable;
    char unk08[0x12];
    uint8_t cFormType;
    char unk1B[5];
    BSHandleRefObject handleRef;
    char unk30[0xa0];
    NiPoint3A data_Location;
    char unkE0[0x20];
    ExtraDataList* spExtraList;
};

class Actor : public TESObjectREFR
{
public:
    float GetLooking() const;
    bool IsGraphDriven() const;
    bool GetLookAtTarget(NiPoint3& target) const;
    void GetActorTransform(NiTransform& transform) const;

    char unk108[0x1f8];
    AIProcess* currentProcess;
};

class VATS
{
public:
    float GetPlayerUpdateMult() const;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* root, const BSFixedString& name, bool recurse, bool testScenegraph);
};

class NiAVObject
{
public:
    char unk00[0xa0];
    NiPoint3 m_kWorld_m_Translate;
};

namespace MovementUtils
{
    void ComputeDirectionFromEulerAngles(const NiPoint3& angles, NiPoint3& direction);
}

hkQsTransformf& NI2HKNS(hkQsTransformf& out, const NiTransform& in);

class BShkbAnimationGraph
{
public:
    char unk000[0x380];
    TESObjectREFR* holder;
};

class hkbBehaviorGraph
{
public:
    char unk00[0x30];
    BShkbAnimationGraph* userData;
};

class hkbCharacter
{
public:
    char unk00[0x80];
    hkbBehaviorGraph* behaviorGraph;
};

class hkbNode;
class hkbEventQueue;
class hkbSharedEventQueue;
class hkbGeneratorOutputListener;
class hkbSyncVariableSetup;
class hkbNodeInternalStateInfo;
class hkbPhysicsInterface;
class hkbAttachmentManager;

static_assert(sizeof(hkbContext) == 96, "hkbContext is 96 bytes");
static_assert(offsetof(Actor, currentProcess) == 0x300, "Actor::currentProcess");
static_assert(offsetof(TESObjectREFR, spExtraList) == 0x100, "TESObjectREFR::extraList");

class BSDirectAtModifier
{
public:
    // Enumerator names describe how this function treats each value.
    enum CONTEXT
    {
        None,
        BlockAnticipate,
        BowAttack,
        GunAttack,
        MagicAttack
    };
};

class BSIDirectAtModifierSingleton
{
public:
    virtual ~BSIDirectAtModifierSingleton();
};

class BSDirectAtModifierInterface : public BSIDirectAtModifierSingleton
{
private:
    virtual void GetTargetInfoImpl(const hkbContext& arContext, BSDirectAtModifier::CONTEXT aContext, hkBool& arHasTarget, hkVector4f& arLocation, hkQsTransformf& arWorldTransform);
};

extern Actor* TESObjectREFR_pPlayerRefr;
extern Actor* pPlayer;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern float appTimer_fDelta;
extern float NiPoint3_ZERO;
extern float NiPoint3_ZERO_y;
extern float NiPoint3_ZERO_z;
extern unsigned int BSUntypedPointerHandle_21_5_hNull;
extern BSFixedString FixedStrings_strWeapon;
extern __m128 DirectX_g_XMMask3;

// Frame time step accessor.
inline float GetFrameDelta() { return appTimer_fDelta; }

struct PlayerCharacter {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual void Unk44();
    virtual void Unk45();
    virtual void Unk46();
    virtual void Unk47();
    virtual void Unk48();
    virtual void Unk49();
    virtual void Unk4A();
    virtual void Unk4B();
    virtual void Unk4C();
    virtual void Unk4D();
    virtual void Unk4E();
    virtual void Unk4F();
    virtual void Unk50();
    virtual void Unk51();
    virtual void Unk52();
    virtual void Unk53();
    virtual void Unk54();
    virtual void Unk55();
    virtual void Unk56();
    virtual void Unk57();
    virtual void Unk58();
    virtual void Unk59();
    virtual void Unk5A();
    virtual void Unk5B();
    virtual void Unk5C();
    virtual void Unk5D();
    virtual void Unk5E();
    virtual void Unk5F();
    virtual void Unk60();
    virtual void Unk61();
    virtual void Unk62();
    virtual void Unk63();
    virtual void Unk64();
    virtual void Unk65();
    virtual void Unk66();
    virtual void Unk67();
    virtual void Unk68();
    virtual void Unk69();
    virtual void Unk6A();
    virtual void Unk6B();
    virtual void Unk6C();
    virtual void Unk6D();
    virtual void Unk6E();
    virtual void Unk6F();
    virtual void Unk70();
    virtual void Unk71();
    virtual void Unk72();
    virtual void Unk73();
    virtual void Unk74();
    virtual void Unk75();
    virtual void Unk76();
    virtual void Unk77();
    virtual void Unk78();
    virtual void Unk79();
    virtual void Unk7A();
    virtual void Unk7B();
    virtual void Unk7C();
    virtual void Unk7D();
    virtual void Unk7E();
    virtual void Unk7F();
    virtual void Unk80();
    virtual void Unk81();
    virtual void Unk82();
    virtual void Unk83();
    virtual void Unk84();
    virtual void Unk85();
    virtual void Unk86();
    virtual void Unk87();
    virtual void Unk88();
    virtual void Unk89();
    virtual void Unk8A();
    virtual void Unk8B();
    virtual void Unk8C();
    virtual void Unk8D();
    virtual void Unk8E();
    virtual void Unk8F();
    virtual void Unk90();
    virtual void Unk91();
    virtual void Unk92();
    virtual void Unk93();
    virtual void Unk94();
    virtual void Unk95();
    virtual void Unk96();
    virtual void Unk97();
    virtual void Unk98();
    virtual void Unk99();
    virtual void Unk9A();
    virtual void Unk9B();
    virtual void Unk9C();
    virtual void Unk9D();
    virtual void Unk9E();
    virtual void Unk9F();
    virtual void UnkA0();
    virtual void UnkA1();
    virtual void UnkA2();
    virtual void UnkA3();
    virtual void UnkA4();
    virtual void UnkA5();
    virtual void UnkA6();
    virtual void UnkA7();
    virtual void UnkA8();
    virtual void UnkA9();
    virtual void UnkAA();
    virtual void UnkAB();
    virtual void UnkAC();
    virtual void UnkAD();
    virtual void UnkAE();
    virtual void UnkAF();
    virtual void UnkB0();
    virtual void UnkB1();
    virtual void UnkB2();
    virtual void UnkB3();
    virtual void UnkB4();
    virtual void UnkB5();
    virtual void UnkB6();
    virtual void UnkB7();
    virtual void UnkB8();
    virtual void UnkB9();
    virtual void UnkBA();
    virtual void UnkBB();
    virtual void UnkBC();
    virtual void UnkBD();
    virtual void UnkBE();
    virtual void UnkBF();
    virtual void UnkC0();
    virtual void UnkC1();
    virtual void UnkC2();
    virtual void UnkC3();
    virtual void UnkC4();
    virtual void UnkC5();
    virtual void UnkC6();
    virtual float GetHeading();
};

// src: PC_PDB_2019 0x140f9ac50
// Finds what the character should direct at: the head track target, the look-at point (for the
// player, a point along the view direction), or else the reference's own direct-at target.
void BSDirectAtModifierInterface::GetTargetInfoImpl(const hkbContext& arContext, BSDirectAtModifier::CONTEXT aContext, hkBool& arHasTarget, hkVector4f& arLocation, hkQsTransformf& arWorldTransform)
{
    arHasTarget = false;
    hkbBehaviorGraph* prootBehavior;
    prootBehavior = arContext.m_rootBehavior;
    if (!prootBehavior) {
        prootBehavior = arContext.m_character->behaviorGraph;
        if (!prootBehavior)
            return;
    }
    BShkbAnimationGraph* panimGraph = prootBehavior->userData;
    if (!panimGraph)
        return;
    TESObjectREFR* pref = panimGraph->holder;
    if (!pref)
        return;
    Actor* pactor = pref->cFormType == 0x41 ? static_cast<Actor*>(pref) : 0;
    if (pactor) {
        if (aContext != BSDirectAtModifier::BlockAnticipate) {
            if (aContext >= BSDirectAtModifier::BowAttack && aContext <= BSDirectAtModifier::MagicAttack) {
                NiPoint3 target(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                if (pactor == TESObjectREFR_pPlayerRefr) {
                    Actor* player = pPlayer;
                    NiPoint3 dir(NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z);
                    float heading = reinterpret_cast<PlayerCharacter*>(player)->GetHeading();
                    NiPoint3 angles;
                    angles.x = player->GetLooking();
                    angles.y = 0;
                    angles.z = heading;
                    if (pPlayer->IsGraphDriven()) {
                        ActorMovementData moveData;
                        if (pPlayer->currentProcess != 0) {
                            pPlayer->currentProcess->GetMovementOutputData(moveData);
                            angles.z += BSTSingletonSDMBase_pinstanceS_VATS->GetPlayerUpdateMult() * (GetFrameDelta() * moveData.HandlerData_RotationSpeed_z);
                        }
                    }
                    MovementUtils::ComputeDirectionFromEulerAngles(angles, dir);
                    NiPoint3 offset;
                    offset = dir * 4000.0f;
                    __declspec(align(16)) NiPoint3A offsetA;
                    offsetA.x = offset.x;
                    offsetA.y = offset.y;
                    offsetA.z = offset.z;
                    __m128 sum = _mm_add_ps(_mm_load_ps(&pPlayer->data_Location.x), _mm_load_ps(&offsetA.x));

                    __declspec(align(16)) NiPoint3A total;
                    _mm_store_ps(&total.x, sum);
                    arHasTarget = true;
                    target.x = total.x;
                    target.y = total.y;
                    target.z = total.z;
                } else {
                    arHasTarget = pactor->GetLookAtTarget(target);
                }
                if (arHasTarget) {
                    arLocation(0) = target.x;
                    arLocation(1) = target.y;
                    arLocation(3) = 0;
                    arLocation(2) = target.z;
                }
            }
        } else {
            arHasTarget = false;
            if (pactor->currentProcess) {
                NiPointer<TESObjectREFR> sptarget = pactor->currentProcess->GetCurrentHeadTrackTarget().get();
                TESObjectREFR* held = sptarget.m_pObject;
                if (held != 0) {
                    Actor* pactorTarget;
                    pactorTarget = held->cFormType == 0x41 ? static_cast<Actor*>(held) : 0;
                    if (pactorTarget && pactorTarget != pactor) {
                        NiAVObject* root = ((NiAVObject* (*)(Actor*, int))pactorTarget->vtable[0x458 / 8])(pactorTarget, 0);
                        bool recurse = true;
                        NiAVObject* pweaponBone = BSUtilities::GetObjectByName(root, FixedStrings_strWeapon, recurse, recurse);
                        if (pweaponBone) {
                            arHasTarget = true;
                            arLocation(0) = pweaponBone->m_kWorld_m_Translate.x;
                            arLocation(1) = pweaponBone->m_kWorld_m_Translate.y;
                            arLocation(2) = pweaponBone->m_kWorld_m_Translate.z;
                            arLocation(3) = 0;
                        }
                    }
                }
                if (held)
                    held->handleRef.DecRef();
            }
        }
    }
    if (!arHasTarget) {
        ObjectRefHandle htarget;
        htarget.handle = BSUntypedPointerHandle_21_5_hNull;
        pref->spExtraList->GetDirectAtTarget(htarget);
        NiPointer<TESObjectREFR> sptarget;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, sptarget);
        if (sptarget.m_pObject) {
            arLocation.m_quad = _mm_and_ps(_mm_load_ps(&sptarget.m_pObject->data_Location.x), DirectX_g_XMMask3);
            arHasTarget = true;
            sptarget.m_pObject->handleRef.DecRef();
        }
    }
    __declspec(align(16)) NiTransform characterNiTransform;
    characterNiTransform.m_fScale = 1.0f;
    if (pactor)
        pactor->GetActorTransform(characterNiTransform);
    else
        ((void (*)(TESObjectREFR*, NiTransform*))pref->vtable[0x490 / 8])(pref, &characterNiTransform);
    NI2HKNS(arWorldTransform, characterNiTransform);
}
