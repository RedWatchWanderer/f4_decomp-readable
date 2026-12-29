// Functions of game/ai/combat/ChainExplosion in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "NiPoint3.h"
#include <cstring>
#include <math.h>
#include "Actor.h"
#include "shared/HandleManager.h"

// @f4 0x140d204c0
namespace ns_ChainExplosion_Update {
extern int BSUntypedPointerHandle_21_5_hNull;

extern "C" bool ChainExplosion_FindNextTarget(void*);
extern "C" bool ChainExplosion_ProcessTarget(void*, float);
extern "C" void ChainExplosion_LaunchProjectile(void*);
extern "C" void Explosion_Kill(void*);

struct ChainExplosion
{
    uint8_t pad0[0x528];
    float f528;
    uint8_t pad52c[0x104];
    int hCurrentTarget;
    uint8_t pad634[0x2c];
    float fEffectiveness;
};

void ChainExplosion_Update(ChainExplosion* thisPtr, float afDelta)
{
    if (0.0f >= thisPtr->fEffectiveness)
        goto L_kill;

    int target = BSUntypedPointerHandle_21_5_hNull;

    if (thisPtr->f528 == 0.0f)
    {
        if (thisPtr->hCurrentTarget != target)
            goto L_process;
        if (!ChainExplosion_FindNextTarget(thisPtr))
            goto L_kill;
        ChainExplosion_LaunchProjectile(thisPtr);
        return;
    }

    if (thisPtr->hCurrentTarget != target)
        goto L_process;
    ChainExplosion_FindNextTarget(thisPtr);

L_process:
    bool failed = !ChainExplosion_ProcessTarget(thisPtr, afDelta);
    if ((&failed)[0])
    {
L_kill:
        Explosion_Kill(thisPtr);
    }
}
}   // namespace ns_ChainExplosion_Update

// @f4 0x140d20ac0
namespace ns_ChainExplosion_ProcessTarget {

struct NiPointerActor
{
    Actor* object;
};

struct BSHandleRefObject
{
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    uint32_t refCount;
};

extern "C" bool BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(const uint32_t* handle, NiPointerActor* out);
extern "C" bool ChainExplosion_FindNextTarget(void* obj);
extern "C" void ChainExplosion_LaunchProjectile(void* obj);

class ChainExplosion
{
public:
    bool ProcessTarget(float afDelta);

    uint8_t pad00[0x630];
    uint32_t hCurrentTarget;
    uint8_t pad634[0x28];
    float fTimer;
    float fEffectiveness;
    float fProjectilePower;
    bool bWaiting;
};

// src: PC_PDB_2019 0x140d20ac0
bool ChainExplosion::ProcessTarget(float afDelta)
{
    uint32_t handle = hCurrentTarget;
    NiPointerActor sptarget;
    bool result = false;
    sptarget.object = 0;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange_2(&handle, &sptarget);

    struct { Actor* actor; } target = { sptarget.object };

    if (target.actor != 0)
    {
        if (!bWaiting)
        {
            bWaiting = false;
            if (ChainExplosion_FindNextTarget(this))
            {
                ChainExplosion_LaunchProjectile(this);
                result = true;
            }
            goto cleanup;
        }

        fTimer = fTimer - afDelta;
        if (fTimer <= 0.0f)
            bWaiting = false;
        else
            result = true;

    cleanup:
        BSHandleRefObject* ref = reinterpret_cast<BSHandleRefObject*>(reinterpret_cast<uint8_t*>(target.actor) + 0x20);
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&ref->refCount)) & 0x3ff) == 0)
            ref->DeleteThis();
    }

    return result;
}
}   // namespace ns_ChainExplosion_ProcessTarget

// @f4 0x140d21e00
namespace ns_ActorTargetCheck_IsValid_ChainExplosion {
// src: PC_PDB_2019 0x140d21e00

// NiPoint3::Unitize's minimum length and 1.0f
extern "C" float real_358637bd;
extern "C" float real_3f800000;
// the fraction of an actor's height aimed at, and how far the line-of-sight origin moves toward the target
extern "C" float real_3f000000;
extern "C" float real_42000000;

__forceinline float Unitize(NiPoint3& arPoint) {
    float fLength = sqrtf(arPoint.x * arPoint.x + arPoint.y * arPoint.y + arPoint.z * arPoint.z);
    if (fLength > real_358637bd) {
        float fRecip = real_3f800000 / fLength;
        arPoint.x *= fRecip;
        arPoint.y *= fRecip;
        arPoint.z *= fRecip;
    } else {
        arPoint.x = 0.0f;
        arPoint.y = 0.0f;
        arPoint.z = 0.0f;
    }
    return fLength;
}

template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    unsigned int uiHandle;
};

// the null handle
extern "C" BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
};


template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static BSPointerHandle<T> CreateHandle(T* apObject);
};

class Actor {
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual void Unk_33();
    virtual void Unk_34();
    virtual void Unk_35();
    virtual void Unk_36();
    virtual void Unk_37();
    virtual void Unk_38();
    virtual void Unk_39();
    virtual void Unk_3A();
    virtual void Unk_3B();
    virtual void Unk_3C();
    virtual void Unk_3D();
    virtual void Unk_3E();
    virtual void Unk_3F();
    virtual void Unk_40();
    virtual void Unk_41();
    virtual void Unk_42();
    virtual void Unk_43();
    virtual void Unk_44();
    virtual void Unk_45();
    virtual void Unk_46();
    virtual void Unk_47();
    virtual void Unk_48();
    virtual void Unk_49();
    virtual void Unk_4A();
    virtual void Unk_4B();
    virtual void Unk_4C();
    virtual void Unk_4D();
    virtual void Unk_4E();
    virtual void Unk_4F();
    virtual void Unk_50();
    virtual void Unk_51();
    virtual void Unk_52();
    virtual void Unk_53();
    virtual void Unk_54();
    virtual void Unk_55();
    virtual void Unk_56();
    virtual void Unk_57();
    virtual void Unk_58();
    virtual void Unk_59();
    virtual void Unk_5A();
    virtual void Unk_5B();
    virtual void Unk_5C();
    virtual void Unk_5D();
    virtual void Unk_5E();
    virtual void Unk_5F();
    virtual void Unk_60();
    virtual void Unk_61();
    virtual void Unk_62();
    virtual void Unk_63();
    virtual void Unk_64();
    virtual void Unk_65();
    virtual void Unk_66();
    virtual void Unk_67();
    virtual void Unk_68();
    virtual void Unk_69();
    virtual void Unk_6A();
    virtual void Unk_6B();
    virtual void Unk_6C();
    virtual void Unk_6D();
    virtual void Unk_6E();
    virtual void Unk_6F();
    virtual void Unk_70();
    virtual void Unk_71();
    virtual void Unk_72();
    virtual void Unk_73();
    virtual void Unk_74();
    virtual void Unk_75();
    virtual void Unk_76();
    virtual void Unk_77();
    virtual void Unk_78();
    virtual void Unk_79();
    virtual void Unk_7A();
    virtual void Unk_7B();
    virtual void Unk_7C();
    virtual void Unk_7D();
    virtual void Unk_7E();
    virtual void Unk_7F();
    virtual void Unk_80();
    virtual void Unk_81();
    virtual void Unk_82();
    virtual void Unk_83();
    virtual void Unk_84();
    virtual void Unk_85();
    virtual void Unk_86();
    virtual void Unk_87();
    virtual void Unk_88();
    virtual void Unk_89();
    virtual void Unk_8A();
    virtual void Unk_8B();
    virtual void* Get3D() const;                // 0x460
    virtual void Unk_8D();
    virtual void Unk_8E();
    virtual void Unk_8F();
    virtual void Unk_90();
    virtual void Unk_91();
    virtual void Unk_92();
    virtual void Unk_93();
    virtual void Unk_94();
    virtual void Unk_95();
    virtual void Unk_96();
    virtual void Unk_97();
    virtual void Unk_98();
    virtual void Unk_99();
    virtual void Unk_9A();
    virtual void Unk_9B();
    virtual void Unk_9C();
    virtual void Unk_9D();
    virtual void Unk_9E();
    virtual void Unk_9F();
    virtual void Unk_A0();
    virtual void Unk_A1();
    virtual void Unk_A2();
    virtual void Unk_A3();
    virtual void Unk_A4();
    virtual void Unk_A5();
    virtual void Unk_A6();
    virtual void Unk_A7();
    virtual void Unk_A8();
    virtual void Unk_A9();
    virtual void Unk_AA();
    virtual void Unk_AB();
    virtual void Unk_AC();
    virtual void Unk_AD();
    virtual void Unk_AE();
    virtual void Unk_AF();
    virtual void Unk_B0();
    virtual void Unk_B1();
    virtual void Unk_B2();
    virtual void Unk_B3();
    virtual void Unk_B4();
    virtual void Unk_B5();
    virtual void Unk_B6();
    virtual void Unk_B7();
    virtual void Unk_B8();
    virtual void Unk_B9();
    virtual void Unk_BA();
    virtual void Unk_BB();
    virtual void Unk_BC();
    virtual void Unk_BD();
    virtual void Unk_BE();
    virtual void Unk_BF();
    virtual bool IsDead(bool abNotEssential) const;   // 0x600

    bool GetGhost() const;
    bool CanAttackActor(Actor* apTarget);
    float GetHeight() const;
    bool IsCommandedActor() const { return ((unsigned char)(uiActorFlags >> 26) & 1) != 0; }

    char pad08[0x20];
    unsigned int uiRefCountAndHandleBits;       // 0x28 (BSHandleRefObject)
    char pad2C[0xa4];
    NiPoint3 Location;                          // 0xd0
    char padDC[0x1f4];
    unsigned int uiActorFlags;                  // 0x2d0
};

// the player
extern "C" Actor* TESObjectREFR_pPlayerRefr;

class MagicCaster {
public:
    static bool RunExplosionLOSPick(const NiPoint3& arOrigin, Actor* apTarget);
};

struct ActorHandleArray : BSTArrayHeapAllocator, BSTArrayBase {
    typedef BSPointerHandle<Actor> Handle;
    static const unsigned int NotFound = 0xFFFFFFFF;

    unsigned int find(const Handle& arHandle) const {
        unsigned int uiFoundIndex = NotFound;
        unsigned int uiIndex = 0;
        const unsigned int uiCount = size;
        if (uiCount != 0) {
            size_t byteOffset;
            std::memset(&byteOffset, 0, sizeof(byteOffset));
            do {
                if (uiFoundIndex != NotFound) {
                    break;
                }
                const unsigned char* pBytes = static_cast<const unsigned char*>(data);
                const Handle& rElement = *reinterpret_cast<const Handle*>(pBytes + byteOffset);
                if (rElement.uiHandle == arHandle.uiHandle) {
                    uiFoundIndex = uiIndex;
                }
                ++uiIndex;
                byteOffset += sizeof(Handle);
            } while (uiIndex < uiCount);
        }
        return uiFoundIndex;
    }
};

namespace {
    class ActorTargetCheck {
    public:
        virtual bool IsValid(Actor* apActor);

        const NiPoint3* pOrigin;                // 0x08
        Actor* pSource;                         // 0x10
        const ActorHandleArray* pExcluded;      // 0x18
    };

    bool ActorTargetCheck::IsValid(Actor* apActor) {
        NiPoint3 origin = *pOrigin;
        if (apActor) {
            NiPoint3 direction = apActor->Location;
            direction.z += apActor->GetHeight() * real_3f000000;
            direction.x -= origin.x;
            direction.y -= origin.y;
            direction.z -= origin.z;
            Unitize(direction);
            float fDistance = real_42000000;
            direction.x *= fDistance;
            direction.y *= fDistance;
            direction.z *= fDistance;
            origin.x += direction.x;
            origin.y += direction.y;
            origin.z += direction.z;
        }
        BSPointerHandle<Actor> hactor;
        if (apActor && !(apActor->uiRefCountAndHandleBits & 0x3FF)) {
            hactor.uiHandle = BSUntypedPointerHandle_21_5_hNull.uiHandle;
        } else {
            BSPointerHandle<Actor> hnew = BSPointerHandleManagerInterface<Actor, HandleManager>::CreateHandle(apActor);
            hactor = hnew;
        }
        bool bSourceIsPlayer = pSource && pSource == TESObjectREFR_pPlayerRefr;
        if (!apActor || !apActor->Get3D() || apActor->GetGhost() || apActor->IsDead(false) || apActor == pSource) return false;
        if (bSourceIsPlayer) {
            if (apActor->IsCommandedActor()) return false;
        } else if (!pSource || !pSource->CanAttackActor(apActor)) {
            return false;
        }
        if (pExcluded->find(hactor) != ActorHandleArray::NotFound || !MagicCaster::RunExplosionLOSPick(origin, apActor)) return false;
        return true;
    }
}
}   // namespace ns_ActorTargetCheck_IsValid_ChainExplosion
