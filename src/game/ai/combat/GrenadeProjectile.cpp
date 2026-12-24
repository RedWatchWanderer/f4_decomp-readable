// Functions of game/ai/combat/GrenadeProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "MemoryManager.h"
#include <stddef.h>
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <xmmintrin.h>
#include "TESObjectREFR.h"
#include "NiRefObject.h"
#include "Setting.h"
#include <new>

// @f4 0x140fb86c0
namespace ns_GrenadeProjectile_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool GrenadeProjectile_lambda_3917b636_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_GrenadeProjectile_lambda_3917b636_operator_call

// @f4 0x140fb8710
namespace ns_GrenadeProjectile_lambda_4b841932_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GrenadeProjectile_lambda_4b841932_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GrenadeProjectile_lambda_4b841932_operator_call

// @f4 0x140fb8cb0
namespace ns_GrenadeProjectile_dtor {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x18];
	void** pVtable20;
	char pad28[0x8];
	void** pVtable30;
	void** pVtable38;
	void** pVtable40;
	void** pVtable48;
	void** pVtable50;
	void** pVtable58;
	char pad60[0x210];
	unsigned __int64 u270;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern void* GrenadeProjectile_vftable_TESForm[];
extern void* GrenadeProjectile_vftable_BSHandleRefObject[];
extern void* GrenadeProjectile_vftable_BSActiveGraphIfInactiveEvent[];
extern void* GrenadeProjectile_vftable_BSAnimationGraphEvent[];
extern void* GrenadeProjectile_vftable_BGSInventoryListEvent[];
extern void* GrenadeProjectile_vftable_IAnimationGraphManagerHolder[];
extern void* GrenadeProjectile_vftable_IKeywordFormBase[];
extern void* GrenadeProjectile_vftable_ActorValueOwner[];
void BGSDecalGroup_RemoveAllDecals(unsigned __int64);
void BGSDecalGroup_dtor(unsigned __int64);
void MemoryManager_UpdateInitState(void*, void*);
void Projectile_dtor(Object*);

void GrenadeProjectile_dtor(Object* apThis)
{
	apThis->pVtable = GrenadeProjectile_vftable_TESForm;
	apThis->pVtable20 = GrenadeProjectile_vftable_BSHandleRefObject;
	apThis->pVtable30 = GrenadeProjectile_vftable_BSActiveGraphIfInactiveEvent;
	apThis->pVtable38 = GrenadeProjectile_vftable_BSAnimationGraphEvent;
	apThis->pVtable40 = GrenadeProjectile_vftable_BGSInventoryListEvent;
	apThis->pVtable48 = GrenadeProjectile_vftable_IAnimationGraphManagerHolder;
	apThis->pVtable50 = GrenadeProjectile_vftable_IKeywordFormBase;
	apThis->pVtable58 = GrenadeProjectile_vftable_ActorValueOwner;
	unsigned __int64 v0 = apThis->u270;
	if (v0)
	{
	BGSDecalGroup_RemoveAllDecals(v0);
	}
	unsigned __int64 v1 = apThis->u270;
	if (v1)
	{
	BGSDecalGroup_dtor(v1);
	if (MemoryManager_Instance_uiinitFence != 2)
	{
	MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
	}
	MemoryManager_Instance_cbuffer.Deallocate((void*)v1, false);
	}
	Projectile_dtor(apThis);
}
}   // namespace ns_GrenadeProjectile_dtor

// @f4 0x140fb8fd0
namespace ns_GrenadeProjectile_IsGrenadeProjectile {
class GrenadeProjectile;

bool GrenadeProjectile_IsGrenadeProjectile(const GrenadeProjectile*)
{
    return true;
}
}   // namespace ns_GrenadeProjectile_IsGrenadeProjectile

// @f4 0x140fb8fe0
namespace ns_GrenadeProjectile_Process3D {
// src: RTTI -- GrenadeProjectile, virtual function slot 205.
// Broadcasts the projectile's "third person" state flag to the global event source.
extern "C" {
extern void* TaskQueueInterface_pInstance;   // event source global (loaded by value)
void TaskQueueInterface_QueueSetLightState(void* source, void* target, bool flag);
}

struct GrenadeStateFlags {
    unsigned __int64 low : 9;
    unsigned __int64 inThirdPerson : 1;   // +0x260, bit 9
    unsigned __int64 rest : 54;
};

void GrenadeProjectile_Process3D(void* self)
{
    GrenadeStateFlags* flags = (GrenadeStateFlags*)((char*)self + 0x260);
    bool flag = ~flags->inThirdPerson & 1;
    TaskQueueInterface_QueueSetLightState(TaskQueueInterface_pInstance, self, flag);
}
}   // namespace ns_GrenadeProjectile_Process3D

// @f4 0x140fb9270
namespace ns_GrenadeProjectile_OnKill {
// The grenade is killed: its decal group (when it has one) goes through BGSDecalGroup_RemoveAllDecals, then its 3D is cleared with the
// 3D tasks queued.
// Written from the game's code with CommonLibF4's names.


// Private stand-ins until include/ has the types.

class NiAVObject;

// src: RTTI (BGSDecalGroup)
class BGSDecalGroup
{
public:
    void BGSDecalGroup_RemoveAllDecals();
};

// src: RTTI (TESObjectREFR); slots 01-87 named by their offset, Set3D (88) after CommonLibF4 TESObjectREFRs.h
class TESObjectREFR
{
public:
    virtual ~TESObjectREFR();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void Set3D(NiAVObject* object, bool queue3DTasks);
};

// src: RTTI (Projectile; TESObjectREFR first)
class Projectile : public TESObjectREFR
{
public:
    unsigned char unknown008[0x268];
};

// src: RTTI (GrenadeProjectile; Projectile first), decalGroup after CommonLibF4 Projectiles.h
class GrenadeProjectile : public Projectile
{
public:
    void OnKill();   // src: CommonLibF4 Projectiles.h (Projectile slot CC; vtable from the f4decomp symbol map)

    BGSDecalGroup* decalGroup;   // 270
};

void GrenadeProjectile::OnKill()
{
    if (decalGroup)
        decalGroup->BGSDecalGroup_RemoveAllDecals();
    Set3D(NULL, true);
}
}   // namespace ns_GrenadeProjectile_OnKill

// @f4 0x140fb92b0
#pragma push_macro("VSLOT")
namespace ns_GrenadeProjectile_ReportCollision_hknpContactImpulseEvent {
struct hknpBodyIdBaseDiscriminant;

struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>
{
    hknpBodyId() {}
};

typedef hkUint32 hknpShapeKey;

class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A() {}
    NiPoint3A(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); }
    NiPoint3A& operator=(const NiPoint3A& arPoint) { _mm_store_ps(&x, _mm_load_ps(&arPoint.x)); return *this; }
    NiPoint3A operator-() const
    {
        NiPoint3A kResult;
        _mm_store_ps(&kResult.x, _mm_sub_ps(_mm_setzero_ps(), _mm_load_ps(&x)));
        return kResult;
    }
};

struct hknpStreamContactJacobian;

struct hknpStreamContactSolverTypes
{
    struct JacModHdr;
    struct JacModMfoldData
    {
        hknpShapeKey m_shapeKeyA;   // 00
        hknpShapeKey m_shapeKeyB;   // 04
    };
    struct MfoldData
    {
        hkUint8 m_pad00[0x10];
        hknpShapeKey m_shapeKeyA;   // 10
        hknpShapeKey m_shapeKeyB;   // 14
        hkUint8 m_pad18[0x30 - 0x18];
    };
};

struct hknpStreamContactJacobian
{
    hknpStreamContactSolverTypes::MfoldData m_manifolds[1];
};

class hknpStreamContactJacobianUtil
{
public:
    static hknpStreamContactSolverTypes::JacModHdr* getJacModHdr(const hknpStreamContactJacobian* jac);
    static hknpStreamContactSolverTypes::JacModMfoldData* getJacModMfoldData(const hknpStreamContactSolverTypes::JacModHdr* hdr);
};

struct hknpEvent
{
    hkUint16 m_type;
    hkUint16 m_sizeInBytes;
    hkUint32 m_pad04;
};

struct hknpBinaryBodyEvent : public hknpEvent
{
    hknpBodyId m_bodyIds[2];   // 08
};

struct hknpContactSolverEvent : public hknpBinaryBodyEvent
{
    __forceinline hknpShapeKey getShapeKeyA() const
    {
        if (m_isSingleManifold == 1)
            return m_contactJacobian->m_manifolds[m_manifoldIndex].m_shapeKeyA;
        return hknpStreamContactJacobianUtil::getJacModMfoldData(hknpStreamContactJacobianUtil::getJacModHdr(m_contactJacobian))->m_shapeKeyA;
    }
    __forceinline hknpShapeKey getShapeKeyB() const
    {
        if (m_isSingleManifold == 1)
            return m_contactJacobian->m_manifolds[m_manifoldIndex].m_shapeKeyB;
        return hknpStreamContactJacobianUtil::getJacModMfoldData(hknpStreamContactJacobianUtil::getJacModHdr(m_contactJacobian))->m_shapeKeyB;
    }

    const hknpStreamContactJacobian* m_contactJacobian;   // 10
    hkUint8 m_manifoldIndex;                              // 18
    hkUint8 m_isSingleManifold;                           // 19
};

struct hknpContactImpulseEvent : public hknpContactSolverEvent
{
    enum Status
    {
        STATUS_NONE = 0,
        STATUS_STARTED = 1
    };
    hkEnum<Status, hkUint8> m_status;   // 20
    float m_frictionFactor;             // 24
    hkUint8 m_pad28[0x30 - 0x28];
    float m_contactImpulses[4];         // 30
};

class hknpBody
{
public:
    hkUint8 m_pad00[0x44];
    hkUint32 m_44;                           // 44
    hkUint8 m_pad48[0x90 - 0x48];
};

class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadScope
    {
        ReadScope(hknpThreadSafetyCheck* apCheck) : m_pCheck(apCheck) { m_pCheck->acquireReadAccess(); }
        ~ReadScope() { m_pCheck->releaseReadAccess(); }
        hknpThreadSafetyCheck* m_pCheck;
    };

    hkUint8 m_data[0x28];
};

class hknpWorld
{
public:
    __forceinline const hknpBody& getBody(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::ReadScope scope(&m_threadSafetyCheck);
        return m_bodies[bodyId.value()];
    }

    hkUint8 m_pad000[0x20];
    hkArray<hknpBody> m_bodies;                               // 020
    hkUint8 m_pad030[0x690 - 0x30];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;        // 690
};

// stand-in for the Bethesda hknpWorld subclass
class hknpBSWorld : public hknpWorld
{
};

class bhkWorld
{
public:
    hkUint8 pad00[0x60];
    hknpBSWorld* pWorld;   // 60
};

class TESObjectCELL
{
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR;

namespace TESHavokUtilities
{
    TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId aBodyId);
}

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t QSize() const { return size; }
};

#define VSLOT(n) virtual void VirtualSlot##n();

class TESObjectREFR
{
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34) VSLOT(35) VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    VSLOT(60) VSLOT(61) VSLOT(62) VSLOT(63) VSLOT(64) VSLOT(65) VSLOT(66) VSLOT(67) VSLOT(68) VSLOT(69)
    VSLOT(70) VSLOT(71) VSLOT(72) VSLOT(73) VSLOT(74) VSLOT(75) VSLOT(76) VSLOT(77) VSLOT(78) VSLOT(79)
    VSLOT(80) VSLOT(81) VSLOT(82) VSLOT(83) VSLOT(84) VSLOT(85) VSLOT(86) VSLOT(87) VSLOT(88) VSLOT(89)
    VSLOT(90) VSLOT(91) VSLOT(92) VSLOT(93) VSLOT(94) VSLOT(95) VSLOT(96) VSLOT(97) VSLOT(98) VSLOT(99)
    VSLOT(100) VSLOT(101) VSLOT(102) VSLOT(103) VSLOT(104) VSLOT(105) VSLOT(106) VSLOT(107) VSLOT(108) VSLOT(109)
    VSLOT(110) VSLOT(111) VSLOT(112) VSLOT(113) VSLOT(114) VSLOT(115) VSLOT(116) VSLOT(117) VSLOT(118) VSLOT(119)
    VSLOT(120) VSLOT(121) VSLOT(122) VSLOT(123) VSLOT(124) VSLOT(125) VSLOT(126) VSLOT(127) VSLOT(128) VSLOT(129)
    VSLOT(130) VSLOT(131) VSLOT(132) VSLOT(133) VSLOT(134) VSLOT(135) VSLOT(136) VSLOT(137) VSLOT(138) VSLOT(139)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143) VSLOT(144) VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT(150) VSLOT(151) VSLOT(152) VSLOT(153) VSLOT(154) VSLOT(155) VSLOT(156) VSLOT(157) VSLOT(158) VSLOT(159)
    VSLOT(160) VSLOT(161) VSLOT(162) VSLOT(163) VSLOT(164) VSLOT(165) VSLOT(166) VSLOT(167) VSLOT(168) VSLOT(169)
    VSLOT(170) VSLOT(171) VSLOT(172) VSLOT(173) VSLOT(174) VSLOT(175) VSLOT(176) VSLOT(177) VSLOT(178) VSLOT(179)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189)
    VSLOT(190) VSLOT(191) VSLOT(192) VSLOT(193) VSLOT(194) VSLOT(195) VSLOT(196) VSLOT(197) VSLOT(198) VSLOT(199)
    VSLOT(200) VSLOT(201) VSLOT(202) VSLOT(203) VSLOT(204) VSLOT(205) VSLOT(206) VSLOT(207) VSLOT(208) VSLOT(209)
    VSLOT(210) VSLOT(211) VSLOT(212) VSLOT(213) VSLOT(214) VSLOT(215) VSLOT(216) VSLOT(217) VSLOT(218) VSLOT(219)
    VSLOT(220) VSLOT(221) VSLOT(222) VSLOT(223) VSLOT(224) VSLOT(225) VSLOT(226) VSLOT(227)

    hkUint8 pad008[0xb8 - 0x8];
    TESObjectCELL* pParentCell;     // B8
    hkUint8 pad0c0[0x110 - 0xc0];
};

class Projectile : public TESObjectREFR
{
public:
    struct ImpactData;

    struct __declspec(align(16)) ImpactCreation
    {
        NiPoint3A kLocation;            // 00
        NiPoint3A kNormal;              // 10
        TESObjectREFR* pCollidee;       // 20
        hkUint32 uiBodyData;            // 28
        hknpBodyId kBodyId;             // 2C
        hknpShapeKey uiShapeKey;        // 30
        bool bUnk34;                // 34
        bool bUnk35;                // 35
        bool bUnk36;                // 36

        ImpactCreation(const NiPoint3A& arLocation, const NiPoint3A& arNormal, TESObjectREFR* apCollidee, hkUint32 auiBodyData, const hknpBodyId& aBodyId, hknpShapeKey auiShapeKey)
            : kLocation(arLocation), kNormal(arNormal), pCollidee(apCollidee), uiBodyData(auiBodyData), kBodyId(aBodyId), uiShapeKey(auiShapeKey), bUnk34(false), bUnk35(false), bUnk36(false)
        {
        }
    };

    virtual void AddImpact(const ImpactCreation& arData);   // +0x720

    BSTArray<ImpactData*> kImpacts;     // 110
    hkUint8 pad128[0x270 - 0x128];
};

class GrenadeProjectile : public Projectile
{
public:
    void ReportCollision(const hknpContactImpulseEvent& arEvent, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal);

    void* pDecalGroup;              // 270
    bool bCollisionGroupReset;      // 278
};

// src: PC_PDB_2019 0x140fb92b0
void GrenadeProjectile::ReportCollision(const hknpContactImpulseEvent& arEvent, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal)
{
    bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
    if (kImpacts.size == 0 && pWorld && arEvent.m_status == hknpContactImpulseEvent::STATUS_STARTED)
    {
        unsigned int uiIndex = 1;
        TESObjectREFR* pRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, arEvent.m_bodyIds[1]);
        if (pRef == this)
        {
            uiIndex = 0;
            pRef = TESHavokUtilities::FindBodyIdRef(*pWorld->pWorld, arEvent.m_bodyIds[0]);
        }
        const hknpBody& kBody = pWorld->pWorld->getBody(arEvent.m_bodyIds[uiIndex]);
        hknpShapeKey uiShapeKey = uiIndex == 1 ? arEvent.getShapeKeyB() : arEvent.getShapeKeyA();
        ImpactCreation impactCData(arContactPoint, uiIndex == 1 ? arContactNormal : -arContactNormal, pRef, kBody.m_44, arEvent.m_bodyIds[uiIndex], uiShapeKey);
        AddImpact(impactCData);
    }
}
}   // namespace ns_GrenadeProjectile_ReportCollision_hknpContactImpulseEvent
#pragma pop_macro("VSLOT")

// @f4 0x140fb94a0
namespace ns_GrenadeProjectile_ReportCollision_Actor {
// Collision filter info (layer, group and flags in one word).
class CFilter {
public:
    CFilter();

    uint32_t filter;
};

// 16-byte aligned point.
class NiPoint3A {
public:
    NiPoint3A(const NiPoint3A& other) : quad(other.quad) {}

    __m128 quad;
};

class bhkCharacterController {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual CFilter GetCollisionFilter() const;   // 0x208
};

class Actor : public TESObjectREFR {
public:
    bhkCharacterController* GetCharController() const;
    CFilter GetCollisionFilter() const;
};

class Projectile {
public:
    // What a projectile hit and where.
    struct ImpactCreation {
        NiPoint3A location;          // 0x00
        NiPoint3A normal;            // 0x10
        TESObjectREFR* collidee;     // 0x20
        CFilter collideeFilter;      // 0x28
        CFilter sourceFilter;        // 0x2C
        uint32_t bodyID;             // 0x30
        uint8_t unk34;
        uint8_t unk35;
        uint8_t unk36;

        ImpactCreation(const NiPoint3A& point, const NiPoint3A& direction, TESObjectREFR* ref, CFilter refFilter, CFilter filter)
            : location(point), normal(direction), collidee(ref), collideeFilter(refFilter), sourceFilter(filter), bodyID(0xFFFFFFFF), unk34(0), unk35(0), unk36(0) {}
    };

    virtual void v000();
    virtual void v001();
    virtual void v002();
    virtual void v003();
    virtual void v004();
    virtual void v005();
    virtual void v006();
    virtual void v007();
    virtual void v008();
    virtual void v009();
    virtual void v010();
    virtual void v011();
    virtual void v012();
    virtual void v013();
    virtual void v014();
    virtual void v015();
    virtual void v016();
    virtual void v017();
    virtual void v018();
    virtual void v019();
    virtual void v020();
    virtual void v021();
    virtual void v022();
    virtual void v023();
    virtual void v024();
    virtual void v025();
    virtual void v026();
    virtual void v027();
    virtual void v028();
    virtual void v029();
    virtual void v030();
    virtual void v031();
    virtual void v032();
    virtual void v033();
    virtual void v034();
    virtual void v035();
    virtual void v036();
    virtual void v037();
    virtual void v038();
    virtual void v039();
    virtual void v040();
    virtual void v041();
    virtual void v042();
    virtual void v043();
    virtual void v044();
    virtual void v045();
    virtual void v046();
    virtual void v047();
    virtual void v048();
    virtual void v049();
    virtual void v050();
    virtual void v051();
    virtual void v052();
    virtual void v053();
    virtual void v054();
    virtual void v055();
    virtual void v056();
    virtual void v057();
    virtual void v058();
    virtual void v059();
    virtual void v060();
    virtual void v061();
    virtual void v062();
    virtual void v063();
    virtual void v064();
    virtual void v065();
    virtual void v066();
    virtual void v067();
    virtual void v068();
    virtual void v069();
    virtual void v070();
    virtual void v071();
    virtual void v072();
    virtual void v073();
    virtual void v074();
    virtual void v075();
    virtual void v076();
    virtual void v077();
    virtual void v078();
    virtual void v079();
    virtual void v080();
    virtual void v081();
    virtual void v082();
    virtual void v083();
    virtual void v084();
    virtual void v085();
    virtual void v086();
    virtual void v087();
    virtual void v088();
    virtual void v089();
    virtual void v090();
    virtual void v091();
    virtual void v092();
    virtual void v093();
    virtual void v094();
    virtual void v095();
    virtual void v096();
    virtual void v097();
    virtual void v098();
    virtual void v099();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105();
    virtual void v106();
    virtual void v107();
    virtual void v108();
    virtual void v109();
    virtual void v110();
    virtual void v111();
    virtual void v112();
    virtual void v113();
    virtual void v114();
    virtual void v115();
    virtual void v116();
    virtual void v117();
    virtual void v118();
    virtual void v119();
    virtual void v120();
    virtual void v121();
    virtual void v122();
    virtual void v123();
    virtual void v124();
    virtual void v125();
    virtual void v126();
    virtual void v127();
    virtual void v128();
    virtual void v129();
    virtual void v130();
    virtual void v131();
    virtual void v132();
    virtual void v133();
    virtual void v134();
    virtual void v135();
    virtual void v136();
    virtual void v137();
    virtual void v138();
    virtual void v139();
    virtual void v140();
    virtual void v141();
    virtual void v142();
    virtual void v143();
    virtual void v144();
    virtual void v145();
    virtual void v146();
    virtual void v147();
    virtual void v148();
    virtual void v149();
    virtual void v150();
    virtual void v151();
    virtual void v152();
    virtual void v153();
    virtual void v154();
    virtual void v155();
    virtual void v156();
    virtual void v157();
    virtual void v158();
    virtual void v159();
    virtual void v160();
    virtual void v161();
    virtual void v162();
    virtual void v163();
    virtual void v164();
    virtual void v165();
    virtual void v166();
    virtual void v167();
    virtual void v168();
    virtual void v169();
    virtual void v170();
    virtual void v171();
    virtual void v172();
    virtual void v173();
    virtual void v174();
    virtual void v175();
    virtual void v176();
    virtual void v177();
    virtual void v178();
    virtual void v179();
    virtual void v180();
    virtual void v181();
    virtual void v182();
    virtual void v183();
    virtual void v184();
    virtual void v185();
    virtual void v186();
    virtual void v187();
    virtual void v188();
    virtual void v189();
    virtual void v190();
    virtual void v191();
    virtual void v192();
    virtual void v193();
    virtual void v194();
    virtual void v195();
    virtual void v196();
    virtual void v197();
    virtual void v198();
    virtual void v199();
    virtual void v200();
    virtual void v201();
    virtual void v202();
    virtual void v203();
    virtual void v204();
    virtual void v205();
    virtual void v206();
    virtual void v207();
    virtual void v208();
    virtual void v209();
    virtual void v210();
    virtual void v211();
    virtual void v212();
    virtual void v213();
    virtual void v214();
    virtual void v215();
    virtual void v216();
    virtual void v217();
    virtual void v218();
    virtual void v219();
    virtual void v220();
    virtual void v221();
    virtual void v222();
    virtual void v223();
    virtual void v224();
    virtual void v225();
    virtual void v226();
    virtual void v227();
protected:
    virtual unsigned int AddImpact(const ImpactCreation& impact);   // 0x720

public:
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    uint32_t unk120;   // 0x120
};

class GrenadeProjectile : public Projectile {
public:
    void ReportCollision(Actor* apActor, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal);
};

// src: PC_PDB_2019 0x140fb94a0
// Reports a collision with an actor as an impact unless impacts are suppressed.
void GrenadeProjectile::ReportCollision(Actor* apActor, const NiPoint3A& arContactPoint, const NiPoint3A& arContactNormal)
{
    bhkCharacterController* controller = apActor ? apActor->GetCharController() : 0;
    if (!unk120 && controller) {
        CFilter filter = controller->GetCollisionFilter();
        ImpactCreation impactCData(arContactPoint, arContactNormal, apActor, apActor->GetCollisionFilter(), filter);
        AddImpact(impactCData);
    }
}
}   // namespace ns_GrenadeProjectile_ReportCollision_Actor

// @f4 0x140fb98b0
namespace ns_GrenadeProjectile_TurnOff {
// Turns the grenade off as any projectile, then processes its 3D; returns what the turn-off returned.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;
class NiAVObject;

namespace CELLJobs
{
    struct AnimatedRefJobData;
}

// src: RTTI (Projectile; bases TESObjectREFR, TESForm); slots C6-D8 after CommonLibF4 Projectiles.h, the earlier
// ones by their vtable offset
class Projectile
{
public:
    virtual ~Projectile();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* obj3D);
    virtual void UpdateImpl(float delta);
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData* data);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool Projectile_TurnOff(Actor* actionActor, bool silent);   // Projectile's TurnOff (slot D7)
    virtual bool Projectile_IsPermanent();                                  // Projectile's IsPermanent (slot D8)
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    bool GrenadeProjectile_TurnOff(Actor* actionActor, bool silent);   // GrenadeProjectile's TurnOff (src: CommonLibF4 Projectiles.h, slot D7)
};

bool GrenadeProjectile::GrenadeProjectile_TurnOff(Actor* actionActor, bool silent)
{
    bool result = Projectile::Projectile_TurnOff(actionActor, silent);
    Process3D();
    return result;
}
}   // namespace ns_GrenadeProjectile_TurnOff

// @f4 0x140fb98f0
namespace ns_GrenadeProjectile_HitBackToShooter {
struct Point3 {
    float x;
    float y;
    float z;
};

// The zero point.
extern const Point3 NiPoint3_ZERO;

struct Body;
void bhkUtilFunctions_AddVelocity_NiPoint3(Body* body, const Point3& value, bool flag);

class Reference {
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual void Unknown087();
    virtual void Unknown088();
    virtual void Unknown089();
    virtual void Unknown090();
    virtual void Unknown091();
    virtual void Unknown092();
    virtual void Unknown093();
    virtual void Unknown094();
    virtual void Unknown095();
    virtual void Unknown096();
    virtual void Unknown097();
    virtual void Unknown098();
    virtual void Unknown099();
    virtual void Unknown100();
    virtual void Unknown101();
    virtual void Unknown102();
    virtual void Unknown103();
    virtual void Unknown104();
    virtual void Unknown105();
    virtual void Unknown106();
    virtual void Unknown107();
    virtual void Unknown108();
    virtual void Unknown109();
    virtual void Unknown110();
    virtual void Unknown111();
    virtual void Unknown112();
    virtual void Unknown113();
    virtual void Unknown114();
    virtual void Unknown115();
    virtual void Unknown116();
    virtual void Unknown117();
    virtual void Unknown118();
    virtual void Unknown119();
    virtual void Unknown120();
    virtual void Unknown121();
    virtual void Unknown122();
    virtual void Unknown123();
    virtual void Unknown124();
    virtual void Unknown125();
    virtual void Unknown126();
    virtual void Unknown127();
    virtual void Unknown128();
    virtual void Unknown129();
    virtual void Unknown130();
    virtual void Unknown131();
    virtual void Unknown132();
    virtual void Unknown133();
    virtual void Unknown134();
    virtual void Unknown135();
    virtual void Unknown136();
    virtual void Unknown137();
    virtual void Unknown138();
    virtual void Unknown139();
    virtual Body* GetBody();
    virtual void Unknown141();
    virtual void Unknown142();
    virtual void Unknown143();
    virtual void Unknown144();
    virtual void Unknown145();
    virtual void Unknown146();
    virtual void Unknown147();
    virtual void Unknown148();
    virtual void Unknown149();
    virtual void Unknown150();
    virtual void Unknown151();
    virtual void Unknown152();
    virtual void Unknown153();
    virtual void Unknown154();
    virtual void Unknown155();
    virtual void Unknown156();
    virtual void Unknown157();
    virtual void Unknown158();
    virtual void Unknown159();
    virtual void Unknown160();
    virtual void Unknown161();
    virtual void Unknown162();
    virtual void Unknown163();
    virtual void Unknown164();
    virtual void Unknown165();
    virtual void Unknown166();
    virtual void Unknown167();
    virtual void Unknown168();
    virtual void Unknown169();
    virtual void Unknown170();
    virtual void Unknown171();
    virtual void Unknown172();
    virtual void Unknown173();
    virtual void Unknown174();
    virtual void Unknown175();
    virtual void Unknown176();
    virtual void Unknown177();
    virtual void Unknown178();
    virtual void Unknown179();
    virtual void Unknown180();
    virtual void Unknown181();
    virtual void Unknown182();
    virtual void Unknown183();
    virtual void Unknown184();
    virtual void Unknown185();
    virtual void Unknown186();
    virtual void Unknown187();
    virtual void Unknown188();
    virtual void Unknown189();
    virtual void Unknown190();
    virtual void Unknown191();
    virtual void Unknown192();
    virtual void Unknown193();
    virtual void Unknown194();
    virtual void Unknown195();
    virtual void Unknown196();
    virtual void Unknown197();
    virtual void Unknown198();
    virtual void Unknown199();
    virtual void Unknown200();
    virtual void Unknown201();
    virtual void Unknown202();
    virtual void Unknown203();
    virtual void Unknown204();
    virtual void Unknown205();
    virtual void Unknown206();
    virtual void Unknown207();
    virtual void Unknown208();
    virtual void Unknown209();
    virtual void Unknown210();
    virtual void Unknown211();
    virtual void Unknown212();
    virtual void Unknown213();
    virtual void Unknown214();
    virtual void Unknown215();
    virtual void Unknown216();
    virtual void Unknown217();
    virtual void Unknown218();
    virtual void Unknown219();
    virtual void Unknown220();
    virtual void Unknown221();
    virtual void Unknown222();
    virtual void Unknown223();
    virtual void Unknown224();
    virtual void Unknown225();
    virtual void Unknown226();
    virtual void Unknown227();
    virtual void Unknown228();
    virtual void Unknown229();
    virtual void Unknown230();
    virtual void UpdateBody();

    void GrenadeProjectile_HitBackToShooter();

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
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint32_t unk1A8;
};

// When the count at 0x1A8 is non-zero and the reference has a body, sets the body's value to the zero point and
// refreshes the reference.
void Reference::GrenadeProjectile_HitBackToShooter()
{
    if (unk1A8 != 0 && GetBody()) {
        bhkUtilFunctions_AddVelocity_NiPoint3(GetBody(), NiPoint3_ZERO, true);
        UpdateBody();
    }
}
}   // namespace ns_GrenadeProjectile_HitBackToShooter

// @f4 0x140fb9990
namespace ns_GrenadeProjectile_IsPermanent {
// Whether the grenade is permanent: when it is a mine, or as any projectile.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class Actor;
class NiAVObject;

namespace CELLJobs
{
    struct AnimatedRefJobData;
}

// src: RTTI (Projectile; bases TESObjectREFR, TESForm); slots C6-D8 after CommonLibF4 Projectiles.h, the earlier
// ones by their vtable offset
class Projectile
{
public:
    virtual ~Projectile();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0A0();
    virtual void unknown0A8();
    virtual void unknown0B0();
    virtual void unknown0B8();
    virtual void unknown0C0();
    virtual void unknown0C8();
    virtual void unknown0D0();
    virtual void unknown0D8();
    virtual void unknown0E0();
    virtual void unknown0E8();
    virtual void unknown0F0();
    virtual void unknown0F8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178();
    virtual void unknown180();
    virtual void unknown188();
    virtual void unknown190();
    virtual void unknown198();
    virtual void unknown1A0();
    virtual void unknown1A8();
    virtual void unknown1B0();
    virtual void unknown1B8();
    virtual void unknown1C0();
    virtual void unknown1C8();
    virtual void unknown1D0();
    virtual void unknown1D8();
    virtual void unknown1E0();
    virtual void unknown1E8();
    virtual void unknown1F0();
    virtual void unknown1F8();
    virtual void unknown200();
    virtual void unknown208();
    virtual void unknown210();
    virtual void unknown218();
    virtual void unknown220();
    virtual void unknown228();
    virtual void unknown230();
    virtual void unknown238();
    virtual void unknown240();
    virtual void unknown248();
    virtual void unknown250();
    virtual void unknown258();
    virtual void unknown260();
    virtual void unknown268();
    virtual void unknown270();
    virtual void unknown278();
    virtual void unknown280();
    virtual void unknown288();
    virtual void unknown290();
    virtual void unknown298();
    virtual void unknown2A0();
    virtual void unknown2A8();
    virtual void unknown2B0();
    virtual void unknown2B8();
    virtual void unknown2C0();
    virtual void unknown2C8();
    virtual void unknown2D0();
    virtual void unknown2D8();
    virtual void unknown2E0();
    virtual void unknown2E8();
    virtual void unknown2F0();
    virtual void unknown2F8();
    virtual void unknown300();
    virtual void unknown308();
    virtual void unknown310();
    virtual void unknown318();
    virtual void unknown320();
    virtual void unknown328();
    virtual void unknown330();
    virtual void unknown338();
    virtual void unknown340();
    virtual void unknown348();
    virtual void unknown350();
    virtual void unknown358();
    virtual void unknown360();
    virtual void unknown368();
    virtual void unknown370();
    virtual void unknown378();
    virtual void unknown380();
    virtual void unknown388();
    virtual void unknown390();
    virtual void unknown398();
    virtual void unknown3A0();
    virtual void unknown3A8();
    virtual void unknown3B0();
    virtual void unknown3B8();
    virtual void unknown3C0();
    virtual void unknown3C8();
    virtual void unknown3D0();
    virtual void unknown3D8();
    virtual void unknown3E0();
    virtual void unknown3E8();
    virtual void unknown3F0();
    virtual void unknown3F8();
    virtual void unknown400();
    virtual void unknown408();
    virtual void unknown410();
    virtual void unknown418();
    virtual void unknown420();
    virtual void unknown428();
    virtual void unknown430();
    virtual void unknown438();
    virtual void unknown440();
    virtual void unknown448();
    virtual void unknown450();
    virtual void unknown458();
    virtual void unknown460();
    virtual void unknown468();
    virtual void unknown470();
    virtual void unknown478();
    virtual void unknown480();
    virtual void unknown488();
    virtual void unknown490();
    virtual void unknown498();
    virtual void unknown4A0();
    virtual void unknown4A8();
    virtual void unknown4B0();
    virtual void unknown4B8();
    virtual void unknown4C0();
    virtual void unknown4C8();
    virtual void unknown4D0();
    virtual void unknown4D8();
    virtual void unknown4E0();
    virtual void unknown4E8();
    virtual void unknown4F0();
    virtual void unknown4F8();
    virtual void unknown500();
    virtual void unknown508();
    virtual void unknown510();
    virtual void unknown518();
    virtual void unknown520();
    virtual void unknown528();
    virtual void unknown530();
    virtual void unknown538();
    virtual void unknown540();
    virtual void unknown548();
    virtual void unknown550();
    virtual void unknown558();
    virtual void unknown560();
    virtual void unknown568();
    virtual void unknown570();
    virtual void unknown578();
    virtual void unknown580();
    virtual void unknown588();
    virtual void unknown590();
    virtual void unknown598();
    virtual void unknown5A0();
    virtual void unknown5A8();
    virtual void unknown5B0();
    virtual void unknown5B8();
    virtual void unknown5C0();
    virtual void unknown5C8();
    virtual void unknown5D0();
    virtual void unknown5D8();
    virtual void unknown5E0();
    virtual void unknown5E8();
    virtual void unknown5F0();
    virtual void unknown5F8();
    virtual void unknown600();
    virtual void unknown608();
    virtual void unknown610();
    virtual void unknown618();
    virtual void unknown620();
    virtual void unknown628();
    virtual bool IsMissileProjectile() const;
    virtual bool IsGrenadeProjectile() const;
    virtual bool IsFlameProjectile() const;
    virtual bool IsBeamProjectile() const;
    virtual bool IsFogProjectile() const;
    virtual bool IsBarrierProjectile() const;
    virtual void OnKill();
    virtual void Process3D();
    virtual void PostLoad3D(NiAVObject* obj3D);
    virtual void UpdateImpl(float delta);
    virtual bool ProcessImpacts();
    virtual void Update3D(CELLJobs::AnimatedRefJobData* data);
    virtual bool IsMine() const;
    virtual float GetPowerSpeedMult() const;
    virtual float GetWeaponSpeedMult() const;
    virtual bool GetStopMainSoundAfterImpact() const;
    virtual void ReportHavokDeactivation();
    virtual bool Projectile_TurnOff(Actor* actionActor, bool silent);   // Projectile's TurnOff (slot D7)
    virtual bool Projectile_IsPermanent();                                  // Projectile's IsPermanent (slot D8)
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    bool GrenadeProjectile_IsPermanent();   // GrenadeProjectile's IsPermanent (src: CommonLibF4 Projectiles.h, slot D8)
};

bool GrenadeProjectile::GrenadeProjectile_IsPermanent()
{
    return IsMine() || Projectile::Projectile_IsPermanent();
}
}   // namespace ns_GrenadeProjectile_IsPermanent

// @f4 0x140fb99d0
namespace ns_GrenadeProjectile_SaveGame {
// Saves a grenade projectile for a save game: the projectile's own state, then its decal group.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class BGSSaveFormBuffer;

// src: RTTI (BGSDecalGroup)
class BGSDecalGroup
{
public:
    void BGSDecalGroup_SaveDecalGroup(BGSSaveFormBuffer* buffer);
};

// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_SaveGame(BGSSaveFormBuffer* buffer);   // Projectile::SaveGame, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (GrenadeProjectile); decalGroup after CommonLibF4 Projectiles.h.
class GrenadeProjectile : public Projectile
{
public:
    void GrenadeProjectile_SaveGame(BGSSaveFormBuffer* buffer);

    BGSDecalGroup* decalGroup;
};

void GrenadeProjectile::GrenadeProjectile_SaveGame(BGSSaveFormBuffer* buffer)
{
    Projectile::Projectile_SaveGame(buffer);
    decalGroup->BGSDecalGroup_SaveDecalGroup(buffer);
}
}   // namespace ns_GrenadeProjectile_SaveGame

// @f4 0x140fb9a10
namespace ns_GrenadeProjectile_LoadGame {
extern "C" {
    void Projectile_LoadGame(void* param);
    void BGSDecalGroup_LoadDecalGroup(void* param1, void* param2);
}

struct TargetObject {
    uint8_t unk_000[0x270];
    void* field_270;
};

void GrenadeProjectile_LoadGame(void* param_rcx, void* param_rdx) {
    void* param_rbx = param_rdx;
    TargetObject* obj = static_cast<TargetObject*>(param_rcx);

    Projectile_LoadGame(obj);

    void* arg_rcx = obj->field_270;
    void* arg_rdx = param_rbx;

    BGSDecalGroup_LoadDecalGroup(arg_rcx, arg_rdx);
}
}   // namespace ns_GrenadeProjectile_LoadGame

// @f4 0x140fb9a50
namespace ns_GrenadeProjectile_InitLoadGame {
void Projectile_InitLoadGame();

void GrenadeProjectile_InitLoadGame(void)
{
    Projectile_InitLoadGame();
    return;
}
}   // namespace ns_GrenadeProjectile_InitLoadGame

// @f4 0x140fb9a60
namespace ns_GrenadeProjectile_FinishLoadGame {
// Finishes loading the projectile as any projectile, then runs the step at 0x140fb9db0 when bit 8 of its flags is set.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSLoadGameBuffer)
class BGSLoadGameBuffer;

// src: RTTI (Projectile); flags after CommonLibF4 Projectiles.h, with a bit test of our own
class Projectile
{
public:
    virtual ~Projectile();
    void Projectile_FinishLoadGame(BGSLoadGameBuffer* buffer);   // the projectile's own finish

    bool IsFlagSet(uint32_t bit) const { return ((flags >> bit) & 1) != 0; }

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (GrenadeProjectile)
class GrenadeProjectile : public Projectile
{
public:
    void GrenadeProjectile_FinishLoadGame(BGSLoadGameBuffer* buffer);
    void GrenadeProjectile_Track();
};

void GrenadeProjectile::GrenadeProjectile_FinishLoadGame(BGSLoadGameBuffer* buffer)
{
    Projectile::Projectile_FinishLoadGame(buffer);
    if (IsFlagSet(8))
        GrenadeProjectile_Track();
}
}   // namespace ns_GrenadeProjectile_FinishLoadGame

// @f4 0x140fb9aa0
namespace ns_GrenadeProjectile_Revert {
// Reverts a grenade projectile: the projectile's own revert, then its collision group is no longer marked reset.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class BGSLoadFormBuffer;
class BGSDecalGroup;

// Private stand-ins until include/ has the types.
// src: RTTI (Projectile)
class Projectile
{
public:
    void Projectile_Revert(BGSLoadFormBuffer* buffer);   // Projectile::Revert, the base class's own

    unsigned char unknown000[0x270];
};

// src: RTTI (GrenadeProjectile); fields after CommonLibF4 Projectiles.h.
class GrenadeProjectile : public Projectile
{
public:
    void GrenadeProjectile_Revert(BGSLoadFormBuffer* buffer);

    BGSDecalGroup* decalGroup;
    bool collisionGroupReset;
};

void GrenadeProjectile::GrenadeProjectile_Revert(BGSLoadFormBuffer* buffer)
{
    Projectile::Projectile_Revert(buffer);
    collisionGroupReset = false;
}
}   // namespace ns_GrenadeProjectile_Revert

// @f4 0x140fb9ad0
namespace ns_GrenadeProjectile_GetCollisionGroup {
class bhkCollisionFilter {
public:
    enum { kFirstDynamicGroup = 10 };

    char unknown00[0x1C];
    unsigned int collisionGroup;

    unsigned int AllocateCollisionGroup() {
        collisionGroup = (collisionGroup + 1) & 0xFFFF;
        if (collisionGroup == 0) {
            collisionGroup = kFirstDynamicGroup;
        }
        return collisionGroup;
    }
};

extern "C" bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;

class Projectile {
public:
    virtual unsigned int GetCollisionGroup() const;
};

class GrenadeProjectile : public Projectile {
public:
    unsigned int GetCollisionGroup() const override;
};

// src: PC_PDB_2019 0x140fb9ad0
unsigned int GrenadeProjectile::GetCollisionGroup() const {
    return BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter->AllocateCollisionGroup();
}
}   // namespace ns_GrenadeProjectile_GetCollisionGroup

// @f4 0x140fb9b00
namespace ns_GrenadeProjectile_GetLinearVelocity {
void TESObjectREFR_GetLinearVelocity();

void GrenadeProjectile_GetLinearVelocity(void)
{
    TESObjectREFR_GetLinearVelocity();
    return;
}
}   // namespace ns_GrenadeProjectile_GetLinearVelocity

// @f4 0x140fb9d50
namespace ns_GrenadeProjectile_TargetsWholeBody {
class GrenadeProjectile;

bool GrenadeProjectile_TargetsWholeBody(const GrenadeProjectile*)
{
    return true;
}
}   // namespace ns_GrenadeProjectile_TargetsWholeBody

// @f4 0x140fb9d60
namespace ns_GrenadeProjectile_GetDecalGroup {
// GrenadeProjectile_GetDecalGroup: qword field getter at far offset 0x270.
// src: reasoned â€” far-offset getter via byte arithmetic (Q4).
long long GrenadeProjectile_GetDecalGroup(void* self) { return *(long long*)((char*)self + 0x270); }
}   // namespace ns_GrenadeProjectile_GetDecalGroup

// @f4 0x140fb9d70
namespace ns_GrenadeProjectile_KillDecalGroup {
struct Object_140fb9d70 {
    char pad00[0x270];
    void* pTarget;
};

void BGSDecalGroup_RemoveAllDecals(Object_140fb9d70* object);

void GrenadeProjectile_KillDecalGroup(Object_140fb9d70* object)
{
    Object_140fb9d70* target = (Object_140fb9d70*)object->pTarget;
    if (target != 0)
        BGSDecalGroup_RemoveAllDecals(target);
}
}   // namespace ns_GrenadeProjectile_KillDecalGroup

// @f4 0x140fb9d90
namespace ns_GrenadeProjectile_OnEnterTrigger {
// Marks the grenade as having entered a trigger: sets bit 0x40000000 of the projectile's flags.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (Projectile), flags after CommonLibF4 Projectiles.h
class Projectile
{
public:
    virtual ~Projectile();

    unsigned char unknown008[0x258];
    uint64_t flags;   // 260
};

// src: RTTI (GrenadeProjectile; Projectile first)
class GrenadeProjectile : public Projectile
{
public:
    void OnEnterTrigger();   // src: CommonLibF4 Projectiles.h (Projectile slot E6; vtable from the f4decomp symbol map)
};

void GrenadeProjectile::OnEnterTrigger()
{
    flags |= 0x40000000;
}
}   // namespace ns_GrenadeProjectile_OnEnterTrigger

// @f4 0x140fba520
namespace ns_GrenadeProjectile_lambda_95ae4263_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool GrenadeProjectile_lambda_95ae4263_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_GrenadeProjectile_lambda_95ae4263_operator_call

// @f4 0x140fba5a0
namespace ns_GrenadeProjectile_lambda_e486b28e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool GrenadeProjectile_lambda_e486b28e_operator_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace ns_GrenadeProjectile_lambda_e486b28e_operator_call

// @f4 0x140fba630
namespace ns_GrenadeProjectile_lambda_e536666a_operator_call {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GrenadeProjectile_lambda_e536666a_operator_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GrenadeProjectile_lambda_e536666a_operator_call

// @f4 0x140fba680
namespace ns_GrenadeProjectile_lambda_e536666a_helper_func_cdecl {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool GrenadeProjectile_lambda_e536666a_helper_func_cdecl(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_GrenadeProjectile_lambda_e536666a_helper_func_cdecl

// @f4 0x140fba700
namespace ns_GrenadeProjectile_lambda_d1590af9_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool GrenadeProjectile_lambda_d1590af9_operator_call(void*, void** handle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, handle);
    return true;
}
}   // namespace ns_GrenadeProjectile_lambda_d1590af9_operator_call

// @f4 0x140fba720
namespace ns_GrenadeProjectile_lambda_d1590af9_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool GrenadeProjectile_lambda_d1590af9_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}
}   // namespace ns_GrenadeProjectile_lambda_d1590af9_helper_func_cdecl

// @f4 0x140fba7dc
namespace ns_GrenadeProjectile_vector_deleting_dtor {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x18];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba7dc
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor

// @f4 0x140fba7e8
namespace ns_GrenadeProjectile_vector_deleting_dtor_2 {
// src: reasoned from the two subobjects preceding the active graph sink in TESObjectREFR
class ProjectileReferencePrefix : public TESForm
{
    BSHandleRefObject handle;
};

// src: RTTI GrenadeProjectile, active graph event sink slot zero
// src: PC_PDB_2019 0x140fba7e8 (the suggested getter conflicts with the deleting destructor)
// Only the prefix and the event sink participate in this destructor adjustment.
class GrenadeProjectile : public ProjectileReferencePrefix, public BSTEventSink<BSActiveGraphIfInactiveEvent>
{
public:
    GrenadeProjectile();
    virtual ~GrenadeProjectile();
};

// Q14: The constructor emits the secondary vtable and its destructor thunk.
GrenadeProjectile::GrenadeProjectile()
{
}
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_2

// @f4 0x140fba7f4
namespace ns_GrenadeProjectile_vector_deleting_dtor_3 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x30];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba7f4
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_3

// @f4 0x140fba800
namespace ns_GrenadeProjectile_vector_deleting_dtor_4 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x38];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba800
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_4

// @f4 0x140fba80c
namespace ns_GrenadeProjectile_vector_deleting_dtor_5 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x40];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba80c
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_5

// @f4 0x140fba818
namespace ns_GrenadeProjectile_vector_deleting_dtor_6 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x48];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba818
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_6

// @f4 0x140fba824
namespace ns_GrenadeProjectile_vector_deleting_dtor_7 {
struct GrenadeProjectilePrimaryBase {
    virtual ~GrenadeProjectilePrimaryBase();
    char pad[0x50];
};

struct GrenadeProjectileSecondaryBase {
    virtual ~GrenadeProjectileSecondaryBase();
};

class GrenadeProjectile : public GrenadeProjectilePrimaryBase, public GrenadeProjectileSecondaryBase {
public:
    // src: RTTI 0x140fba824
    virtual ~GrenadeProjectile();
};


template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<GrenadeProjectile>();
}   // namespace ns_GrenadeProjectile_vector_deleting_dtor_7

// @f4 0x140fba830
namespace ns_GrenadeProjectile_scalar_deleting_dtor {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

class GrenadeProjectile;

void GrenadeProjectile_dtor(GrenadeProjectile* object);  // GrenadeProjectile's destructor

// src: RTTI (slot 0 of GrenadeProjectile's vtable, .?AVGrenadeProjectile@@: its scalar deleting destructor, written out). Destroys the object and
// returns its (aligned) memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GrenadeProjectile* object, unsigned int flags)
{
    GrenadeProjectile_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(object, true);
    }
    return object;
}
}   // namespace ns_GrenadeProjectile_scalar_deleting_dtor

// @f4 0x140fba890
namespace ns_bhkCharacterController_GetBodyId {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
};

unsigned __int64 bhkCharacterController_GetBodyId(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->V65();
	return auiArg1;
}
}   // namespace ns_bhkCharacterController_GetBodyId

// @f4 0x140fba8f0
namespace ns_Projectile_IsRune {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual void V87();
	virtual void V88();
	virtual void V89();
	virtual void V90();
	virtual void V91();
	virtual void V92();
	virtual void V93();
	virtual void V94();
	virtual void V95();
	virtual void V96();
	virtual void V97();
	virtual void V98();
	virtual void V99();
	virtual void V100();
	virtual void V101();
	virtual void V102();
	virtual void V103();
	virtual void V104();
	virtual void V105();
	virtual void V106();
	virtual void V107();
	virtual void V108();
	virtual void V109();
	virtual void V110();
	virtual void V111();
	virtual void V112();
	virtual void V113();
	virtual void V114();
	virtual void V115();
	virtual void V116();
	virtual void V117();
	virtual void V118();
	virtual void V119();
	virtual void V120();
	virtual void V121();
	virtual void V122();
	virtual void V123();
	virtual void V124();
	virtual void V125();
	virtual void V126();
	virtual void V127();
	virtual void V128();
	virtual void V129();
	virtual void V130();
	virtual void V131();
	virtual void V132();
	virtual void V133();
	virtual void V134();
	virtual void V135();
	virtual void V136();
	virtual void V137();
	virtual void V138();
	virtual void V139();
	virtual void V140();
	virtual void V141();
	virtual void V142();
	virtual void V143();
	virtual void V144();
	virtual void V145();
	virtual void V146();
	virtual void V147();
	virtual void V148();
	virtual void V149();
	virtual void V150();
	virtual void V151();
	virtual void V152();
	virtual void V153();
	virtual void V154();
	virtual void V155();
	virtual void V156();
	virtual void V157();
	virtual void V158();
	virtual void V159();
	virtual void V160();
	virtual void V161();
	virtual void V162();
	virtual void V163();
	virtual void V164();
	virtual void V165();
	virtual void V166();
	virtual void V167();
	virtual void V168();
	virtual void V169();
	virtual void V170();
	virtual void V171();
	virtual void V172();
	virtual void V173();
	virtual void V174();
	virtual void V175();
	virtual void V176();
	virtual void V177();
	virtual void V178();
	virtual void V179();
	virtual void V180();
	virtual void V181();
	virtual void V182();
	virtual void V183();
	virtual void V184();
	virtual void V185();
	virtual void V186();
	virtual void V187();
	virtual void V188();
	virtual void V189();
	virtual void V190();
	virtual void V191();
	virtual void V192();
	virtual void V193();
	virtual void V194();
	virtual void V195();
	virtual void V196();
	virtual void V197();
	virtual void V198();
	virtual void V199();
	virtual void V200();
	virtual void V201();
	virtual void V202();
	virtual void V203();
	virtual void V204();
	virtual void V205();
	virtual void V206();
	virtual void V207();
	virtual void V208();
	virtual void V209();
	virtual unsigned char V210();
	char pad08[0x1c0];
	unsigned __int64 u1c8;
};

unsigned char Projectile_IsRune(Object* apThis)
{
	unsigned char r0 = apThis->V210();
	unsigned __int64 v0 = r0;
	if ((unsigned char)v0)
	{
	if (apThis->u1c8)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_Projectile_IsRune

// @f4 0x142ab51c0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile

// @f4 0x142ab51f0
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GrenadeProjectile {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GrenadeProjectile()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_GrenadeProjectile

// @f4 0x142ab5200
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile

// @f4 0x142ab5210
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile

// @f4 0x142ab5220
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile

// @f4 0x142ab5230
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile

// @f4 0x142ab5240
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile

// @f4 0x142ab5250
namespace ns_init_DEG_15_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float DEG_15_GrenadeProjectile;

// Derives one global setting from another at startup.
void init_DEG_15_GrenadeProjectile()
{
    DEG_15_GrenadeProjectile = DEG_1_GrenadeProjectile * 15.0f;
}
}   // namespace ns_init_DEG_15_GrenadeProjectile

// @f4 0x142ab5270
namespace ns_init_DEG_1_GrenadeProjectile {
extern float DEG_TO_RAD_GrenadeProjectile;
extern float DEG_1_GrenadeProjectile;

void init_DEG_1_GrenadeProjectile()
{
    DEG_1_GrenadeProjectile = DEG_TO_RAD_GrenadeProjectile;
}
}   // namespace ns_init_DEG_1_GrenadeProjectile

// @f4 0x142ab5290
namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GrenadeProjectile {
extern unsigned char EmptyIdentifierSC_GrenadeProjectile[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_GrenadeProjectile()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_GrenadeProjectile, 0);
}
}   // namespace ns_init_SubgraphDataUtils_EmptyIdentifierSC_GrenadeProjectile

// @f4 0x142ab52a0
namespace ns_init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile {
extern float fHk2BSScaleSC_GrenadeProjectile;
extern float fBS2HkScaleSC_GrenadeProjectile;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile()
{
    fBS2HkScaleSC_GrenadeProjectile = 1.0f / fHk2BSScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_GrenadeProjectile

// @f4 0x142ab52c0
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile {
extern float DEG_15_GrenadeProjectile;
extern float fMaxAngleToConsiderForwardC_GrenadeProjectile;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile()
{
    fMaxAngleToConsiderForwardC_GrenadeProjectile = DEG_15_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_GrenadeProjectile

// @f4 0x142ab52e0
namespace ns_init_Movement_Constants_fSmallAngleS_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float fSmallAngleS_GrenadeProjectile;

void init_Movement_Constants_fSmallAngleS_GrenadeProjectile()
{
    fSmallAngleS_GrenadeProjectile = DEG_1_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_GrenadeProjectile

// @f4 0x142ab5300
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GrenadeProjectile {
extern float DEG_1_GrenadeProjectile;
extern float fSmallAngleSpeedS_GrenadeProjectile;

void init_Movement_Constants_fSmallAngleSpeedS_GrenadeProjectile()
{
    fSmallAngleSpeedS_GrenadeProjectile = DEG_1_GrenadeProjectile;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_GrenadeProjectile

// @f4 0x142ab5320
namespace ns_init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile {
extern float fBS2HkScaleSC_GrenadeProjectile;
extern float vBS2HkScaleSC_GrenadeProjectile;
extern float vBS2HkScaleSC_m128_f32_1_GrenadeProjectile;
extern float vBS2HkScaleSC_m128_f32_2_GrenadeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile()
{
    vBS2HkScaleSC_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
    vBS2HkScaleSC_m128_f32_1_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
    vBS2HkScaleSC_m128_f32_2_GrenadeProjectile = fBS2HkScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_GrenadeProjectile

// @f4 0x142ab5350
namespace ns_init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile {
extern float fHk2BSScaleSC_GrenadeProjectile;
extern float vHk2BSScaleSC_GrenadeProjectile;
extern float vHk2BSScaleSC_m128_f32_1_GrenadeProjectile;
extern float vHk2BSScaleSC_m128_f32_2_GrenadeProjectile;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile()
{
    vHk2BSScaleSC_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
    vHk2BSScaleSC_m128_f32_1_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
    vHk2BSScaleSC_m128_f32_2_GrenadeProjectile = fHk2BSScaleSC_GrenadeProjectile;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_GrenadeProjectile

// @f4 0x142be87e0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_GrenadeProjectile

// @f4 0x142be8840
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_GrenadeProjectile

// @f4 0x142be8850
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_GrenadeProjectile

// @f4 0x142be8860
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_GrenadeProjectile

// @f4 0x142be8870
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_GrenadeProjectile

// @f4 0x142be8880
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_GrenadeProjectile
